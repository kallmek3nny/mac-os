#!/usr/bin/env python3
"""Compare Metal's feature table IDs, labels and family queries in 25G83 and 26B131."""

import argparse
from collections import defaultdict
from contextlib import closing
from hashlib import sha256
import json
from pathlib import Path
import struct

import unicorn as uc
from unicorn import arm64_const as arm, x86_const as x86

from dyldcache import CacheSet
from metal_calls import stub
from metal_features import DEVICE, QUERY, FAMILY, SEARCH, Replay, RosettaReplay, measure
from metal_recovery import ARM, ROSETTA, SURVEY
from metal_tailcalls import CALLS, OBJC, checked_json


PUBLIC = 'MTLDeviceFeatureQueries'
PRIVATE = '_' + PUBLIC
ACCESSORS = ('nameForFeature:', 'requirementForFeature:', 'supportForFeature:')
PROFILES = ('AGX', 'nonAGX')
# SHA-256 of Metal's file-backed segments in load-command order (excluding
# the cache-wide __LINKEDIT), then the archived Objective-C and symbol exports.
EVIDENCE = {
    '25G83-arm64e': ('45a8c4837b2278abd6b10aa3970b065dc26ef01505fd5d8dd67a9f5ea45e5f11',
                     'fabbd58e6744b0ac56e79d71eec66bb5d6dc49302a2be12a786be66463881be7',
                     'c8703747c8c6e3f5c30b19294d4e62dcd78782eb160bfbacfbdfa6372da39aca'),
    '25G83-rosetta': ('89b43463d45b82fd78926996e0be66fe01b17957e74bea8c536c298ab0695474',
                      '37ce427e9acbb39c74ce7455382314b6d11e4db3e4cc20d56f220239c54fc3bc',
                      '5cced0e8e2a9df547221c2cd69658a876c2f630445caacdb15992e5eacf34107'),
    '26B131-arm64e': ('6ab8d4b5dfebfbfc3db95d7a57bf8ba614b0df98271cdeb9948f1a133e3fb6c7',
                      OBJC['Metal'], SURVEY[ARM]),
    '26B131-rosetta': ('9b9657b12529a441a28d677ba51c4702ccd6ab7110383a7352217aa751d160ca',
                       'cc6a21d21bf756db822f4144f9e3f268bc38893900bb3cce93fb44acc4f975e4', SURVEY[ROSETTA]),
}


def exports(image, meta, symbols, is_arm):
    """Recover the independent public ivar order and verify the getter instructions."""
    if (meta['image'], meta['uuid'], meta['base']) != (image.path, image.uuid, image.base):
        raise ValueError('Metal cache and Objective-C survey disagree')
    classes = {o['name']: o for o in meta['classes']}
    public, private = classes[PUBLIC], classes[PRIVATE]
    exported = set(image.symbols()).intersection(map(tuple, symbols['symbols']))
    slots = dict(exported)
    starts = set(symbols['function_starts'])
    boolean, width = ('B', 4) if is_arm else ('c', 8)
    for obj in (public, private):
        for name, enc, pc in obj['methods']:
            if (f'-[{obj["name"]} {name}]', pc) not in exported or pc not in starts:
                raise ValueError(f'unverified method {name} at {pc:#x}')
            if name.startswith(('familySupports', 'supports')) and enc != boolean + '16@0:8':
                raise ValueError(f'wrong boolean encoding for {name}')
        for name, _, offset, _ in obj['ivars']:
            addr = slots[f'_OBJC_IVAR_$_{obj["name"]}.{name}']
            if int.from_bytes(image.read_vm(addr, width), 'little', signed=True) != offset:
                raise ValueError(f'wrong exported offset for {name}')

    getters = {n: pc for n, _, pc in public['methods']}
    names = {n for n, _, _ in private['methods'] if n.startswith('familySupports')}
    ids = {}
    for ivar, enc, offset, size in public['ivars']:
        name = ivar.removeprefix('_')
        if name in ids or name not in names or (enc, size) != (boolean, 1):
            raise ValueError(f'unexpected feature ivar {ivar}')
        # ldrb w0,[x0,#offset] / movsx eax,byte ptr [rdi+disp8|disp32].
        if is_arm:
            body = struct.pack('<II', 0x39400000 | (offset << 10), 0xd65f03c0)
        else:
            disp = b'\x47' + bytes([offset]) if offset < 128 else b'\x87' + struct.pack('<I', offset)
            body = bytes.fromhex('554889e50fbe') + disp + bytes.fromhex('5dc3')
        if image.read_vm(getters[name], len(body)) != body:
            raise ValueError(f'feature getter disagrees with ivar {ivar}')
        ids[name] = offset - public['instance_start']
    layout = {n: size for n, _, _, size in private['ivars']}
    if (private['superclass'] != PUBLIC or names != ids.keys() or not 0 < len(ids) <= 255 or
            set(ids.values()) != set(range(len(ids))) or layout['_featureInfo'] != len(ids)*24):
        raise ValueError('incomplete feature table layout')
    return classes, ids


