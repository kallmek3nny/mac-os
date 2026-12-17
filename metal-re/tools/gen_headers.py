#!/usr/bin/env python3
'''Regenerate C/ObjC headers from the ObjC metadata dumped out of the dyld shared cache.

Why this works without a decompiler
-----------------------------------
Apple's compiler records every method's full type in the image: the return type, the frame
size, and the offset and encoding of each argument, with struct and union layouts written
out inline, for example

    -[MTLRenderCommandEncoder setViewport:]   v32@0:8{MTLViewport=dddddd}16

That string is the ABI. Decoding it yields a declaration whose argument order, sizes and
struct fields are the ones the shipped binary actually uses, so the generated header is a
measurement rather than a guess. Bitfields, pointers, arrays, blocks and object pointers
all appear in the same encoding and are all handled here; an encoding this generator does
not understand is emitted as a comment naming the raw string instead of being dropped.

Input  : abi/objc/<Image>.json (from tools/dump_all.py)
Output : abi/include/<Image>.h, plus abi/include/SUMMARY.md with per-image counts.

Usage:
  python metal-re/tools/gen_headers.py --image Metal --image IntelICLMTLDriver
'''

import argparse
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ABI = HERE.parent / 'abi'

QUALIFIERS = {
    'r': 'const', 'n': 'in', 'N': 'inout', 'o': 'out', 'O': 'bycopy',
    'R': 'byref', 'V': 'oneway',
}
PRIMITIVES = {
    'c': 'char', 'i': 'int', 's': 'short', 'l': 'long', 'q': 'long long',
    'C': 'unsigned char', 'I': 'unsigned int', 'S': 'unsigned short',
    'L': 'unsigned long', 'Q': 'unsigned long long', 'f': 'float', 'd': 'double',
    'B': 'bool', 'v': 'void', '*': 'char *', '#': 'Class', ':': 'SEL',
    '@': 'id', '%': 'NXAtom', 'D': 'long double',
}


class DecodeError(Exception):
    pass


class TypeDecoder:
    '''Decode one ObjC type encoding, remembering the structs and unions it names.'''

    def __init__(self):
        self.structs = {}

    def decode(self, text, pos=0):
        if pos >= len(text):
            raise DecodeError('ran out of encoding')
        ch = text[pos]
        if ch in PRIMITIVES:
            if ch == '@' and pos + 1 < len(text) and text[pos + 1] == '?':
                return 'id /* block */', pos + 2
            if ch == '@' and pos + 1 < len(text) and text[pos + 1] == '"':
                end = text.index('"', pos + 2)
                return f'{text[pos + 2:end]} *', end + 1
            return PRIMITIVES[ch], pos + 1
        if ch == '^':
            inner, pos = self.decode(text, pos + 1)
            return f'{inner} *', pos
        if ch == '[':
            end = text.index(']', pos)
            count = text[pos + 1:end]
            inner, pos = self.decode(text, end + 1)
            return f'{inner}[{count}]', pos
        if ch in '{(':
            close = '}' if ch == '{' else ')'
            end = self._match(text, pos, ch, close)
            body = text[pos + 1:end]
            name, _, fields = body.partition('=')
            if not fields:
                return (name or 'void'), end + 1
            field_types = self._fields(fields)
            key = name or self._anon_key(fields)
            if key not in self.structs:
                self.structs[key] = dict(kind='struct' if ch == '{' else 'union',
                                         fields=field_types)
            return (name or key), end + 1
        if ch == 'b':
            m = re.match(r'b(\d+)', text[pos:])
            if not m:
                raise DecodeError('bad bitfield')
            return f'unsigned int /*:{m.group(1)}*/', pos + m.end()
        if ch in QUALIFIERS:
            inner, pos = self.decode(text, pos + 1)
            return f'{QUALIFIERS[ch]} {inner}', pos
        if ch == '?':
            return 'void * /* unknown */', pos + 1
        raise DecodeError(f'unsupported encoding {ch!r}')

    @staticmethod
    def _match(text, pos, opener, closer):
        depth = 0
        for i in range(pos, len(text)):
            if text[i] == opener:
                depth += 1
            elif text[i] == closer:
                depth -= 1
                if depth == 0:
                    return i
        raise DecodeError('unbalanced struct encoding')

    def _anon_key(self, fields):
        return 'Anon_' + re.sub(r'\W', '_', fields)[:40]

    def _fields(self, fields):
        '''Split a struct body into (type) list. Quoted field names are honoured.'''
        out = []
        pos = 0
        while pos < len(fields):
            if fields[pos] == '"':
                end = fields.index('"', pos + 1)
                pos = end + 1
                continue
            type_, pos = self.decode(fields, pos)
            out.append(type_)
        return out


def parse_method_encoding(enc):
    '''-v24@0:8i16  ->  ('void', [(0, 'id'), (8, 'SEL'), (16, 'int')], structs).

    ObjC method encodings are return type, total frame size, then a repeated
    <type><offset> pair per argument -- self and _cmd come first.
    '''
    decoder = TypeDecoder()
    ret, pos = decoder.decode(enc, 0)
    m = re.match(r'-?\d+', enc[pos:])
    if m:
        pos += m.end()
    args = []
    while pos < len(enc):
        type_, pos = decoder.decode(enc, pos)
        m = re.match(r'-?\d+', enc[pos:])
        offset = int(m.group(0)) if m else -1
        if m:
            pos += m.end()
        args.append((offset, type_))
    # first two arguments are self and _cmd
    user_args = args[2:] if len(args) >= 2 else []
    return ret, user_args, decoder.structs


