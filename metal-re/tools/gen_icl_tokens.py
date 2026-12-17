#!/usr/bin/env python3
'''Emit abi/include/IntelMTLTokens.h from the decoded Intel kernel-command stream.

Every token number in this table was read out of a shipping binary, and each one carries the
address it came from so a reader can re-check it:

  * the class split (1/3/4) and the token ranges come from
    IGAccelCommandQueue::processSegmentKernelCommand (AppleIntelICLGraphics 0x14169b98), which
    switches on `token & 0xFFFF0000`;
  * the individual opcodes come from the three execute() dispatchers, which switch on the full
    32-bit token;
  * the field offsets come from the arms that read them, and the names from the symbol table where
    a named handler exists.

Fields that are known only as "a dword lives here" are emitted with `reserved` names rather than
guessed semantics. Nothing in this header is invented: an offset with no measured meaning is
commented, not named.
'''

import argparse
import subprocess
from pathlib import Path

# token -> (handler or None, {offset: (ctype, name, note)})
RENDER = {
    0x10000: ('BindCommandBuffer', {8: ('u32', 'count', ''), 12: ('u32', 'resourceIndex', 'index returned by IOAccelResourceListAddResource'),
                                    16: ('u32', 'offset', ''), 24: ('u8', 'flags', 'bit 0 selects the ICB-buffer path')}),
    0x10001: ('CommandBufferEnd_SaveState', {24: ('u32', 'reserved24', ''), 32: ('u32', 'reserved32', '')}),
    0x10002: (None, {12: ('u32', 'reserved12', ''), 16: ('u32', 'reserved16', '')}),
    0x10003: ('IndirectStateBaseAddress', {}),
    0x10004: (None, {16: ('u32', 'reserved16', ''), 24: ('u32', 'reserved24', '')}),
    0x10005: (None, {12: ('u32', 'reserved12', '')}),
    0x10006: ('BindDepthBuffer', {8: ('u32', 'value', ''), 12: ('u32', 'resourceIndex', ''), 16: ('u64', 'offset', 'tested against 0'),
                                  24: ('u32', 'reserved24', ''), 32: ('u8', 'flags', '')}),
    0x10007: ('BindIndexBuffer', {8: ('u32', 'count', ''), 12: ('u32', 'resourceIndex', '')}),
    0x10008: ('BindIndirectBuffer', {}),
    0x10009: (None, {16: ('u32', 'reserved16', ''), 20: ('u32', 'reserved20', '')}),
    0x1000a: ('BindStencilBuffer', {}),
    0x1000b: ('BindHiZBuffer', {}),
    0x1000c: (None, {16: ('u32', 'reserved16', '')}),
    0x1000d: (None, {16: ('u32', 'reserved16', '')}),
    0x1000e: ('VisibilityQueryBegin', {}),
    0x1000f: ('VisibilityQueryEnd', {}),
    0x10010: (None, {16: ('u32', 'reserved16', '')}),
    0x10011: ('GatherPoolAlloc', {8: ('u32', 'reserved8', ''), 12: ('u32', 'reserved12', ''), 16: ('u32', 'reserved16', '')}),
    0x10012: ('BindingTablePoolAlloc', {8: ('u32', 'reserved8', ''), 12: ('u32', 'reserved12', ''), 16: ('u32', 'reserved16', '')}),
    0x10013: ('BindIndirectBufferTess', {}),
    0x10014: (None, {12: ('u32', 'reserved12', '')}),
    0x10015: (None, {}),
    0x10016: (None, {}),
    0x10017: ('SkipDrawIfDepthResourceCleared', {}),
    0x10018: (None, {12: ('u32', 'reserved12', '')}),
    0x10019: (None, {}),
    0x1001a: (None, {}),
    0x1001b: (None, {}),
    0x1001c: (None, {}),
    0x1001d: (None, {12: ('u32', 'reserved12', ''), 16: ('u32', 'reserved16', '')}),
    0x1001e: (None, {12: ('u32', 'reserved12', '')}),
    0x1001f: (None, {12: ('u32', 'reserved12', '')}),
    0x10020: ('ConditionalResolveHiZMulti', {8: ('u32', 'count', ''), 24: ('u16', 'lo', 'range low'),
                                               26: ('u16', 'hi', 'range high'), 28: ('u32', 'shiftBase', 'used in a 1<<(n+base-1) expression'),
                                               29: ('u8', 'level', ''), 30: ('u8', 'flags', 'writer clears this byte'),
                                               48: ('u8', 'entries', 'count * 4 bytes, reserved then filled')}),
    0x10021: (None, {}),
}