class Cache25:
    """Use the original 25G83 cache images, including the x86 image without a splice."""

    def __init__(self, image, classes, symbols):
        self.image = image
        obj = classes[PRIVATE]
        self.entries = {n: pc for n, _, pc in obj['methods']}
        self.methods = {n: pc for n, pc in self.entries.items() if n.startswith('familySupports')}
        device = {n: pc for n, _, pc in classes['_MTLDevice']['methods']}
        self.family_entry, self.search_entry = device[FAMILY], device[SEARCH]
        self.heap_entry = device['isPlacementHeapSupported']
        offsets = {n: offset for n, _, offset, _ in obj['ivars']}
        self.table, self.flag = QUERY + offsets['_featureInfo'], QUERY + offsets['isAGX']
        self.m = m = uc.Uc(*self.cpu)
        m.mem_map(QUERY, 0x10000)
        m.mem_write(QUERY + offsets['_device'], struct.pack('<Q', DEVICE))
        for seg in image.segments:
            if seg.name != '__LINKEDIT' and seg.filesize:
                start = seg.vmaddr & ~4095
                m.mem_map(start, (seg.vmaddr-start + seg.filesize+4095) & ~4095)
                m.mem_write(seg.vmaddr, image.read_vm(seg.vmaddr, seg.filesize))
        # Keep the cache-encoded references in registers, with a checked mapping
        # back to the strings resolved through this cache's slide information.
        refs = image.section('__objc_selrefs')
        self.selectors = {}
        for pc in range(refs.addr, refs.addr + refs.size, 8):
            value, = struct.unpack('<Q', m.mem_read(pc, 8))
            name = image.cstring(image.pointer_at(pc))
            if not name or self.selectors.setdefault(value, name) != name:
                raise ValueError(f'ambiguous selector at {pc:#x}')
        objc = dict(image.cache.image('libobjc.A.dylib').symbols())
        self.dispatch = objc['_objc_msgSend']
        self.executed, self.runs = set(), 0
        self.setup(symbols, objc['_objc_msgSendSuper2'])

    def display_name(self, address):
        sect = self.image.section('__cfstring')
        if not sect.addr <= address <= sect.addr + sect.size - 32 or (address-sect.addr) % 32:
            raise ValueError(f'invalid label address {address:#x}')
        _, flags, _, length = struct.unpack('<4Q', self.image.read_vm(address, 32))
        if flags != 0x7c8 or not 0 < length < 4096:
            raise ValueError(f'unsupported label at {address:#x}')
        data = self.image.read_vm(self.image.pointer_at(address+16), length+1)
        if data[-1] or 0 in data[:-1]:
            raise ValueError('label length mismatch')
        return data[:-1].decode('utf8')


