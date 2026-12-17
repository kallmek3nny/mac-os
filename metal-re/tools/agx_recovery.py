#!/usr/bin/env python3
"""Recover missing 26B131 AGX Metal code and retain the exception and dispatch evidence."""

import argparse
from bisect import bisect_left, bisect_right
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path

import capstone as cs

from instruction_map import Coverage, database, export, sections, verify
from metal_coverage import build_index, landing_pads, read_map
from metal_recovery import switch


G13G = 'e8b3e9e86c123e21420cdecb8f8e0432b1469be37436efde7c974673da5fbfda'
G13G_SURVEY = '0dd8fe33a851d316e6ea4c4981452ca1b106340a68162667a33699838fe0100a'
IOGPU = 'adeb6eb094542c4950d1f0c4d4ffa44f22758113b58aae4dede395156f8a6c86'
IOGPU_SURVEY = 'e1e7524a1d60dd891e7c7cda729089568127744dc79b4a91b0ab0c5b550f3087'
SURVEYS = {G13G: G13G_SURVEY, IOGPU: IOGPU_SURVEY}
RESUME = 0x25002c590
TERMINATE = 0x248b5ac04
IOGPU_RESUME = 0x198104280
STACK_FAIL = 0x25002cb70
ENDPOINTS = {RESUME: '_Unwind_Resume', IOGPU_RESUME: '_Unwind_Resume',
             TERMINATE: '__clang_call_terminate', STACK_FAIL: '__stack_chk_fail'}
IMPORTS = {RESUME: '_Unwind_Resume', 0x25002d1c0: 'objc_release',
           0x25002cda0: 'dispatch_release', 0x25002d2e0: 'os_unfair_lock_unlock',
           0x25002ca40: '_ZdlPv', 0x25002c8e0: '_ZNSt3__16localeD1Ev',
           0x25002c880: '_ZNSt3__15mutexD1Ev', 0x25002d110: 'objc_destroyWeak',
           0x25002c720: '_ZNSt3__113basic_filebufIcNS_11char_traitsIcEEED1Ev',
           0x25002c540: '_Block_object_dispose', 0x25002ced0: 'free',
           0x25002c790: 'ostream_sentry_destructor', 0x25002cad0: '__cxa_begin_catch',
           0x25002c7a0: 'ostream_destructor',
           0x25002c900: 'ios_set_badbit_and_consider_rethrow', 0x25002cae0: '__cxa_end_catch',
           0x25002ca60: 'typed_operator_delete', 0x25002c870: 'mutex_unlock',
           0x25002c840: 'shared_weak_count_destructor', 0x25002c9c0: 'basic_ios_destructor',
           STACK_FAIL: '___stack_chk_fail', 0x25002cfd0: '_memmove'}
IOGPU_IMPORTS = {IOGPU_RESUME: '_Unwind_Resume', 0x198104230: '_Block_object_dispose',
                 0x198111180: '_ZdlPv', 0x1981048b0: 'os_unfair_lock_unlock'}


def split_gaps(gaps, starts):
    """A single unclaimed range can contain a landing pad, a table and several functions."""
    for lo, hi, _, _ in gaps:
        left = bisect_right(starts, lo)
        right = bisect_left(starts, hi)
        cuts = [lo, *starts[left:right], hi]
        yield from zip(cuts, cuts[1:])


def original_map(path, data, text, digest):
    start, end, off, _ = text
    marks = Coverage([text])
    failed = []
    entries = set()
    for record in read_map(path, digest, 'all-functions'):
        entry = record['entry']
        if entry in entries:
            raise ValueError(f'duplicate function {entry:#x}')
        entries.add(entry)
        if not record.get('code'):
            failed.append(entry)
        for row in record['rows']:
            pc, raw, mnemonic = row[:3]
            pos = off + pc - start
            if (not start <= pc < end or pc % 4 or len(raw) != 8 or not mnemonic or
                    data[pos:pos+4].hex() != raw):
                raise ValueError(f'unverified AGX word at {pc:#x}')
            marks.add(row)
    _, gaps = marks.finish()
    return marks, gaps, entries, failed


