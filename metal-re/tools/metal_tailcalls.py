#!/usr/bin/env python3
"""Re-decompile 26B131 arm64e Metal wrappers with the cache's external tail calls."""

import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from contextlib import closing
from hashlib import sha256
import json
from pathlib import Path
import re
import sqlite3
import struct

from instruction_map import export, sections, verify
from metal_coverage import read_map
from metal_recovery import restore_caller


# The splices omit the dyld stub pages. Pin the saved metal_calls inventories
# separately from the splices, including the strings and final symbol owners.
CALLS = {
    'Metal-arm64e': 'e9b47eaf7c604a94dfc36edb086712fc53bede3f4a91d5fcaeb48d447c0817f0',
    'IOGPU': '37224ca2e2cd55d96e957803ac384e5708ee2ebd4094453a0deaec98df2a462b',
    'G13G': '47fdd01f2e30311aac692fc27c1ca5063066d8a205d6b234686a80f61eba730a',
}
OBJC = {
    'Metal': 'a64611b9c2415857331cb4bf3d24fb9486dea3aaa2a20c7295b3310c1c5df13d',
    'IOGPU': '7ebe961d95b222ea0956db80a902fd335820eab59e183eef6bbb2dc830502723',
    'AGXMetal13_3': 'd172078b68535afcd55dcfd335092fb9f7c0d4ae9d01464451c85eb307a7df3e',
}
STARTS = {
    'Metal': '4032e8c8306ece80109949390dd3c31391688b85ffc991bee208097d19b09fe8',
    'IOGPU': 'e1e7524a1d60dd891e7c7cda729089568127744dc79b4a91b0ab0c5b550f3087',
    'AGXMetal13_3': '0dd8fe33a851d316e6ea4c4981452ca1b106340a68162667a33699838fe0100a',
}
SCALAR = {'v': 'void', 'B': 'bool', 'C': 'unsigned char', 'c': 'signed char',
          'I': 'unsigned int', 'i': 'int', 'Q': 'unsigned __int64', 'q': '__int64',
          'S': 'unsigned short', 's': 'short'}
POINTER = 'void *'

# The non-trivial C++ pair is returned indirectly even though it is 16 bytes.
# The selector stub sets X1. Both callers supply scratch storage in X8.
LIBRARY_PAIR = '{pair<id<MTLLibrary>, id<MTLBinaryArchive>>=@@}24@0:8I16B20'
PAIR_ARGS = 'unsigned int backend@<W2>, bool assertLib@<W3>, void **pairOut@<X8>'
SHADER_CACHE = {
    0x248baa6c0: 'unsigned int getBackend(void *device);',
    0x248baa7d8: 'unsigned int backendOverride(void);',
    0x248ba9dd8: 'bool allowShaderValidation(void);',
    0x248ba9e34: 'bool logPSOCompileTime(void);',
    0x248bab594: 'bool logFunctionNames(void);',
    0x248bab5f0: 'bool skipBinaryArchive(void);',
    0x248ba8eb0: 'void *getPipeline(void *self, unsigned int kernel, unsigned int backend, bool assertLib);',
    0x248ba907c: 'void *get(void *entry, bool assertLib, void *factory);',
    0x248ba9590: f'void __usercall getLibrary(void *self@<X0>, void *cmd@<X1>, {PAIR_ARGS});',
    0x248ba9750: 'void get(void **pairOut, void **slot, void *factory);',
    0x248ba9cd8: 'void *getEntryPoint(unsigned int kernel, unsigned int backend);',
    0x248ba9e90: 'void __usercall findMissing(void *self@<X0>, void *cmd@<X1>, unsigned int backend@<W2>, '
                 'bool assertLib@<W3>, void *namesOut@<X8>);',
    0x248baafb0: 'void __usercall loadLibrary(void *capture@<X0>, void **pairOut@<X8>);',
}
G13G_SENDS = {
    'stringWithUTF8String:': 'void *__usercall send@<X0>(void *receiver@<X0>, const char *text@<X2>);',
    'stringByAppendingString:': 'void *__usercall send@<X0>(void *receiver@<X0>, void *suffix@<X2>);',
    'arrayWithObjects:count:': 'void *__usercall send@<X0>(void *receiver@<X0>, void **objects@<X2>, unsigned __int64 count@<X3>);',
    'URLForResource:withExtension:': 'void *__usercall send@<X0>(void *receiver@<X0>, void *resource@<X2>, void *extension@<X3>);',
    'bundleForClass:': 'void *__usercall send@<X0>(void *receiver@<X0>, void *cls@<X2>);',
}
G13G_IMPORTS = {
    '_objc_opt_new': 'void *f(void *);', '_objc_opt_class': 'void *f(void *);',
    '_objc_autoreleasePoolPush': 'void *f(void);', '_objc_autoreleasePoolPop': 'void f(void *);',
    '_objc_claimAutoreleasedReturnValue': 'void *f(void *);',
    '_os_unfair_lock_lock_with_options': 'void f(void *, unsigned int);',
    '__ZnwmSt19__type_descriptor_t': 'void *f(unsigned __int64, unsigned __int64);',
    '___stack_chk_fail': 'void __noreturn f(void);', '___cxa_guard_acquire': 'int f(void *);',
    '___cxa_guard_abort': 'void f(void *);', '__platform_strcmp': 'int f(const char *, const char *);',
}

