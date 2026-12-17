#!/usr/bin/env python3
'''Recover named C structs from ObjC ivar type encodings (field names and bitfields included).

Why this is worth doing
-----------------------
Objective-C type encodings can carry the *names* of struct fields and the *widths* of
bitfields, because the compiler has to describe the layout for the runtime:

    {IntelMtlDeviceSettingsRec=""(?=""{?="ExFtrMPSPluginEnable"b1"ExFtrFastFillBufferEnable"b1"...
    {SGfx3dStateBlendStatePointers="DWordLength"b8"Reserved_8"b8...

That is a driver's internal hardware-state layout written out field by field, and for the Intel
iGPU it is the closest thing that exists to a public description of the Gen12 pipeline state
commands: the encodings name the dwords, their bitfields and their nesting.

This tool walks every ivar of every class in a dumped image, parses each encoding that is a
struct or union (recursively, with names and bitfield widths), and emits C declarations plus a
recursively-expanded .h. Anonymous bitfield runs reuse the previous field's base type, which is
how the encoding means them.

Usage:
  python metal-re/tools/gen_structs.py --image IntelICLMTLDriver --min-size 256 \
      --out abi/include/IntelICLStateStructures.h --md abi/intel-icl-state-structures.md
'''

import argparse
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ABI = HERE.parent / 'abi'

PRIMITIVES = {
    'c': 'char', 'i': 'int', 's': 'short', 'l': 'long', 'q': 'long long',
    'C': 'unsigned char', 'I': 'unsigned int', 'S': 'unsigned short',
    'L': 'unsigned long', 'Q': 'unsigned long long', 'f': 'float', 'd': 'double',
    'B': 'bool', 'v': 'void', '*': 'char *', '#': 'Class', ':': 'SEL', '@': 'id',
}


class EncodingError(Exception):
    pass


class Field:
    __slots__ = ('name', 'type', 'bits', 'kind', 'members')

    def __init__(self, name, type_, bits=None, kind='scalar', members=None):
        self.name = name
        self.type = type_
        self.bits = bits
        self.kind = kind
        self.members = members or []

    def render(self, indent):
        pad = '  ' * indent
        if self.kind in ('struct', 'union'):
            keyword = 'struct' if self.kind == 'struct' else 'union'
            head = f'{pad}{keyword} {self.type} {{'
            if self.name:
                head = f'{pad}{keyword} {self.type} {{  /* {self.name} */'
            lines = [head]
            for member in self.members:
                lines.extend(member.render(indent + 1))
            lines.append(f'{pad}}};')
            return lines
        if self.bits is not None:
            return [f'{pad}{self.type} {self.name} : {self.bits};']
        return [f'{pad}{self.type} {self.name};']