BLIT = {
    0x30000: (None, {12: ('u32', 'resourceIndex', '')}),
    0x30001: (None, {32: ('u32', 'reserved32', ''), 36: ('u32', 'reserved36', ''), 40: ('u32', 'reserved40', ''), 44: ('u32', 'reserved44', '')}),
    0x30002: (None, {12: ('u32', 'resourceIndex', ''), 20: ('u32', 'reserved20', ''), 24: ('u32', 'reserved24', '')}),
    0x30003: (None, {}),
    0x30004: (None, 'VARIABLE'),
    0x30005: (None, {}),
}

COMPUTE = {
    0x40000: (None, {}),
    0x40001: (None, 'NESTED'),
    0x40002: (None, {32: ('u32', 'reserved32', '')}),
    0x40003: (None, {12: ('u32', 'reserved12', '')}),
    0x40004: (None, {16: ('u32', 'reserved16', '')}),
    0x40005: (None, {12: ('u32', 'reserved12', ''), 16: ('u32', 'reserved16', '')}),
    0x40006: (None, {12: ('u32', 'resourceIndex', 'must be non-zero'), 16: ('u32', 'reserved16', '')}),
    0x40007: (None, 'VARIABLE'),
    0x40008: (None, {}),
}

# Measured by matching the KBL dispatcher's arms to process_token_* names (decompiled at
# 0x1437c501); this is what proves the numbering is not simply Ice Lake's.
KBL_RENDER_NAMED = [
    (0x10000, 'BindCommandBuffer'), (0x10001, 'CommandBufferEnd'),
    (0x10003, 'IndirectStateBaseAddress'), (0x10006, 'BindDepthBuffer'),
    (0x10007, 'BindIndexBuffer'), (0x10008, 'BindIndirectBuffer'),
    (0x1000a, 'BindStencilBuffer'), (0x1000b, 'BindHiZBuffer'),
    (0x1000c, 'BindClearParam'), (0x1000f, 'VisibilityQueryBegin'),
    (0x10010, 'VisibilityQueryEnd'), (0x10012, 'GatherPoolAlloc'),
    (0x10013, 'BindingTablePoolAlloc'), (0x10014, 'BindIndirectBufferTess'),
    (0x10015, 'SkipDrawIfDepthResourceCleared'),
]

IOACCEL = ['DebugLog', 'DebugLogResource', 'DebugSleep', 'LockPeer', 'CollectTimeStamp',
           'PurgeResources', 'SetProtectionOptions', 'SignalSharedEvent', 'WaitSharedEvent']

DENOMINATOR = """\
/* Field-denominator note: offsets below are from the command base, so the first argument byte is
   at +8. `+4` holds the total command size, which the kernel uses to advance to the next command;
   it must be >= 8 and a multiple of 4. Nothing here is a guess: an offset whose meaning was not
   measured is called `reserved<offset>` rather than given a plausible name. */
"""


CTYPE = {'u32': 'uint32_t', 'u64': 'uint64_t', 'u16': 'uint16_t', 'u8': 'uint8_t'}