def checked_blocks(data, text, intervals, starts, names, pads, tables, marks):
    start, end, off, _ = text
    decoder = cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_ARM)
    blocks = []
    table_addresses = set()
    known = set(starts)
    for lo, hi in intervals:
        if not start <= lo < hi <= end or lo % 4 or hi % 4:
            raise ValueError(f'unaligned or unmapped interval {lo:#x}')
        if lo in tables:
            if lo in pads or lo + len(tables[lo]['targets'])*4 != hi:
                raise ValueError(f'conflicting table extent at {lo:#x}')
            table_addresses.update(range(lo, hi, 4))
            continue
        if lo in pads:
            kind = 'landing_pad'
        elif lo in known and lo in names:
            kind = 'function'
        else:
            raise ValueError(f'no entry evidence at {lo:#x}')
        pos = off + lo - start
        insns = list(decoder.disasm_lite(data[pos:pos+hi-lo], lo))
        if len(insns)*4 != hi-lo or any(mn == 'udf' for _, _, mn, _ in insns):
            raise ValueError(f'incomplete decode at {lo:#x}')
        sites = {pc: pads[pc] for pc in range(lo, hi, 4) if pc in pads}
        owners = {site[0] for group in sites.values() for site in group}
        if kind == 'landing_pad' and len(owners) != 1:
            raise ValueError(f'ambiguous exception owner at {lo:#x}')
        block = dict(entry=lo, end=hi, kind=kind, name=names.get(lo), pads=sites,
                     owner=next(iter(owners)) if owners else lo)
        pc, _, mnemonic, operand = insns[-1]
        if kind == 'landing_pad':
            if mnemonic == 'bl' and int(operand.lstrip('#'), 0) in ENDPOINTS:
                block['terminal'] = int(operand.lstrip('#'), 0)
            elif ((mnemonic == 'mov' or (mnemonic == 'bl' and int(operand.lstrip('#'), 0) in IMPORTS))
                  and hi < end and marks[hi-start] in (3, 4) and hi not in known):
                block['continuation'] = hi
            else:
                raise ValueError(f'unconfirmed exception exit at {pc:#x}')
        blocks.append(block)
    code = {pc for b in blocks for pc in range(b['entry'], b['end'], 4)}

    def is_code(pc):
        return start <= pc < end and pc % 4 == 0 and (marks[pc-start] in (3, 4) or pc in code)

    for tab in tables.values():
        if not is_code(tab['branch']) or any(not is_code(x) for x in tab['targets']):
            raise ValueError(f'unresolved switch at {tab["branch"]:#x}')
    if any(not is_code(x) for x in pads) or any(not is_code(x) for x in known - tables.keys()):
        raise ValueError('unresolved function or landing pad')
    if (code & table_addresses or any(marks[pc-start] for pc in code | table_addresses)
            or len(code | table_addresses)*4 != marks.count(0)):
        raise ValueError('gap partition does not cover the original gaps')
    return blocks


def plan(image, original, survey):
    import ida_nalt  # imported only when an IDA database is open
    import ida_name

    data = image.read_bytes()
    raw = survey.read_bytes()
    digest = sha256(data).hexdigest()
    if digest not in SURVEYS or sha256(raw).hexdigest() != SURVEYS[digest]:
        raise ValueError('expected a matched 26B131 image and symbol survey')
    metadata = json.loads(raw)
    names = {a: k for k, a in metadata['symbols']}
    starts = sorted(set(metadata['function_starts']))
    text, = sections(data)[1]
    pads = landing_pads(data, text)
    coverage, gaps, entries, failed = original_map(original, data, text, digest)
    intervals = list(split_gaps(gaps, starts))
    tables = {}
    for lo, hi in intervals:
        label = ida_name.get_name(lo)
        if not label.startswith('jpt_'):
            continue
        branch = int(label[4:], 16)
        info = ida_nalt.get_switch_info(branch)
        if (not info or info.jumps != lo or info.elbase != branch - 8 or
                info.get_jtable_element_size() != 4 or lo + 4*info.get_jtable_size() != hi):
            raise ValueError(f'unconfirmed table at {lo:#x}')
        tables[lo] = switch(data, text, lo, branch, info.get_jtable_size())
    blocks = checked_blocks(data, text, intervals, starts, names, pads, tables, coverage.marks[0])
    shared = set(starts) - entries - tables.keys() - {b['entry'] for b in blocks}
    return dict(sha256=digest, original=str(original.resolve()), survey_sha256=SURVEYS[digest],
                tables=list(tables.values()), blocks=blocks, failed=failed, shared=sorted(shared),
                landing_pads=pads, original_entries=len(entries), original_gaps=len(gaps))