class Arm25(Cache25, Replay):
    cpu = uc.UC_ARCH_ARM64, uc.UC_MODE_ARM
    profile_begin, profile_end = 0x18cb77f50, 0x18cb77fcc
    super_init = 0x18cd59518

    def setup(self, symbols, super_target):
        m = self.m
        imported = stub(self.super_init, self.image.read_vm(self.super_init, 16))
        if imported['kind'] != 'import' or self.image.pointer_at(imported['address']) != super_target:
            raise ValueError('unexpected 25G83 super import')
        # This build uses 32-byte __objc_stubs. The first two instructions
        # load X1 from __objc_selrefs, the next four perform an indirect send.
        refs = {name: value for value, name in self.selectors.items()}
        self.stubs = {}
        for symbol, pc in symbols['symbols']:
            if symbol.startswith('_objc_msgSend$'):
                name = symbol.split('$', 1)[1]
                self.stubs[pc] = dict(selector=name, address=refs[name])
        section = self.image.section('__objc_stubs')
        if self.stubs.keys() != set(range(section.addr, section.addr+section.size, 32)):
            raise ValueError('incomplete 25G83 selector stubs')
        self.slot = 0x1ee573b38
        if self.image.pointer_at(self.slot) != self.dispatch:
            raise ValueError('unexpected 25G83 message import')
        m.mem_map(self.slot & ~4095, 4096)
        m.mem_write(self.slot, self.image.read_vm(self.slot, 8))
        # As in metal_features.Replay, model returns only in Unicorn's copy.
        for pc in (0x18cb7b040, 0x18cb7b084, 0x18cd3e530, 0x18cd3e55c, 0x18cd3e89c, 0x18cd3ff54):
            if m.mem_read(pc, 4).hex() != 'ff0f5fd6':
                raise ValueError(f'expected RETAB at {pc:#x}')
            m.mem_write(pc, bytes.fromhex('c0035fd6'))
        self.visited = set()
        m.hook_add(uc.UC_HOOK_CODE, self.step)

    def step(self, m, pc, size, context):
        if pc == self.super_init:
            receiver, = struct.unpack('<Q', m.mem_read(m.reg_read(arm.UC_ARM64_REG_X0), 8))
            caller = m.reg_read(arm.UC_ARM64_REG_LR)
            if (receiver != QUERY or caller != 0x18cb77f34 or
                    self.image.cstring(m.reg_read(arm.UC_ARM64_REG_X1)) != 'init'):
                raise ValueError('unexpected 25G83 arm64e superclass call')
            m.reg_write(arm.UC_ARM64_REG_X0, receiver)
            m.reg_write(self.pc_reg, caller)
            return
        if pc-20 in self.stubs:
            # At BRAA, verify the import and both actual registers. The base
            # hook checks the selector and receiver and supplies device replies.
            send = stub(pc-12, self.image.read_vm(pc-12, 16))
            if (send != dict(kind='import', address=self.slot) or self.pending is not self.stubs[pc-20] or
                    m.reg_read(arm.UC_ARM64_REG_X17) != self.slot or
                    m.reg_read(arm.UC_ARM64_REG_X16) != int.from_bytes(self.image.read_vm(self.slot, 8), 'little')):
                raise ValueError(f'unexpected 25G83 send at {pc:#x}')
            pc = self.dispatch
        super().step(m, pc, size, context)


class Rosetta25(Cache25, RosettaReplay):
    cpu = uc.UC_ARCH_X86, uc.UC_MODE_64
    profile_begin, profile_end = 0x7ff80f8a9c57, 0x7ff80f8a9cae

    def setup(self, symbols, super_target):
        self.super_init = super_target
        self.m.mem_map(0x7ff840048000, 4096)
        for page in {self.dispatch & ~4095, super_target & ~4095}:
            self.m.mem_map(page, 4096)
        for slot, target in ((0x7ff840048080, self.dispatch), (0x7ff840048090, super_target)):
            if self.image.pointer_at(slot) != target:
                raise ValueError(f'unexpected 25G83 dispatch slot {slot:#x}')
            self.m.mem_write(slot, struct.pack('<Q', target))
            self.m.hook_add(uc.UC_HOOK_CODE, self.step, None, target, target)

    def step(self, m, pc, size, context):
        if pc != self.super_init:
            return super().step(m, pc, size, context)
        sp = m.reg_read(x86.UC_X86_REG_RSP)
        caller, = struct.unpack('<Q', m.mem_read(sp, 8))
        receiver, = struct.unpack('<Q', m.mem_read(m.reg_read(x86.UC_X86_REG_RDI), 8))
        if (receiver != QUERY or caller != 0x7ff80f8a9c30 or
                self.selectors[m.reg_read(x86.UC_X86_REG_RSI)] != 'init'):
            raise ValueError('unexpected 25G83 x86_64 superclass call')
        m.reg_write(self.profile_reg, receiver)
        m.reg_write(x86.UC_X86_REG_RSP, sp+8)
        m.reg_write(self.pc_reg, caller)


