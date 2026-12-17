#!/usr/bin/env python3
"""Decode IOAcceleratorFamily2 method tables from an x86-64 System KC."""

import argparse
import json
import mmap
import struct

import kc_symbols as kc


ENTRY = 'com.apple.iokit.IOAcceleratorFamily2'
DISPATCH = struct.Struct('<QIIII')
LEGACY = struct.Struct('<QQqI4xQQ')
TABLES = (
    ('device', '__ZN14IOAccelDevice214sDeviceMethodsE', LEGACY),
    ('shared', '__ZN24IOAccelSharedUserClient214sSharedMethodsE', LEGACY),
    ('shared_dispatch_overrides',
     '__ZZN24IOAccelSharedUserClient214externalMethodEjP25IOExternalMethodArguments'
     'P24IOExternalMethodDispatchP8OSObjectPvE7methods', DISPATCH),
    ('command_queue', '__ZN19IOAccelCommandQueue20sCommandQueueMethodsE', DISPATCH),
)


def read_table(buf, record, symbol, span, layout, reader, collection_base,
               collection_level, text_symbols):
    start = symbol['fileoff']
    count, padding = divmod(span, layout.size)
    section = record['image']['sections'][symbol['sect'] - 1]
    if (start is None or count == 0 or count > 128 or start + span > len(buf)
            or symbol['value'] + span > section['addr'] + section['size']):
        raise kc.MachOError('invalid method table extent: ' + symbol['name'])
    if padding not in (0, 8) or any(buf[start + count * layout.size:start + span]):
        raise kc.MachOError('unexpected method table padding: ' + symbol['name'])

    rows = []
    for selector in range(count):
        row = start + selector * layout.size
        fields = layout.unpack_from(buf, row)
        if not any(fields):
            rows.append({'selector': selector, 'handler': None})
            continue
        handler_field = row + (8 if layout is LEGACY else 0)
        pointer = reader.read(handler_field)
        if pointer is None or pointer['level'] != collection_level:
            raise kc.MachOError(f'{symbol["name"]}[{selector}]: unresolved handler fixup')
        address = collection_base + pointer['target']
        handler = text_symbols.get(address)
        if not handler:
            raise kc.MachOError(f'{symbol["name"]}[{selector}]: no IOAccelerator handler at {address:#x}')
        if layout is LEGACY:
            target, _, adjustment, flags, count0, count1 = fields
            args = dict(target_word=target, this_adjustment=adjustment, flags=flags,
                        count0=count0, count1=count1)
        else:
            _, scalar_in, struct_in, scalar_out, struct_out = fields
            args = dict(scalar_input_count=scalar_in, structure_input_size=struct_in,
                        scalar_output_count=scalar_out, structure_output_size=struct_out)
        rows.append(dict(selector=selector, handler_address=hex(address), handler=handler, **args))
    return rows


def decode(buf, collection_level):
    top, records = kc.load_images(buf)
    record = next((item for item in records if item['id'] == ENTRY and item['image']), None)
    if record is None or record['base_kind'] != 'collection' or record['base'] != 0:
        raise kc.MachOError('IOAcceleratorFamily2 is missing or has unsupported file offsets')
    image = record['image']
    symbols = kc.read_symbols(buf, record, [(image['segments'], 0)], False, False)
    span = kc.span_finder(symbols, image['sections'])
    by_name = {symbol['name']: symbol for symbol in symbols if symbol['section'] == '__DATA,__const'}
    text = {symbol['value']: symbol['name'] for symbol in symbols if symbol['section'] == '__TEXT,__text'}
    reader = kc.PointerReader(buf, image, [record], header_fileoff=record['fileoff'])
    if reader.mode != 'chained' or set(reader.formats) != {11}:
        raise kc.MachOError('expected entry-local x86-64 kernel-cache chained fixups')

    tables = {}
    for name, mangled, layout in TABLES:
        symbol = by_name.get(mangled)
        extent = span(symbol) if symbol else None
        if not extent:
            raise kc.MachOError('missing method table: ' + mangled)
        rows = read_table(buf, record, symbol, extent, layout, reader, kc.header_vmaddr(top),
                          collection_level, text)
        tables[name] = dict(address=hex(symbol['value']), stride=layout.size, selectors=rows)
    names = list(dict.fromkeys(row['handler'] for table in tables.values()
                               for row in table['selectors'] if row['handler']))
    demangled = kc.demangle(names, kc.find_cxxfilt(None))
    for table in tables.values():
        for row in table['selectors']:
            if row['handler']:
                row['handler'] = demangled.get(row['handler'], row['handler'])
    return {'entry': ENTRY, 'collection_level': collection_level, 'fixup_notes': reader.notes,
            'tables': tables}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('collection', help='path to SystemKernelExtensions.kc')
    parser.add_argument('--collection-level', type=int, default=1, choices=range(4))
    args = parser.parse_args()
    try:
        with open(args.collection, 'rb') as file, mmap.mmap(file.fileno(), 0, access=mmap.ACCESS_READ) as buf:
            report = decode(buf, args.collection_level)
        print(json.dumps(report, indent=2))
    except (kc.MachOError, OSError, ValueError) as exc:
        parser.exit(1, f'{exc}\n')


if __name__ == '__main__':
    main()
