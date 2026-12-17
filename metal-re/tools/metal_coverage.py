#!/usr/bin/env python3
"""Reconcile Metal's saved instruction maps with exception and switch metadata."""

from collections import defaultdict
from hashlib import sha256
from pathlib import Path
import argparse
import gzip
import json
import re
import sqlite3
import struct

from instruction_map import database, export, instruction_effects, kc, sections, verify
from metal_recovery import ARM, SURVEY, switch


def _uleb(data, pos, limit):
    value = 0
    for shift in range(0, 64, 7):
        if pos >= limit:
            break
        byte = data[pos]
        pos += 1
        value |= (byte & 127) << shift
        if byte < 128 and value < 1 << 64:
            return value, pos
    raise ValueError('truncated or oversized LSDA integer')


def call_sites(data, start, limit):
    """Itanium LSDA as emitted in the 26B131 Metal images, offsets from entry."""
    if not 0 <= start < start + 2 < limit <= len(data) or data[start] != 0xff:
        raise ValueError('missing or unsupported landing-pad base')
    encoding = data[start + 1]
    pos = start + 2
    if encoding == 0x9b:
        _, pos = _uleb(data, pos, limit)
    elif encoding != 0xff:
        raise ValueError('unsupported exception type table')
    if pos >= limit or data[pos] != 1:
        raise ValueError('expected ULEB128 call sites')
    size, pos = _uleb(data, pos + 1, limit)
    end = pos + size
    if end > limit:
        raise ValueError('LSDA call-site table outside record')
    while pos < end:
        offset, pos = _uleb(data, pos, end)
        length, pos = _uleb(data, pos, end)
        pad, pos = _uleb(data, pos, end)
        action, pos = _uleb(data, pos, end)
        if pad:
            yield offset, length, pad, action


def landing_pads(data, text):
    """Follow the first-level compact unwind LSDA indexes to __gcc_except_tab."""
    image = kc.parse_image(data, 0)
    segment = next(s for s in image['segments'] if s['name'] == '__TEXT')
    base = segment['vmaddr']

    def read(name):
        section = next(s for s in image['sections'] if s['name'] == '__TEXT,' + name)
        delta = section['addr'] - base
        offset = segment['fileoff'] + delta
        if delta < 0 or delta + section['size'] > segment['filesize'] or offset + section['size'] > len(data):
            raise ValueError(f'invalid {name} extent')
        return section['addr'], data[offset:offset + section['size']]

    _, unwind = read('__unwind_info')
    table_base, table = read('__gcc_except_tab')
    version, _, _, _, _, pos, count = struct.unpack_from('<7I', unwind)
    if version != 1 or count < 2 or pos + count * 12 > len(unwind):
        raise ValueError('invalid compact unwind index')
    index = list(struct.iter_unpack('<3I', unwind[pos:pos + count * 12]))
    records = []
    for (lo, _, first), (hi, _, end) in zip(index, index[1:]):
        if not 0 <= first <= end <= len(unwind) or (end - first) % 8:
            raise ValueError('invalid LSDA index')
        for offset, pointer in struct.iter_unpack('<II', unwind[first:end]):
            if not lo <= offset < hi or not text[0] <= base + offset < text[1]:
                raise ValueError('LSDA function outside index range')
            records.append((base + offset, base + pointer - table_base))
    positions = sorted({pos for _, pos in records})
    limits = dict(zip(positions, positions[1:] + [len(table)]))
    pads = defaultdict(list)
    for entry, pos in records:
        for start, size, pad, action in call_sites(table, pos, limits[pos]):
            if entry + start + size > text[1] or entry + pad >= text[1]:
                raise ValueError(f'exception range outside text at {entry:#x}')
            pads[entry + pad].append((entry, entry + start, size, action))
    return dict(pads)