# Only give a C import an explicit prototype when the ABI is known. Keep
# aliases, untyped imports and runtime resolvers visible in the evidence.
IMPORT_TYPES = {
    '_objc_release': 'void f(void *);', '_objc_retain': 'void *f(void *);',
    '_objc_autorelease': 'void *f(void *);', '_objc_alloc': 'void *f(void *);',
    '_objc_allocWithZone': 'void *f(void *);', '_objc_alloc_init': 'void *f(void *);',
    '_objc_destroyWeak': 'void f(void *);', '_objc_storeStrong': 'void f(void *, void *);',
    '_objc_loadWeak': 'void *f(void *);', '_objc_storeWeak': 'void *f(void *, void *);',
    '_objc_getProperty': 'void *f(void *, void *, __int64, bool);',
    '_os_unfair_lock_unlock': 'void f(void *);', '_os_unfair_lock_lock': 'void f(void *);',
    '__Block_object_assign': 'void f(void *, void *, int);',
    '__Block_object_dispose': 'void f(void *, int);', '__Block_release': 'void f(void *);',
    '_CFRelease': 'void f(void *);', '_free': 'void f(void *);', '__ZdlPv': 'void f(void *);',
    '_dispatch_once': 'void f(void *, void *);', '_dispatch_group_leave': 'void f(void *);',
    '_dispatch_release': 'void f(void *);', '_dispatch_async': 'void f(void *, void *);',
    '__platform_memmove': 'void *f(void *, void *, unsigned __int64);',
    '___bzero': 'void f(void *, unsigned __int64);',
    '_os_variant_has_internal_diagnostics': 'bool f(const char *);',
    '__ZdlPvSt19__type_descriptor_t': 'void f(void *, unsigned __int64);',
    '__ZdaPvSt19__type_descriptor_t': 'void f(void *, unsigned __int64);',
    '__ZNSt13runtime_errorD2Ev': 'void *f(void *);',
    '___cxa_guard_release': 'void f(void *);', '_dispatch_suspend': 'void f(void *);',
    '__ZnamSt19__type_descriptor_t': 'void *f(unsigned __int64, unsigned __int64);',
    '_dispatch_data_create_subrange': 'void *f(void *, unsigned __int64, unsigned __int64);',
    '_abort': 'void __noreturn f(void);', '__Unwind_Resume': 'void __noreturn f(void *);',
    '__ZNSt3__122__libcpp_verbose_abortEPKcz': 'void __noreturn f(const char *, ...);',
    '_objc_autoreleaseReturnValue': 'void *f(void *);', '_objc_retainAutoreleaseReturnValue': 'void *f(void *);',
    '__platform_memset': 'void *f(void *, int, unsigned __int64);',
    '_dyld_get_program_sdk_version': 'unsigned int f(void);',
    '_MTLReportFailure': 'void f(void *, const char *, int, void *, ...);',
    # Argument registers in the forwarding methods and the imported entry
    # points agree. Use opaque pointers for the resource and list types.
    '_IOAccelGLDrawableSetSwapRect': 'int f(void *, unsigned int, unsigned int, unsigned int, unsigned int);',
    '_IOAccelGLDrawableSetSwapInterval': 'int f(void *, int, int);',
    '_IOAccelResourceSetOwnerIdentity': 'int f(void *, unsigned int);',
    '_IOSurfaceSetOwnershipIdentity': 'int f(void *, unsigned int, unsigned int, unsigned int);',
    '_IOAccelResourceListAddResource': 'unsigned int f(void *, void *, unsigned int);',
    # libc++ to_string copies X8 into X19 at both 0x185583c64 and 0x185567878.
    '__ZNSt3__19to_stringEy': 'void __usercall f(unsigned __int64 value@<X0>, void *result@<X8>);',
    '__ZNSt3__19to_stringEx': 'void __usercall f(__int64 value@<X0>, void *result@<X8>);',
}
for _setter in ('atomic', 'nonatomic', 'atomic_copy', 'nonatomic_copy'):
    IMPORT_TYPES['_objc_setProperty_' + _setter] = 'void f(void *, void *, void *, __int64);'


