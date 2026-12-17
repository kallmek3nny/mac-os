#!/usr/bin/env python3
"""Match physical Metal instructions to Hex-Rays statements and retain unmapped bytes."""

from collections import Counter, defaultdict
from contextlib import contextmanager
from functools import lru_cache
from hashlib import sha256
from pathlib import Path
import argparse
import gzip
import json
import re
import shutil
import sys
import tempfile

sys.path.append(str(Path(__file__).resolve().parents[2] / 'tools'))
import kc_symbols as kc


PROCESSOR = {0x01000007: 'x86_64', 0x0100000c: 'arm64'}
INSTRUCTION_FLAGS = 0x80000400


def sections(data):
    """Cross-check both file mappings, including splices with detached headers."""
    image = kc.parse_image(data, 0)
    result = []
    pos = kc.HEADER_64.size
    for _ in range(kc.HEADER_64.unpack_from(data)[4]):
        cmd, size = kc.LOAD_COMMAND.unpack_from(data, pos)
        if cmd == kc.LC_SEGMENT_64:
            seg = kc.SEGMENT_64.unpack_from(data, pos)
            for i in range(seg[9]):
                s = kc.SECTION_64.unpack_from(data, pos + kc.SEGMENT_64.size + i * kc.SECTION_64.size)
                addr, length, offset = s[2:5]
                if not length or not (s[8] & INSTRUCTION_FLAGS):
                    continue
                name = ','.join(v.rstrip(b'\0').decode() for v in (s[1], s[0]))
                delta = addr - seg[3]
                if (delta < 0 or delta + length > min(seg[4], seg[6]) or
                        offset != seg[5] + delta or offset + length > len(data)):
                    raise ValueError(f'inconsistent file mapping for {name}')
                result.append((addr, addr + length, offset, name))
        pos += size
    result.sort()
    if not result or any(a[1] > b[0] for a, b in zip(result, result[1:])):
        raise ValueError('empty or overlapping instruction sections')
    return PROCESSOR[image['cputype']], result


def statement_lines(cfunc, hx, lines):
    """Resolve C-tree anchors once per listing. Line numbers start at one."""
    code = []
    anchors = defaultdict(set)
    pattern = re.compile(re.escape(lines.SCOLOR_ON + lines.SCOLOR_ADDR)
                         + r'([0-9a-fA-F]{%d})' % lines.COLOR_ADDR_SIZE)
    for number, item in enumerate(cfunc.get_pseudocode(), 1):
        code.append(lines.tag_remove(item.line))
        for raw in pattern.findall(item.line):
            tag = int(raw, 16)
            if tag & hx.ANCHOR_MASK == hx.ANCHOR_CITEM:
                anchors[tag & hx.ANCHOR_INDEX].add(number)
    mapping = defaultdict(set)
    for ea, items in cfunc.get_eamap().items():
        for item in items:
            # INS_EPILOG is a sentinel with no C-tree index. A real statement
            # may still be present at the same address.
            if item.is_epilog():
                continue
            mapping[ea].update(anchors.get(item.index, ()))
    return code, {ea: sorted(numbers) for ea, numbers in mapping.items() if numbers}


def decode_item(decoder, address, raw, arm64):
    """An IDA ARM64 macro can span multiple physical instructions."""
    cursor = address
    for ea, size, mnemonic, operands in decoder.disasm_lite(raw, address):
        if ea != cursor or size <= 0 or (arm64 and size != 4) or mnemonic.startswith('.'):
            raise ValueError(f'unrecognized instruction at {cursor:#x}')
        if not arm64 and size != len(raw):
            raise ValueError(f'x86 instruction length disagrees at {ea:#x}')
        yield ea, raw[ea - address:ea - address + size], mnemonic, operands
        cursor += size
    if cursor != address + len(raw) or not raw:
        raise ValueError(f'incomplete instruction at {cursor:#x}')