def rosetta_switch(decoder, data, text, table, branch, count, load, address):
    """Validate the x86 signed offset load, target addition and indirect jump."""
    from capstone.x86 import X86_OP_MEM, X86_OP_REG, X86_REG_RIP

    start, end, off, _ = text

    def at(pc):
        if not start <= pc < end:
            raise ValueError(f'bad dispatch address {pc:#x}')
        pos = off + pc - start
        return next(decoder.disasm(data[pos:pos + min(end - pc, 15)], pc, count=1))

    if not start <= address < load < branch < end or not start <= table < table + 4 * count <= end:
        raise ValueError(f'invalid switch bounds at {branch:#x}')
    lea, read, jump = map(at, (address, load, branch))
    add = at(load + read.size)
    if (lea.mnemonic != 'lea' or lea.operands[1].type != X86_OP_MEM or
            lea.operands[1].mem.base != X86_REG_RIP or address + lea.size + lea.operands[1].mem.disp != table):
        raise ValueError(f'wrong table reference at {address:#x}')
    base = lea.operands[0].reg
    target = read.operands[0].reg
    mem = read.operands[1].mem
    if (read.mnemonic != 'movsxd' or read.operands[1].type != X86_OP_MEM or
            read.operands[1].size != 4 or not mem.index or mem.base != base or mem.scale != 4 or mem.disp or
            add.mnemonic != 'add' or [op.reg for op in add.operands] != [target, base] or
            jump.mnemonic != 'jmp' or jump.operands[0].type != X86_OP_REG or jump.operands[0].reg != target):
        raise ValueError(f'unrecognized relative dispatch at {branch:#x}')
    pc = add.address + add.size
    while pc < branch:
        insn = at(pc)
        if insn.mnemonic not in ('mov', 'xor') or target in insn.regs_access()[1]:
            raise ValueError(f'changed switch target at {pc:#x}')
        pc += insn.size
    if pc != branch:
        raise ValueError(f'misaligned switch jump at {branch:#x}')
    values = struct.unpack_from(f'<{count}i', data, off + table - start)
    return dict(table=table, branch=branch, address=address, load=load, targets=[table + v for v in values])


def rosetta_tables(path, data, regions, decoder):
    with database(path, data, regions):
        import ida_bytes
        import ida_nalt
        import idautils
        import idc

        text = regions[0]
        for table, name in idautils.Names():
            if not text[0] <= table < text[1] or not name.startswith('jpt_'):
                continue
            branch = int(name[4:], 16)
            info = ida_nalt.get_switch_info(branch)
            if (not info or info.jumps != table or info.elbase != table or
                    info.get_jtable_element_size() != 4):
                raise ValueError(f'inconsistent switch metadata at {table:#x}')
            load = branch
            for _ in range(7):
                load = ida_bytes.prev_head(load, text[0])
                if idc.print_insn_mnem(load) == 'movsxd':
                    break
            address = max(pc for pc in idautils.DataRefsTo(table) if pc < load and idc.print_insn_mnem(pc) == 'lea')
            yield rosetta_switch(decoder, data, text, table, branch, info.get_jtable_size(), load, address)


def read_map(path, digest, scope):
    with gzip.open(path, 'rt', encoding='utf8') as stream:
        header = json.loads(next(stream))
        if header.get('format') != 'metal-map-v1' or header['sha256'] != digest or header['scope'] != scope:
            raise ValueError(f'unexpected map {path}')
        count = 0
        trailer = None
        for record in map(json.loads, stream):
            if trailer is not None:
                raise ValueError('trailing data in map')
            if 'totals' in record:
                trailer = record
                continue
            count += 1
            yield record
        if not trailer or count != trailer['totals']['functions'] or count != header['selected']:
            raise ValueError('incomplete map')