def require_image(data, job):
    if (job['sha256'] not in SURVEYS or sha256(data).hexdigest() != job['sha256'] or
            job['survey_sha256'] != SURVEYS[job['sha256']]):
        raise ValueError('image or survey mismatch')


def iogpu_boundary(data, regions):
    """The last BL calls __assert_rtn. The next four bytes are outside __text."""
    import ida_auto
    import ida_funcs
    import ida_segment
    import idc

    if sha256(data).hexdigest() != IOGPU:
        raise ValueError('expected 26B131 IOGPU')
    if not ida_segment.add_segm(0, 0x198104000, 0x198105000, 'assert_stub', 'XTRN'):
        raise ValueError('cannot register assertion stub')
    idc.set_name(0x1981042a0, '___assert_rtn')
    if not idc.SetType(0x1981042a0, 'void __noreturn assert_rtn(const char *, const char *, int, const char *);'):
        raise ValueError('cannot set assertion prototype')
    ida_auto.auto_wait()
    entry = 0x193f4aa78
    end = regions[0][1]
    if idc.get_func_attr(entry, idc.FUNCATTR_END) != end and not ida_funcs.set_func_end(entry, end):
        raise ValueError('could not restore final IOGPU boundary')
    ida_auto.auto_wait()


def rejoin_iogpu(image, original, survey, output):
    """Join split cold paths only when the call returns to an in-function branch."""
    from bisect import bisect_right
    import re

    data = image.read_bytes()
    meta = survey.read_bytes()
    if sha256(data).hexdigest() != IOGPU or sha256(meta).hexdigest() != IOGPU_SURVEY:
        raise ValueError('expected IOGPU and its symbol survey')
    starts = sorted(json.loads(meta)['function_starts'])
    spans, baseline = {}, {}
    for rec in read_map(original, IOGPU, 'all-functions'):
        baseline.update((r[0], r[1]) for r in rec['rows'])
        pc = rec['entry']
        for line in rec.get('code', []):
            match = re.search(r'JUMPOUT\((0x[0-9a-fA-F]+)', line)
            if not match:
                continue
            target = int(match[1], 16)
            if not starts[0] <= target < starts[-1]:
                continue
            i = bisect_right(starts, pc)
            lo, hi = starts[i-1], starts[i]
            if not lo <= target < hi and (lo, target) != (0x193f38850, 0x193f38efc):
                raise ValueError(f'unexpected local jump at {pc:#x}')
            spans[lo] = (pc, hi)
    if len(spans) != 30:
        raise ValueError('incomplete IOGPU fragment selection')

    def prepare(data, regions):
        import ida_auto
        import ida_funcs as fn
        import ida_segment
        import ida_xref
        import idc

        for addr in (0x198104000, 0x198111000):
            if not ida_segment.add_segm(0, addr, addr+4096, f'import_{addr:x}', 'XTRN'):
                raise ValueError('could not declare IOGPU imports')
        for addr, name, proto in (
                (0x198104430, '_dispatch_once', 'void once(void *, void *);'),
                (0x1981110a0, '_MTLReportFailure', 'void report(void *, const char *, int, void *, ...);'),
                (0x198111090, '_MTLReleaseAssertionFailure', 'void __noreturn failure(void *, int, void *, ...);')):
            if not idc.set_name(addr, name) or not idc.SetType(addr, proto):
                raise ValueError(f'could not set external name or type at {addr:#x}')
        ida_auto.auto_wait()
        for lo, (pc, hi) in spans.items():
            if pc == lo:
                continue
            if idc.print_insn_mnem(pc-4) != 'BL':
                raise ValueError(f'missing call at {pc-4:#x}')
            helper = idc.get_operand_value(pc-4, 0)
            if fn.get_func_start(pc) == pc and not fn.del_func(pc):
                raise ValueError(f'cannot release fragment at {pc:#x}')
            for addr in (helper, lo):
                flags = idc.get_func_attr(addr, idc.FUNCATTR_FLAGS)
                idc.set_func_attr(addr, idc.FUNCATTR_FLAGS, flags & ~(fn.FUNC_NORET | fn.FUNC_NORET_PENDING))
            ida_xref.add_cref(pc-4, pc, ida_xref.fl_F | ida_xref.XREF_USER)
            if fn.get_func_start(pc) != lo and not fn.set_func_end(lo, hi):
                raise ValueError(f'cannot join fragment at {pc:#x}')
        ida_auto.auto_wait()
        return spans.keys()

    export(image, output, recover=prepare)
    proof = verify(output, image, lift=True)
    for rec in read_map(output, IOGPU, 'selected'):
        lo = rec['entry']
        _, hi = spans.pop(lo)
        if (not rec.get('code') or any('may be wrong' in l or 'JUMPOUT(0x193F' in l for l in rec['code']) or
                {r[0]: r[1] for r in rec['rows']} != {pc: baseline[pc] for pc in range(lo, hi, 4)}):
            raise ValueError(f'incomplete rejoin at {lo:#x}')
    if spans:
        raise ValueError('missing rejoined listings')
    with output.with_suffix('.verification.json').open('x') as stream:
        json.dump(proof, stream, indent=2)
    return proof