class StructParser:
    '''Parse one {...} or (...) encoding into a named tree of Fields.'''

    def __init__(self, text):
        self.text = text
        self.pos = 0
        self.named = {}

    def parse(self):
        kind, name, members = self.parse_compound()
        return name, kind, members

    def parse_compound(self):
        opener = self.text[self.pos]
        if opener not in '{(':
            raise EncodingError(f'expected struct at {self.pos}')
        closer = '}' if opener == '{' else ')'
        self.pos += 1
        # optional name up to '='
        name_chars = []
        while self.pos < len(self.text) and self.text[self.pos] not in '=})':
            name_chars.append(self.text[self.pos])
            self.pos += 1
        name = ''.join(name_chars).strip()
        members = []
        if self.pos < len(self.text) and self.text[self.pos] == '=':
            self.pos += 1
            members = self.parse_members(closer)
        # consume the closer
        if self.pos < len(self.text) and self.text[self.pos] == closer:
            self.pos += 1
        return ('struct' if opener == '{' else 'union'), name, members


    def _match_array(self):
        """Return the index of the ']' that closes the '[' at self.pos, honouring nesting."""
        depth = 0
        i = self.pos
        while i < len(self.text):
            ch = self.text[i]
            if ch in '[{(':
                depth += 1
            elif ch in ']})':
                depth -= 1
                if depth == 0:
                    return i
            i += 1
        raise EncodingError('unbalanced array')

    def parse_members(self, closer):
        members = []
        last_bitfield_type = None
        while self.pos < len(self.text) and self.text[self.pos] != closer:
            name = None
            if self.text[self.pos] == '"':
                end = self.text.index('"', self.pos + 1)
                name = self.text[self.pos + 1:end]
                self.pos = end + 1
            if self.pos >= len(self.text):
                break
            ch = self.text[self.pos]
            if ch in '{(':
                kind, sub_name, sub_members = self.parse_compound()
                display = sub_name or (name if name else f'anon{len(members)}')
                members.append(Field(name or '', display, kind=kind,
                                     members=sub_members))
                if sub_name:
                    self.named.setdefault(sub_name, (kind, sub_members))
                continue
            if ch == '[':
                end = self._match_array()
                count = self.text[self.pos + 1:end]
                # the element type may itself be compound; take everything inside the brackets
                inner_parser = StructParser(self.text[self.pos + 1:end])
                try:
                    inner, _ = inner_parser.parse_type_inline()
                except EncodingError:
                    inner = 'void *'
                for nested_name, (nk, nm) in inner_parser.named.items():
                    self.named.setdefault(nested_name, (nk, nm))
                self.pos = end + 1
                members.append(Field(name or f'f{len(members)}', f'{inner}[{count}]'))
                continue
            if ch in '^@':
                base, saved = self.parse_type_inline()
                type_ = f'{base} *' if ch == '^' else base
                members.append(Field(name or f'f{len(members)}', type_))
                continue
            if ch == 'b':
                m = re.match(r'b(\d+)', self.text[self.pos:])
                if not m:
                    raise EncodingError(f'bad bitfield at {self.pos}')
                bits = int(m.group(1))
                self.pos += m.end()
                base = last_bitfield_type or 'unsigned int'
                last_bitfield_type = base
                members.append(Field(name or f'f{len(members)}', base, bits=bits))
                continue
            if ch == '?':
                self.pos += 1
                members.append(Field(name or f'f{len(members)}', 'void *'))
                last_bitfield_type = None
                continue
            try:
                base, _ = self.parse_type_inline()
            except EncodingError:
                # An encoding this parser does not model is skipped byte by byte rather than
                # discarding the whole structure: a partial layout is still evidence.
                self.pos += 1
                continue
            last_bitfield_type = None
            members.append(Field(name or f'f{len(members)}', base))
        return members

    def parse_type_inline(self):
        '''Parse a single type; returns (C type, consumed). Handles pointers, blocks,
        object types, arrays, bitfields and the const/in/out qualifiers, because a nested
        member can be any of them and the encodings mix them freely.'''
        start = self.pos
        ch = self.text[self.pos]
        if ch in 'rnNoORV':
            self.pos += 1
            inner, _ = self.parse_type_inline()
            return inner, self.pos - start
        if ch == '^':
            self.pos += 1
            inner, _ = self.parse_type_inline()
            return f'{inner} *', self.pos - start
        if ch == '@':
            if self.text[self.pos:self.pos + 2] == '@?':
                self.pos += 2
                return 'void (^)(void)', self.pos - start
            if self.text[self.pos + 1:self.pos + 2] == '"':
                end = self.text.index('"', self.pos + 2)
                self.pos = end + 1
                return f'{self.text[start + 2:end]} *', self.pos - start
            self.pos += 1
            return 'id', self.pos - start
        if ch == '[':
            end = self._match_array()
            body = self.text[self.pos + 1:end]
            self.pos = end + 1
            inner_parser = StructParser(body)
            try:
                inner, _ = inner_parser.parse_type_inline()
            except EncodingError:
                inner = 'void *'
            for nested_name, (nk, nm) in inner_parser.named.items():
                self.named.setdefault(nested_name, (nk, nm))
            count = body.split('{')[0].split('(')[0] or '?'
            return f'{inner}[{count}]', self.pos - start
        if ch == 'b':
            m = re.match(r'b(\d+)', self.text[self.pos:])
            if not m:
                raise EncodingError(f'bad bitfield at {self.pos}')
            self.pos += m.end()
            return 'unsigned int', self.pos - start
        if ch in PRIMITIVES:
            self.pos += 1
            return PRIMITIVES[ch], self.pos - start
        if ch in '{(':
            kind, sub_name, sub_members = self.parse_compound()
            display = sub_name or f'anon{len(self.named)}'
            if sub_name and sub_name not in self.named:
                self.named[sub_name] = (kind, sub_members)
            return display, self.pos - start
        # Unknown byte (a stray terminator, an encoding feature this parser does not model):
        # consume it and describe it honestly rather than losing the whole structure.
        self.pos += 1
        return f'void * /* unparsed {ch!r} */', 1