def collect(image, original, recovery, symbols):
    import capstone as cs
    data = image.read_bytes()
    digest = sha256(data).hexdigest()
    if digest not in SURVEY or sha256(symbols.read_bytes()).hexdigest() != SURVEY[digest]:
        raise ValueError('expected matched 26B131 framework and survey')
    arch, regions = sections(data)
    text = regions[0]
    start, end, off, _ = text
    arm = digest == ARM
    decoder = cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_ARM) if arm else cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_64)
    decoder.detail = True
    survey = json.loads(symbols.read_bytes())
    starts = set(survey['function_starts'])
    pads = landing_pads(data, text)
    if arm:
        source = json.loads(recovery.with_suffix('.recovery.json').read_bytes())['tables']
        tables = [switch(data, text, t['table'], t['branch'], len(t['targets'])) for t in source]
        if tables != source:
            raise ValueError('switch targets differ from saved analysis')
    else:
        tables = list(rosetta_tables(image, data, regions, decoder))
    if len(tables) != (57 if arm else 197):
        raise ValueError('unexpected table count')
    marks = bytearray(end - start)
    heads = set()
    linked = set()
    for source, scope in [(original, 'all-functions'), (recovery, 'selected')]:
        for record in read_map(source, digest, scope):
            for pc, raw, mnemonic, _, _, lines in record['rows']:
                if not start <= pc < end:
                    continue  # __stubs are counted independently in the full map
                i = pc - start
                n = len(raw) // 2
                if not mnemonic or data[off+i:off+i+n].hex() != raw:
                    raise ValueError(f'unverified text at {pc:#x}')
                if pc not in heads and any(marks[i:i+n]):
                    raise ValueError(f'conflicting boundaries at {pc:#x}')
                marks[i:i+n] = b'\1' * n
                heads.add(pc)
                if lines:
                    linked.add(pc)
    for tab in tables:
        i = tab['table'] - start
        n = 4 * len(tab['targets'])
        if any(marks[i:i+n]) or tab['branch'] not in heads or any(t not in heads for t in tab['targets']):
            raise ValueError(f'table overlaps code or has unknown targets at {tab["table"]:#x}')
        marks[i:i+n] = b'\2' * n
    return data, digest, arch, decoder, text, starts, pads, tables, marks, heads, linked


def displace_false_heads(data, text, pads, starts, marks, heads, linked):
    """For this exact Rosetta image, reconcile conflicts with independent entry metadata."""
    start, end, off, _ = text
    displaced = []

    def remove(pc, expected, reason):
        i = pc - start
        if (pc not in heads or pc in starts or pc in pads or
                data[off+i:off+i+len(expected)] != expected or
                not all(m == 1 for m in marks[i:i+len(expected)])):
            raise ValueError(f'unexpected original boundary {pc:#x}')
        displaced.append([pc, expected.hex(), reason])
        marks[i:i+len(expected)] = bytes(len(expected))
        heads.remove(pc)
        linked.discard(pc)

    for pc in sorted(pads):
        i = pc - start
        if pc in heads or data[off+i:off+i+3] != b'\x48\x89\xc3':
            continue
        # The final C3 in MOV RBX,RAX was recognized as a one-byte function.
        if pc + 2 in heads:
            if marks[i]:
                # Two pads are preceded by a missing EB rel8. IDA also
                # decoded the displacement and the MOV prefix as XOR.
                prefix = data[off+i-2:off+i+2]
                if pc - 2 not in pads or prefix not in (b'\xeb\x31\x48\x89', b'\xeb\x30\x48\x89'):
                    raise ValueError(f'unexpected preceding branch at {pc:#x}')
                remove(pc - 1, prefix[1:], pc - 2)
            remove(pc + 2, b'\xc3', pc)
    # The non-returning throw helper ended before a zero and the actual
    # PUSH RBP / MOV RBP,RSP prologue of ___Block_byref_object_copy_.
    copy = 0x7ff817759091
    if copy not in starts or data[off+copy-start:off+copy-start+4] != b'\x55\x48\x89\xe5':
        raise ValueError('missing block-copy prologue')
    remove(copy - 1, b'\0\x55\x48', copy)
    return displaced


def padding(decoder, raw, pc):
    """Recognize linker zero-fill and complete Intel NOP encodings only."""
    while raw:
        if not raw.strip(b'\0'):
            return True
        insn = next(decoder.disasm_lite(raw, pc, count=1), None)
        if insn is None or insn[2] != 'nop':
            return False
        pc += insn[1]
        raw = raw[insn[1]:]
    return True