def recover(root, build, arch):
    """Check both sources of IDs on one architecture before comparing builds."""
    key = f'{build}-{arch}'
    folder = root / key
    is_arm = arch == 'arm64e'
    segments_hash, objc_hash, symbols_hash = EVIDENCE[key]
    survey = folder / 'userspace-survey'
    objc_path, = survey.glob('Metal-*.objc.json')
    meta = checked_json(objc_path, objc_hash)
    symbols = checked_json(survey / f'Metal-{meta["uuid"]}.symbols.json', symbols_hash)
    # Both 25G83 cache sets reside under the arm64e extraction.
    cache_dir = (root / '25G83-arm64e' if build == '25G83' else folder) / 'cache-extract/System/Library/dyld'
    stem = 'dyld_shared_cache_arm64e' if is_arm else 'dyld_shared_cache_x86_64'
    with closing(CacheSet(cache_dir, stem)) as cache:
        image = cache.image('Metal')
        digest = sha256()
        for segment in image.segments:
            if segment.name != '__LINKEDIT':
                digest.update(cache.read(segment.vmaddr, segment.filesize))
        if digest.hexdigest() != segments_hash:
            raise ValueError(f'unexpected Metal segments for {key}')
        classes, ids = exports(image, meta, symbols, is_arm)
        evidence = dict(uuid=image.uuid, cache=cache_dir.relative_to(root).as_posix() + '/' + stem,
                        cache_uuid=cache.main.uuid.hex(), segments_sha256=segments_hash,
                        objc_sha256=objc_hash, symbols_sha256=symbols_hash)
        if build == '25G83':
            machine = (Arm25 if is_arm else Rosetta25)(image, classes, symbols)
        elif is_arm:
            machine = Replay(folder, root / 'verified-instructions-20261213')
            evidence.update(splice_sha256=ARM, calls_sha256=CALLS['Metal-arm64e'])
        else:
            machine = RosettaReplay(folder)
            evidence.update(splice_sha256=ROSETTA)
        result = measure(machine)
        rows = result['predicates']
        if {n: row['index'] for n, row in rows.items()} != ids:
            raise ValueError(f'{key} constructor and public getter IDs disagree')
        # Make an unchecked read of any of the three fields observably nonzero.
        # The flag and device slot overlap this synthetic row. Do this last.
        machine.m.mem_write(machine.table + 24*len(ids), b'\x01'*24)
        for name in ACCESSORS:
            if machine.run(machine.entries[name], 1, argument=len(ids)) != (0, []):
                raise ValueError(f'{key} {name} did not return zero at {len(ids)}')
        evidence.update(getters_checked=len(ids), measurement_calls=result['runs'],
                        first_excluded_id=len(ids), zero_at_first_excluded=list(ACCESSORS),
                        table_offset=machine.table-QUERY,
                        methods={n: hex(machine.entries[n]) for n in ('initWithDevice:', *ACCESSORS)})
    return result, evidence