def checked_json(path, expected):
    raw = path.read_bytes()
    if sha256(raw).hexdigest() != expected:
        raise ValueError(f'wrong evidence for {path}')
    return json.loads(raw)


def signature(selector, encoding):
    """Classify integer-register ABIs only. Pointer pointees can be aggregates."""
    fields = []
    rest = encoding
    while rest:
        rest = rest.lstrip('rnNoORV')
        pointer = rest.startswith('^')
        if pointer:
            rest = rest.lstrip('^rnNoORV')
        if not rest:
            return None
        ch, rest = rest[0], rest[1:]
        if pointer and ch in '{(':
            depth = 1
            for i, c in enumerate(rest):
                depth += (c == ch) - (c == {'{': '}', '(': ')'}[ch])
                if not depth:
                    rest = rest[i+1:]
                    break
            if depth:
                return None
        if ch == '@' and rest.startswith('?'):
            rest = rest[1:]
        size = re.match(r'\d+', rest)
        if not size:
            return None
        rest = rest[size.end():]
        kind = POINTER if pointer or ch in '@#:*' else SCALAR.get(ch)
        if not kind or (fields and kind == 'void'):
            return None
        fields.append(kind)
    if (len(fields) != 3 + selector.count(':') or fields[1:3] != [POINTER, POINTER]
            or not re.search(r'\d+@0:8', encoding) or len(fields) > 9):
        return None
    return tuple(fields)


def declaration(methods, stub=False):
    """Require agreement across all observed declarations of the selector or IMP."""
    shapes = {signature(sel, enc) for sel, enc in methods}
    if len(shapes) != 1 or None in shapes:
        return None
    ret, _, _, *args = shapes.pop()
    if not stub:
        params = ['void *self', 'void *cmd'] + [f'{a} arg{i}' for i, a in enumerate(args, 1)]
        return f'{ret} method({", ".join(params)});'
    # The stub itself writes X1. Its caller supplies receiver in X0 and the
    # first explicit integer parameter in X2, even for a one-argument send.
    params = ['void *receiver@<X0>']
    for i, a in enumerate(args, 1):
        reg = 'X' if a == POINTER or '__int64' in a else 'W'
        params.append(f'{a} arg{i}@<{reg}{i+1}>')
    result = '' if ret == 'void' else '@<X0>' if ret == POINTER or '__int64' in ret else '@<W0>'
    return f'{ret} __usercall send{result}({", ".join(params)});'


def objc_types(directory):
    imps, selectors = defaultdict(set), defaultdict(set)
    for name, digest in OBJC.items():
        path, = directory.glob(f'{name}-*.objc.json')
        survey = checked_json(path, digest)
        for group in ('classes', 'categories', 'protocols'):
            for owner in survey[group]:
                for key in ('methods', 'class_methods', 'required_instance', 'required_class',
                            'optional_instance', 'optional_class'):
                    for sel, enc, imp in owner.get(key, []):
                        selectors[sel].add((sel, enc))
                        if imp:
                            imps[imp].add((sel, enc))
    # CoreFoundation 0E72BE04-5C19-3F5D-9809-94553E6A31F0, NSObject 0x18488a594.
    sel = 'doesNotRecognizeSelector:'
    selectors[sel].add((sel, 'v24@0:8:16'))
    return imps, selectors


def branch(pc, word):
    if word & 0x7c000000 != 0x14000000:
        raise ValueError(f'not an immediate transfer at {pc:#x}')
    delta = (word & 0x1ffffff) - (word & 0x2000000)
    return ('bl' if word >> 31 else 'b'), pc + delta * 4