def partition(image, original, recovery, symbols):
    data, digest, arch, decoder, text, starts, pads, tables, marks, heads, linked = collect(
        image, original, recovery, symbols)
    start, end, off, _ = text
    arm = digest == ARM
    displaced = [] if arm else displace_false_heads(data, text, pads, starts, marks, heads, linked)
    blocks, fill, edges = [], [], []
    if not arm:
        # The single zero before the block copy lies between two functions.
        gap = 0x7ff817759090
        marks[gap - start] = 3
        fill.append([gap, gap + 1])
    data_starts = {t['table'] for t in tables}
    if any(t not in heads for table in tables for t in table['targets']):
        raise ValueError('switch reaches a displaced instruction')
    for gap in re.finditer(b'\0+', marks):
        lo, hi = gap.span()
        pc = start + lo
        raw = data[off+lo:off+hi]
        if not arm and pc not in pads and pc not in starts and padding(decoder, raw, pc):
            fill.append([pc, start + hi])
            marks[lo:hi] = b'\3' * len(raw)
            continue
        if pc not in pads and pc not in starts:
            raise ValueError(f'no entry evidence at {pc:#x}')
        kind = 'landing_pad' if pc in pads else 'function'
        insns = list(decoder.disasm_lite(raw, pc))
        # Some Rosetta pads share one block and have alignment after the
        # final non-returning call. Never decode trailing zeros as ADD.
        if not arm and kind == 'landing_pad':
            last = max((i for i, (_, _, mnemonic, op) in enumerate(insns)
                        if mnemonic in ('jmp', 'ud2', 'ret') or
                        (mnemonic == 'call' and op in ('0x7ff8178ba0cc', '0x7ff817650634'))), default=-1)
            insns = insns[:last + 1]
        if not insns:
            raise ValueError(f'no decode at {pc:#x}')
        stop = insns[-1][0] + insns[-1][1]
        if stop < start + hi:
            if arm or not padding(decoder, raw[stop-pc:], stop):
                raise ValueError(f'unresolved bytes after {stop:#x}')
            fill.append([stop, start + hi])
            marks[stop-start:hi] = b'\3' * (start + hi - stop)
        for a, size, mnemonic, op in insns:
            if mnemonic.startswith('j') or mnemonic in ('b', 'bl', 'call') or mnemonic.startswith('b.'):
                if op.lstrip('#').startswith('0x'):
                    edges.append((a, int(op.lstrip('#'), 16)))
            heads.add(a)
        marks[lo:stop-start] = b'\4' * (stop - pc)
        blocks.append(dict(entry=pc, end=stop, kind=kind, count=len(insns),
                           pads={a: pads[a] for a, *_ in insns if a in pads}))
    for a, target in edges:
        if start <= target < end and target not in heads:
            raise ValueError(f'branch at {a:#x} misses an instruction at {target:#x}')
    if (set(pads) - heads or starts - heads - data_starts or 0 in marks or
            any(k not in heads for k in linked)):
        raise ValueError('unresolved landing pad, function start or byte range')
    totals = dict(text_bytes=len(marks), instructions=len(heads), existing_linked=len(linked),
                  mapped_bytes=marks.count(1), table_bytes=marks.count(2), padding_bytes=marks.count(3),
                  supplemental_bytes=marks.count(4), supplemental_instructions=sum(b['count'] for b in blocks),
                  landing_pads=len(pads), sites=sum(map(len, pads.values())), tables=len(tables),
                  switch_entries=sum(len(t['targets']) for t in tables), displaced_rows=len(displaced))
    return dict(sha256=digest, arch=arch, totals=totals, blocks=blocks, padding=fill, tables=tables,
                displaced=displaced, landing_pads=pads)