@contextmanager
def database(path, data, regions):
    """Use an isolated copy. Verify even the bytes IDA left outside functions."""
    # Use the workspace's IDA launcher when present. A clean checkout can
    # instead use the Python environment configured by IDA's idalib install.
    if Path(__file__).with_name('decompile.py').is_file():
        from decompile import _setup
        _setup()
    import idapro
    import ida_auto
    import ida_bytes
    import ida_hexrays as hx
    import ida_nalt

    db = path.with_suffix(path.suffix + '.i64')
    scratch = Path(tempfile.gettempdir()) / 'opencode'
    with tempfile.TemporaryDirectory(prefix='metal-map-', dir=scratch if scratch.is_dir() else None) as tmp:
        target = Path(tmp) / path.name
        target.write_bytes(data)
        shutil.copyfile(db, target.with_suffix(target.suffix + '.i64'))
        idapro.open_database(str(target), True)
        try:
            ida_auto.auto_wait()
            digest = ida_nalt.retrieve_input_file_sha256()
            if digest and bytes(digest) != sha256(data).digest():
                raise ValueError(f'IDA input hash differs for {path}')
            for start, end, off, name in regions:
                actual = ida_bytes.get_bytes(start, end - start)
                if actual != data[off:off + end - start]:
                    raise ValueError(f'IDA bytes differ for {name} at {start:#x}')
            if not hx.init_hexrays_plugin():
                raise RuntimeError('Hex-Rays unavailable')
            yield 'sha256+sections' if digest else 'sections'
        finally:
            idapro.close_database(False)


def function_listing(entry):
    import ida_hexrays as hx
    import ida_lines
    import ida_name
    import idautils

    record = dict(entry=entry, name=ida_name.get_name(entry), chunks=list(idautils.Chunks(entry)))
    try:
        func = hx.decompile(entry, None, hx.DECOMP_NO_CACHE | hx.DECOMP_GXREFS_NOUPD)
    except hx.DecompilationFailure as exc:
        record['error'] = str(exc)
        return record, {}
    if not func or func.entry_ea != entry:
        record['error'] = 'no listing at requested entry'
        return record, {}
    code, mapping = statement_lines(func, hx, ida_lines)
    record['code'] = code
    return record, mapping


def physical_rows(decoder, arm64, entry, regions, data, mapping, items):
    """Keep IDA's logical head distinct from each physical instruction address."""
    for head, size in items:
        for start, end, offset, name in regions:
            if start <= head < end:
                break
        else:
            raise ValueError(f'{entry:#x} has code outside instruction sections at {head:#x}')
        if size <= 0 or head + size > end:
            raise ValueError(f'bad item size at {head:#x} in {name}')
        pos = offset + head - start
        raw = data[pos:pos + size]
        try:
            decoded = list(decode_item(decoder, head, raw, arm64))
        except ValueError as exc:
            yield [head, raw.hex(), '', str(exc), head, []]
            continue
        for ea, body, mnemonic, operands in decoded:
            yield [ea, body.hex(), mnemonic, operands, head, mapping.get(ea) or mapping.get(head, [])]


def code_items(entry):
    import ida_bytes
    import idautils

    for head in idautils.FuncItems(entry):
        if ida_bytes.is_code(ida_bytes.get_full_flags(head)):
            yield head, ida_bytes.get_item_size(head)


def lookup_correction(entry, data, regions):
    """Apply the measured two-register result only to the exact replayed body."""
    if entry != 0x22847045c:
        return None
    body = bytes.fromhex('08701d53 08210011 081d7d92 a92b00b0 29c10c91 '
                         '216968f8 493620f0 29811a91 206968f8 c0035fd6')
    for start, end, offset, _ in regions:
        pos = offset + entry - start
        if start <= entry and entry + len(body) <= end and data[pos:pos + len(body)] == body:
            return dict(code=['uint8_t index = (uint8_t)(type + 1);',
                              'uint64_t length = lengths[index];  // X1, table at 0x2289e5330',
                              'const char *ptr = pointers[index];  // X0, table at 0x268b3b6a0',
                              'return (StringRef){ptr, length};'],
                        lines=[1, 1, 1, 2, 2, 2, 3, 3, 3, 4])
    return None