def inventory(data, report):
    arch, regions = sections(data)
    (lo, hi, off, _), = regions
    if (arch != 'arm64' or sha256(data).hexdigest() != report['sha256'] or
            sha256(data[off:off+hi-lo]).hexdigest() != report['text_sha256']):
        raise ValueError('image differs from cache inventory')
    targets, tails = {}, {}
    for item in report['entries']:
        dest = item['stub']
        for pc in item['sites']:
            if pc in targets or pc % 4 or not lo <= pc < hi:
                raise ValueError(f'invalid call site at {pc:#x}')
            op, target = branch(pc, struct.unpack_from('<I', data, off+pc-lo)[0])
            if target != dest or lo <= target < hi:
                raise ValueError(f'wrong destination at {pc:#x}')
            targets[pc] = dest
            if op == 'b':
                tails[pc] = dest
    if not tails:
        raise ValueError('empty tail call inventory')
    return tails


def symbols(report, selectors):
    result = {}
    used = set()
    g13g = report.get('uuid') == '0A57038E-467A-3697-94C2-0220A1C4AE8D'
    for item in report['entries']:
        pc = item['stub']
        if item['kind'] == 'selector':
            sel = item['selector']
            name = 'send_' + sel.replace(':', '_')
            proto = declaration(selectors.get(sel, ()), stub=True)
            # Float values use S0, independently of the integer register file.
            if sel == 'numberWithFloat:':
                proto = 'void *__usercall send@<X0>(void *receiver@<X0>, float value@<S0>);'
            if sel == 'initWithBaseObject:parent:':
                proto = 'void *__usercall send@<X0>(void *receiver@<X0>, void *base@<X2>, void *parent@<X3>);'
            if sel == 'setObject:forKeyedSubscript:':
                proto = 'void __usercall send(void *receiver@<X0>, void *object@<X2>, void *key@<X3>);'
            if sel == 'getLibrary:assertLib:':
                if selectors.get(sel) != {(sel, LIBRARY_PAIR)}:
                    raise ValueError('unexpected library pair encoding')
                proto = f'void __usercall send(void *receiver@<X0>, {PAIR_ARGS});'
            if g13g and sel in G13G_SENDS:
                proto = G13G_SENDS[sel]
        else:
            symbol = item['symbols'][0]
            name = ('resolve_' if item['kind'] == 'resolver' else 'ext_') + symbol.lstrip('_')
            proto = IMPORT_TYPES.get(symbol) if item['kind'] == 'import' else None
            if g13g and item['kind'] == 'import' and symbol in G13G_IMPORTS:
                proto = G13G_IMPORTS[symbol]
        name = re.sub('[^A-Za-z0-9_]', '_', name)[:180]
        if name in used or len(name) == 180:
            name += f'_{pc:x}'
        used.add(name)
        result[pc] = name, proto
    return result


def prepare_shader_cache(targets, names, imps, starts):
    import ida_nalt
    import ida_typeinf as ti
    import idc

    if (imps[0x248ba9590] != {('getLibrary:assertLib:', LIBRARY_PAIR)} or
            imps[0x248ba98b4] != {('compilePipeline:backend:assertLib:', '@28@0:8I16I20B24')}):
        raise ValueError('unexpected shader cache methods')
    if len(starts) != 57 or not SHADER_CACHE.keys() <= starts:
        raise ValueError('unexpected shader cache function starts')
    targets.update(starts)
    targets.add(0x248b869ac)  # +[AccelerationStructureBuilder backendForDevice:]
    # The driver also uses these two selectors with object-valued options.
    # Narrow only the three descriptor pairs with an observed integer OR.
    for get, put in ((0x248ba9958, 0x248ba9964), (0x248ba9f64, 0x248ba9f70), (0x248bab1d4, 0x248bab1e4)):
        for pc, name, proto in (
                (get, 'send_options', 'unsigned __int64 __usercall f@<X0>(void *receiver@<X0>);'),
                (put, 'send_setOptions_', 'void __usercall f(void *receiver@<X0>, unsigned __int64 options@<X2>);')):
            info = ti.tinfo_t()
            if (idc.print_insn_mnem(pc) != 'BL' or names[idc.get_operand_value(pc, 0)][0] != name
                    or not ti.parse_decl(info, None, proto, ti.PT_SIL) or not ida_nalt.set_op_tinfo(pc, 0, info)):
                raise ValueError(f'cannot type descriptor send at {pc:#x}')