def decompile_blocks(image, plan, output):
    """Create analysis fragments for exception code with live-in registers."""
    def prepare(data, regions):
        import ida_auto
        import ida_bytes
        import ida_funcs
        import ida_segment
        import ida_ua
        import idautils
        import idc

        if sha256(data).hexdigest() != plan['sha256']:
            raise ValueError('partition belongs to another image')
        if plan['sha256'] == ARM:
            # The dyld cache places these stubs outside the spliced image.
            if not ida_segment.add_segm(0, 0x198104000, 0x198105000, 'unwind_imports', 'XTRN'):
                raise ValueError('cannot register unwind imports')
            for address, name in ((0x198104280, '_Unwind_Resume'), (0x198104710, '_objc_destroyWeak'),
                                  (0x1981048b0, '_os_unfair_lock_unlock')):
                idc.set_name(address, name)
            resume, terminate = 0x198104280, 0x193f89dfc
        else:
            resume, terminate = 0x7ff8178ba0cc, 0x7ff817650634
            for entry, _, _ in plan['displaced']:
                if ida_funcs.get_func_start(entry) == entry:
                    ida_funcs.del_func(entry)
            if not ida_funcs.set_func_end(0x7ff817759080, 0x7ff817759090):
                raise ValueError('failed to restore end of length-error helper')
            ida_bytes.del_items(0x7ff817759090, ida_bytes.DELIT_SIMPLE, 3)
        for address in (resume, terminate):
            if not idc.SetType(address, 'void __noreturn cleanup(void *exception);'):
                raise ValueError(f'cannot mark cleanup at {address:#x}')
        ida_auto.auto_wait()
        result = []
        for block in plan['blocks']:
            lo, hi = block['entry'], block['end']
            # Two ARM64 pads were data islands inside an IDA chunk. New
            # automatic analysis also creates functions in some Rosetta
            # pads. Detach the enclosing chunk on the copy only. The main
            # map already preserves its original instructions and listing.
            for owner in list(idautils.Functions(lo, hi)):
                if owner in result or not ida_funcs.del_func(owner):
                    raise ValueError(f'failed to isolate pad at {lo:#x}')
            ida_bytes.del_items(lo, ida_bytes.DELIT_SIMPLE, hi - lo)
            pc = lo
            while pc < hi:
                size = ida_ua.create_insn(pc)
                if not size or pc + size > hi:
                    raise ValueError(f'IDA boundary mismatch at {pc:#x}')
                pc += size
            if not ida_funcs.add_func(lo, hi):
                raise ValueError(f'could not analyze block at {lo:#x}')
            # A near JMP as the first pad in a run can make IDA shrink
            # the analysis range to a thunk, dropping the adjacent pads.
            if idc.get_func_attr(lo, idc.FUNCATTR_END) != hi:
                ida_auto.auto_wait()
                for child in reversed(list(idautils.Functions(lo, hi))):
                    if lo < child < hi:
                        ida_funcs.del_func(child)
                flags = idc.get_func_attr(lo, idc.FUNCATTR_FLAGS)
                if not flags & ida_funcs.FUNC_THUNK:
                    raise ValueError(f'unexpected truncation at {lo:#x}')
                idc.set_func_attr(lo, idc.FUNCATTR_FLAGS, flags & ~ida_funcs.FUNC_THUNK)
                if not ida_funcs.set_func_end(lo, hi):
                    raise ValueError(f'could not extend thunk at {lo:#x}')
            result.append(lo)
        ida_auto.auto_wait()
        return result

    export(image, output, recover=prepare)
    checked = verify(output, image, lift=True)
    expected = {b['entry']: b for b in plan['blocks']}
    for record in read_map(output, plan['sha256'], 'selected'):
        block = expected.pop(record['entry'])
        cursor = block['entry']
        for pc, raw, *rest in record['rows']:
            if pc != cursor:
                raise ValueError(f'non-contiguous supplemental listing at {cursor:#x}')
            cursor += len(raw) // 2
        if cursor != block['end'] or len(record['rows']) != block['count']:
            raise ValueError(f'partial block at {block["entry"]:#x}')
    if expected:
        raise ValueError('missing analysis fragments')
    return checked