class Coverage:
    """Count physical bytes once, including shared tails with several owners."""

    def __init__(self, regions):
        self.regions = regions
        self.marks = [bytearray(end - start) for start, end, _, _ in regions]
        self.counts = Counter()

    def add(self, row):
        ea, body, mnemonic, _, head, lines = row
        size = len(body) // 2
        for (start, end, _, _), marks in zip(self.regions, self.marks):
            if start <= ea < end:
                break
        else:
            raise ValueError(f'address outside sections at {ea:#x}')
        if not size or ea + size > end or len(body) % 2:
            raise ValueError(f'invalid byte length at {ea:#x}')
        # Each item starts with a status byte and has 1 in all remaining bytes.
        # A later owner can supply a missing line but cannot move a boundary.
        index = ea - start
        stop = index + size
        old = marks[index]
        state = 2 if not mnemonic else 3 if not lines else 4
        if old:
            if (old == 1 or (old == 2) != (state == 2) or
                    marks[index + 1:stop] != b'\1' * (size - 1) or
                    (stop < len(marks) and marks[stop] == 1)):
                raise ValueError(f'inconsistent shared instruction at {ea:#x}')
            self.counts['repeated_rows'] += 1
            if state > old:
                marks[index] = state
                self.counts['linked_bytes'] += size
            return
        if any(marks[index:stop]):
            raise ValueError(f'overlapping instructions at {ea:#x}')
        marks[index] = state
        marks[index + 1:stop] = b'\1' * (size - 1)
        if state == 4:
            self.counts['linked_bytes'] += size
        if state == 2:
            self.counts['decode_error_bytes'] += size
        if ea != head:
            self.counts['macro_continuations'] += 1

    def finish(self):
        totals = self.counts.copy()
        missing = []
        for (start, end, offset, name), marks in zip(self.regions, self.marks):
            totals['section_bytes'] += end - start
            totals['unclaimed_bytes'] += marks.count(0)
            totals['decode_errors'] += marks.count(2)
            totals['unlinked'] += marks.count(3)
            totals['linked'] += marks.count(4)
            for run in re.finditer(b'\x00+', marks):
                missing.append([start + run.start(), start + run.end(), offset + run.start(), name])
        totals['decoded'] = totals['linked'] + totals['unlinked']
        totals['decoded_bytes'] = totals['section_bytes'] - totals['unclaimed_bytes'] - totals['decode_error_bytes']
        totals['unlinked_bytes'] = totals['decoded_bytes'] - totals['linked_bytes']
        return dict(totals), missing


def saved_prefix(path, header, targets):
    """Read only complete validated JSON lines before an interrupted gzip tail."""
    with gzip.open(path, 'rt', encoding='utf-8') as stream:
        try:
            line = stream.readline()
            if not line.endswith('\n'):
                return
            prior = json.loads(line)
            for key in ('format', 'sha256', 'arch', 'sections', 'scope', 'selected', 'available',
                        'ida', 'capstone', 'columns'):
                if prior[key] != header[key]:
                    raise ValueError(f'cannot resume, different {key}')
            for entry in targets:
                line = stream.readline()
                if not line.endswith('\n'):
                    return
                record = json.loads(line)
                if record.get('entry') != entry or 'rows' not in record:
                    raise ValueError(f'different function order at {entry:#x}')
                yield record
        except EOFError:
            # A killed exporter can leave an incomplete deflate block.
            # The new map must still pass verification against its source.
            return


def export(path, output, requested=(), recover=None, resume=None, prepare_database=None):
    """Stream per-function evidence. Only a finished stream has a coverage trailer."""
    import capstone as cs

    data = path.read_bytes()
    arch, regions = sections(data)
    arm64 = arch == 'arm64'
    decoder = cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_ARM) if arm64 else cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_64)
    coverage = Coverage(regions)
    with database(path, data, regions) as verification:
        import idautils
        import idaapi

        if prepare_database:
            prepare_database(data, regions)
        if recover:
            requested = recover(data, regions)
            if not requested:
                raise ValueError('no functions recovered')
        entries = sorted({ea for lo, hi, _, _ in regions for ea in idautils.Functions(lo, hi)
                          if lo <= ea < hi})
        targets = sorted(set(requested)) if requested else entries
        absent = set(targets).difference(entries)
        if absent or not targets:
            raise ValueError(f'no IDA function at {sorted(map(hex, absent)) or path}')
        header = dict(format='metal-map-v1', image=str(path.resolve()), sha256=sha256(data).hexdigest(),
                      arch=arch, sections=list(map(list, regions)), verified=verification, ida=idaapi.get_kernel_version(),
                      capstone=cs.__version__, available=len(entries), selected=len(targets),
                      scope='selected' if requested else 'all-functions',
                      columns=['address', 'bytes', 'mnemonic', 'operands', 'ida_head', 'lines'])
        with gzip.open(output, 'xt', encoding='utf-8', compresslevel=2) as stream:
            def emit(item):
                stream.write(json.dumps(item, separators=(',', ':')) + '\n')

            emit(header)
            prior = saved_prefix(resume, header, targets) if resume else iter(())
            for i, entry in enumerate(targets):
                record = next(prior, None)
                if record is None:
                    record, mapping = function_listing(entry)
                    rows = list(physical_rows(decoder, arm64, entry, regions, data, mapping, code_items(entry)))
                    record['rows'] = rows
                    correction = lookup_correction(entry, data, regions)
                    if correction:
                        record['correction'] = correction
                else:
                    rows = record['rows']
                for row in rows:
                    coverage.add(row)
                coverage.counts['functions'] += 1
                coverage.counts['listings'] += bool(record.get('code'))
                coverage.counts['empty_functions'] += not rows
                coverage.counts['linked_functions'] += any(row[-1] for row in rows)
                emit(record)
                if (i + 1) % 32 == 0 or len(rows) >= 10000:
                    stream.flush()
            totals, missing = coverage.finish()
            emit(dict(totals=totals, unclaimed=missing))
    return dict(header=header, totals=totals)