def isolate_blocks(data, regions, job):
    """Create exact analysis fragments on the temporary IDA copy only."""
    import ida_auto
    import ida_bytes
    import ida_funcs
    import ida_segment
    import ida_ua
    import idautils
    import idc

    require_image(data, job)
    text, = regions
    gpu = job['sha256'] == G13G
    imports = IMPORTS if gpu else IOGPU_IMPORTS
    for page in sorted({pc & ~4095 for pc in imports}):
        if not ida_segment.add_segm(0, page, page + 4096, f'import_{page:x}', 'XTRN'):
            raise ValueError('could not declare shared cache imports')
    for pc, name in imports.items():
        idc.set_name(pc, name)
    for target in ((RESUME, TERMINATE) if gpu else (IOGPU_RESUME,)):
        if not idc.SetType(target, 'void __noreturn cleanup(void *exception);'):
            raise ValueError(f'could not set cleanup prototype at {target:#x}')
    if gpu:
        if not idc.SetType(STACK_FAIL, 'void __noreturn stack_failure(void);'):
            raise ValueError('could not type stack failure')
        if not idc.SetType(0x25002cfd0, 'void *memmove(void *, const void *, unsigned long long);'):
            raise ValueError('could not type memmove')
    ida_auto.auto_wait()
    # Clear fragment ownership before creating any supplemental functions.
    # Several intervals can belong to one IDA function. Its original listing
    # remains in the baseline map, along with any shared continuation.
    blocks = job['blocks']
    owners = set()
    last = text[0]
    for block in blocks:
        lo, hi = block['entry'], block['end']
        if not last <= lo < hi <= text[1] or lo % 4 or hi % 4:
            raise ValueError(f'invalid block at {lo:#x}')
        last = hi
        owners.update(idautils.Functions(lo, hi))
    for entry in sorted(owners, reverse=True):
        if ida_funcs.get_func_start(entry) == entry and not ida_funcs.del_func(entry):
            raise ValueError(f'failed to detach enclosing function at {entry:#x}')
    for block in blocks:
        lo, hi = block['entry'], block['end']
        ida_bytes.del_items(lo, ida_bytes.DELIT_SIMPLE, hi - lo)
        pc = lo
        while pc < hi:
            size = ida_ua.create_insn(pc)
            if not size or pc + size > hi:
                raise ValueError(f'could not decode block at {pc:#x}')
            pc += size
        if not ida_funcs.add_func(lo, hi) and ida_funcs.get_func_start(lo) != lo:
            raise ValueError(f'could not create block at {lo:#x}')
        if lo == 0x2487399f8:
            idc.set_name(lo, 'ADSCommandEncoder_setBytes')
            if not idc.SetType(lo, 'void setBytes(void *encoder, const void *bytes, unsigned long long size, unsigned long long index);'):
                raise ValueError('could not type setBytes')
    ida_auto.auto_wait()
    for block in blocks:
        lo, hi = block['entry'], block['end']
        # IDA sometimes rediscovers a shared tail. Preserve it as a second
        # owner and verify its bytes independently during the merge.
        if (lo, hi) not in idautils.Chunks(lo):
            raise ValueError(f'IDA changed block extent at {lo:#x}')
    return [b['entry'] for b in blocks]