def build_index(image, original, recovery, supplemental, plan, output, additional=()):
    """Store physical instructions once, with one or more references to each listing."""
    raw = image.read_bytes()
    digest = sha256(raw).hexdigest()
    arch, regions = sections(raw)
    if digest != plan['sha256'] or arch != plan['arch']:
        raise ValueError('partition does not match the image')
    removed = {a: code for a, code, _ in plan['displaced']}
    # Reserve the output name before opening SQLite. A finished index always
    # has a summary row, even when recovery sources share instruction heads.
    output.touch(exist_ok=False)
    db = sqlite3.connect(output)
    try:
        db.executescript('''
            CREATE TABLE listing(id INTEGER PRIMARY KEY, source, entry INTEGER, name, code, error);
            CREATE TABLE instruction(pc INTEGER PRIMARY KEY, raw BLOB, asm, status, ops);
            CREATE TABLE reference(pc INTEGER, listing INTEGER, ida_head INTEGER, lines TEXT);
            CREATE TABLE ranges(lo INTEGER, hi INTEGER, kind, detail);
            CREATE TABLE exception(pad INTEGER, owner INTEGER, site INTEGER, size INTEGER, action INTEGER);
            CREATE TABLE summary(result TEXT);
        ''')
        seen = bytearray(len(raw))
        counts = defaultdict(int)
        sources = [('original', original, 'all-functions'), ('recovery', recovery, 'selected'),
                   ('supplement', supplemental, 'selected'), *additional]
        for source, path, scope in sources:
            if path is None:
                continue
            for rec in read_map(path, digest, scope):
                code = rec.get('code', [])
                listing = db.execute('INSERT INTO listing VALUES(NULL,?,?,?,?,?)',
                                     (source, rec['entry'], rec['name'], json.dumps(code), rec.get('error'))).lastrowid
                for row in rec['rows']:
                    pc, body, mnemonic, op, head, lines = row
                    if source == 'original' and pc in removed:
                        if body != removed.pop(pc):
                            raise ValueError(f'wrong displaced bytes at {pc:#x}')
                        continue
                    data = bytes.fromhex(body)
                    if not data or not mnemonic or any(not 1 <= n <= len(code) for n in lines):
                        raise ValueError(f'invalid row at {pc:#x}')
                    for lo, hi, offset, _ in regions:
                        if lo <= pc < pc + len(data) <= hi:
                            pos = offset + pc - lo
                            break
                    else:
                        raise ValueError(f'instruction outside image at {pc:#x}')
                    if raw[pos:pos+len(data)] != data:
                        raise ValueError(f'wrong bytes at {pc:#x}')
                    if seen[pos]:
                        if db.execute('SELECT raw FROM instruction WHERE pc=?', (pc,)).fetchone() != (data,):
                            raise ValueError(f'conflicting instruction at {pc:#x}')
                    else:
                        if any(seen[pos:pos+len(data)]):
                            raise ValueError(f'overlapping instruction at {pc:#x}')
                        seen[pos:pos+len(data)] = b'\1' * len(data)
                        effects = instruction_effects(arch, row)
                        counts[effects['status']] += 1
                        db.execute('INSERT INTO instruction VALUES(?,?,?,?,?)',
                                   (pc, data, (mnemonic + ' ' + op).strip(), effects['status'],
                                    json.dumps(effects.get('ops', [effects.get('error')]))))
                    db.execute('INSERT INTO reference VALUES(?,?,?,?)', (pc, listing, head, json.dumps(lines)))
        if removed:
            raise ValueError('missing displaced rows')
        start, end, off, _ = regions[0]
        ranges = [(t['table'], t['table'] + 4 * len(t['targets']), 'switch', t) for t in plan['tables']]
        ranges.extend((lo, hi, 'padding', None) for lo, hi in plan['padding'])
        for lo, hi, kind, detail in ranges:
            pos = off + lo - start
            if not start <= lo < hi <= end or any(seen[pos:pos+hi-lo]):
                raise ValueError(f'overlap at {lo:#x}')
            seen[pos:pos+hi-lo] = b'\2' * (hi - lo)
            db.execute('INSERT INTO ranges VALUES(?,?,?,?)', (lo, hi, kind, json.dumps(detail)))
        if any(0 in seen[o:o+hi-lo] for lo, hi, o, _ in regions):
            raise ValueError('unaccounted instruction section bytes')
        if db.execute('SELECT count(*) FROM instruction WHERE pc>=? AND pc<?', (start, end)).fetchone()[0] != plan['totals']['instructions']:
            raise ValueError('instruction count differs from partition')
        for key, sites in plan['landing_pads'].items():
            db.executemany('INSERT INTO exception VALUES(?,?,?,?,?)', [(int(key), *row) for row in sites])
        db.execute('CREATE INDEX by_pc ON reference(pc)')
        db.execute('CREATE INDEX by_entry ON listing(entry)')
        db.execute('CREATE INDEX by_pad ON exception(pad)')
        if 'cleanup_paths' in plan:
            db.execute('CREATE TABLE cleanup(pad INTEGER PRIMARY KEY, detail TEXT)')
            db.executemany('INSERT INTO cleanup VALUES(?,?)',
                           ((int(pad), json.dumps(path)) for pad, path in plan['cleanup_paths'].items()))
            db.execute('CREATE TABLE fragment(lo INTEGER PRIMARY KEY, hi INTEGER, detail TEXT)')
            db.executemany('INSERT INTO fragment VALUES(?,?,?)',
                           ((b['entry'], b['end'], json.dumps({k: v for k, v in b.items() if k != 'pads'}))
                            for b in plan['blocks']))
        linked, = db.execute("SELECT count(DISTINCT pc) FROM reference WHERE lines != '[]'").fetchone()
        result = dict(sha256=digest, architecture=arch, sections=regions, text=plan['totals'],
                      instruction_bytes=seen.count(1), instructions=sum(counts.values()),
                      linked=linked, unlinked=sum(counts.values()) - linked, effects=counts)
        if 'cleanup_paths' in plan:
            orphaned, = db.execute('''SELECT count(*) FROM instruction i WHERE NOT EXISTS
                    (SELECT 1 FROM reference r JOIN listing l ON r.listing=l.id
                     WHERE r.pc=i.pc AND l.error IS NULL AND l.code != '[]')''').fetchone()
            result['no_listing'] = orphaned
            if orphaned or counts.get('failed', 0):
                raise ValueError(f'{orphaned} instructions without a listing, {counts.get("failed", 0)} lift errors')
        db.execute('INSERT INTO summary VALUES(?)', (json.dumps(result),))
        db.commit()
        return result
    finally:
        db.close()


