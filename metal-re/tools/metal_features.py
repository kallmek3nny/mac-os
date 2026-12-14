#!/usr/bin/env python3
"""Replay 26B131 Metal feature predicates and their real arm64e selector stubs."""

import argparse
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path
import struct

import unicorn as uc
from unicorn import arm64_const as reg
from unicorn import x86_const as x86

from instruction_map import kc, sections
from metal_tailcalls import CALLS, OBJC, checked_json, inventory
from metal_recovery import ROSETTA


QUERY, DEVICE, ARRAY, STACK, STOP = 0x100000, 0x103000, 0x105000, 0x10e000, 0x10f000
FAMILY = 'supportsFamily:'
SEARCH = 'supportsFamily:withFamilyArray:count:'
TIERS = {'argumentBuffersSupport', 'readWriteTextureSupport', 'samplerReductionModeSupport'}
MASK = (1 << 64) - 1


class Replay:
    family_entry, search_entry, heap_entry = 0x193f60734, 0x19405f7e8, 0x193f60748
    profile_begin, profile_end = 0x193f5d2d8, 0x193f5d358
    query_reg, profile_reg, pc_reg = reg.UC_ARM64_REG_X19, reg.UC_ARM64_REG_X0, reg.UC_ARM64_REG_PC
    validate_bytes = 'c0035fd6'

    def __init__(self, root, directory):
        data = (root / 'Metal.macho').read_bytes()
        calls = checked_json(directory / 'Metal-arm64e-calls.calls.json', CALLS['Metal-arm64e'])
        inventory(data, calls)
        survey, = (root / 'userspace-survey').glob('Metal-*.objc.json')
        meta = checked_json(survey, OBJC['Metal'])
        obj, = [o for o in meta['classes'] if o['name'] == '_MTLDeviceFeatureQueries']
        self.entries = {n: pc for n, _, pc in obj['methods']}
        self.methods = {n: pc for n, enc, pc in obj['methods'] if n.startswith('familySupports')}
        if (len(set(self.methods.values())) != 239 or len(self.methods) != 239 or
                any(t != 'B16@0:8' for n, t, _ in obj['methods'] if n in self.methods)):
            raise ValueError('unexpected feature inventory')
        ivars = {name: offset for name, _, offset, _ in obj['ivars']}
        self.table = QUERY + ivars['_featureInfo']
        self.flag = QUERY + ivars['isAGX']
        self.m = m = uc.Uc(uc.UC_ARCH_ARM64, uc.UC_MODE_ARM)
        m.mem_map(QUERY, 0x10000)
        m.mem_write(QUERY + ivars['_device'], struct.pack('<Q', DEVICE))
        (start, end, off, _), = sections(data)[1]
        page = start & ~4095
        m.mem_map(page, (end-page+4095) & ~4095)
        m.mem_write(start, data[off:off+end-start])
        # Use the splice's actual signed ivar offsets and check the survey.
        slot = 0x1eb8ba794
        layout = kc.parse_image(data, 0)
        self.sections = {s['name']: s for s in layout['sections']}
        for s in layout['segments']:
            if s['name'] not in ('__DATA', '__DATA_CONST', '__AUTH_CONST'):
                continue
            addr, size, pos = s['vmaddr'], s['filesize'], s['fileoff']
            m.mem_map(addr & ~4095, ((addr & 4095)+size+4095) & ~4095)
            m.mem_write(addr, data[pos:pos+size])
        if struct.unpack('<iii', m.mem_read(slot, 12)) != (ivars['_featureInfo'], ivars['_device'], ivars['isAGX']):
            raise ValueError('different Objective-C ivar layout')
        section = self.sections['__TEXT,__cstring']
        offset = layout['segments'][0]['fileoff'] + section['addr'] - layout['segments'][0]['vmaddr']
        self.strings = data[offset:offset+section['size']]

        self.stubs = {x['stub']: x for x in calls['entries'] if x['kind'] == 'selector'}
        self.dispatch, = {s['target'] for s in self.stubs.values()}
        self.super_init, = [x['stub'] for x in calls['entries'] if '_objc_msgSendSuper2' in x['symbols']]
        for page in {a & ~4095 for a in (*self.stubs, self.dispatch, self.super_init)}:
            m.mem_map(page, 4096)
        for addr, stub in self.stubs.items():
            m.mem_write(addr, bytes.fromhex(stub['bytes']))
        # Authentication is outside this probe. Substitute an ordinary return
        # only for a verified RETAB, in the private Unicorn address space.
        for pc in (0x1941388f0, 0x194138920, 0x194138cf0, 0x19413a7a8, 0x193f60774, 0x193f60730):
            if m.mem_read(pc, 4).hex() != 'ff0f5fd6':
                raise ValueError(f'expected RETAB at {pc:#x}')
            m.mem_write(pc, bytes.fromhex('c0035fd6'))
        self.visited = set()
        self.runs = 0
        self.executed = set()
        m.hook_add(uc.UC_HOOK_CODE, self.step)

    def step(self, m, pc, size, context):
        self.visited.add(pc)
        if pc in self.stubs:
            self.pending = self.stubs[pc]
        if pc == self.super_init:
            receiver, = struct.unpack('<Q', m.mem_read(m.reg_read(reg.UC_ARM64_REG_X0), 8))
            if receiver != QUERY or m.reg_read(reg.UC_ARM64_REG_LR) != 0x193f5d2b8:
                raise ValueError('unexpected superclass call')
            m.reg_write(reg.UC_ARM64_REG_X0, receiver)
            m.reg_write(reg.UC_ARM64_REG_PC, m.reg_read(reg.UC_ARM64_REG_LR))
            return
        if pc != self.dispatch:
            return
        stub, self.pending = self.pending, None
        if not stub or m.reg_read(reg.UC_ARM64_REG_X1) != stub['address']:
            raise ValueError('selector register disagrees with stub')
        if m.reg_read(reg.UC_ARM64_REG_X0) != DEVICE:
            raise ValueError('unexpected receiver')
        name = stub['selector']
        args = [m.reg_read(reg.UC_ARM64_REG_X2+i) for i in range(name.count(':'))]
        self.trace.append((name, args))
        if name in self.forward:
            m.reg_write(reg.UC_ARM64_REG_PC, self.forward[name])
            return
        result = self.reply[len(self.trace)-1]
        m.reg_write(reg.UC_ARM64_REG_X0, result)
        m.reg_write(reg.UC_ARM64_REG_PC, m.reg_read(reg.UC_ARM64_REG_LR))

    def run(self, entry, flag, reply=(), receiver=QUERY, argument=0, forward=None):
        self.pending, self.trace, self.reply, self.forward = None, [], reply, forward or {}
        self.runs += 1
        self.executed.add(entry)
        m = self.m
        m.mem_write(self.flag, bytes([flag]))
        m.reg_write(reg.UC_ARM64_REG_SP, STACK)
        m.reg_write(reg.UC_ARM64_REG_LR, STOP)
        m.reg_write(reg.UC_ARM64_REG_X0, receiver)
        m.reg_write(reg.UC_ARM64_REG_X1, 0xfeed)
        m.reg_write(reg.UC_ARM64_REG_X2, argument)
        m.emu_start(entry, STOP, count=5000)
        if m.reg_read(reg.UC_ARM64_REG_PC) != STOP or m.reg_read(reg.UC_ARM64_REG_SP) != STACK or self.pending:
            raise ValueError(f'incomplete feature call at {entry:#x}')
        return m.reg_read(reg.UC_ARM64_REG_X0), self.trace

    def predicate(self, entry, flag):
        """Distinguish a constant, a family query, a tier test and conditional sends."""
        value, trace = self.run(entry, flag, (1, 1), argument=0xdead)
        if not trace:
            if value != 0:
                raise ValueError(f'unexpected constant at {entry:#x}')
            return dict(kind='false')
        first, args = trace[0]
        if len(trace) == 2:
            if trace != [('supportsRaytracing', []), ('requiresRaytracingEmulation', [])]:
                raise ValueError(f'unknown two-message path at {entry:#x}')
            for a in (0, 1):
                for b in (0, 1):
                    result, actual = self.run(entry, flag, (a, b))
                    if result != (a and b) or actual != trace[:1+a]:
                        raise ValueError(f'wrong conditional dispatch at {entry:#x}')
            return dict(kind='and', selectors=[s for s, _ in trace])
        if len(trace) != 1:
            raise ValueError('unknown message sequence')
        samples = (0, 1, 2, MASK) if first in TIERS else (0, 1)
        for response in samples:
            result, actual = self.run(entry, flag, (response,), argument=0xfeed)
            expected = {'argumentBuffersSupport': response == 1,
                        'readWriteTextureSupport': response > 1,
                        'samplerReductionModeSupport': response != 0}.get(first, response)
            if actual != trace or result != expected:
                raise ValueError(f'unexpected reply handling at {entry:#x} for {first}')
        if first == FAMILY:
            return dict(kind='family', id=args[0])
        return dict(kind='tier' if first in TIERS else 'send', selector=first, arguments=args)

    def membership(self, families):
        """Route real sends into the two default Metal implementations in memory."""
        for items in ((), (1001,), (2002, 1001, 1010), (0, 0, 1002, 2002, MASK)):
            self.m.mem_write(DEVICE+0x288, struct.pack('<QQ', ARRAY, ARRAY+8*len(items)))
            self.m.mem_write(ARRAY, struct.pack(f'<{len(items)}Q', *items))
            for arg in sorted(families | {MASK, 0, 0x1000003e9}):
                result, trace = self.run(self.family_entry, 0, receiver=DEVICE, argument=arg,
                                         forward={SEARCH: self.search_entry})
                if result != (arg in items) or trace != [(SEARCH, [arg, ARRAY, len(items)])]:
                    raise ValueError('family membership mismatch')
            result, trace = self.run(self.heap_entry, 0, receiver=DEVICE,
                                     forward={FAMILY: self.family_entry, SEARCH: self.search_entry})
            if (result != (1001 in items or 2002 in items) or
                    [a[0] for name, a in trace if name == FAMILY] != ([1001] if 1001 in items else [1001, 2002])):
                raise ValueError('placement heap selection mismatch')

    def display_name(self, address):
        section = self.sections['__AUTH_CONST,__cfstring']
        if not section['addr'] <= address <= section['addr'] + section['size'] - 32:
            raise ValueError(f'unknown CFString at {address:#x}')
        _, flags, raw, length = struct.unpack('<4Q', self.m.mem_read(address, 32))
        # This cache uses slide format 5. The low 34 bits are a region offset.
        pos = 0x180000000 + (raw & ((1 << 34)-1)) - self.sections['__TEXT,__cstring']['addr']
        if (flags != 0x7c8 or pos < 0 or length == 0 or pos+length >= len(self.strings)
                or self.strings[pos+length] != 0):
            raise ValueError(f'unexpected CFString format at {address:#x}')
        return self.strings[pos:pos+length].decode('utf8')

    def constructor(self, records):
        """Tag each device reply across eight executions to recover the permutation."""
        count = len(records)
        accessors = ('nameForFeature:', 'requirementForFeature:', 'supportForFeature:')
        for profile, key, flag in ((10000, 'nonAGX', 0), (4, 'AGX', 1)):
            tags = [0]*count
            previous = trace = None
            for bit in range(8):
                self.m.mem_write(self.table, b'\0'*(24*count))
                reply = [profile] + [(i >> bit) & 1 for i in range(1, count+1)]
                result, events = self.run(self.entries['initWithDevice:'], 1-flag, reply, argument=DEVICE)
                if (result != QUERY or len(events) != count+1 or events[0] != ('featureProfile', [])
                        or (trace and events != trace) or self.m.mem_read(self.flag, 1)[0] != flag):
                    raise ValueError('unexpected initializer dispatch')
                trace = events
                rows = list(struct.iter_unpack('<QQB7x', self.m.mem_read(self.table, 24*count)))
                keys = [(title, requirement) for title, requirement, _ in rows]
                if previous and keys != previous:
                    raise ValueError('feature identity changed with device reply')
                previous = keys
                for i, (_, _, supported) in enumerate(rows):
                    if supported > 1:
                        raise ValueError('unexpected feature support encoding')
                    tags[i] |= supported << bit
            if sorted(tags) != list(range(1, count+1)):
                raise ValueError('device replies do not map one-to-one onto records')
            for i, (title, requirement, supported) in enumerate(rows):
                selector, args = trace[tags[i]]
                name = 'family' + selector[0].upper() + selector[1:]
                if args or name not in records:
                    raise ValueError(f'unmatched feature selector {selector}')
                row = records[name]
                facts = dict(index=i, label=self.display_name(title), device_query=selector)
                if any(row.setdefault(k, v) != v for k, v in facts.items()):
                    raise ValueError(f'inconsistent row identity at {i}')
                if row[key].get('id', 0) != requirement:
                    raise ValueError(f'family requirement disagrees with dispatch at index {i}')
                row[key]['requirement'] = requirement
                for accessor, expected in zip(accessors, (title, requirement, supported)):
                    actual, calls = self.run(self.entries[accessor], flag, argument=i)
                    if calls or actual != expected:
                        raise ValueError(f'{accessor} failed at index {i}')
        if {r['index'] for r in records.values()} != set(range(count)):
            raise ValueError('incomplete feature index')
        validate = self.entries['validate']
        if self.m.mem_read(validate, len(self.validate_bytes)//2).hex() != self.validate_bytes or self.run(validate, 0)[1]:
            raise ValueError('unexpected validation body')
        if not set(self.entries.values()) <= self.executed:
            raise ValueError('missing method replay')

    def profiles(self):
        # Start just after featureProfile and stop before the first use of
        # isAGX. Opposite initial values distinguish a zero store from no store.
        result = {}
        for base, end in ((-1, 15), (9999, 10004), (19999, 20004), (29999, 30008)):
            for profile in range(base, end):
                values = []
                for prior in (0, 1):
                    self.m.mem_write(self.flag, bytes([prior]))
                    self.m.reg_write(self.query_reg, QUERY)
                    self.m.reg_write(self.profile_reg, profile & MASK)
                    self.m.emu_start(self.profile_begin, self.profile_end, count=40)
                    if self.m.reg_read(self.pc_reg) != self.profile_end:
                        raise ValueError('profile selection failed')
                    values.append(self.m.mem_read(self.flag, 1)[0])
                result[str(profile)] = {(0, 1): 'preserved', (0, 0): 'nonAGX', (1, 1): 'AGX'}[tuple(values)]
        return result


class RosettaReplay(Replay):
    """Use Rosetta's own selector references and x86-64 message dispatch ABI."""
    family_entry, search_entry, heap_entry = 0x7ff81761895e, 0x7ff817729e1d, 0x7ff817618986
    profile_begin, profile_end = 0x7ff817613ef4, 0x7ff817613f4b
    query_reg, profile_reg, pc_reg = x86.UC_X86_REG_RBX, x86.UC_X86_REG_RAX, x86.UC_X86_REG_RIP
    validate_bytes = '554889e55dc3'

    def __init__(self, root):
        from dyldcache import CacheSet
        data = (root / 'lowering/Metal.macho').read_bytes()
        if sha256(data).hexdigest() != ROSETTA:
            raise ValueError('unexpected Rosetta Metal image')
        survey, = (root / 'userspace-survey').glob('Metal-*.objc.json')
        meta = checked_json(survey, 'cc6a21d21bf756db822f4144f9e3f268bc38893900bb3cce93fb44acc4f975e4')
        obj, = [o for o in meta['classes'] if o['name'] == '_MTLDeviceFeatureQueries']
        self.entries = {n: pc for n, _, pc in obj['methods']}
        self.methods = {n: pc for n, pc in self.entries.items() if n.startswith('familySupports')}
        ivars = {name: offset for name, _, offset, _ in obj['ivars']}
        self.table, self.flag = QUERY + ivars['_featureInfo'], QUERY + ivars['isAGX']
        self.m = m = uc.Uc(uc.UC_ARCH_X86, uc.UC_MODE_64)
        m.mem_map(QUERY, 0x10000)
        m.mem_write(QUERY+ivars['_device'], struct.pack('<Q', DEVICE))
        layout = kc.parse_image(data, 0)
        self.sections = {s['name']: s for s in layout['sections']}
        for seg in layout['segments']:
            addr, size, off = seg['vmaddr'], seg['filesize'], seg['fileoff']
            if size:
                m.mem_map(addr & ~4095, ((addr & 4095)+size+4095) & ~4095)
                m.mem_write(addr, data[off:off+size])
        # Map the two shared GOT slots after decoding them through the cache.
        # Keep the original encoded selector references as opaque RSI values.
        cache = CacheSet(root/'cache-extract/System/Library/dyld', 'dyld_shared_cache_x86_64')
        try:
            image = cache.image('Metal')
            if image.uuid != meta['uuid']:
                raise ValueError('wrong Rosetta cache')
            symbols = dict(cache.image('libobjc.A.dylib').symbols())
            self.dispatch, self.super_init = symbols['_objc_msgSend'], symbols['_objc_msgSendSuper2']
            m.mem_map(0x7ff840055000, 4096)
            for addr, target in ((0x7ff840055668, self.dispatch), (0x7ff840055678, self.super_init)):
                if image.pointer_at(addr) != target:
                    raise ValueError('unexpected dispatch slot')
                m.mem_write(addr, struct.pack('<Q', target))
            refs = self.sections['__DATA_CONST,__objc_selrefs']
            self.selectors = {}
            for addr in range(refs['addr'], refs['addr']+refs['size'], 8):
                raw, = struct.unpack('<Q', m.mem_read(addr, 8))
                name = cache.cstring(image.pointer_at(addr))
                if not name or self.selectors.setdefault(raw, name) != name:
                    raise ValueError('ambiguous selector reference')
            strings = self.sections['__DATA_CONST,__cfstring']
            self.strings = {}
            for addr in range(strings['addr'], strings['addr']+strings['size'], 32):
                _, flags, _, length = struct.unpack('<4Q', m.mem_read(addr, 32))
                if flags == 0x7c8 and length < 4096:
                    self.strings[addr] = cache.read(image.pointer_at(addr+16), length)
        finally:
            cache.close()
        for page in {self.dispatch & ~4095, self.super_init & ~4095}:
            m.mem_map(page, 4096)
        self.executed = set()
        self.runs = 0
        for pc in (self.dispatch, self.super_init):
            m.hook_add(uc.UC_HOOK_CODE, self.step, None, pc, pc)

    def display_name(self, address):
        return self.strings[address].decode('utf8')

    def step(self, m, pc, size, context):
        sp = m.reg_read(x86.UC_X86_REG_RSP)
        caller, = struct.unpack('<Q', m.mem_read(sp, 8))
        receiver = m.reg_read(x86.UC_X86_REG_RDI)
        if pc == self.super_init:
            result, = struct.unpack('<Q', m.mem_read(receiver, 8))
            if caller != 0x7ff817613ecd or result != QUERY:
                raise ValueError('unexpected super init')
        else:
            if receiver != DEVICE:
                raise ValueError('wrong Rosetta receiver')
            name = self.selectors[m.reg_read(x86.UC_X86_REG_RSI)]
            regs = (x86.UC_X86_REG_RDX, x86.UC_X86_REG_RCX, x86.UC_X86_REG_R8)
            self.trace.append((name, [m.reg_read(r) for r in regs[:name.count(':')]]))
            if name in self.forward:
                m.reg_write(self.pc_reg, self.forward[name])
                return
            result = self.reply[len(self.trace)-1]
        m.reg_write(self.profile_reg, result)
        m.reg_write(x86.UC_X86_REG_RSP, sp+8)
        m.reg_write(self.pc_reg, caller)

    def run(self, entry, flag, reply=(), receiver=QUERY, argument=0, forward=None):
        self.trace, self.reply, self.forward = [], reply, forward or {}
        self.runs += 1
        self.executed.add(entry)
        m = self.m
        m.mem_write(self.flag, bytes([flag]))
        m.mem_write(STACK-8, struct.pack('<Q', STOP))
        m.reg_write(x86.UC_X86_REG_RSP, STACK-8)
        m.reg_write(x86.UC_X86_REG_RDI, receiver)
        m.reg_write(x86.UC_X86_REG_RSI, 0xfeed)
        m.reg_write(x86.UC_X86_REG_RDX, argument)
        m.emu_start(entry, STOP, count=8000)
        if m.reg_read(self.pc_reg) != STOP or m.reg_read(x86.UC_X86_REG_RSP) != STACK:
            raise ValueError(f'incomplete Rosetta method at {entry:#x}')
        return m.reg_read(self.profile_reg), self.trace


def replay(root, directory, rosetta=None):
    machine = Replay(root, directory)
    result = measure(machine)
    result.update(sha256=sha256((root / 'Metal.macho').read_bytes()).hexdigest(), calls_sha256=CALLS['Metal-arm64e'])
    if rosetta:
        other = measure(RosettaReplay(rosetta))
        result.update(rosetta_sha256=ROSETTA, rosetta_runs=other['runs'])
        if other['profiles'] != result['profiles'] or other['predicates'].keys() != result['predicates'].keys():
            raise ValueError('different profile or method inventory')
        for name, row in result['predicates'].items():
            alt = other['predicates'][name]
            if any(row[k] != alt[k] for k in row if k != 'entry'):
                raise ValueError(f'{name} differs across architectures: {row} vs {alt}')
            row['rosetta_entry'] = alt['entry']
    return result


def measure(machine):
    records = {name: dict(entry=hex(pc), nonAGX=machine.predicate(pc, 0), AGX=machine.predicate(pc, 1))
               for name, pc in sorted(machine.methods.items())}
    families = {row[k]['id'] for row in records.values() for k in ('AGX', 'nonAGX') if row[k]['kind'] == 'family'}
    machine.membership(families)
    machine.constructor(records)
    profiles = machine.profiles()
    totals = {k: Counter(row[k]['kind'] for row in records.values()) for k in ('AGX', 'nonAGX')}
    return dict(families=sorted(families), totals=totals,
                runs=machine.runs, profiles=profiles, predicates=dict(sorted(records.items(), key=lambda p: p[1]['index'])))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('root', type=Path, help='26B131-arm64e splice folder')
    parser.add_argument('directory', type=Path, help='verified call inventory directory')
    parser.add_argument('output', type=Path)
    parser.add_argument('--rosetta', type=Path, help='compare the 26B131 x86-64 image and its dyld cache')
    args = parser.parse_args()
    report = replay(args.root, args.directory, args.rosetta)
    with args.output.open('x', encoding='utf8') as stream:
        json.dump(report, stream, indent=2)
    print(json.dumps({k: v for k, v in report.items() if k != 'predicates'}))
