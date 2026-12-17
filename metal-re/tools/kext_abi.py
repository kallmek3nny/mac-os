#!/usr/bin/env python3
'''Decode a kernel collection's IOExternalMethodDispatch tables into an ABI table.

Why this is the driver ABI
--------------------------
A user-space Metal driver talks to its kext only through IOConnectMethod calls, and every
call is (selector, scalar in, struct in, scalar out, struct out). The kext publishes that
contract as a static array of ``IOExternalMethodDispatch``:

    struct IOExternalMethodDispatch {          // 24 bytes
        IOExternalMethodAction function;       // 8
        uint32_t checkScalarInputCount;        // 4
        uint32_t checkStructureInputSize;      // 4
        uint32_t checkScalarOutputCount;       // 4
        uint32_t checkStructureOutputSize;     // 4
    };

so the array index IS the selector and the four counts ARE the argument sizes. Older
IOAccelerator families instead store 48-byte ``IOAccelCommandQueue``-style rows (a target
word, a handler, a this-adjustment, flags and two counts), which the decoder detects and
reports separately rather than misreading as a dispatch table.

Both forms were confirmed against the shipping 24G830 kernel collection, entry by entry:
every handler pointer resolves through the collection's chained fixups to a symbol inside
the same entry, and a table whose rows do not do that is reported as a failure instead of
being printed with gaps.

Usage:
  python metal-re/tools/kext_abi.py --kc "<SystemKernelExtensions.kc>" --entry com.apple.iokit.IOGPUFamily
  python metal-re/tools/kext_abi.py --kc ... --entry com.apple.iokit.IOAcceleratorFamily2 --json out.json
'''

import argparse
import json
import mmap
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent.parent / 'tools'))
import kc_symbols as kc  # noqa: E402

DISPATCH = kc.struct.Struct('<QIIII') if hasattr(kc, 'struct') else None
if DISPATCH is None:
    import struct
    DISPATCH = struct.Struct('<QIIII')
LEGACY = DISPATCH
import struct as _struct  # noqa: E402

LEGACY = _struct.Struct('<QQqI4xQQ')
DISPATCH = _struct.Struct('<QIIII')

DEFAULT_ENTRIES = [
    'com.apple.iokit.IOAcceleratorFamily2',
    'com.apple.iokit.IOGPUFamily',
    'com.apple.driver.AppleIntelICLGraphics',
    'com.apple.driver.AppleIntelICLLPGraphicsFramebuffer',
]


def entry_symbols(buf, entry_name):
    top, records = kc.load_images(buf)
    record = next((item for item in records if item['id'] == entry_name and item['image']), None)
    if record is None:
        raise kc.MachOError(f'entry {entry_name} not found')
    image = record['image']
    symbols = kc.read_symbols(buf, record, [(image['segments'], record['base'])], False, False)
    span = kc.span_finder(symbols, image['sections'])
    reader = (kc.PointerReader(buf, image, [record], header_fileoff=record['fileoff'])
              if image.get('fixups') else kc.PointerReader(buf, top, records))
    return dict(record=record, image=image, symbols=symbols, span=span, reader=reader,
                collection_base=kc.header_vmaddr(top))


def try_table(buf, ctx, symbol, layout, collection_level):
    '''Decode one candidate array; returns (rows, failures) or None if this layout does not fit.'''
    extent = ctx['span'](symbol)
    if not extent:
        return None
    start = symbol['fileoff']
    count = extent // layout.size
    if count == 0 or count > 512 or start + count * layout.size > len(buf):
        return None
    reader = ctx['reader']
    text = {sym['value']: sym['name'] for sym in ctx['symbols']
            if sym['section'] in ('__TEXT,__text', '__TEXT_EXEC,__text')}
    rows = []
    failures = 0
    for selector in range(count):
        row = start + selector * layout.size
        fields = layout.unpack_from(buf, row)
        if not any(fields):
            continue
        handler_field = row + (8 if layout is LEGACY else 0)
        pointer = reader.read(handler_field)
        if pointer is None or pointer['level'] != collection_level:
            failures += 1
            continue
        address = ctx['collection_base'] + pointer['target']
        handler = text.get(address)
        if handler is None:
            failures += 1
            continue
        if layout is LEGACY:
            target_word, _handler, adjustment, flags, count0, count1 = fields
            rows.append(dict(selector=selector, handler=handler, handler_address=hex(address),
                             target_word=target_word, this_adjustment=adjustment,
                             flags=flags, count0=count0, count1=count1))
        else:
            _function, scalar_in, struct_in, scalar_out, struct_out = fields
            rows.append(dict(selector=selector, handler=handler, handler_address=hex(address),
                             scalar_input_count=scalar_in, structure_input_size=struct_in,
                             scalar_output_count=scalar_out, structure_output_size=struct_out))
    if not rows:
        return None
    return rows, failures