def collect(image, min_size):
    path = ABI / 'objc' / f'{image}.json'
    if not path.is_file():
        raise SystemExit(f'{path} missing; run tools/dump_all.py first')
    data = json.loads(path.read_text())
    structs = {}
    for cls in data['classes']:
        for name, enc, offset, size in cls['ivars']:
            if not enc.startswith('{'):
                continue
            if size is not None and size < min_size:
                continue
            try:
                parser = StructParser(enc)
                type_name, kind, members = parser.parse()
            except (EncodingError, ValueError, IndexError) as exc:
                print(f'  skip {cls["name"]}.{name}: {exc}', file=sys.stderr)
                continue
            if not type_name:
                continue
            for nested_name, (nested_kind, nested_members) in parser.named.items():
                structs.setdefault(nested_name, (nested_kind, nested_members, None))
            structs.setdefault(type_name, (kind, members,
                                           (cls['name'], name, offset, size)))
    return structs, data


def render_header(structs, image):
    out = [f'// Recovered from {image} (macOS 15.7.9, 24G830)',
           '// Every field name, bitfield width, nesting and order below comes from the',
           '// ObjC type encoding the shipped binary carries for its own ivars. Offsets are',
           '// not computed here: field order and padding follow the encoding as written.',
           '#pragma once', '#include <stdint.h>', '']
    emitted = set()

    def emit(name, kind, members):
        if name in emitted:
            return
        emitted.add(name)
        keyword = 'struct' if kind == 'struct' else 'union'
        out.append(f'{keyword} {name} {{')
        for field in members:
            if field.kind in ('struct', 'union') and field.type not in PRIMITIVES:
                emit(field.type, field.kind, field.members)
                suffix = f' {field.name};' if field.name else ';'
                out.append(f'  {field.kind} {field.type}{suffix}')
            else:
                for line in field.render(1):
                    out.append(line)
        out.append('};')
        out.append('')

    for name in sorted(structs):
        kind, members, origin = structs[name]
        if origin:
            out.append(f'// {name}: from -[{origin[0]} {origin[1]}] '
                       f'(offset {origin[2]}, size {origin[3]})')
        emit(name, kind, members)
    return '\n'.join(out) + '\n'


def render_markdown(structs, image, min_size):
    lines = [f'# Named structures recovered from {image}', '',
             f'Only ivars of {min_size} bytes or more are included; field names and bitfield',
             'widths are the encoding\'s own.', '',
             '| struct | kind | fields | from |', '|---|---|---:|---|']
    for name in sorted(structs):
        kind, members, origin = structs[name]
        src = f'`-[{origin[0]} {origin[1]}]` size {origin[3]}' if origin else 'nested'
        lines.append(f'| `{name}` | {kind} | {len(members)} | {src} |')
    return '\n'.join(lines) + '\n'


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.strip().splitlines()[0])
    ap.add_argument('--image', required=True)
    ap.add_argument('--min-size', type=int, default=256)
    ap.add_argument('--out', type=Path)
    ap.add_argument('--md', type=Path)
    args = ap.parse_args(argv)
    structs, data = collect(args.image, args.min_size)
    print(f'{len(structs)} named structures from {args.image}')
    header = render_header(structs, args.image)
    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(header)
        print(f'wrote {args.out} ({args.out.stat().st_size:,} bytes)')
    if args.md:
        args.md.parent.mkdir(parents=True, exist_ok=True)
        args.md.write_text(render_markdown(structs, args.image, args.min_size))
        print(f'wrote {args.md}')
    if not args.out and not args.md:
        print(header[:4000])
    return 0


if __name__ == '__main__':
    sys.exit(main())