def implicit_effect(asm):
    """Effects omitted by the SLEIGH arm64e model, with the disassembled operands."""
    mnemonic, _, args = asm.partition(' ')
    first, _, second = args.partition(', ')
    if mnemonic in ('pacibsp', 'autibsp'):
        operation = 'sign' if mnemonic == 'pacibsp' else 'authenticate'
        return f'X30 = {operation}_IB(X30, SP)'
    if mnemonic == 'retab':
        return 'return to authenticate_IB(X30, SP)'
    if mnemonic in ('blraa', 'blraaz', 'braa', 'braaz'):
        action = 'call' if mnemonic.startswith('bl') else 'branch to'
        return f'{action} authenticate_IA({first}, {second or "0"})'
    if mnemonic in ('pacda', 'pacia', 'paciza', 'autda', 'autdza'):
        operation = 'sign' if mnemonic.startswith('pac') else 'authenticate'
        key = 'IA' if mnemonic.startswith('paci') else 'DA'
        return f'{first} = {operation}_{key}({first}, {second or "0"})'
    if mnemonic == 'xpacd':
        return f'{first} = strip_data_pointer_signature({first})'
    if mnemonic == 'brk':
        return f'raise software breakpoint {args}'
    if mnemonic == 'nop':
        return 'advance to the next instruction'
    return None