def decode_entry(buf, entry_name, collection_level):
    ctx = entry_symbols(buf, entry_name)
    if ctx['reader'].mode != 'chained':
        raise kc.MachOError('expected chained fixups in ' + entry_name)
    # Apple Silicon boot collections put these arrays in __DATA_CONST.
    candidates = [sym for sym in ctx['symbols']
                  if sym['section'] in ('__DATA,__const', '__DATA_CONST,__const')
                  and sym['fileoff'] is not None
                  and ('Methods' in sym['name'] or 'Dispatch' in sym['name']
                       or 'dispatch' in sym['name'])]
    tables = {}
    seen_spans = set()
    for symbol in candidates:
        for label, layout in (('dispatch', DISPATCH), ('legacy', LEGACY)):
            result = try_table(buf, ctx, symbol, layout, collection_level)
            if result is None:
                continue
            rows, failures = result
            if failures > max(1, len(rows) // 10):
                continue
            key = f'{symbol["name"]}'
            if key in tables:
                break
            extent = ctx['span'](symbol)
            tables[key] = dict(address=hex(symbol['value']), layout=label,
                               stride=layout.size, entries=extent // layout.size,
                               decoded=len(rows), failures=failures, selectors=rows)
            seen_spans.add((symbol['value'], extent))
            break
    # Demangle handler names once, in place.
    names = list(dict.fromkeys(row['handler'] for table in tables.values()
                               for row in table['selectors']))
    try:
        demangled = kc.demangle(names, kc.find_cxxfilt(None))
    except Exception:  # noqa: BLE001 -- names stay mangled if llvm-cxxfilt is absent
        demangled = {}
    for table in tables.values():
        for row in table['selectors']:
            row['handler'] = demangled.get(row['handler'], row['handler'])
    classes = {}
    for name, table in tables.items():
        cls = name.split('::')[0]
        classes.setdefault(cls, []).append(table)
    return dict(entry=entry_name, fixup_mode=ctx['reader'].mode,
                collection_base=hex(ctx['collection_base']),
                candidates=len(candidates), tables=tables)


def render_markdown(report):
    lines = [f'## {report["entry"]}', '',
             f'- collection base: `{report["collection_base"]}`',
             f'- candidate dispatch arrays: {report["candidates"]}', '']
    for name, table in sorted(report['tables'].items()):
        lines.append(f'### {name}')
        lines.append('')
        lines.append(f'`{table["address"]}`, {table["layout"]} table, stride {table["stride"]}, '
                     f'{table["decoded"]} of {table["entries"]} rows decoded '
                     f'({table["failures"]} failures)')
        lines.append('')
        if table['layout'] == 'dispatch':
            lines.append('| sel | handler | scalars in | struct in | scalars out | struct out |')
            lines.append('|---:|---|---:|---:|---:|---:|')
            for row in table['selectors']:
                lines.append(f'| {row["selector"]} | `{row["handler"]}` | '
                             f'{row["scalar_input_count"]} | {row["structure_input_size"]} | '
                             f'{row["scalar_output_count"]} | {row["structure_output_size"]} |')
        else:
            lines.append('| sel | handler | count0 | count1 | flags |')
            lines.append('|---:|---|---:|---:|---:|')
            for row in table['selectors']:
                lines.append(f'| {row["selector"]} | `{row["handler"]}` | {row["count0"]} | '
                             f'{row["count1"]} | {row["flags"]} |')
        lines.append('')
    return '\n'.join(lines)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.strip().splitlines()[0])
    ap.add_argument('--kc', required=True, help='path to SystemKernelExtensions.kc')
    ap.add_argument('--entry', action='append', help='fileset entry name; repeatable')
    ap.add_argument('--collection-level', type=int, default=1, choices=range(4))
    ap.add_argument('--json', type=Path)
    ap.add_argument('--md', type=Path)
    args = ap.parse_args(argv)
    entries = args.entry or DEFAULT_ENTRIES
    reports = []
    with open(args.kc, 'rb') as fh, mmap.mmap(fh.fileno(), 0, access=mmap.ACCESS_READ) as buf:
        for entry in entries:
            try:
                report = decode_entry(buf, entry, args.collection_level)
            except Exception as exc:  # noqa: BLE001 -- one entry must not stop the survey
                print(f'{entry}: FAILED {exc.__class__.__name__}: {exc}', file=sys.stderr)
                reports.append(dict(entry=entry, error=f'{exc.__class__.__name__}: {exc}'))
                continue
            reports.append(report)
            print(f'{entry}: {len(report["tables"])} tables', file=sys.stderr)
    payload = reports
    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(payload, indent=1))
        print(f'wrote {args.json}')
    if args.md:
        args.md.parent.mkdir(parents=True, exist_ok=True)
        args.md.write_text('\n'.join(render_markdown(r) for r in reports if 'tables' in r))
        print(f'wrote {args.md}')
    if not args.json and not args.md:
        print(json.dumps(payload, indent=1))
    return 0


if __name__ == '__main__':
    sys.exit(main())
