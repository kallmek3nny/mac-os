#!/usr/bin/env python3
"""Compare 26B131 AGX kernel tables, G13G pipeline requests and AIRNT compute archives."""

import argparse
from collections import Counter
from contextlib import closing
import csv
import gzip
from hashlib import sha256
import json
from pathlib import Path
import sqlite3
import struct
from types import SimpleNamespace

import unicorn as uc
from unicorn import arm64_const as arm

from instruction_map import kc, sections
from metal_tailcalls import CALLS, OBJC, STARTS, checked_json, inventory
from metallib_keys import compute_script, inventory as archive_inventory


DRIVERS = '12fc49337270cec03bd08fe78ca36a87127c17370a4d48521ad914074bcdeada'
ARCHIVES = '3f8e36a84b90d1b6e38209a974387687c3987d54e2b03e2a30018f75ea537f3d'
KERNELS = 0x26929f2b8
COUNT = 172
BACKENDS = ('', 'Ria1', 'Ria2', 'Ria3')
SLOT_COUNT = 6


class CacheEvidence:
    """Keep the precise reads used in the comparison and the image metadata for resolving them."""

    def __init__(self, cache=None, snapshot=None):
        self.cache = cache
        self.data = snapshot or dict(format='26B131-agx-v1', images=[], reads={}, strings={})
        if self.data['format'] != '26B131-agx-v1':
            raise ValueError('wrong cache evidence format')

    def read(self, address, size):
        key = f'{address:x}/{size}'
        if self.cache:
            self.data['reads'][key] = self.cache.read(address, size).hex()
        value = bytes.fromhex(self.data['reads'][key])
        require(len(value) == size, f'truncated cache read at {address:#x}')
        return value

    def cstring(self, address):
        key = hex(address)
        if self.cache:
            text = self.cache.cstring(address)
            self.data['strings'][key] = self.cache.read(address, len(text.encode())+1).hex()
        raw = bytes.fromhex(self.data['strings'][key])
        require(raw.endswith(b'\0') and b'\0' not in raw[:-1], f'bad string at {address:#x}')
        return raw[:-1].decode()

    def images(self):
        if not self.cache:
            for item in self.data['images']:
                yield EvidenceImage(self, item)
            return
        for image in self.cache.images():
            gpu = '/AGXMetal' in image.path and '.bundle/' in image.path
            if not gpu and '/libobjcMsgSend' not in image.path:
                continue
            item = dict(path=image.path, uuid=image.uuid,
                        sections=[dict(name=s.name, addr=s.addr, size=s.size) for s in image.sections],
                        spans=[(s.vmaddr, s.vmaddr+s.vmsize) for s in image.segments],
                        starts=list(image.function_starts()) if gpu else [],
                        symbols=[(n, a) for n, a in image.symbols() if gpu or n == '_objc_msgSend'])
            self.data['images'].append(item)
            yield EvidenceImage(self, item, image)


class EvidenceImage:
    def __init__(self, cache, item, original=None):
        self.cache, self.item, self.original = cache, item, original
        self.path, self.uuid = item['path'], item['uuid']
        self.sections = [SimpleNamespace(**s) for s in item['sections']]

    def symbols(self):
        return self.item['symbols']

    def function_starts(self):
        return self.item['starts']

    def in_image(self, addr):
        return any(lo <= addr < hi for lo, hi in self.item['spans'])

    def pointer_at(self, addr):
        raw, = struct.unpack('<Q', self.cache.read(addr, 8))
        value = 0x180000000 + (raw & 0x3ffffffff)
        if self.original and self.original.pointer_at(addr) != value:
            raise ValueError(f'unexpected slide format at {addr:#x}')
        return value