def check_supplement(job, path):
    blocks = {b['entry']: b for b in job['blocks']}
    for record in read_map(path, job['sha256'], 'selected'):
        entry = record['entry']
        block = blocks.pop(entry)
        expected = range(entry, block['end'], 4)
        if (not record.get('code') or [r[0] for r in record['rows'] if r[0] in expected] != list(expected)
                or any(len(r[1]) != 8 or not r[2] for r in record['rows'])):
            raise ValueError(f'incomplete supplemental listing at {entry:#x}')
    if blocks:
        raise ValueError(f'missing supplement at {min(blocks):#x}')


def supplement(image, job, output):
    export(image, output, recover=lambda data, regions: isolate_blocks(data, regions, job))
    proof = verify(output, image, lift=True)
    check_supplement(job, output)
    with output.with_suffix('.verification.json').open('x', encoding='utf8') as stream:
        json.dump(proof, stream, indent=2)
    return proof


def retry(image, job, entry, output):
    def prepare(data, regions):
        import ida_hexrays as hx
        import ida_auto
        import ida_segment
        import idc
        require_image(data, job)
        if job['sha256'] != G13G or entry not in job['failed'] or not hx.change_hexrays_config('MAX_FUNCSIZE = 128'):
            raise ValueError(f'unavailable retry at {entry:#x}')
        if not ida_segment.add_segm(0, 0x25002c000, 0x25002e000, 'AGX_imports', 'XTRN'):
            raise ValueError('cannot register G13G imports')
        for pc, name, declaration in (
                (RESUME, '_Unwind_Resume', 'void __noreturn resume(void *exception);'),
                (STACK_FAIL, '___stack_chk_fail', 'void __noreturn fail(void);'),
                (0x25002cb20, '___cxa_guard_release', 'void release(void *guard);')):
            idc.set_name(pc, name)
            if not idc.SetType(pc, declaration):
                raise ValueError(f'failed to set type at {pc:#x}')
        ida_auto.auto_wait()
        return [entry]

    export(image, output, recover=prepare)
    proof = verify(output, image, lift=True)
    if proof['totals']['listings'] != 1:
        raise ValueError(f'no listing for {entry:#x}')
    with output.with_suffix('.verification.json').open('x', encoding='utf8') as stream:
        json.dump(proof, stream, indent=2)
    return proof