@lru_cache(maxsize=2)
def _lifter(arch):
    import pypcode as pc
    languages = {'arm64': 'AARCH64:LE:64:v8A', 'x86_64': 'x86:LE:64:default'}
    return pc.Context(languages[arch])


def lift_instruction(arch, address, raw):
    """Require exactly one SLEIGH instruction matching the physical byte range."""
    import pypcode as pc
    if not raw:
        raise ValueError(f'empty instruction boundary at {address:#x}')
    try:
        ops = _lifter(arch).translate(raw, base_address=address).ops
    except (pc.BadDataError, pc.DecoderError, pc.LowlevelError, pc.UnimplError) as exc:
        raise ValueError(f'cannot lift instruction at {address:#x}: {exc}') from exc
    marks = [op.inputs for op in ops if op.opcode == pc.OpCode.IMARK]
    if (len(marks) != 1 or len(marks[0]) != 1 or marks[0][0].space.name != 'ram'
            or (marks[0][0].offset, marks[0][0].size) != (address, len(raw))):
        raise ValueError(f'SLEIGH instruction boundary disagrees at {address:#x}')
    return dict(ops=[str(op) for op in ops if op.opcode != pc.OpCode.IMARK],
                userop=any(op.opcode == pc.OpCode.CALLOTHER for op in ops))


def instruction_effects(arch, row):
    """Report known limitations even when SLEIGH emits a branch or return."""
    ea, raw, mnemonic, _, _, _ = row
    try:
        result = lift_instruction(arch, ea, bytes.fromhex(raw))
    except ValueError as exc:
        return dict(status='failed', error=str(exc))
    if arch == 'arm64' and mnemonic.startswith(('pac', 'aut', 'xpac', 'retaa', 'retab',
                                                'braa', 'brab', 'blraa', 'blrab', 'ldraa', 'ldrab')):
        result['status'] = 'pointer_authentication'
    elif result['userop']:
        result['status'] = 'userop'
    elif not result['ops']:
        result['status'] = 'empty'
    else:
        result['status'] = 'translated'
    return result


def verify(path, image, lift=False):
    """Recheck saved evidence without opening IDA. Replay every physical decode."""
    import capstone as cs
    data = image.read_bytes()
    arch, regions = sections(data)
    arm64 = arch == 'arm64'
    decoder = cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_ARM) if arm64 else cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_64)
    coverage = Coverage(regions)
    effects, unlinked = Counter(), Counter()
    previous = -1
    trailer = None
    with gzip.open(path, 'rt', encoding='utf-8') as stream:
        header = json.loads(stream.readline())
        if (header.get('format') != 'metal-map-v1' or header['sha256'] != sha256(data).hexdigest()
                or header['arch'] != arch or header['sections'] != list(map(list, regions))):
            raise ValueError('map and image disagree')
        if (header['scope'] not in ('all-functions', 'selected') or
                not 0 < header['selected'] <= header['available'] or
                (header['scope'] == 'all-functions' and header['selected'] != header['available'])):
            raise ValueError('invalid function selection')
        for line in stream:
            if trailer is not None:
                raise ValueError('unexpected records after coverage trailer')
            record = json.loads(line)
            if 'totals' in record:
                trailer = record
                continue
            entry, rows = record['entry'], record['rows']
            if entry <= previous or not any(lo <= entry < hi for lo, hi, _, _ in regions):
                raise ValueError(f'invalid function entry {entry:#x}')
            previous = entry
            if record.get('correction') != lookup_correction(entry, data, regions):
                raise ValueError(f'correction disagrees at {entry:#x}')
            chunks = record['chunks']
            if not any(lo == entry < hi for lo, hi in chunks):
                raise ValueError(f'missing entry chunk at {entry:#x}')
            last_end = None
            for row in rows:
                ea, raw, mnemonic, operands, head, numbers = row
                body = bytes.fromhex(raw)
                end = ea + len(body)
                if not any(lo <= head <= ea < end <= hi for lo, hi in chunks):
                    raise ValueError(f'instruction outside function at {ea:#x}')
                if head != ea and (not arm64 or ea != last_end or head != last_head):
                    raise ValueError(f'invalid macro continuation at {ea:#x}')
                last_end, last_head = end, head
                if any(n < 1 or n > len(record.get('code', [])) for n in numbers):
                    raise ValueError(f'invalid line reference at {ea:#x}')
                for lo, hi, offset, _ in regions:
                    if lo <= ea < end <= hi:
                        pos = offset + ea - lo
                        break
                else:
                    raise ValueError(f'unmapped instruction at {ea:#x}')
                if data[pos:pos + len(body)] != body:
                    raise ValueError(f'bytes disagree at {ea:#x}')
                if mnemonic:
                    if list(decode_item(decoder, ea, body, arm64)) != [(ea, body, mnemonic, operands)]:
                        raise ValueError(f'decode disagrees at {ea:#x}')
                elif numbers:
                    raise ValueError(f'line attached to failed decode at {ea:#x}')
                coverage.add(row)
                if lift and mnemonic:
                    status = instruction_effects(arch, row)['status']
                    effects[status] += 1
                    if not numbers:
                        unlinked[status] += 1
            coverage.counts['functions'] += 1
            coverage.counts['listings'] += bool(record.get('code'))
            coverage.counts['empty_functions'] += not rows
            coverage.counts['linked_functions'] += any(row[-1] for row in rows)
    totals, missing = coverage.finish()
    if not trailer or totals.get('functions') != header['selected']:
        raise ValueError('incomplete map')
    if totals != trailer['totals'] or missing != trailer['unclaimed']:
        raise ValueError('coverage disagrees with saved trailer')
    result = dict(image=str(image), sha256=header['sha256'], scope=header['scope'], totals=totals)
    if lift:
        result.update(effect_rows=effects, unlinked_effect_rows=unlinked)
    return result