def emit_struct(name, fields, doc=None):
    out = []
    if doc:
        out.append(f'/* {doc} */')
    if not fields:
        out.append(f'struct {name} {{')
        out.append('    uint32_t reserved[1];  /* no argument field was observed being read */')
        out.append('};')
        return out
    last = 8
    body = []
    for off in sorted(fields):
        raw_ctype, field, note = fields[off]
        ctype = CTYPE[raw_ctype]
        if off > last:
            body.append(f'    uint8_t pad{last}[{off - last}];')
        decl = f'    {ctype} {field}[];' if field == 'entries' else f'    {ctype} {field};'
        body.append(decl + (f'  /* {note} */' if note else ''))
        width = {'uint64_t': 8, 'uint16_t': 2, 'uint8_t': 1}.get(ctype, 4)
        last = off + width
    out.append(f'struct {name} {{')
    out.append('    struct sIOAccelKernelCommand header;  /* token + size */')
    out.extend(body)
    out.append('};')
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.strip().splitlines()[0])
    ap.add_argument('--out', type=Path,
                    default=Path(__file__).resolve().parent.parent / 'abi/include/IntelMTLTokens.h')
    args = ap.parse_args(argv)

    lines = [
        '/* Intel Metal kernel-command tokens and payload frames.',
        ' *',
        ' * Generated by tools/gen_icl_tokens.py. Every value was read out of a shipping binary;',
        ' * see docs/11-intel-mtl-token-stream.md for the addresses each one came from.',
        ' *',
        ' * Do not edit by hand -- regenerate.',
        ' */',
        '#ifndef INTEL_MTL_TOKENS_H',
        '#define INTEL_MTL_TOKENS_H',
        '',
        '#include <stdint.h>',
        '',
        DENOMINATOR.rstrip(),
        '',
        'struct sIOAccelKernelCommand {',
        '    uint32_t token;',
        '    uint32_t size;',
        '};',
        '',
        '/* The token is class-tagged: (class << 16) | opcode.',
        ' *',
        ' * THE CLASS NUMBERING IS PER-GENERATION. These are the Ice Lake values; Kaby Lake uses',
        ' * 1/2/3 for the same three classes (verified in each kext own',
        ' * IGAccelCommandQueue::processSegmentKernelCommand). A token built with the wrong',
        ' * generation tag selects the wrong class silently. */',
        'enum IOAccelKernelCommandClassICL {',
        '    kClassICLRender  = 1,',
        '    kClassICLBlit    = 3,',
        '    kClassICLCompute = 4,',
        '};',
        '',
        'enum IOAccelKernelCommandClassKBL {',
        '    kClassKBLRender  = 1,',
        '    kClassKBLBlit    = 2,',
        '    kClassKBLCompute = 3,',
        '};',
        '',
    ]
    for label, table, enum_name in (('render', RENDER, 'IntelMTLRenderToken'),
                                    ('blit', BLIT, 'IntelMTLBlitToken'),
                                    ('compute', COMPUTE, 'IntelMTLComputeToken')):
        lines.append(f'/* {label}: {len(table)} opcodes, contiguous, from the {label} execute() dispatcher */')
        lines.append(f'enum {enum_name} {{')
        for tok in sorted(table):
            handler = table[tok][0]
            comment = f'  /* process_token_{handler} */' if handler else ''
            lines.append(f'    k{label.capitalize()}Token_{tok:05X} = 0x{tok:05X},{comment}')
        lines.append('};')
        lines.append('')
        for tok in sorted(table):
            handler, fields = table[tok]
            if fields == 'VARIABLE':
                lines.append(f'/* 0x{tok:05X}: variable-length list -- {{u32 count; u32 limit; u8 entries[count][8]}}')
                lines.append(' * bounded by 8*count + 20, entries from +20, count <= limit. */')
                lines.append(f'struct sIntel{label.capitalize()}Token{tok:05X}Args {{')
                lines.append('    struct sIOAccelKernelCommand header;')
                lines.append('    uint32_t count;')
                lines.append('    uint32_t limit;')
                lines.append('    uint8_t  entries[];  /* count * 8 bytes */')
                lines.append('};')
                lines.append('')
                continue
            if fields == 'NESTED':
                lines.append(f'/* 0x{tok:05X}: reserves 4*count + 28 bytes and continues the command walk at +28. */')
                lines.append(f'struct sIntel{label.capitalize()}Token{tok:05X}Args {{')
                lines.append('    struct sIOAccelKernelCommand header;')
                lines.append('    uint32_t value12;')
                lines.append('    uint32_t flag16;')
                lines.append('    uint16_t zero24;')
                lines.append('    uint16_t zero26;')
                lines.append('    uint8_t  nested[];  /* 4 * count bytes of further commands */')
                lines.append('};')
                lines.append('')
                continue
            if not fields:
                continue
            name = f'sIntel{label.capitalize()}Token{tok:05X}Args'
            lines.extend(emit_struct(name, fields))
            lines.append('')
    lines.append('/* Kaby Lake token ranges, measured from ITS three execute() dispatchers. These are')
    lines.append(' * ranges only: the per-token handler names below are NOT copied across from Ice Lake,')
    lines.append(' * because the two generations disagree about what a number means from 0x1000c onward')
    lines.append(' * (see docs/11). An unlabelled number here means "a token exists at this value". */')
    for enum_name, base, count, note in (('IntelMTLRenderTokenKBL', 0x10000, 24, 'render'),
                                         ('IntelMTLBlitTokenKBL', 0x20000, 8, 'blit'),
                                         ('IntelMTLComputeTokenKBL', 0x30000, 7, 'compute')):
        lines.append(f'enum {enum_name} {{  /* {note}: {count} opcodes */')
        for i in range(count):
            lines.append(f'    k{note.capitalize()}TokenKBL_{base + i:05X} = 0x{base + i:05X},')
        lines.append('};')
        lines.append('')
    lines.append('/* Kaby Lake render opcodes whose handler was measured by name (the stable prefix plus')
    lines.append(' * the ones that moved). Everything else in the KBL enums above is a bare range. */')
    lines.append('enum IntelMTLRenderTokenKBLNamed {')
    for tok, handler in KBL_RENDER_NAMED:
        lines.append(f'    kRenderTokenKBL_{tok:05X}_{handler} = 0x{tok:05X},')
    lines.append('};')
    lines.append('')
    lines.append('/* IOAccel-level commands, no class tag. Names are the ones that survive in the kernel\'s')
    lines.append(' * own log strings (eIOAccelKernelCommands); the numbering is read off the arms of')
    lines.append(' * IOAccelCommandQueue::processSegmentKernelCommand. Only 0..2 are handled by the base class. */')
    lines.append('enum IOAccelKernelCommandToken {')
    for i, name in enumerate(IOACCEL):
        lines.append(f'    kIOAccelKernelCommand{name} = {i},')
    lines.append('};')
    lines.append('')
    lines.append('/* Size gates, read from the arms of IOAccelCommandQueue::processKernelCommand')
    lines.append(' * (0x148898fc) and processSegmentKernelCommand (0x14888c58). Tokens 0..2 are handled')
    lines.append(' * at segment level; 3..13 at command level. -1 means the arm read no size field. */')
    lines.append('enum IOAccelKernelCommandMinBytes {')
    gates = {0: 8, 1: 16, 2: 8, 3: 8, 6: 1, 8: 8, 9: 4, 10: 8, 11: 1, 12: 1, 13: 1}
    for tok in sorted(gates):
        lines.append(f'    kIOAccelKernelCommandMinBytes_{tok} = {gates[tok]},')
    lines.append('};')
    lines.append('')
    lines.append('/* Which tokens each entry point handles, measured from the two switches. */')
    lines.append('#define kIOAccelSegmentLevelTokens  "0,1,2"')
    lines.append('#define kIOAccelCommandLevelTokens  "3,4,5,6,7,8,9,10,11,12,13"')
    lines.append('')
    lines.append('#endif /* INTEL_MTL_TOKENS_H */')
    args.out.parent.mkdir(parents=True, exist_ok=True)
    text = '\n'.join(lines) + '\n'
    args.out.write_text(text, encoding='utf-8')
    total = len(RENDER) + len(BLIT) + len(COMPUTE) + len(IOACCEL)
    # Count newlines in the TEXT, not entries in `lines`: several entries carry embedded
    # newlines for struct bodies, so len(lines) undercounts the file by exactly as many.
    # (Before this fix the tool reported 428 for a 431-line header.)
    print(f'wrote {args.out} ({text.count(chr(10))} lines, {total} tokens)')
    # A generated header that does not compile is worse than no header: check it if a C
    # compiler is on PATH, and say so plainly when one is not.
    for cc in ('gcc', 'clang', 'cc'):
        try:
            proc = subprocess.run([cc, '-fsyntax-only', '-x', 'c', str(args.out)],
                                  capture_output=True, text=True)
        except FileNotFoundError:
            continue
        if proc.returncode == 0:
            print(f'syntax check: OK ({cc})')
        else:
            detail = proc.stderr.strip()[:600]
            print(f'syntax check: FAILED ({cc})')
            print(detail)
        break
    else:
        print('syntax check: no C compiler on PATH, header not compiled')


if __name__ == '__main__':
    main()