def paired(arm_result, x86_result):
    """Keep both entry addresses but require all recovered feature data to agree."""
    a, b = arm_result['predicates'], x86_result['predicates']
    if a.keys() != b.keys() or arm_result['profiles'] != x86_result['profiles']:
        raise ValueError('architecture mismatch in selectors or sampled profiles')
    rows = {}
    for name, row in sorted(a.items(), key=lambda item: item[1]['index']):
        if row != dict(b[name], entry=row['entry']):
            raise ValueError(f'architecture mismatch for {name}')
        rows[name] = dict(feature_id=row['index'], label=row['label'], device_query=row['device_query'],
                          AGX=row['AGX'], nonAGX=row['nonAGX'],
                          entries=dict(arm64e=row['entry'], x86_64=b[name]['entry']))
    return rows


def label_collisions(rows):
    by_label = defaultdict(list)
    for row in rows.values():
        by_label[row['label']].append(row['feature_id'])
    return {label: sorted(ids) for label, ids in by_label.items() if len(ids) > 1}


def compare(old, new):
    """Join by selector, recording changes of ID separately from GPU family arguments."""
    for table in (old, new):
        if not table or {r['feature_id'] for r in table.values()} != set(range(len(table))):
            raise ValueError('feature IDs must cover consecutive slots exactly once')
    shared = sorted(old.keys() & new.keys(), key=lambda n: old[n]['feature_id'])
    added = {n: new[n]['feature_id'] for n in sorted(new.keys() - old.keys(), key=lambda n: new[n]['feature_id'])}
    removed = {n: old[n]['feature_id'] for n in sorted(old.keys() - new.keys(), key=lambda n: old[n]['feature_id'])}
    changes = {}
    for field in ('feature_id', 'label', 'device_query', *PROFILES):
        changes[field] = {n: dict(before=old[n][field], after=new[n][field]) for n in shared
                          if old[n][field] != new[n][field]}
    summary = dict(before=len(old), after=len(new), shared=len(shared), added=len(added), removed=len(removed),
                   stable_ids=len(shared)-len(changes['feature_id']), moved_ids=len(changes['feature_id']),
                   changed_labels=len(changes['label']), changed_device_queries=len(changes['device_query']),
                   changed_predicates={p: len(changes[p]) for p in PROFILES})
    return dict(summary=summary, added=added, removed=removed, changes=changes)


def report(root):
    builds = {}
    for build in ('25G83', '26B131'):
        arm_result, arm_inputs = recover(root, build, 'arm64e')
        x86_result, x86_inputs = recover(root, build, 'rosetta')
        rows = paired(arm_result, x86_result)
        builds[build] = dict(inputs=dict(arm64e=arm_inputs, x86_64=x86_inputs),
                             features=rows, duplicate_labels=label_collisions(rows),
                             family_arguments=arm_result['families'], predicate_counts=arm_result['totals'],
                             sampled_profiles=arm_result['profiles'])
    old, new = builds['25G83'], builds['26B131']
    diff = compare(old['features'], new['features'])
    a, b = old['sampled_profiles'], new['sampled_profiles']
    if a.keys() != b.keys():
        raise ValueError('different profile samples across versions')
    diff['sampled_profile_changes'] = {p: dict(before=a[p], after=b[p]) for p in a if a[p] != b[p]}
    return dict(before='25G83', after='26B131', match_key='familySupports selector',
                feature_id_source='zero-based _MTLDeviceFeatureQueries accessor argument',
                family_id_source='supportsFamily: argument, including zero',
                scope='Offline Metal method replay with synthetic device replies and superclass init',
                comparison=diff, builds=builds)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('root', type=Path, help='offline macos-26-27 extraction root')
    parser.add_argument('output', type=Path, help='create a new JSON report or verify an existing identical one')
    args = parser.parse_args()
    result = report(args.root)
    data = (json.dumps(result, indent=2, ensure_ascii=False) + '\n').encode('utf8')
    args.output.parent.mkdir(parents=True, exist_ok=True)
    try:
        with args.output.open('xb') as out:
            out.write(data)
    except FileExistsError:
        if args.output.read_bytes() != data:
            raise ValueError(f'refusing to replace different report at {args.output}') from None
    print(json.dumps(dict(result['comparison']['summary'], report_sha256=sha256(data).hexdigest())))


if __name__ == '__main__':
    main()