def trace_cleanup(data, text, heads, blocks):
    """Walk normal successors from each recovered LSDA entry. Calls are opaque."""
    start, end, off, _ = text
    decoder = cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_ARM)
    decoder.detail = True
    cache = {}

    def successors(pc):
        if pc in cache:
            return cache[pc]
        if not start <= pc < end or pc % 4 or heads[(pc-start)//4] != 1:
            raise ValueError(f'cleanup path leaves mapped code at {pc:#x}')
        pos = off + pc - start
        ins = next(decoder.disasm(data[pos:pos+4], pc), None)
        if not ins:
            raise ValueError(f'no decode for cleanup at {pc:#x}')
        op = ins.mnemonic
        edges = [pc + 4]
        call = terminal = None
        if op == 'bl':
            call = ins.operands[0].imm
            terminal = ENDPOINTS.get(call)
        elif op == 'b':
            edges = [ins.operands[0].imm]
        elif op.startswith(('b.', 'cb', 'tb')):
            edges.append(ins.operands[-1].imm)
        elif op in ('ret', 'retab', 'retaa'):
            terminal = op
        elif op.startswith(('br', 'udf', 'blr')):
            raise ValueError(f'unresolved cleanup transfer at {pc:#x}')
        cache[pc] = (edges if not terminal else [], terminal, call)
        return cache[pc]

    paths = {}
    for block in blocks:
        for key in block['pads']:
            pad = int(key)
            todo = [pad]
            seen, exits, calls, branches = set(), {}, {}, {}
            while todo:
                pc = todo.pop()
                if pc in seen:
                    continue
                seen.add(pc)
                edges, terminal, call = successors(pc)
                if terminal:
                    exits[hex(pc)] = terminal
                if call:
                    calls[hex(pc)] = dict(target=hex(call), name=IMPORTS.get(call) or IOGPU_IMPORTS.get(call)
                                          or ENDPOINTS.get(call))
                if edges and edges != [pc+4]:
                    branches[hex(pc)] = list(map(hex, edges))
                todo.extend(edges)
            if not exits:
                raise ValueError(f'cleanup has no identified exit at {pad:#x}')
            paths[pad] = dict(owner=hex(block['owner']), addresses=list(map(hex, sorted(seen))),
                              exits=exits, calls=calls, branches=branches)
    return paths


def merge(image, original, job, supplemental, retries, output, typed=None):
    """Check that every physical word has one classification and a successful listing."""
    data = image.read_bytes()
    require_image(data, job)
    digest = job['sha256']
    text, = sections(data)[1]
    start, end, _, _ = text
    check_supplement(job, supplemental)
    pads = landing_pads(data, text)
    if json.loads(json.dumps(pads)) != job['landing_pads']:
        raise ValueError('landing-pad metadata differs from the image')
    expected = set(job['failed'])
    heads = bytearray((end-start)//4)
    primary = {}
    future = {b['continuation']: [] for b in job['blocks'] if 'continuation' in b}
    for rec in read_map(original, digest, 'all-functions'):
        entry = rec['entry']
        if not rec.get('code'):
            primary[entry] = [(r[0], r[1]) for r in rec['rows']]
        for pc, raw, mnemonic, *_ in rec['rows']:
            if pc % 4 or not start <= pc < end or not mnemonic or len(raw) != 8:
                raise ValueError(f'bad instruction at {pc:#x}')
            heads[(pc-start)//4] = 1
            if pc in future:
                future[pc].append(entry)
    if primary.keys() != expected:
        raise ValueError('original listing failures differ from the plan')
    original_words = heads.count(1)
    for block in job['blocks']:
        lo, hi = block['entry'], block['end']
        if not start <= lo < hi <= end or lo % 4 or hi % 4:
            raise ValueError(f'invalid block at {lo:#x}')
        i, j = (lo-start)//4, (hi-start)//4
        if any(heads[i:j]):
            raise ValueError(f'fragment overlaps code at {lo:#x}')
        if 'continuation' in block:
            if block['continuation'] != hi or not future.get(hi):
                raise ValueError(f'unknown continuation at {hi:#x}')
            block['continuation_owners'] = future[hi]
        heads[i:j] = b'\1' * (j-i)
    for table in job['tables']:
        actual = switch(data, text, table['table'], table['branch'], len(table['targets']))
        if actual != table or any(not heads[(pc-start)//4] for pc in [table['branch'], *table['targets']]):
            raise ValueError(f'invalid switch at {table["branch"]:#x}')
        i = (table['table']-start)//4
        j = i + len(table['targets'])
        if any(heads[i:j]):
            raise ValueError('switch overlaps code or another switch')
        heads[i:j] = b'\2' * (j-i)
    if 0 in heads or any(heads[(pc-start)//4] != 1 for pc in pads):
        raise ValueError('unclassified word or missing landing pad')
    paths = trace_cleanup(data, text, heads, job['blocks'])
    if set(paths) != {pad for pad in pads if any(b['entry'] <= pad < b['end'] for b in job['blocks'])}:
        raise ValueError('incomplete cleanup entry set')
    additional = []
    for path in retries:
        records = list(read_map(path, digest, 'selected'))
        if not records or any(not rec.get('code') or rec.get('error') for rec in records):
            raise ValueError(f'retry failed in {path}')
        for rec in records:
            entry = rec['entry']
            if entry not in expected or primary[entry] != [(r[0], r[1]) for r in rec['rows']]:
                raise ValueError(f'unexpected retry or changed boundaries at {entry:#x}')
            expected.remove(entry)
        additional.append(('retry', path, 'selected'))
    if expected:
        raise ValueError(f'missing retry for {min(expected):#x}')
    counts = dict(text_bytes=end-start, instructions=heads.count(1), table_bytes=heads.count(2)*4,
                  tables=len(job['tables']), original_instructions=original_words,
                  supplemental_instructions=heads.count(1)-original_words, landing_pads=len(pads),
                  sites=sum(map(len, pads.values())), continuations=len(future),
                  cleanup_entries=len(paths), exits=Counter(exit_ for item in paths.values()
                                                           for exit_ in set(item['exits'].values())))
    if typed:
        corrected = {0x2487399f8, 0x248bc5bc4}
        prior = {r['entry']: r for r in read_map(supplemental, digest, 'selected') if r['entry'] in corrected}
        for rec in read_map(typed, digest, 'selected'):
            pc = rec['entry']
            if (pc not in prior or not rec.get('code') or any('JUMPOUT(' in l for l in rec['code']) or
                    [r[:2] for r in rec['rows']] != [r[:2] for r in prior.pop(pc)['rows']]):
                raise ValueError(f'inconsistent typed listing at {pc:#x}')
            corrected.remove(pc)
        if corrected:
            raise ValueError('missing typed listings')
        additional.append(('typed', typed, 'selected'))
    job.update(arch='arm64', totals=counts, cleanup_paths=paths, padding=[], displaced=[])
    result = build_index(image, original, None, supplemental, job, output, additional)
    with output.with_suffix('.coverage.json').open('x', encoding='utf8') as stream:
        json.dump(dict(summary=result, plan=job), stream, separators=(',', ':'))
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    for name, fields in (('iogpu', 'image output'), ('rejoin', 'image original survey output'),
                         ('plan', 'image original survey output'),
                         ('supplement', 'image plan output'), ('retry', 'image plan output'),
                         ('index', 'image original plan supplement output')):
        cmd = commands.add_parser(name)
        for field in fields.split():
            cmd.add_argument(field, type=Path)
        if name == 'iogpu':
            cmd.add_argument('--resume', type=Path)
        if name == 'retry':
            cmd.add_argument('entry', type=lambda x: int(x, 0))
        if name == 'index':
            cmd.add_argument('--retry', type=Path, action='append', default=[])
            cmd.add_argument('--typed', type=Path, help='two corrected G13G function listings')
    args = parser.parse_args()
    if args.command == 'iogpu':
        export(args.image, args.output, resume=args.resume, prepare_database=iogpu_boundary)
        result = verify(args.output, args.image, lift=True)
        with args.output.with_suffix('.verification.json').open('x') as stream:
            json.dump(result, stream, indent=2)
    elif args.command == 'rejoin':
        result = rejoin_iogpu(args.image, args.original, args.survey, args.output)
    elif args.command == 'plan':
        data = args.image.read_bytes()
        with database(args.image, data, sections(data)[1]):
            job = plan(args.image, args.original, args.survey)
        with args.output.open('x', encoding='utf8') as stream:
            json.dump(job, stream, separators=(',', ':'))
        result = dict(blocks=len(job['blocks']), tables=len(job['tables']), failed=list(map(hex, job['failed'])))
    else:
        job = json.loads(args.plan.read_bytes())
        if args.command == 'retry':
            result = retry(args.image, job, args.entry, args.output)
        elif args.command == 'supplement':
            result = supplement(args.image, job, args.output)
        else:
            result = merge(args.image, args.original, job, args.supplement, args.retry, args.output, args.typed)
    print(json.dumps(result))


if __name__ == '__main__':
    main()