def normalize_region(cache, image, symbols, starts, dispatch, table):
    """Compare code across 16 drivers. Retain the identity of every relocated operand."""
    from metal_calls import stub

    by_address = {addr: name for name, addr in symbols}
    base, = [a for n, a in symbols if n == '-[AccelerationStructureShaderCache device]']
    end, = [a for n, a in symbols if n == '__ZN11BVHSettings4Core8logLevelEv']
    region = sorted(a for a in starts if base <= a < end)
    require(len(region) == 57 and region[0] == base and end-base == 0x2844, 'wrong cache extent')
    layout = [(a-base, by_address[a]) for a in region]
    raw = cache.read(base, end-base)
    merged = [a for n, a in symbols if n == '__MergedGlobals']
    settings = set()
    stubs = {}

    def reference(addr):
        section = next((s for s in image.sections if s.addr <= addr < s.addr+s.size), None)
        if not section:
            return ('shared', addr)
        if section.name == '__cfstring':
            length, = struct.unpack('<Q', cache.read(addr+24, 8))
            return ('string', cache.read(image.pointer_at(addr+16), length).decode('ascii'))
        if section.name == '__cstring':
            return ('string', cache.cstring(addr))
        if section.name == '__objc_superrefs':
            return ('super', by_address[image.pointer_at(addr)])
        if section.name == '__bss':
            anchor = max(a for a in merged if a <= addr)
            settings.add(anchor)
            return ('settings', addr-anchor)
        if addr == table+16*COUNT:
            return ('suffixes', 3)
        symbol = by_address[addr]
        if symbol.startswith('__ZTV'):
            offsets = [image.pointer_at(addr+16+8*i)-base for i in range(7)]
            require(all(base+off in region for off in offsets), 'unknown factory method')
            return ('vtable', symbol, offsets)
        return ('symbol', symbol)

    def destination(target):
        if base <= target < end:
            return ('inside', target-base)
        if image.in_image(target):
            require(target in starts, f'local call misses function at {target:#x}')
            return ('local', by_address[target])
        if target not in stubs:
            route = stub(target, cache.read(target, 16))
            if route['kind'] == 'selector':
                require(route['target'] in dispatch, 'unexpected selector destination')
                stubs[target] = ('send', cache.cstring(route['address']))
            else:
                stubs[target] = ('import', image.pointer_at(route['address']))
        return stubs[target]

    def canonical(start, body, vector=None):
        words = list(struct.unpack(f'<{len(body)//4}I', body))
        refs = []
        # The logging flag in X28 is re-read after compilation. The override
        # page in X20 also feeds the cold initialization store. Both base
        # registers are callee-saved. Verify each second operand separately.
        reused = {0xc88: (0xcdc, 0x39400388), 0x18dc: (0x1988, 0xb9000280)}
        scales = {0x91000000: 1, 0xf9400000: 8, 0xb9400000: 4, 0xb9000000: 4, 0x39400000: 1, 0x39000000: 1}
        for i, word in enumerate(words):
            pc = start+4*i
            if word & 0x7c000000 == 0x14000000:
                target = pc + 4*((word & 0x1ffffff)-(word & 0x2000000))
                # Four images lack a symbol for vector<string> growth. Check
                # the entire helper and its five calls on all sixteen images.
                if vector is not None and target == vector:
                    item = ('vector', 'growth')
                else:
                    item = destination(target)
                refs.append((4*i, item))
                words[i] &= 0xfc000000
            elif word & 0x9f000000 == 0x90000000:
                pages = (word >> 5 & 0x7ffff)*4 + (word >> 29 & 3)
                page = (pc & ~4095) + 4096*((pages & 0xfffff)-(pages & 0x100000))
                for j in range(i+1, min(i+6, len(words))):
                    low = words[j]
                    scale = scales.get(low & 0xffc00000)
                    if scale and low >> 5 & 31 == word & 31:
                        displacement = low >> 10 & 4095
                        refs.append((4*i, 4*j, reference(page + scale*displacement)))
                        if start == base and 4*i in reused:
                            offset, opcode = reused[4*i]
                            require(words[offset//4] == opcode | displacement << 10 and
                                    opcode >> 5 & 31 == word & 31, 'inconsistent reused page offset')
                            words[offset//4] = opcode
                        words[i] &= 0x9f00001f
                        words[j] &= 0xffc003ff
                        break
                else:
                    raise ValueError(f'unknown page use at {pc:#x}')
        return words, refs

    call, = struct.unpack_from('<I', raw, 0x154c)
    vector = base+0x154c+4*((call & 0x1ffffff)-(call & 0x2000000))
    require(call >> 26 == 0x25 and vector in starts and vector+272 in starts, 'wrong vector growth function')
    words, refs = canonical(base, raw, vector)
    require(len(settings) == 1, 'ambiguous shader cache settings block')
    helper = canonical(vector, cache.read(vector, 272))
    normalized = json.dumps([layout, words, refs, helper], separators=(',', ':')).encode()
    return dict(base=hex(base), end=hex(end), vector=hex(vector), raw_sha256=sha256(raw).hexdigest(),
                normalized_sha256=sha256(normalized).hexdigest(), functions=len(layout), words=len(words),
                references=Counter('page' if len(r) == 3 else r[1][0] for r in refs)), layout


def cache_tables(root, snapshot=None, save_cache=None):
    """Read each driver's own symbols, slid pointers and strings from dyld."""
    if snapshot:
        with gzip.open(snapshot, 'rt', encoding='utf8') as fp:
            return compare_tables(CacheEvidence(snapshot=json.load(fp)))
    from dyldcache import CacheSet

    with closing(CacheSet(root / 'cache-extract/System/Library/dyld', 'dyld_shared_cache_arm64e')) as cache:
        if not save_cache:
            return compare_tables(cache)
        evidence = CacheEvidence(cache)
        result = compare_tables(evidence)
        with gzip.open(save_cache, 'xt', encoding='utf8', compresslevel=3) as fp:
            json.dump(evidence.data, fp, separators=(',', ':'))
        return result


def compare_tables(cache):
    identities, drivers = [], []
    common = None
    images = list(cache.images())
    dispatch = {a for image in images if '/libobjcMsgSend' in image.path
                for n, a in image.symbols() if n == '_objc_msgSend' and image.in_image(a)}
    for image in images:
        if '/AGXMetal' not in image.path or '.bundle/' not in image.path:
            continue
        symbols = list(image.symbols())
        table, = [a for n, a in symbols if n == '__ZL8kKernels']
        name = image.path.split('/')[-1]
        identities.append((name, image.uuid))
        rows = [(cache.cstring(image.pointer_at(pc)), *struct.unpack('<iI', cache.read(pc+8, 8)))
                for pc in range(table, table+16*COUNT, 16)]
        suffixes = tuple(cache.cstring(image.pointer_at(table+16*COUNT+8*i)) for i in range(3))
        if suffixes != BACKENDS[1:] or (common is not None and rows != common):
            raise ValueError(f'kernel table mismatch for {name}')
        common = rows
        code, layout = normalize_region(cache, image, symbols, set(image.function_starts()), dispatch, table)
        if drivers and code['normalized_sha256'] != drivers[0]['code']['normalized_sha256']:
            raise ValueError(f'different shader cache implementation in {name}')
        drivers.append(dict(name=name, uuid=image.uuid, table=hex(table), code=code,
                            raw_sha256=sha256(cache.read(table, 16*COUNT+24)).hexdigest()))
    if sha256(json.dumps(sorted(identities)).encode()).hexdigest() != DRIVERS:
        raise ValueError('unexpected 26B131 driver inventory')
    return drivers, common, layout


def airp(name, maximum):
    """Encode the observed 0.4.0 compute script, including FlatBuffer alignment."""
    if not name or '\0' in name or not 0 <= maximum <= 0xffffffff:
        raise ValueError('invalid kernel descriptor')
    text = name.encode('ascii')
    title = struct.pack('<I', len(text)) + text + bytes(4 - len(text) % 4)
    # A positive limit occupies aligned u64 slot 1. The empty descriptor has
    # only its vtable displacement. Padding precedes the length-prefixed name.
    if maximum:
        pad = (-len(title)) % 8
        desc = struct.pack('<4HIQ', 8, 12+pad, 0, 4, 8, maximum) + bytes(pad)
        root = 24
    else:
        desc = struct.pack('<HHI', 4, 4, 4)
        root = 20
    header = struct.pack('<I4s', root, b'AIRP') + bytes(root-20)
    header += struct.pack('<6H', 12, 24, 8, 6, 7, 20)
    header += struct.pack('<IHBB4I', 12, 0, 1, 2, 0, 4, 0, 12)
    pipeline = struct.pack('<4H3I', 8, 12, 4, 8, 8, 8+len(desc), 12 if maximum else 8)
    return header + pipeline + desc + title


def resource(backend, assertions, archive):
    base = 'Archive' if archive else 'Shaders'
    variant = 'assert' if assertions else 'release'
    suffix = f'_gen{backend}' if backend else ''
    return f'{base}_{variant}{suffix}.metallib'


def expand(rows):
    result = {}
    for index, (name, limit, specialized) in enumerate(rows):
        if specialized not in (0, 1) or (limit != -1 and limit <= 0):
            raise ValueError(f'unexpected kKernels row {index}')
        for backend in (range(1, len(BACKENDS)) if specialized else (0,)):
            title = name + BACKENDS[backend]
            if title in result:
                raise ValueError(f'duplicate entry point {title}')
            script = airp(title, max(limit, 0))
            decoded = compute_script(script)
            result[title] = dict(index=index, base=name, backend=backend, limit=limit,
                                 archive=resource(backend, False, True), script_sha256=sha256(script).hexdigest(),
                                 **decoded)
    return result


def check_slice(expected, filename, data, entries):
    pending = {name for name, row in expected.items() if row['archive'] == filename}
    if not pending:
        raise ValueError(f'unknown resource {filename}')
    total = 0
    for entry in entries:
        name = entry['name']
        if name not in pending:
            raise ValueError(f'duplicate or misplaced kernel {name} in {filename}')
        pending.remove(name)
        row = expected[name]
        start, size = entry['script_offset'], entry['script_size']
        if (start < 0 or size <= 0 or start+size > len(data) or
                data[start:start+size] != airp(name, row['maximum']) or
                entry['maximum'] != row['maximum'] or entry['descriptor_id'] != row['descriptor_id'] or
                entry['components']['0x403'] != row['vendor_id']):
            raise ValueError(f'AIRP or digest mismatch for {name} in {filename}')
        total += size
    if pending:
        raise ValueError(f'incomplete slice in {filename}, missing {min(pending)}')
    return total


def match_archives(root, catalog):
    paths = sorted(p for p in root.rglob('Archive*.metallib') if p.stat().st_size > 100000)
    archives = archive_inventory(paths, verify_writer=True)['archives']
    hashes = sorted(a['sha256'] for a in archives)
    if sha256(bytes.fromhex(''.join(hashes))).hexdigest() != ARCHIVES:
        raise ValueError('different native archive set')
    groups, scripts, objects = Counter(), 0, []
    for archive in archives:
        path = Path(archive['source'])
        data = path.read_bytes()
        if sha256(data).hexdigest() != archive['sha256']:
            raise ValueError('archive changed after parsing')
        for sl in archive['slices']:
            scripts += check_slice(catalog, path.name, data, sl['entries'])
            groups[path.name] += 1
            for e in sl['entries']:
                row = catalog[e['name']]
                if row.setdefault('function_id', e['function_id']) != e['function_id']:
                    raise ValueError(f'different function IDs for {e["name"]}')
                objects.append(dict(index=row['index'], backend=row['backend'], name=e['name'],
                                    archive=path.relative_to(root).as_posix(), subtype=hex(sl['subtype']),
                                    function_id=e['function_id'], descriptor_id=e['descriptor_id'],
                                    offset=e['text_offset'], size=e['text_size'], sha256=e['text_sha256']))
    if any('function_id' not in row for row in catalog.values()):
        raise ValueError('unmatched driver requests')
    return dict(archives=len(paths), slices=groups, objects=len(objects), script_bytes=scripts,
                distinct_texts=len({o['sha256'] for o in objects}), hashes=hashes), objects


CACHE, DEVICE, OUTPUT, STACK, STOP = 0x100000, 0x110000, 0x111000, 0x11e000, 0x11f000
GLOBALS = 0x272e38000
GET_PIPELINE, COMPILE, LIBRARY, SCAN = 0x248ba8eb0, 0x248ba98b4, 0x248ba9590, 0x248ba9e90
X = [getattr(arm, f'UC_ARM64_REG_X{i}') for i in range(9)]


def require(condition, message):
    if not condition:
        raise ValueError(message)


class Replay:
    """Execute the cache and its four factories. Supply device replies at the import boundary."""

    def __init__(self, root, directory):
        data = (root / 'AGXMetal13_3.macho').read_bytes()
        calls = checked_json(directory / 'G13G-calls.calls.json', CALLS['G13G'])
        inventory(data, calls)
        self.digest = calls['sha256']
        self.stubs = {e['stub']: e for e in calls['entries']}
        survey = root / 'userspace-survey'
        symbols, = survey.glob('AGXMetal13_3-*.symbols.json')
        obj, = survey.glob('AGXMetal13_3-*.objc.json')
        doc = checked_json(symbols, STARTS['AGXMetal13_3'])
        require(['__ZL8kKernels', KERNELS] in doc['symbols'], 'missing kKernels')
        meta = checked_json(obj, OBJC['AGXMetal13_3'])
        cls, = [c for c in meta['classes'] if c['name'] == 'AccelerationStructureShaderCache']
        self.methods = {name: pc for name, _, pc in cls['methods']}
        self.size = cls['instance_size']
        require([(name, offset, size) for name, _, offset, size in cls['ivars']] == [
            ('_device', 8, 8), ('_libraries', 16, SLOT_COUNT*24), ('_assertLibraries', 160, SLOT_COUNT*24),
            ('_kernels', 304, COUNT*SLOT_COUNT*40)], 'unexpected shader cache layout')
        self.m = m = uc.Uc(uc.UC_ARCH_ARM64, uc.UC_MODE_ARM)
        m.mem_map(CACHE, 0x200000)
        for seg in kc.parse_image(data, 0)['segments']:
            addr, size, off = seg['vmaddr'], seg['filesize'], seg['fileoff']
            if size:
                m.mem_map(addr & ~4095, ((addr & 4095)+size+4095) & ~4095)
                m.mem_write(addr, data[off:off+size])
        # Resolve only the pointers read by the selected factories. The low
        # 34 bits of the cache's slide-v5 words are shared-region offsets.
        for i in range(COUNT+3):
            self.rebase(KERNELS + (16*i if i < COUNT else 16*COUNT+8*(i-COUNT)))
        for table, invoke in ((0x26dbd3cd0, 0x248baa9ac), (0x26dbd3b90, 0x248baafb0),
                              (0x26dbd3a90, 0x248baabac), (0x26dbd3b10, 0x248baadb0)):
            require(self.rebase(table+48) == invoke, 'unrecognized factory')
            for slot in (32, 40):
                destroy = self.rebase(table+slot)
                m.hook_add(uc.UC_HOOK_CODE, self.return_only, None, destroy, destroy)
        self.cf = {}
        for addr in range(0x26dbd4368, 0x26dbd4569, 32):
            length = self.word(addr+24)
            self.cf[addr] = bytes(m.mem_read(self.rebase(addr+16), length)).decode('ascii')
        # Bind external class references to distinct opaque objects.
        for page in (0x268186000, 0x2680da000, 0x2680cf000, 0x2680e1000):
            m.mem_map(page, 4096)
        for slot in (0x2680da638, 0x2680da9c0, 0x2680cf178, 0x2680e1050, 0x2680e1120, 0x2680e10c0):
            self.put(slot, slot)
        self.put(0x268186720, 0x110008)
        self.put(0x110008, 0xabcdef1234)
        for page in {pc & ~4095 for pc in self.stubs}:
            m.mem_map(page, 4096)
            m.hook_add(uc.UC_HOOK_CODE, self.external, None, page, page+4095)
        m.hook_add(uc.UC_HOOK_CODE, self.external, None, 0x248ba89ac, 0x248ba89ac)
        # Only the emulator copy uses ordinary indirect calls, returns and
        # loads. No signature or memory-ordering behavior is measured here.
        replacements = {
            'ff0f5fd6': 'c0035fd6', '10093fd7': '00013fd6', '30093fd7': '20013fd6',
            '08c1bf38': '08014039', '68c3bf38': '68034039', '09c1bf38': '09014039',
            **dict.fromkeys(('7f2303d5', 'ff2303d5', '300ac1da', '301ac1da', '1019c1da', 'd01ac1da'), '1f2003d5'),
        }
        self.substitutions = {}
        for lo, hi in ((0x248ba8e10, 0x248baa838), (0x248baafb0, 0x248bab3d0), (0x2486b45e8, 0x2486b46f0)):
            for pc in range(lo, hi, 4):
                raw = m.mem_read(pc, 4).hex()
                if raw in replacements:
                    self.substitutions[hex(pc)] = [raw, replacements[raw]]
                    m.mem_write(pc, bytes.fromhex(replacements[raw]))
        self.calls = Counter()
        self.runs = 0
        self.executed = set()
        self.reset()

    def word(self, ptr):
        return struct.unpack('<Q', self.m.mem_read(ptr, 8))[0]

    def put(self, ptr, value):
        self.m.mem_write(ptr, struct.pack('<Q', value))

    def rebase(self, ptr):
        value = 0x180000000 + (self.word(ptr) & 0x3ffffffff)
        self.put(ptr, value)
        return value

    def reset(self, mode='archive'):
        self.mode, self.miss = mode, {}
        self.heap, self.objects = 0x120000, {}
        self.locks, self.events = [], []
        self.m.mem_write(CACHE, bytes(self.size))
        # Model fully initialized settings. Archive lookup is normally enabled.
        for offset in (0x200, 0x208, 0x218, 0x228, 0x230):
            self.put(GLOBALS+offset, 1)
        self.m.mem_write(GLOBALS+0x1f0, bytes([0, 0, 0, 1, 0, 0, mode == 'skip']))
        self.run(self.methods['.cxx_construct'])
        self.run(self.methods['initWithDevice:'], CACHE, 0, DEVICE)
        require(self.run(self.methods['device']) == DEVICE, 'device did not survive initialization')

    def allocate(self, size=16, value=None):
        ptr = self.heap
        self.heap += (size+15) & ~15
        require(0 < size and self.heap < 0x300000, 'unexpected replay allocation')
        self.objects[ptr] = value
        return ptr

    @staticmethod
    def return_only(m, pc, size, context):
        m.reg_write(arm.UC_ARM64_REG_PC, m.reg_read(arm.UC_ARM64_REG_LR))

    def run(self, entry, *args):
        self.runs += 1
        self.executed.add(entry)
        self.events = []
        for reg, value in zip(X, args or (CACHE,)):
            self.m.reg_write(reg, value)
        self.m.reg_write(X[8], OUTPUT)
        self.m.reg_write(arm.UC_ARM64_REG_SP, STACK)
        self.m.reg_write(arm.UC_ARM64_REG_LR, STOP)
        try:
            self.m.emu_start(entry, STOP, count=180000)
        except uc.UcError as exc:
            raise ValueError(f'replay stopped at {self.m.reg_read(arm.UC_ARM64_REG_PC):#x}') from exc
        require(self.m.reg_read(arm.UC_ARM64_REG_PC) == STOP and
                self.m.reg_read(arm.UC_ARM64_REG_SP) == STACK and not self.locks,
                f'incomplete replay at {entry:#x}')
        return self.m.reg_read(X[0])

    def external(self, m, pc, size, context):
        obj, arg, a, b, c, d = (m.reg_read(reg) for reg in X[:6])
        if pc == 0x248ba89ac:
            require(arg == 0, 'unexpected AssertError input')
            return self.return_only(m, pc, size, context)
        stub = self.stubs[pc]
        name = stub.get('selector', stub['symbols'][0])
        self.calls[name] += 1
        if name in ('compilePipeline:backend:assertLib:', 'getLibrary:assertLib:'):
            require(obj == CACHE, 'wrong shader cache receiver')
            target = self.methods[name]
            self.executed.add(target)
            self.events.append(('compile', a, b, c) if target == COMPILE else ('library', a, b))
            m.reg_write(X[1], stub['address'])
            m.reg_write(arm.UC_ARM64_REG_PC, target)
            return
        result = obj
        if name == 'supportsFamily:':
            family = a - (1 << 64) if a >> 63 else a
            self.events.append(('family', family))
            require(obj == DEVICE, 'wrong family receiver')
            result = int(family in self.families)
        elif name in ('___cxa_guard_acquire', '___cxa_guard_release'):
            self.events.append((name, obj))
            if name == '___cxa_guard_release':
                self.put(obj, 1)
            result = 1
        elif name == '_objc_msgSendSuper2':
            result = self.word(obj)
        elif name == '_objc_storeStrong':
            self.put(obj, arg)
        elif name == '_os_unfair_lock_lock_with_options':
            require(arg == 0 and obj not in self.locks, 'unexpected lock')
            self.locks.append(obj)
            self.events.append(('lock', obj))
        elif name == '_os_unfair_lock_unlock':
            require(self.locks.pop() == obj, 'mutex mismatch')
        elif name == '__ZnwmSt19__type_descriptor_t':
            result = self.allocate(obj)
        elif name == '__platform_memmove':
            if a:
                m.mem_write(obj, bytes(m.mem_read(arg, a)))
        elif name == '__platform_strlen':
            result = len(self.objects[obj])
        elif name == '_objc_autoreleasePoolPush':
            result = 0x111800
        elif name in ('_objc_retain', '_objc_release', '_objc_claimAutoreleasedReturnValue',
                      '_objc_autoreleaseReturnValue', '_objc_retainAutoreleaseReturnValue',
                      '_objc_retainAutorelease', '_objc_opt_class', '_objc_autoreleasePoolPop', '__ZdlPv'):
            pass
        elif name in ('_objc_opt_new', '_objc_alloc_init'):
            result = self.allocate(value={'class': obj, 'options': 0x80})
        elif name == 'stringWithUTF8String:':
            result = self.allocate(value=bytes(m.mem_read(a, 128)).split(b'\0')[0].decode('ascii'))
        elif name == 'stringByAppendingString:':
            result = self.allocate(value=self.objects[obj] + self.objects[a])
        elif name == 'UTF8String':
            text = self.objects[obj]
            result = self.allocate(len(text)+1, text)
            m.mem_write(result, text.encode('ascii')+b'\0')
        elif name == 'bundleForClass:':
            require(a == DEVICE, 'wrong bundle class')
            result = self.allocate()
        elif name == 'URLForResource:withExtension:':
            filename = self.cf[a] + '.' + self.cf[b]
            self.events.append(('url', filename))
            result = 0 if self.mode == 'missing' and filename.startswith('Archive') else self.allocate(value=filename)
        elif name == 'options':
            result = self.objects[obj]['options']
        elif name == 'setOptions:':
            self.objects[obj]['options'] = a
        elif name == 'setUrl:':
            self.objects[obj]['url'] = self.objects[a]
        elif name == 'newBinaryArchiveWithDescriptor:error:':
            desc = self.objects[a]
            require(obj == DEVICE and desc['class'] == 0x2680e1050 and desc['options'] == 0xa0, 'archive options')
            result = self.allocate(value=desc['url'])
            if self.mode == 'error':
                self.put(b, self.allocate())
                result = 0
        elif name == 'newLibraryWithURL:error:':
            path = self.objects[a]
            self.events.append(('load', path))
            result = 0 if self.mode == 'fallback' and path.startswith('Archive') else self.allocate(value=path)
        elif name == 'setLabel:':
            self.events.append(('label', self.cf[a]))
        elif name == 'arrayWithObjects:count:':
            require(b == 1, 'unexpected archive count')
            result = self.allocate(value=self.word(a))
        elif name in ('setBinaryArchives:', 'setName:'):
            self.objects[obj][name] = self.objects[a]
        elif name in ('setComputeFunction:', 'setInternalPipeline:', 'setMaxTotalThreadsPerThreadgroup:',
                      'setShaderValidation:', 'setSupportIndirectCommandBuffers:'):
            self.objects[obj][name] = a
        elif name == 'newFunctionWithDescriptor:error:':
            desc = self.objects[a]
            require(desc['class'] == 0x2680e1120 and desc['options'] == 0x90, 'function options')
            self.events.append(('function', obj, desc))
            result = 0 if self.miss.get(desc['setName:']) == 'function' else self.allocate(value=desc)
        elif name == 'newComputePipelineStateWithDescriptor:options:reflection:error:':
            desc = self.objects[a]
            require(obj == DEVICE and desc['class'] == 0x2680e10c0 and b == 4 and c == 0 and
                    desc['setInternalPipeline:'] == 1, 'pipeline options')
            function = self.objects[desc['setComputeFunction:']]
            self.events.append(('pipeline', function['setName:'], desc))
            if self.miss.get(function['setName:']) == 'pipeline':
                self.put(d, self.allocate())
                result = 0
            else:
                result = self.allocate(value=desc)
        elif name in ('maxTotalThreadsPerThreadgroup', 'threadExecutionWidth'):
            result = self.metrics(obj)[0 if name.startswith('max') else 1]
        else:
            raise ValueError(f'unmodeled cache call {name} at {pc:#x}')
        m.reg_write(X[0], result)
        self.return_only(m, pc, size, context)

    @staticmethod
    def metrics(pso):
        # Vary both synthetic replies so a hit on the wrong slot is observable.
        return 512 + ((pso >> 4) % 251), 16 + ((pso >> 4) % 17)

    def strings(self):
        """Decode the returned vector of libc++ strings, short and heap-backed."""
        first, end, limit = struct.unpack('<3Q', self.m.mem_read(OUTPUT, 24))
        require(first <= end <= limit and (end-first) % 24 == 0 and end-first <= COUNT*24,
                'invalid scan vector')
        names = []
        for address in range(first, end, 24):
            tag = self.m.mem_read(address+23, 1)[0]
            if tag & 128:
                ptr, length = self.word(address), self.word(address+8)
            else:
                ptr, length = address, tag
            require(0 < length < 128 and self.m.mem_read(ptr+length, 1)[0] == 0, 'invalid scan name')
            names.append(bytes(self.m.mem_read(ptr, length)).decode('ascii'))
        return names

    def events_for(self, kind):
        return [event[1:] for event in self.events if event[0] == kind]


def check_requests(machine, rows, catalog):
    """Exercise cold, repeated and aliased requests against one persistent cache."""
    slots, libraries, recovered = {}, {}, set()
    counts = Counter()
    for index, (base, limit, specialized) in enumerate(rows):
        for backend, suffix in enumerate(BACKENDS):
            chosen = backend if specialized else 0
            name = base + (suffix if specialized else '')
            entry = CACHE + 304 + (index*SLOT_COUNT + chosen)*40
            for assertions in (0, 1):
                slot = entry + 8*assertions
                args = (GET_PIPELINE, CACHE, index, backend, assertions)
                result = machine.run(*args)
                if slot in slots:
                    require(result == slots[slot] and machine.events == [('lock', entry+16)], 'alias mismatch')
                    counts['shared_hits'] += 1
                else:
                    require(machine.events[:4] == [('lock', entry+16), ('compile', index, backend, assertions),
                            ('library', chosen, assertions), ('lock', CACHE+32+144*assertions+24*chosen)],
                            f'wrong cache route for {name}')
                    libslot = CACHE + 16 + 144*assertions + 24*chosen
                    pair = machine.word(libslot), machine.word(libslot+8)
                    loads = machine.events_for('load')
                    path = resource(chosen, assertions, True)
                    if libslot in libraries:
                        require(not loads and libraries[libslot] == pair, 'library hit reloaded')
                    else:
                        require(loads == [(path,)] and all(machine.objects[p] == path for p in pair)
                                and pair[0] != pair[1], 'wrong library or archive')
                        libraries[libslot] = pair
                    (library, function), = machine.events_for('function')
                    (title, pipeline), = machine.events_for('pipeline')
                    require(library == pair[0] and title == name and function['setName:'] == name and
                            all(desc['setBinaryArchives:'] == pair[1] for desc in (function, pipeline)) and
                            machine.objects[pipeline['setComputeFunction:']] is function and
                            machine.objects[result] is pipeline and pipeline['setShaderValidation:'] == 2 and
                            'setSupportIndirectCommandBuffers:' not in pipeline, f'wrong descriptors for {name}')
                    require(pipeline.get('setMaxTotalThreadsPerThreadgroup:') == (limit if limit > 0 else None),
                            f'wrong thread limit for {name}')
                    if not assertions:
                        if specialized and backend == 0:
                            require(title not in catalog, 'unexpected unsuffixed specialization')
                            counts['unsuffixed_specializations'] += 1
                        else:
                            row = catalog[title]
                            require(row['archive'] == path and row['index'] == index and
                                    row['maximum'] == pipeline.get('setMaxTotalThreadsPerThreadgroup:', 0),
                                    'archive and request disagree')
                            recovered.add(title)
                    slots[slot] = result
                    counts['cold'] += 1
                require(machine.word(slot) == result, 'wrong pipeline stored')
                actual = tuple(struct.unpack('<I', machine.m.mem_read(entry+offset+4*assertions, 4))[0]
                               for offset in (20, 28))
                require(actual == machine.metrics(result), 'wrong pipeline metrics stored')
                require(machine.run(*args) == result and machine.events == [('lock', entry+16)],
                        'repeat request changed pipeline')
                counts['repeated_hits'] += 1
    require(recovered == catalog.keys(), 'not every archive key was requested')
    counts.update(library_pairs=len(libraries), archive_keys=len(recovered))
    machine.run(machine.methods['.cxx_destruct'])
    require(machine.word(CACHE+8) == 0, 'device not released')
    return counts


def check_fallbacks(machine, rows):
    index = next(i for i, row in enumerate(rows) if row[2])
    cases = []
    for mode in ('archive', 'fallback', 'error', 'missing', 'skip'):
        machine.reset(mode)
        for backend in range(4):
            for assertions in (0, 1):
                machine.run(GET_PIPELINE, CACHE, index, backend, assertions)
                archive = resource(backend, assertions, True)
                shader = resource(backend, assertions, False)
                expected = [archive] if mode == 'archive' else [archive, shader] if mode == 'fallback' else [shader]
                loads = [p for p, in machine.events_for('load')]
                urls = [p for p, in machine.events_for('url')]
                require(loads == expected and urls == ([shader] if mode == 'skip' else
                        [archive] if mode == 'archive' else [archive, shader]), 'wrong resource search')
                (lib, fn), = machine.events_for('function')
                (_, pipeline), = machine.events_for('pipeline')
                attached = mode in ('archive', 'fallback')
                require(machine.objects[lib] == expected[-1] and
                        machine.events_for('label') == [(shader[:-9],)], 'wrong library selected')
                for desc in (fn, pipeline):
                    require(('setBinaryArchives:' in desc) == attached and
                            (not attached or machine.objects[desc['setBinaryArchives:']] == archive),
                            'wrong archive attachment')
                cases.append(dict(mode=mode, backend=backend, assertLib=assertions, urls=urls,
                                  loads=loads, attached=attached))
    return cases


def check_scan(machine, rows, catalog):
    results = []
    for backend, suffix in enumerate(BACKENDS):
        names = [base + (suffix if flag else '') for base, _, flag in rows]
        for case in ('catalog', 'errors', 'missing'):
            machine.reset('missing' if case == 'missing' else 'archive')
            if case == 'errors':
                machine.miss = {names[1]: 'function', names[55]: 'pipeline'}
            elif case == 'catalog':
                machine.miss = {n: 'function' for n in names if n not in catalog}
            machine.m.mem_write(OUTPUT, b'\xaa'*24)
            machine.run(SCAN, CACHE, 0, backend, 0)
            reported = machine.strings()
            expected = names if case == 'missing' else [n for n in names if n in machine.miss]
            require(reported == expected, f'unexpected {case} scan on backend {backend}')
            requested = [fn['setName:'] for _, fn in machine.events_for('function')]
            require(requested == ([] if case == 'missing' else names), 'different scan function order')
            pipelines = machine.events_for('pipeline')
            require([title for title, _ in pipelines] == [n for n in requested if machine.miss.get(n) != 'function']
                    and all(p.get('setSupportIndirectCommandBuffers:') == 1 for _, p in pipelines),
                    'unexpected indirect command buffer option or scan sequence')
            results.append(dict(backend=backend, case=case, functions=len(requested),
                                pipelines=len(pipelines), reported=reported))
    return results


def check_metrics(machine):
    machine.reset()
    for index in range(COUNT):
        for flag in (0, 1):
            entry = CACHE+304+index*240
            for pos in (flag, 1-flag):
                key = ('maxThreadsPerThreadgroup:assertLib:', 'threadExecutionWidth:assertLib:')[pos]
                result = machine.run(machine.methods[key], CACHE, 0, index, flag)
                pso = machine.word(entry+8*flag)
                require(result == machine.metrics(pso)[pos] and machine.events[0] == ('lock', entry+16),
                        'wrong default cache metric')
                require(machine.events_for('compile') == ([(index, 0, flag)] if flag == pos else []),
                        'query did not reuse default pipeline')
    return COUNT*4


def check_backends(machine):
    """The second family argument is negative. Keep X2 at its full width."""
    order = (1010, -1009, 1009)
    entry = 0x248b869ac
    cases = []
    for override in (0, 1, 2, 3, 4, 5, 6, 0xffffffff):
        for mask in range(8):
            machine.families = {f for i, f in enumerate(order) if mask & (1 << i)}
            machine.put(GLOBALS+0x428, 1)
            machine.put(GLOBALS+0x420, override)
            result = machine.run(entry, 0, 0, DEVICE)
            queries = [n for n, in machine.events_for('family')]
            forced = 1 <= override <= 5
            index = next((i for i, f in enumerate(order) if f in machine.families), 3)
            require(result == (override if forced else 3-index) and
                    queries == ([] if forced else list(order[:index+1])), 'backend selection mismatch')
            cases.append(dict(override=override, available=sorted(machine.families), queries=queries, result=result))
    machine.put(GLOBALS+0x428, 0)
    machine.put(0x272e34998, 0)
    machine.put(0x272e34990, 5)
    require(machine.run(entry, 0, 0, DEVICE) == 3 and machine.word(GLOBALS+0x420) == 0 and
            machine.events_for('___cxa_guard_acquire') == [(GLOBALS+0x428,), (0x272e34998,)] and
            machine.events_for('___cxa_guard_release') == [(0x272e34998,), (GLOBALS+0x428,)], 'cold backend')
    machine.families.clear()
    require(machine.run(entry, 0, 0, DEVICE) == 0 and not machine.events_for('___cxa_guard_acquire'),
            'warm backend cached the family result')
    return cases


def analyze(root, directory, snapshot=None, save_cache=None, shaders=None):
    drivers, rows, layout = cache_tables(root, snapshot, save_cache)
    catalog = expand(rows)
    archives, objects = match_archives(shaders or root / 'lowering/native-shaders', catalog)
    machine = Replay(root, directory)
    counts = check_requests(machine, rows, catalog)
    fallbacks = check_fallbacks(machine, rows)
    scans = check_scan(machine, rows, catalog)
    metrics = check_metrics(machine)
    backends = check_backends(machine)
    require(set(machine.methods.values()) <= machine.executed, 'missing shader-cache method')
    report = dict(image=machine.digest, drivers=drivers, archive_summary=archives,
                  rows=len(rows), specialized=sum(row[2] for row in rows), requests=counts,
                  fallbacks=fallbacks, scans=scans, metrics=metrics, methods=machine.methods, backends=backends,
                  runs=machine.runs, imports=machine.calls, emulator_changes=machine.substitutions)
    return report, list(catalog.values()), objects, layout


def listing_map(root, index, drivers, layout):
    """Cross-reference G13G C-tree anchors and the actual exception landing pads."""
    from agx_recovery import trace_cleanup
    from metal_coverage import landing_pads

    image = (root / 'AGXMetal13_3.macho').read_bytes()
    text, = sections(image)[1]
    source, = [row['code'] for row in drivers if row['name'] == 'AGXMetal13_3']
    lo, hi = int(source['base'], 16), int(source['end'], 16)
    start = text[2]+lo-text[0]
    require(sha256(image[start:start+hi-lo]).hexdigest() == source['raw_sha256'], 'different G13G region')
    names = {lo+offset: name for offset, name in layout}
    bodies, links = {}, {}
    with closing(sqlite3.connect(index.resolve().as_uri() + '?mode=ro', uri=True)) as db:
        summary = json.loads(db.execute('SELECT result FROM summary').fetchone()[0])
        require(summary['sha256'] == sha256(image).hexdigest(), 'different G13G index')
        for pc, code in db.execute('SELECT entry,code FROM decompiled WHERE entry>=? AND entry<?', (lo, hi)):
            require(pc in names and pc not in bodies and not any(x in code for x in
                    ('may be wrong', 'JUMPOUT(', '__noreturn')), f'bad cache listing at {pc:#x}')
            bodies[pc] = json.loads(code)
        require(bodies.keys() == names.keys(), 'missing cache listing')
        for entry, pc, refs in db.execute('''SELECT entry,pc,lines FROM wrapper JOIN reference USING(listing)
                                            WHERE entry>=? AND entry<?''', (lo, hi)):
            lines = json.loads(refs)
            require(pc not in links and lo <= pc < hi and all(1 <= n <= len(bodies[entry]) for n in lines),
                    f'bad cache anchor at {pc:#x}')
            links[pc] = entry, lines
        insns = list(db.execute('SELECT pc,raw,asm FROM instruction WHERE pc>=? AND pc<? ORDER BY pc', (lo, hi)))
    require([i[0] for i in insns] == list(range(lo, hi, 4)) and
            b''.join(i[1] for i in insns) == image[start:start+hi-lo], 'different cache instructions')
    pads = {k: v for k, v in landing_pads(image, text).items() if lo <= k < hi}
    blocks = []
    for pad, sites in pads.items():
        owner, = {s[0] for s in sites}
        require(owner in names, 'unrecognized exception owner')
        blocks.append(dict(owner=owner, pads={pad: sites}))
    heads = bytearray((text[1]-text[0])//4)
    heads[(lo-text[0])//4:(hi-text[0])//4] = bytes([1])*len(insns)
    paths = trace_cleanup(image, text, heads, blocks)
    via = {}
    for pad, path in paths.items():
        require(set(path['exits'].values()) == {'_Unwind_Resume'}, f'unexpected cleanup at {pad:#x}')
        path['sites'] = pads[pad]
        for addr in path['addresses']:
            via.setdefault(int(addr, 16), []).append(hex(pad))
    require(paths.keys() == pads.keys() and links.keys() | via.keys() == set(range(lo, hi, 4)),
            'incomplete listing and exception coverage')
    functions, code, addresses = [], [], {}
    for entry in sorted(names):
        code.append(f'// {entry:#x} {names[entry]}')
        addresses[entry] = len(code)+1
        code.extend(bodies[entry])
        code.append('')
        for driver in drivers:
            address = int(driver['code']['base'], 16) + entry-lo
            functions.append(dict(image=driver['name'], address=hex(address), g13g=hex(entry),
                                  line=addresses[entry], symbol=names[entry]))
    rows = []
    for pc, raw, asm in insns:
        entry, lines = links.get(pc, (None, []))
        if entry is None:
            entry, = {int(paths[int(p, 16)]['owner'], 16) for p in via[pc]}
        rows.append(dict(offset=hex(pc-lo), g13g=hex(pc), raw=raw.hex(), instruction=asm, owner=hex(entry),
                         lines=','.join(str(addresses[entry]+n-1) for n in lines), pads=','.join(via.get(pc, []))))
    totals = dict(map_sha256=summary['wrapper_map'], listings=len(bodies), addresses=len(functions),
                  words=len(insns), direct_lines=sum(bool(r['lines']) for r in rows),
                  in_listing=len(links), cleanup_only=len(via.keys()-links.keys()),
                  cleanup_words=len(via), pads=len(pads), sites=sum(map(len, pads.values())))
    return totals, functions, rows, '\n'.join(code), {hex(k): v for k, v in paths.items()}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('root', type=Path, help='26B131-arm64e including dyld and native-shaders')
    parser.add_argument('directory', type=Path, help='verified call inventory directory')
    parser.add_argument('output', type=Path, help='new report directory')
    parser.add_argument('--index', type=Path, help='G13G wrapper index for cross-driver address and line tables')
    parser.add_argument('--shaders', type=Path, help='native-shaders directory on a separate mirror')
    evidence = parser.add_mutually_exclusive_group()
    evidence.add_argument('--save-cache', type=Path, help='save the required dyld data to a new .json.gz file')
    evidence.add_argument('--snapshot', type=Path, help='recompute driver comparisons using saved dyld data')
    args = parser.parse_args()
    report, kernels, objects, layout = analyze(args.root, args.directory, args.snapshot, args.save_cache, args.shaders)
    tables = {'kernels': kernels, 'objects': objects}
    if args.index:
        coverage, functions, instructions, code, paths = listing_map(args.root, args.index, report['drivers'], layout)
        tables.update(functions=functions, instructions=instructions)
        report['coverage'] = coverage
    args.output.mkdir()
    if args.index:
        with (args.output / 'pseudocode.c').open('x', encoding='utf8', newline='\n') as fp:
            fp.write(code)
        with (args.output / 'cleanup.json').open('x', encoding='utf8') as fp:
            json.dump(paths, fp, indent=2)
    for name, rows in tables.items():
        with (args.output / f'{name}.tsv').open('x', encoding='utf8', newline='') as fp:
            writer = csv.DictWriter(fp, fieldnames=rows[0].keys(), delimiter='\t', lineterminator='\n')
            writer.writeheader()
            writer.writerows(rows)
    with (args.output / 'report.json').open('x', encoding='utf8') as fp:
        json.dump(report, fp, indent=2)
    print(json.dumps(dict(requests=report['requests'], drivers=len(report['drivers']), runs=report['runs'],
                          metrics=report['metrics'], fallbacks=len(report['fallbacks']), scans=len(report['scans']),
                          kernels=len(kernels), objects=len(objects), bytes=report['archive_summary']['script_bytes'])))


if __name__ == '__main__':
    main()