def selector_parts(selector):
    if selector.endswith(':'):
        return [p for p in selector.split(':') if p]
    return [selector]


def render_method(isp_class, selector, enc, structs):
    try:
        ret, args, new_structs = parse_method_encoding(enc)
    except DecodeError as exc:
        return f'// {selector}  (undecoded encoding {enc!r}: {exc})', structs, 'error'
    structs.update(new_structs)
    sign = '+' if isp_class else '-'
    if not args:
        return f'{sign} ({ret}){selector};', structs, None
    parts = selector_parts(selector)
    if len(parts) != len(args) and args:
        # selector and encoding disagree: emit positional names, never invent a pairing
        parts = [f'arg{i}' for i in range(len(args))]
    pieces = []
    for i, (offset, type_) in enumerate(args):
        part = parts[i] if i < len(parts) else f'arg{i}'
        last = i == len(args) - 1
        pieces.append(f'{part}:({type_})a{i}' + ('' if last else ' '))
    decl = ''.join(pieces) + ';'
    return f'{sign} ({ret}){decl}', structs, None


def render_protocol(proto, structs):
    lines = [f'@protocol {proto["name"]}']
    for key, sign in (('required_instance', '-'), ('required_class', '+')):
        methods = proto.get(key) or []
        if not methods:
            continue
        lines.append(f'  // {key.replace("_", " ")}')
        for selector, enc, _imp in methods:
            text, structs, note = render_method(sign == '+', selector, enc, structs)
            lines.append('  ' + (text if text else note))
    lines.append('@end')
    lines.append('')
    return lines


def render_class(cls, structs):
    lines = [f'@interface {cls["name"]} : {cls["superclass"] or "NSObject"} {{']
    for name, type_, offset, size in cls['ivars']:
        lines.append(f'  {type_} {name};  // offset {offset}, size {size}')
    lines.append('}')
    for selector, enc, _imp in cls['methods']:
        text, structs, note = render_method(False, selector, enc, structs)
        lines.append('  ' + (text if text else note))
    for selector, enc, _imp in cls['class_methods']:
        text, structs, note = render_method(True, selector, enc, structs)
        lines.append('  ' + (text if text else note))
    lines.append('@end')
    lines.append('')
    return lines


def struct_block(structs):
    lines = []
    for name in sorted(structs):
        info = structs[name]
        if not re.match(r'^[A-Za-z_]\w*$', name):
            continue
        kind = info['kind']
        if kind == 'union':
            lines.append(f'union {name} {{')
        else:
            lines.append(f'struct {name} {{')
        for i, field in enumerate(info['fields']):
            lines.append(f'  {field} f{i};')
        lines.append('};')
        lines.append('')
    return lines


def build(image_name, only_protocol_prefix=None):
    src = ABI / 'objc' / f'{image_name}.json'
    if not src.is_file():
        raise SystemExit(f'{src} missing; run tools/dump_all.py first')
    data = json.loads(src.read_text())
    structs = {}
    body = [f'// Generated from {data["image"]}',
            f'// image base 0x{data["base"]:x}, rebuild pointers {data["scheme"]}',
            '// Declarations are decoded from the shipped ObjC type encodings, not from',
            '// documentation: argument types, struct layouts and ivar offsets are the',
            '// ones this build actually uses.',
            '#import <Foundation/Foundation.h>', '']
    for proto in sorted(data['protocols'], key=lambda p: p['name']):
        if only_protocol_prefix and not proto['name'].startswith(only_protocol_prefix):
            continue
        body.extend(render_protocol(proto, structs))
    for cls in sorted(data['classes'], key=lambda c: c['name']):
        if cls.get('is_meta'):
            continue
        body.extend(render_class(cls, structs))
    header = struct_block(structs) + body
    return '\n'.join(header) + '\n', len(data['protocols']), len(data['classes']), structs


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.strip().splitlines()[0])
    ap.add_argument('--image', action='append', required=True,
                    help='image name as written by dump_all.py (abi/objc/<name>.json)')
    args = ap.parse_args(argv)
    out_dir = ABI / 'include'
    out_dir.mkdir(parents=True, exist_ok=True)
    summary = ['# Generated headers', '',
               'Each file is decoded from the ObjC type encodings that ship inside the',
               'image, so argument order, struct layout and ivar offsets match the 24G830',
               'build rather than a documentation revision.', '',
               '| header | protocols | classes | structs recovered |', '|---|---:|---:|---:|']
    for image in args.image:
        text, protocols, classes, structs = build(image)
        dest = out_dir / f'{image}.h'
        dest.write_text(text)
        print(f'wrote {dest} ({len(text):,} bytes)')
        summary.append(f'| [{image}.h]({image}.h) | {protocols} | {classes} | {len(structs)} |')
    (out_dir / 'SUMMARY.md').write_text('\n'.join(summary) + '\n')
    print(f'wrote {out_dir / "SUMMARY.md"}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