def owners(index, digest, tails, image):
    """Recover original and supplemental owners, checking coverage independently."""
    spans = {}
    with closing(sqlite3.connect(index.resolve().as_uri() + '?mode=ro', uri=True)) as db:
        summary = json.loads(db.execute('SELECT result FROM summary').fetchone()[0])
        if summary['sha256'] != digest:
            raise ValueError('wrong instruction index')
        seen = {}
        for pc, raw, asm, entry, source in db.execute('''
                SELECT pc, raw, asm, l.entry, l.source FROM instruction JOIN reference USING(pc)
                JOIN listing l ON l.id=reference.listing WHERE asm LIKE 'b #0x%' '''):
            if pc not in tails:
                continue
            if (branch(pc, int.from_bytes(raw, 'little')) != ('b', tails[pc]) or
                    asm != f'b #{tails[pc]:#x}' or seen.setdefault(pc, entry) != entry):
                raise ValueError(f'inconsistent tail owner at {pc:#x}')
            if source in ('recovery', 'supplement'):
                # These compact wrappers end at the branch. Require a separate
                # saved listing for every word before re-creating the function.
                spans[entry] = pc + 4
        if seen.keys() != tails.keys():
            raise ValueError('incomplete tail owner set')
        for entry, end in spans.items():
            pcs = [row[0] for row in db.execute('''
                SELECT DISTINCT pc FROM listing l JOIN reference r ON r.listing=l.id
                WHERE l.entry=? AND source IN ('recovery','supplement') ORDER BY pc''', (entry,))]
            if pcs != list(range(entry, end, 4)):
                raise ValueError(f'inconsistent supplemental span at {entry:#x}')
    survey, = (image.parent/'userspace-survey').glob(f'{image.stem}-*.symbols.json')
    doc = checked_json(survey, STARTS[image.stem])
    starts = sorted(set(doc['function_starts']))
    names = {pc: name for name, pc in doc['symbols']}
    for pc, owner in seen.items():
        i = bisect_right(starts, pc)
        if not i:
            raise ValueError('tail precedes first function')
        start = starts[i-1]
        if owner != start:
            # The earlier listing sometimes extends across a non-returning
            # call into the next helper. Require its own symbol and exact end.
            if not (owner < start and names.get(start) and pc+4 == starts[i] and pc-start <= 16):
                raise ValueError(f'unknown shared tail at {pc:#x}')
            spans[start] = pc+4
            seen[pc] = start
    return seen, spans


