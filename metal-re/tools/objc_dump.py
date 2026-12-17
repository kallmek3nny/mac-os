#!/usr/bin/env python3
'''Dump the Objective-C ABI of one image out of a dyld shared cache.

Why this exists
---------------
Reconstructing the Metal ABI does not need a disassembler for most of it. An
Objective-C image carries its own interface: every class, its superclass, its
instance size and ivar offsets, every method with its full type encoding
(arguments, struct layouts, return types), every protocol with its required and
optional methods, and every category. That is the ABI a driver communicates over
and the ABI an app is compiled against, and it is *data*, not code.

So: dump it, exactly, and keep the raw values. Method type encodings give the
argument layout (`v32@0:8@16Q24` means a 32-byte frame, self at 0, _cmd at 8,
object at 16, uint64 at 24), which is enough to regenerate API headers that
match Apple's ABI field for field rather than approximately.

Layouts used (objc4, 64-bit)
  class_t        isa@0 superclass@8 cache@16(16B) bits@32          (40 B)
  class_ro_t     flags@0 instanceStart@4 instanceSize@8 reserved@12
                 ivarLayout@16 name@24 baseMethods@32 baseProtocols@40
                 ivars@48 weakIvarLayout@56 baseProperties@64       (72 B)
  method_list_t  entsizeAndFlags@0 count@4, entries after; bit 31 of the
                 entsize word set => relative ("small") method_t of three int32s
  protocol_t     isa@0 mangledName@8 protocols@16 instanceMethods@24
                 classMethods@32 optInstance@40 optClass@48
                 instanceProperties@56 size@64 flags@68
                 extendedMethodTypes@72 demangledName@80 classProperties@88

Everything is validated rather than trusted: a decoded name must be printable
and non-empty, a method list is rejected when its own entry size does not match
the layout the flags imply, and the run prints how many classes/methods failed to
decode so a silent 60% success rate cannot read as a complete dump.

Usage:
  python metal-re/tools/objc_dump.py --image Metal.framework/Versions/A/Metal --classes
  python metal-re/tools/objc_dump.py --image AppleIntelICLGraphicsMTLDriver --json out.json
  python metal-re/tools/objc_dump.py --image Metal --protocols --protocol MTLDeviceSPI
'''

import argparse
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import dyldcache as dc  # noqa: E402

CLASS_SIZE = 40
RO_SIZE = 72
PROTOCOL_SIZE = 96

RO_META = 0x1
RO_ROOT = 0x2

PROPERTY_READONLY = 0x4


class DumpError(Exception):
    pass


def _printable(text):
    return isinstance(text, str) and bool(text) and all(32 <= ord(ch) < 127 for ch in text)