def lookup(index, address):
    db = sqlite3.connect(index.resolve().as_uri() + '?mode=ro', uri=True)
    try:
        if not db.execute('SELECT result FROM summary').fetchone():
            raise ValueError('incomplete framework index')
        row = db.execute('SELECT * FROM instruction WHERE pc<=? ORDER BY pc DESC LIMIT 1', (address,)).fetchone()
        if not row or row[0] + len(row[1]) <= address:
            span = db.execute('SELECT * FROM ranges WHERE lo<=? AND hi>?', (address, address)).fetchone()
            if not span:
                raise ValueError('outside instruction sections')
            return dict(kind=span[2], start=hex(span[0]), end=hex(span[1]), detail=json.loads(span[3]))
        pc, data, asm, status, ops = row
        owners = []
        for source, entry, name, code, error, head, lines in db.execute('''
                SELECT l.source,l.entry,l.name,l.code,l.error,r.ida_head,r.lines
                FROM reference r JOIN listing l ON l.id=r.listing WHERE r.pc=?''', (pc,)):
            listing = json.loads(code)
            owners.append(dict(source=source, entry=hex(entry), name=name, error=error, ida_head=hex(head),
                               lines={n: listing[n-1] for n in json.loads(lines)}))
        sites = [dict(owner=hex(owner), site=hex(site), size=size, action=action) for owner, site, size, action
                 in db.execute('SELECT owner,site,size,action FROM exception WHERE pad=?', (pc,))]
        hit = dict(pc=hex(pc), raw=data.hex(), instruction=asm, status=status, ops=json.loads(ops),
                   owners=owners, exception_sites=sites)
        effect = implicit_effect(asm)
        if effect:
            hit['architectural_effect'] = effect
        if db.execute("SELECT 1 FROM sqlite_master WHERE type='table' AND name='callsite'").fetchone():
            external = db.execute('SELECT detail FROM callsite JOIN stub USING(target) WHERE pc=?', (pc,)).fetchone()
            if external:
                hit['external'] = json.loads(external[0])
        if db.execute("SELECT 1 FROM sqlite_master WHERE type='table' AND name='cleanup'").fetchone():
            fragment = db.execute('SELECT detail FROM fragment WHERE lo<=? AND hi>?', (pc, pc)).fetchone()
            if fragment:
                hit['fragment'] = json.loads(fragment[0])
            cleanup = db.execute('SELECT detail FROM cleanup WHERE pad=?', (pc,)).fetchone()
            if cleanup:
                hit['cleanup'] = json.loads(cleanup[0])
        return hit
    finally:
        db.close()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    find = commands.add_parser('lookup')
    find.add_argument('index', type=Path)
    find.add_argument('address', type=lambda v: int(v, 0))
    index = commands.add_parser('index')
    for arg in ('image', 'original', 'recovery', 'supplemental', 'partition', 'output'):
        index.add_argument(arg, type=Path)
    write = commands.add_parser('recover')
    for arg in ('image', 'original', 'recovery', 'symbols', 'output'):
        write.add_argument(arg, type=Path)
    args = parser.parse_args()
    if args.command == 'lookup':
        print(json.dumps(lookup(args.index, args.address), indent=2))
        return
    if args.command == 'index':
        plan = json.loads(args.partition.read_bytes())
        print(json.dumps(build_index(args.image, args.original, args.recovery, args.supplemental, plan, args.output)))
        return
    plan = partition(args.image, args.original, args.recovery, args.symbols)
    print(json.dumps(plan['totals']), flush=True)
    report = decompile_blocks(args.image, plan, args.output)
    plan['verification'] = report
    with args.output.with_suffix('.partition.json').open('x', encoding='utf8') as stream:
        json.dump(plan, stream, indent=2)
    print(json.dumps(report))


if __name__ == '__main__':
    main()