def prepare(data, regions, expected, spans, names, imps, details, starts):
    import ida_auto
    import ida_funcs as fn
    import ida_hexrays as hx
    import ida_nalt
    import ida_segment
    import ida_typeinf as ti
    import ida_xref
    import idc

    if not hx.change_hexrays_config('MAX_FUNCSIZE = 128'):
        raise ValueError('cannot enable large G13G wrappers')
    for page in sorted({pc & ~4095 for pc in names}):
        if not ida_segment.add_segm(0, page, page+4096, f'cache_{page:x}', 'XTRN'):
            raise ValueError(f'cannot declare externals at {page:#x}')
    for pc, (name, proto) in names.items():
        if not idc.set_name(pc, name) or (proto and not idc.SetType(pc, proto)):
            raise ValueError(f'cannot declare {name} at {pc:#x} with {proto}')
    ida_auto.auto_wait()
    if 0x19407affc in spans:
        # Restore the two version helpers before their wrapper. Otherwise
        # Hex-Rays truncates it at the first version check.
        restore_caller(0x19405fb7c, 0x19405fb88, 'int isInternalBuild(void);')
        restore_caller(0x1940b5588, 0x1940b5660, 'int llvmVersionForDevice(void *device);')
        if not idc.SetType(0x193f8aba8, 'void __noreturn throwLengthError(void);'):
            raise ValueError('cannot declare vector length error')
    if 0x248767b64 in expected.values():
        if not idc.SetType(0x248590ca0, 'void __noreturn badFunctionCall(void);'):
            raise ValueError('cannot declare bad function call')
    for entry, end in sorted(spans.items()):
        if fn.get_func_start(end-4) != entry:
            restore_caller(entry, end)
    targets = set(expected.values())
    if 0x248ba98b4 in targets:
        prepare_shader_cache(targets, names, imps, starts)
    for pc, entry in expected.items():
        if fn.get_func_start(pc) != entry:
            raise ValueError(f'IDA disagrees on owner of {pc:#x}')
    # Include the constructor, accessors and non-tail predicates for replay.
    if 0x193f60734 in targets:
        features = {pc for pc in imps if regions[0][0] <= pc < regions[0][1]
                    and idc.get_func_name(pc).startswith('-[_MTLDeviceFeatureQueries ')}
        if len(features) != 244:
            raise ValueError('missing feature query methods')
        targets.update(features)
    # Expanding these outlined helpers inline made the subsequent loop and
    # unlock disappear. The first saves self in X19, the next consumes it.
    if 0x193f28e08 in targets:
        for pc, proto in (
                (0x193f28e08, 'void *__usercall lockSelf@<X19>(void *self@<X0>);'),
                (0x193f28de8, 'void __usercall suspendSource(void *self@<X19>);'),
                (0x193f28dc8, 'void *__usercall lockAddress@<X0>(void *self@<X19>, void *page@<X20>);'),
                (0x193f28dbc, 'void *__usercall poolArray@<X8>(void *self@<X19>, __int64 offset@<X8>);')):
            flags = idc.get_func_attr(pc, idc.FUNCATTR_FLAGS)
            if (not idc.set_func_attr(pc, idc.FUNCATTR_FLAGS, flags & ~fn.FUNC_OUTLINE)
                    or not idc.SetType(pc, proto)):
                raise ValueError(f'cannot type IOGPU helper at {pc:#x}')
    for entry in sorted(targets):
        methods = imps.get(entry, ())
        proto = SHADER_CACHE.get(entry) or declaration(methods)
        # The selector at 0x1f5253ed0 takes a 32-bit identity. Apply the
        # signature to these super sends only. Other calls share this stub.
        if entry in (0x193f1fc3c, 0x193f39020, 0x19407435c, 0x194075418):
            call = entry + 0x5c
            info = ti.tinfo_t()
            signature = 'int f(void *info, void *sel, unsigned int identity);'
            if (('setOwnerWithIdentity:', 'i20@0:8I16') not in methods
                    or idc.get_operand_value(call, 0) != 0x198104760
                    or not ti.parse_decl(info, None, signature, ti.PT_SIL)
                    or not ida_nalt.set_op_tinfo(call, 0, info)):
                raise ValueError(f'could not type super send at {call:#x}')
        if entry in (0x193f28e08, 0x193f28de8):
            proto = idc.get_type(entry)
            details[entry] = dict(methods=[], prototype=proto)
            continue
        if idc.get_func_name(entry).endswith('D0Ev'):
            proto = 'void deletingDestructor(void *self);'
        if entry == 0x19407affc:
            proto = 'void *wrapDevice(void *device);'
        if entry == 0x19405fb7c:
            proto = 'int isInternalBuild(void);'
        if entry in (0x193fc9bbc, 0x2485a0d54):
            proto = 'void *allocate(void *self, unsigned __int64 size);'
        if entry in (0x19407e5cc, 0x19407fb88):
            proto = 'void *newAirScript(void *self, unsigned __int64 offset, unsigned __int64 length);'
        if entry == 0x1940c2d80:
            proto = 'void *getManager(void *device, int version);'
        if entry in (0x193f27194, 0x19407a8e0):
            proto = 'void copyBlock(void *destination, void *source);'
        if entry in (0x19405acf4, 0x194117804):
            proto = 'void once(void);'
        if entry in (0x248bac1f0, 0x248bac1f4, 0x248bae228, 0x248baef34):
            target = idc.get_operand_value(entry, 0)
            if target not in (0x25002ca00, 0x25002c9f0):
                raise ValueError('unexpected to_string thunk')
            proto = 'void __usercall formatter(unsigned __int64 bits@<X0>, void *outString@<X8>);'
        if entry == 0x248b5b458:
            proto = 'void *destroy(void *self);'
        if entry == 0x193fa2718:
            proto = 'void setString(void *self, unsigned int index, void *value);'
        if entry == 0x193fa2848:
            proto = 'void setName(void *self, void *name);'
        if entry == 0x194125d24:
            proto = 'void setNamePrefix(void *self, const char *prefix);'
        if '.cold.' in idc.get_func_name(entry) and idc.get_operand_value(entry+16, 0) == 0x198104430:
            proto = 'void once(void);'
        if proto and not idc.SetType(entry, proto):
            raise ValueError(f'cannot declare IMP at {entry:#x}')
        details[entry] = dict(methods=sorted(methods), prototype=proto)
    ida_auto.auto_wait()
    if 0x1940c2d80 in targets:
        for call in (0x1940c2e58, 0x1940c2e60, 0x1940c2e68, 0x1940c2e70):
            helper = idc.get_operand_value(call, 0)
            if (helper not in targets or idc.get_operand_value(helper+16, 0) != 0x198104430
                    or idc.print_insn_mnem(call+4) != 'B'):
                raise ValueError('unexpected compiler initialization helper')
            ida_xref.add_cref(call, call+4, ida_xref.fl_F | ida_xref.XREF_USER)
    for entry in targets:
        # A branch into a missing segment caused IDA to propagate FUNC_NORET.
        # Clear that inference after autoanalysis, before asking for a C-tree.
        flags = idc.get_func_attr(entry, idc.FUNCATTR_FLAGS)
        if flags & (fn.FUNC_NORET | fn.FUNC_NORET_PENDING):
            flags &= ~(fn.FUNC_NORET | fn.FUNC_NORET_PENDING)
            if not idc.set_func_attr(entry, idc.FUNCATTR_FLAGS, flags):
                raise ValueError(f'cannot reset inferred flags at {entry:#x}')
    return targets