class ObjCDumper:
    def __init__(self, image):
        self.image = image
        self.cache = image.cache
        self.scheme = image.cache.scheme()
        self.selector_base = image.cache.relative_selector_base()
        self.stats = dict(classes=0, class_fail=0, methods=0, method_fail=0,
                          protocols=0, protocol_fail=0, ivars=0, ivar_fail=0,
                          properties=0, categories=0, selrefs=0)

    # -- primitives --------------------------------------------------------
    def u32(self, addr):
        return struct.unpack('<I', self.cache.read(addr, 4))[0]

    def i32(self, addr):
        return struct.unpack('<i', self.cache.read(addr, 4))[0]

    def u64(self, addr):
        return struct.unpack('<Q', self.cache.read(addr, 8))[0]

    def ptr(self, addr):
        return self.image.pointer_at(addr)

    def class_ro(self, addr):
        slot = addr + 32
        raw = self.u64(slot)
        return self.cache.decode_at(slot, raw, clear_low=7)

    def string_at_ptr_slot(self, addr, depth=1):
        '''Follow one pointer slot (or a relative selref slot) to a C string.'''
        target = self.ptr(addr)
        if target is None or self.cache.mapping_for(target) is None:
            return None
        return self.cache.cstring(target, 512)

    # -- method lists ------------------------------------------------------
    def method_list(self, list_addr):
        '''[(selector, type_encoding, imp)] for one method_list_t, or ([], reason).

        The encoding is objc4's, as lldb implements it in
        AppleObjCClassDescriptorV2::method_t::Read (verified against this cache):
            bit 31 (0x80000000)  small/relative list, 12-byte entries
            bit 30 (0x40000000)  selector offsets are relative to the shared
                                 selector-string base, NOT to the entry
            bit 29 (0x20000000)  type offsets are relative to that same base
        Without bit 30 the small form's selector offset is relative to the entry and
        points at a selref cell, which must be dereferenced once more.
        '''
        if list_addr is None:
            return [], 'null'
        try:
            header = self.u32(list_addr)
            count = self.u32(list_addr + 4)
        except dc.CacheError:
            return [], 'unreadable header'
        if count > 20000:
            return [], f'implausible count {count}'
        small = bool(header & 0x80000000)
        direct_selector = bool(header & 0x40000000)
        relative_types = bool(header & 0x20000000)
        entsize = header & 0x0000FFFC
        out = []
        bad = 0
        entry = list_addr + 8
        if small:
            if entsize != 12:
                return [], f'small list with entsize {entsize}'
            for i in range(count):
                base = entry + i * 12
                try:
                    name_delta = self.i32(base)
                    types_delta = self.i32(base + 4)
                    imp_delta = self.i32(base + 8)
                except dc.CacheError:
                    bad += 1
                    continue
                name = self._selector_name(base, name_delta, direct_selector)
                if relative_types and self.selector_base:
                    types = self._cstring_at(self.selector_base + types_delta)
                else:
                    types = self._cstring_at(base + 4 + types_delta)
                imp = base + 8 + imp_delta if imp_delta else None
                if not _printable(name) or not _printable(types):
                    bad += 1
                    continue
                out.append((name, types, imp))
        else:
            if entsize == 0:
                entsize = 24
            if entsize < 16 or entsize > 64:
                return [], f'absolute list with entsize {entsize}'
            for i in range(count):
                base = entry + i * entsize
                try:
                    name = self.string_at_ptr_slot(base)
                    types_addr = self.ptr(base + 8)
                    types = self.cache.cstring(types_addr, 512) if types_addr else None
                    imp = self.ptr(base + 16)
                except dc.CacheError:
                    bad += 1
                    continue
                if name is None or types is None:
                    bad += 1
                    continue
                out.append((name, types, imp))
        self.stats['methods'] += len(out)
        self.stats['method_fail'] += bad
        reason = f'{bad} unreachable entries' if bad else ''
        return out, reason

    def _selector_name(self, field_addr, delta, direct_selector):
        '''Selector for one small-method-list entry, following the two documented forms.'''
        if direct_selector and self.selector_base:
            return self._cstring_at(self.selector_base + delta)
        target = field_addr + delta
        try:
            indirect = self.string_at_ptr_slot(target)
            if _printable(indirect):
                return indirect
        except dc.CacheError:
            pass
        direct = self._cstring_at(target)
        return direct if _printable(direct) else None

    def _relative_name(self, field_addr, delta):
        '''Relative method entry name: an offset to a selref slot, or straight to a string.'''
        target = field_addr + delta
        if self.cache.mapping_for(target) is None:
            return None
        first = self.cache.read(target, 8)
        as_string = self.cache.cstring(target, 256)
        if _printable(as_string):
            return as_string
        # otherwise treat it as a selref slot holding a pointer to the name
        try:
            return self.string_at_ptr_slot(target)
        except dc.CacheError:
            return None

    def _cstring_at(self, addr):
        if addr is None or self.cache.mapping_for(addr) is None:
            return None
        text = self.cache.cstring(addr, 512)
        return text if text else None

    # -- protocol lists ----------------------------------------------------
    def protocol_list(self, addr):
        if addr is None:
            return []
        try:
            count = self.u64(addr)
        except dc.CacheError:
            return []
        if count > 512:
            return []
        out = []
        for i in range(count):
            target = self.ptr(addr + 8 + i * 8)
            if target is not None:
                out.append(target)
        return out

    def protocol(self, addr):
        '''(name, required_instance, required_class, optional_instance, optional_class, props)'''
        try:
            mangled = self.ptr(addr + 8)
            name = self.cache.cstring(mangled, 256) if mangled else ''
            if not _printable(name):
                demangled = self.ptr(addr + 80)
                name = self.cache.cstring(demangled, 256) if demangled else name
            parts = dict(
                protocols=self.protocol_list(self.ptr(addr + 16)),
                required_instance=self.method_list(self.ptr(addr + 24))[0],
                required_class=self.method_list(self.ptr(addr + 32))[0],
                optional_instance=self.method_list(self.ptr(addr + 40))[0],
                optional_class=self.method_list(self.ptr(addr + 48))[0],
            )
            try:
                props = self.property_list(self.ptr(addr + 56))[0]
            except dc.CacheError:
                props = []
            parts['properties'] = props
            return name, parts
        except dc.CacheError:
            self.stats['protocol_fail'] += 1
            return None, None

    # -- properties and ivars ---------------------------------------------
    def property_list(self, addr):
        if addr is None:
            return [], ''
        try:
            entsize = self.u32(addr)
            count = self.u32(addr + 4)
        except dc.CacheError:
            return [], 'unreadable'
        if count > 4096:
            return [], f'implausible count {count}'
        plain = entsize & 0xFFFF
        if plain < 16:
            plain = 16
        out = []
        for i in range(count):
            base = addr + 8 + i * plain
            try:
                name = self.string_at_ptr_slot(base)
                attrs = self.string_at_ptr_slot(base + 8)
            except dc.CacheError:
                continue
            if name is None:
                continue
            out.append((name, attrs or ''))
        self.stats['properties'] += len(out)
        return out, ''

    def ivar_list(self, addr):
        '''[(name, type, offset, size)] with the layout inferred from entsize.'''
        if addr is None:
            return [], ''
        try:
            entsize = self.u32(addr)
            count = self.u32(addr + 4)
        except dc.CacheError:
            return [], 'unreadable'
        if count > 4096:
            return [], f'implausible count {count}'
        plain = entsize & 0xFFFF
        out = []
        bad = 0
        # Two known layouts: absolute 64-bit (offset_ptr, name, type, align, size = 32)
        # and the relative form objc uses in optimized caches (three int32 offsets + u32 size).
        if plain in (32, 0):
            for i in range(count):
                base = addr + 8 + i * (plain or 32)
                try:
                    offset_ptr = self.ptr(base)
                    name = self.string_at_ptr_slot(base + 8)
                    type_ = self.string_at_ptr_slot(base + 16)
                    size = self.u32(base + 28)
                    offset = self.u32(offset_ptr) if offset_ptr else None
                except dc.CacheError:
                    bad += 1
                    continue
                if name is None:
                    bad += 1
                    continue
                out.append((name, type_ or '', offset, size))
        else:
            for i in range(count):
                base = addr + 8 + i * plain
                try:
                    name = self._relative_name(base, self.i32(base))
                    type_ = self._cstring_at(base + 4 + self.i32(base + 4))
                    offset = self.u32(base + 8)
                    size = self.u32(base + 12)
                except dc.CacheError:
                    bad += 1
                    continue
                if name is None:
                    bad += 1
                    continue
                out.append((name, type_ or '', offset, size))
        self.stats['ivars'] += len(out)
        self.stats['ivar_fail'] += bad
        return out, (f'{bad} undecodable' if bad else '')

    # -- classes -----------------------------------------------------------
    def class_at(self, cls_addr):
        '''Decode one class_t. Returns a dict, or None when the pointer was not a class.'''
        try:
            superclass = self.ptr(cls_addr + 8)
            ro = self.class_ro(cls_addr)
        except dc.CacheError:
            return None
        if ro is None or self.cache.mapping_for(ro) is None:
            return None
        name_ptr = self.ptr(ro + 24)
        if name_ptr is None:
            return None
        name = self.cache.cstring(name_ptr, 256)
        if not _printable(name):
            return None
        cls = dict(name=name, address=cls_addr, ro=ro,
                   superclass_addr=superclass, superclass=None,
                   flags=self.u32(ro), instance_start=self.u32(ro + 4),
                   instance_size=self.u32(ro + 8), methods=[], class_methods=[],
                   protocols=[], ivars=[], properties=[])
        self.stats['classes'] += 1
        cls['methods'], _ = self.method_list(self.ptr(ro + 32))
        cls['protocols'] = self.protocol_list(self.ptr(ro + 40))
        cls['ivars'], _ = self.ivar_list(self.ptr(ro + 48))
        cls['properties'], _ = self.property_list(self.ptr(ro + 64))
        if superclass is not None and self.cache.mapping_for(superclass) is not None:
            super_ro = self.class_ro(superclass)
            if super_ro:
                super_name_ptr = self.ptr(super_ro + 24)
                if super_name_ptr:
                    super_name = self.cache.cstring(super_name_ptr, 256)
                    cls['superclass'] = super_name if _printable(super_name) else None
        elif hasattr(self.image, 'bound_symbol'):
            prefix = '_OBJC_CLASS_$_'
            symbol = self.image.bound_symbol(cls_addr + 8)
            if symbol.startswith(prefix):
                cls['superclass'] = symbol.removeprefix(prefix)
        if cls['flags'] & RO_META:
            # A metaclass reached from __objc_classlist: its methods are the class methods.
            cls['is_meta'] = True
        # The metaclass holds the class methods; find it through the class's own isa.
        isa = self.ptr(cls_addr)
        if isa is not None and self.cache.mapping_for(isa) is not None and isa != cls_addr:
            isa_ro = self.class_ro(isa)
            if isa_ro and self.cache.mapping_for(isa_ro):
                isa_name_ptr = self.ptr(isa_ro + 24)
                isa_name = self.cache.cstring(isa_name_ptr, 256) if isa_name_ptr else ''
                if _printable(isa_name):
                    cls['class_methods'], _ = self.method_list(self.ptr(isa_ro + 32))
                    cls['metaclass'] = isa_name
        return cls

    def all_classes(self):
        sect = self.image.section('__objc_classlist')
        out = []
        if sect is None:
            return out
        for index in range(sect.size // 8):
            try:
                target = self.ptr(sect.addr + index * 8)
                cls = self.class_at(target) if target else None
            except dc.CacheError:
                cls = None
            if cls is None:
                self.stats['class_fail'] += 1
            else:
                out.append(cls)
        return out

    def all_protocols(self):
        sect = self.image.section('__objc_protolist')
        out = []
        if sect is None:
            return out
        for _slot, target in self.image.pointer_table(sect):
            name, parts = self.protocol(target)
            if name:
                self.stats['protocols'] += 1
                out.append(dict(name=name, address=target, **parts))
        return out

    def all_categories(self):
        sect = self.image.section('__objc_catlist')
        out = []
        if sect is None:
            return out
        for _slot, target in self.image.pointer_table(sect):
            try:
                name = self.string_at_ptr_slot(target) or ''
                cls_ptr = self.ptr(target + 8)
                methods, _ = self.method_list(self.ptr(target + 16))
                class_methods, _ = self.method_list(self.ptr(target + 24))
                protocols = self.protocol_list(self.ptr(target + 32))
            except dc.CacheError:
                continue
            cls_name = None
            if cls_ptr:
                ro = self.class_ro(cls_ptr)
                if ro:
                    name_ptr = self.ptr(ro + 24)
                    cls_name = self.cache.cstring(name_ptr, 256) if name_ptr else None
            out.append(dict(name=name, cls=cls_name, methods=methods,
                            class_methods=class_methods, protocols=protocols))
            self.stats['categories'] += 1
        return out


def _fmt_methods(methods, indent='    '):
    lines = []
    for selector, types, imp in methods:
        lines.append(f'{indent}- {selector}  : {types}' + (f'  imp=0x{imp:x}' if imp else ''))
    return lines


def render(classes, protocols, categories, image, stats, scheme):
    out = []
    out.append(f'# ObjC ABI: {image.path}')
    out.append('')
    out.append(f'- image base: 0x{image.base:x}')
    out.append(f'- rebase pointers: {scheme!r}')
    out.append(f'- classes: {stats["classes"]} (undecodable class pointers: {stats["class_fail"]})')
    out.append(f'- methods: {stats["methods"]} (undecodable entries: {stats["method_fail"]})')
    out.append(f'- protocols: {stats["protocols"]} (undecodable: {stats["protocol_fail"]})')
    out.append(f'- ivars: {stats["ivars"]} (undecodable: {stats["ivar_fail"]})')
    out.append(f'- properties: {stats["properties"]}')
    out.append(f'- categories: {stats["categories"]}')
    out.append('')
    for cls in sorted(classes, key=lambda c: c['name']):
        if cls.get('is_meta'):
            continue
        supers = cls['superclass'] or '(root)'
        out.append(f'## {cls["name"]} : {supers}')
        out.append(f'')
        out.append(f'- address: 0x{cls["address"]:x}  ro: 0x{cls["ro"]:x}')
        out.append(f'- instance size: {cls["instance_size"]}  ivar start: {cls["instance_start"]}  flags: 0x{cls["flags"]:x}')
        if cls['protocols']:
            out.append(f'- protocols: {len(cls["protocols"])} (see protocol section)')
        for name, type_, offset, size in cls['ivars']:
            out.append(f'  ivar {name} : {type_} @ {offset} (size {size})')
        for name, attrs in cls['properties']:
            out.append(f'  property {name} : {attrs}')
        if cls['methods']:
            out.append(f'  instance methods ({len(cls["methods"])}):')
            out.extend(_fmt_methods(cls['methods']))
        if cls['class_methods']:
            out.append(f'  class methods ({len(cls["class_methods"])}):')
            out.extend(_fmt_methods(cls['class_methods']))
        out.append('')
    if protocols:
        out.append('# Protocols')
        out.append('')
        for proto in sorted(protocols, key=lambda p: p['name']):
            out.append(f'## {proto["name"]}')
            for key in ('required_instance', 'required_class', 'optional_instance', 'optional_class'):
                methods = proto.get(key) or []
                if methods:
                    out.append(f'  {key} ({len(methods)}):')
                    out.extend(_fmt_methods(methods, indent='      '))
            for name, attrs in proto.get('properties') or []:
                out.append(f'  property {name} : {attrs}')
            out.append('')
    if categories:
        out.append('# Categories')
        out.append('')
        for cat in categories:
            out.append(f'## {cat["cls"]} ({cat["name"]})')
            lines = _fmt_methods(cat['methods'], indent='    ')
            lines += _fmt_methods(cat['class_methods'], indent='    + ')
            out.extend(lines)
            out.append('')
    return '\n'.join(out)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.strip().splitlines()[0])
    ap.add_argument('--dir', type=Path, default=Path('D:/metalre-scratch/dyld/System/Library/dyld'))
    ap.add_argument('--stem', help='dyld cache filename stem')
    ap.add_argument('--image', required=True, help='substring of the image path inside the cache')
    ap.add_argument('--json', type=Path, help='write the raw dump here')
    ap.add_argument('--md', type=Path, help='write the rendered markdown here')
    ap.add_argument('--classes', action='store_true', help='print the class section to stdout')
    ap.add_argument('--protocols', action='store_true', help='print just protocol names and counts')
    ap.add_argument('--protocol', help='print one protocol in full')
    ap.add_argument('--class', dest='klass', help='print one class in full')
    ap.add_argument('--summary', action='store_true')
    args = ap.parse_args(argv)

    cache = dc.CacheSet(args.dir, args.stem)
    image = cache.image(args.image)
    dumper = ObjCDumper(image)
    classes = dumper.all_classes()
    protocols = dumper.all_protocols()
    categories = dumper.all_categories()

    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(dict(
            image=image.path, base=image.base, scheme=repr(dumper.scheme),
            stats=dumper.stats, classes=classes, protocols=protocols,
            categories=categories), indent=1))
        print(f'wrote {args.json}')
    rendered = render(classes, protocols, categories, image, dumper.stats, dumper.scheme)
    if args.md:
        args.md.parent.mkdir(parents=True, exist_ok=True)
        args.md.write_text(rendered)
        print(f'wrote {args.md}')

    if args.summary or not (args.classes or args.protocols or args.protocol or args.klass):
        for key, value in dumper.stats.items():
            print(f'{key:12s} {value}')
        print(f'image        {image.path}')
    if args.protocols:
        for proto in sorted(protocols, key=lambda p: p['name']):
            n = sum(len(proto.get(k) or []) for k in
                    ('required_instance', 'required_class', 'optional_instance', 'optional_class'))
            print(f'{proto["name"]:52s} {n:3d} methods')
    if args.protocol:
        for proto in protocols:
            if args.protocol in proto['name']:
                print(f'## {proto["name"]}')
                for key in ('required_instance', 'required_class', 'optional_instance', 'optional_class'):
                    methods = proto.get(key) or []
                    if methods:
                        print(f'  {key} ({len(methods)}):')
                        for line in _fmt_methods(methods, indent='      '):
                            print(line)
    if args.klass:
        for cls in classes:
            if args.klass in cls['name']:
                print(f'## {cls["name"]} : {cls["superclass"]}')
                print(f'   instance_size={cls["instance_size"]} flags=0x{cls["flags"]:x}')
                for name, type_, offset, size in cls['ivars']:
                    print(f'   ivar {name} : {type_} @ {offset} size {size}')
                for line in _fmt_methods(cls['methods']):
                    print(line)
                for line in _fmt_methods(cls['class_methods'], indent='    + '):
                    print(line)
    if args.classes:
        print(rendered)
    return 0


if __name__ == '__main__':
    sys.exit(main())