def lookup(path, address, lift=False):
    """Return every owner of an instruction, including requests inside its bytes."""
    hits = []
    with gzip.open(path, 'rt', encoding='utf-8') as stream:
        header = json.loads(next(stream))
        if header.get('format') != 'metal-map-v1':
            raise ValueError('unknown map format')
        trailer = None
        count = 0
        for line in stream:
            record = json.loads(line)
            if trailer is not None:
                raise ValueError('unexpected records after coverage trailer')
            if 'totals' in record:
                trailer = record
                continue
            count += 1
            for row in record['rows']:
                ea, raw, mnemonic, operands, head, numbers = row
                if not ea <= address < ea + len(raw) // 2:
                    continue
                hit = dict(entry=hex(record['entry']), name=record['name'], address=hex(ea),
                           raw=raw, instruction=(mnemonic + ' ' + operands).strip(), ida_head=hex(head),
                           lines={n: record['code'][n-1] for n in numbers})
                if 'error' in record:
                    hit['error'] = record['error']
                if lift:
                    hit['pcode'] = instruction_effects(header['arch'], row)
                correction = record.get('correction')
                if correction and 0 <= ea - record['entry'] < 4 * len(correction['lines']):
                    number = correction['lines'][(ea - record['entry']) // 4]
                    hit['correction'] = correction['code'][number-1]
                hits.append(hit)
        if not trailer or count != header['selected'] or count != trailer['totals']['functions']:
            raise ValueError('incomplete map')
        for lo, hi, offset, name in trailer['unclaimed']:
            if lo <= address < hi:
                hits.append(dict(unclaimed=[hex(lo), hex(hi)], section=name, file_offset=hex(offset + address - lo)))
    if not hits:
        raise ValueError(f'{address:#x} outside mapped sections')
    return dict(image=header['image'], sha256=header['sha256'], scope=header['scope'], hits=hits)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    commands = ap.add_subparsers(dest='command', required=True)
    write = commands.add_parser('export')
    write.add_argument('image', type=Path)
    write.add_argument('output', type=Path)
    write.add_argument('--ea', type=lambda s: int(s, 0), action='append', default=[])
    write.add_argument('--resume', type=Path, help='copy the verified prefix of a matching interrupted map')
    find = commands.add_parser('lookup')
    find.add_argument('map', type=Path)
    find.add_argument('address', type=lambda s: int(s, 0))
    find.add_argument('--lift', action='store_true', help='show the instruction effects from pypcode')
    check = commands.add_parser('verify', help='check map rows and coverage against a Mach-O')
    check.add_argument('map', type=Path)
    check.add_argument('image', type=Path)
    check.add_argument('--lift', action='store_true', help='also translate each instruction with pypcode')
    args = ap.parse_args()
    if args.command == 'lookup':
        print(json.dumps(lookup(args.map, args.address, args.lift), indent=2))
    elif args.command == 'verify':
        print(json.dumps(verify(args.map, args.image, args.lift)))
    else:
        print(json.dumps(export(args.image, args.output, args.ea, resume=args.resume)))


if __name__ == '__main__':
    main()