def recover(image, directory, label, output):
    report = checked_json(directory / f'{label}-calls.calls.json', CALLS[label])
    tails = inventory(image.read_bytes(), report)
    expected, spans = owners(directory / f'{label}-calls.sqlite', report['sha256'], tails, image)
    imps, selectors = objc_types(image.parent / 'userspace-survey')
    names = symbols(report, selectors)
    details = {}
    starts = set()
    if label == 'G13G':
        survey, = (image.parent / 'userspace-survey').glob('AGXMetal13_3-*.symbols.json')
        doc = checked_json(survey, STARTS[image.stem])
        starts = {a for a in doc['function_starts'] if 0x248ba8e08 <= a < 0x248bab64c}
    export(image, output, recover=lambda data, regions: prepare(data, regions, expected, spans, names, imps, details, starts))
    proof = verify(output, image, lift=True)
    if 0x248ba98b4 in details:
        check_shader_cache(output, report['sha256'])
    proof.update(methods=details, externals=names, calls_sha256=CALLS[label], surveys=OBJC, starts=STARTS[image.stem],
                 map_sha256=sha256(output.read_bytes()).hexdigest())
    with output.with_suffix('.verification.json').open('x', encoding='utf8') as stream:
        json.dump(proof, stream, separators=(',', ':'))
    return proof['totals']


def check_shader_cache(path, digest):
    """Check both pair consumers and the two-word result in the loader and cache."""
    required = {
        0x248baa6c0: ('send_supportsFamily_', '1010', '1009'),
        0x248ba98b4: ('send_getLibrary_assertLib_(', 'pairOut:', 'send_newFunctionWithDescriptor_error_',
                      'send_newComputePipelineStateWithDescriptor_options_reflection_error_', '| 0x10'),
        0x248ba9e90: ('send_getLibrary_assertLib_(', 'pairOut:', 'send_setSupportIndirectCommandBuffers_'),
        0x248ba9590: ('pairOut@<X8>', 'Library::get(pairOut,'),
        0x248ba9750: ('*pairOut =', 'pairOut[1] ='),
        0x248baafb0: ('pairOut@<X8>', '*pairOut =', 'pairOut[1] =', '| 0x20'),
    }
    for rec in read_map(path, digest, 'selected'):
        entry = rec['entry']
        if entry in required:
            text = '\n'.join(rec.get('code', ()))
            if ('may be wrong' in text or 'JUMPOUT(' in text or '__noreturn' in text or
                    any(token not in text for token in required.pop(entry))):
                raise ValueError(f'incomplete shader-cache listing at {entry:#x}')
    if required:
        raise ValueError('missing shader-cache listings')


def tail_lines(code, rows, tails, labels):
    """A merged C statement may name the right callee but lack this site's anchor."""
    for pc, raw, op, args, head, lines in rows:
        if pc not in tails:
            continue
        dest = tails[pc]
        if (branch(pc, int.from_bytes(bytes.fromhex(raw), 'little')) != ('b', dest)
                or op != 'b' or args != f'#{dest:#x}'):
            raise ValueError(f'tail changed at {pc:#x}')
        name, proto = labels[dest]
        match = re.compile(r'\b' + re.escape(name) + r'\s*\(')
        direct = [n for n in lines if match.search(code[n-1])]
        if not direct and not any(match.search(line) for line in code):
            raise ValueError(f'missing {name} in listing for {pc:#x}')
        yield pc, dest, name, proto, direct


def publish(image, directory, label, output, source):
    """Keep the original listings and add verified decompilations to a fresh index."""
    report = checked_json(directory / f'{label}-calls.calls.json', CALLS[label])
    tails = inventory(image.read_bytes(), report)
    index = directory / f'{label}-calls.sqlite'
    digest = report['sha256']
    expected, _ = owners(index, digest, tails, image)
    proof = json.loads(source.with_suffix('.verification.json').read_bytes())
    if (proof['map_sha256'] != sha256(source.read_bytes()).hexdigest() or proof['sha256'] != digest
            or proof['calls_sha256'] != CALLS[label] or proof['surveys'] != OBJC
            or proof['starts'] != STARTS[image.stem]):
        raise ValueError('different wrapper map or evidence')
    labels = {int(k): v for k, v in proof['externals'].items()}
    counts = Counter()
    output.touch(exist_ok=False)
    with closing(sqlite3.connect(index.resolve().as_uri() + '?mode=ro', uri=True)) as src, \
            closing(sqlite3.connect(output)) as db:
        src.backup(db)
        with db:
            db.execute('BEGIN')
            db.execute('CREATE TABLE wrapper(entry INTEGER PRIMARY KEY, listing INTEGER, prototype, methods)')
            db.execute('CREATE TABLE tail(pc INTEGER PRIMARY KEY, target INTEGER, entry INTEGER, name, prototype, lines)')
            db.execute('CREATE VIEW decompiled AS SELECT w.entry,l.name,w.prototype,w.methods,l.code '
                       'FROM wrapper w JOIN listing l ON l.id=w.listing')
            summary = json.loads(db.execute('SELECT result FROM summary').fetchone()[0])
            for record in read_map(source, digest, 'selected'):
                entry, name, rows = record['entry'], record['name'], record['rows']
                code = record.get('code')
                if not code or not rows or 'error' in record:
                    raise ValueError(f'incomplete wrapper at {entry:#x}')
                info = proof['methods'][str(entry)]
                key = db.execute('INSERT INTO listing VALUES(NULL,?,?,?,?,NULL)',
                                 ('wrapper', entry, name, json.dumps(code))).lastrowid
                db.execute('INSERT INTO wrapper VALUES(?,?,?,?)',
                           (entry, key, info['prototype'], json.dumps(info['methods'])))
                counts['listings'] += 1
                counts['typed_entries'] += bool(info['prototype'])
                counts['residual_noreturn'] += any('__noreturn' in l for l in code)
                counts['residual_jumpout'] += any('JUMPOUT(' in l for l in code)
                for pc, raw, op, args, head, lines in rows:
                    saved = db.execute('SELECT raw,asm FROM instruction WHERE pc=?', (pc,)).fetchone()
                    if (saved != (bytes.fromhex(raw), (op+' '+args).strip()) or
                            any(not 1 <= n <= len(code) for n in lines)):
                        raise ValueError(f'inconsistent row at {pc:#x}')
                    db.execute('INSERT INTO reference VALUES(?,?,?,?)', (pc, key, head, json.dumps(lines)))
                for pc, target, symbol, proto, direct in tail_lines(code, rows, tails, labels):
                    if (expected.pop(pc) != entry or
                            db.execute('SELECT target FROM callsite WHERE pc=?', (pc,)).fetchone() != (target,)):
                        raise ValueError(f'different owner or stub at {pc:#x}')
                    db.execute('INSERT INTO tail VALUES(?,?,?,?,?,?)',
                               (pc, target, entry, symbol, proto, json.dumps(direct)))
                    counts['tails'] += 1
                    counts['direct_line'] += bool(direct)
                    counts['typed_tails'] += bool(proto)
            if expected or counts['listings'] != len(proof['methods']):
                raise ValueError('incomplete wrapper coverage')
            linked, = db.execute("SELECT count(DISTINCT pc) FROM reference WHERE lines != '[]'").fetchone()
            counts['new_line_links'] = linked - summary['linked']
            summary.update(linked=linked, unlinked=summary['instructions']-linked,
                           wrappers=counts, wrapper_map=proof['map_sha256'])
            db.execute('UPDATE summary SET result=?', (json.dumps(summary),))
            if db.execute('PRAGMA quick_check').fetchall() != [('ok',)]:
                raise ValueError('index integrity check failed')
    return counts


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('image', type=Path)
    parser.add_argument('directory', type=Path, help='directory containing the verified call indexes')
    parser.add_argument('label', choices=CALLS)
    parser.add_argument('output', type=Path)
    parser.add_argument('--source', type=Path, help='publish a verified wrapper map into a new SQLite index')
    args = vars(parser.parse_args())
    if args['source']:
        result = publish(**args)
    else:
        del args['source']
        result = recover(**args)
    print(json.dumps(result))


if __name__ == '__main__':
    main()
