#!/usr/bin/env python3
"""Correlate merged arm64e tail calls in the revised 26B131 Metal listings."""

import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from contextlib import closing
import csv
from hashlib import file_digest, sha256
import io
import json
from pathlib import Path
import re
import sqlite3
import struct

from instruction_map import sections
from metal_calls import signed, stub
from metal_coverage import read_map
from metal_tailcalls import CALLS, STARTS, branch, checked_json, inventory, tail_lines


MANIFEST = '02f391ae7bddaabd0e2e51c8167d12390cec7fb8f9920e2c290ac848752ff738'
# Call inventory, Mach-O splice, revised index and pseudocode export.
IMAGES = (
    ('Metal-arm64e', 'Metal', 'Metal-owner', '26B131-Metal-arm64e'),
    ('IOGPU', 'IOGPU', 'IOGPU-owner', '26B131-IOGPU'),
    ('G13G', 'AGXMetal13_3', 'G13G-backends', '26B131-G13G-backends'),
)
GUARD = re.compile(r'if \( \(\((\w+) \^ \(2 \* \1\)\) & 0x4000000000000000LL\) != 0 \)')
LABEL = re.compile(r'LABEL_\d+:')


def continuation(code, trap):
    """First statement on the false edge of the one-line conditional break.

    Accept only the structured exits and forward labels in these listings.
    Closing the true arm skips its entire else, even across nested blocks.
    All numbers, including the returned path, are one-based within the listing.
    """
    lines = [''] + [line.strip() for line in code]
    stack, pairs, labels = [], {}, {}
    for n, text in enumerate(lines):
        if text == '{':
            stack.append(n)
        elif text == '}':
            if not stack:
                raise ValueError('unmatched closing brace')
            start = stack.pop()
            pairs[start], pairs[n] = n, start
        elif LABEL.fullmatch(text):
            if text in labels:
                raise ValueError('duplicate exit label')
            labels[text] = n
    if stack:
        raise ValueError('unclosed block')

    n, path = trap + 1, []
    while n < len(lines):
        path.append(n)
        text = lines[n]
        if text == '}':
            control = lines[pairs[n]-1]
            if control != 'else' and not re.fullmatch(r'if \(.+\)', control):
                raise ValueError('exit leaves unsupported block')
            n += 1
            if n < len(lines) and lines[n] == 'else':
                if control == 'else' or lines[n+1:n+2] != ['{']:
                    raise ValueError('unsupported else arm')
                n = pairs[n+1] + 1
        elif LABEL.fullmatch(text):
            n += 1
        elif jump := re.fullmatch(r'goto (LABEL_\d+);', text):
            dest = labels.get(jump[1]+':', 0)
            if dest <= n:
                raise ValueError('missing or backward exit label')
            n = dest
        else:
            return n, path
    raise ValueError('no statement after exit')


def immediate_target(pc, word):
    """Decode in-listing incoming branch edges, including conditional jumps."""
    if word & 0x7c000000 == 0x14000000:  # B, BL
        return branch(pc, word)[1]
    if word >> 24 == 0x54 or word & 0x7e000000 == 0x34000000:  # B.cond, CBZ/CBNZ
        return pc + 4*signed((word >> 5) & 0x7ffff, 19)
    if word & 0x7e000000 == 0x36000000:  # TBZ/TBNZ
        return pc + 4*signed((word >> 5) & 0x3fff, 14)
    return None


def merged_exits(code, rows, target, name, direct):
    """Prove that all branches to this stub converge on one anchored statement."""
    # A unique callee spelling alone says nothing about an omitted machine path.
    # Require a direct peer and independently follow *each* anchored guard.
    pattern = re.compile(r'\b' + re.escape(name) + r'\s*\(')
    occurrences = [n for n, text in enumerate(code, 1) for _ in pattern.finditer(text)]
    peers = [pc for pc, lines in direct.items() if lines]
    if len(peers) != 1 or len(direct) < 2 or len(occurrences) != 1 or direct[peers[0]] != occurrences:
        raise ValueError(f'no unique anchored call to {name}')
    line, = occurrences
    if not re.fullmatch(r'(?:return )?' + re.escape(name) + r'\([^;]*\);', code[line-1].strip()):
        raise ValueError('expected a standalone call or return')
    by_pc = {}
    incoming = defaultdict(set)
    for pc, raw, op, args, head, lines in rows:
        word, = struct.unpack('<I', bytes.fromhex(raw))
        if pc in by_pc:
            raise ValueError(f'duplicate instruction at {pc:#x}')
        by_pc[pc] = word, op, args, head, lines
        dest = immediate_target(pc, word)
        if dest is not None:
            incoming[dest].add(pc)
    if incoming[target] != direct.keys():
        raise ValueError('other transfer to the same stub')

    paths, guards = [], set()
    for pc in sorted(direct):
        # TBZ X16, #62, PC+8 skips exactly the BRK and lands on B. Require
        # separate IDA heads so no anchor came from a neighbouring macro.
        suffix = (
            (0xca1e07d0, 'eor', 'x16, x30, x30, lsl #1'),
            (0xb6f00050, 'tbz', f'x16, #0x3e, #{pc:#x}'),
            (0xd4388e20, 'brk', '#0xc471'),
            (0x14000000 | ((target-pc)//4 & 0x3ffffff), 'b', f'#{target:#x}'),
        )
        anchors = []
        for ea, insn in zip(range(pc-12, pc+4, 4), suffix):
            row = by_pc.get(ea)
            if not row or row[:4] != (*insn, ea):
                raise ValueError(f'different exit instruction at {ea:#x}')
            anchors.append(row[4])
        eor, tbz, brk, original = anchors
        if incoming[pc] != {pc-8} or incoming[pc-4] or incoming[pc-8]:
            raise ValueError(f'other branch into exit at {pc:#x}')
        if (len(eor) != 1 or tbz != eor or brk != [eor[0]+1] or not 1 <= eor[0] < len(code)
                or eor[0] in guards or not GUARD.fullmatch(code[eor[0]-1].strip())
                or code[brk[0]-1].strip() != '__break(0xC471u);'):
            raise ValueError(f'inconsistent guard anchors at {pc:#x}')
        guards.add(eor[0])
        reached, route = continuation(code, brk[0])
        if reached != line or (pc == peers[0] and line not in original) or (pc != peers[0] and original):
            raise ValueError(f'exit at {pc:#x} does not corroborate the shared call')
        paths.append(dict(pc=hex(pc), suffix_pc=hex(pc-12), guard=eor[0], trap=brk[0],
                          raw=struct.pack('<4I', *(by_pc[ea][0] for ea in range(pc-12, pc+4, 4))).hex(),
                          asm=[f'{op} {args}' for _, op, args in suffix], branch_anchors=original,
                          guard_text=code[eor[0]-1].strip(), trap_text=code[brk[0]-1].strip(),
                          continuation=route, continuation_text=[code[n-1].strip() for n in route]))
    return dict(target=hex(target), callee=name, anchor_pc=hex(peers[0]), local_line=line,
                statement=code[line-1].strip(), paths=paths)


def exported_wrappers(db, directory):
    """Bind each revised listing ID to both its byte span and its file line."""
    query = '''SELECT w.entry,l.id,l.name,l.code FROM wrapper w JOIN listing l
               ON l.id=w.listing AND l.entry=w.entry WHERE l.source='wrapper' AND l.error IS NULL'''
    pending = {key: (entry, name, code) for entry, key, name, code in db.execute(query)}
    wrappers = {}
    with (directory/'functions.tsv').open(encoding='utf8', newline='') as table, \
            (directory/'pseudocode.c').open('rb') as stream:
        line = 1
        for row in csv.DictReader(table, delimiter='\t'):
            if row['source'] != 'wrapper':
                continue
            key, offset = int(row['id']), int(row['offset'])
            entry, name, text = pending.pop(key)
            if offset < stream.tell():
                raise ValueError('out-of-order wrapper offsets')
            line += stream.read(offset-stream.tell()).count(b'\n')
            body = stream.read(int(row['size']))
            code = json.loads(text)
            if (int(row['entry'], 0) != entry or row['name'] != name or entry in wrappers
                    or line != int(row['line']) or sha256(body).hexdigest() != row['sha256']
                    or body != ('\n'.join(code)+'\n').encode('utf8') or body.count(b'\n') != len(code)):
                raise ValueError(f'wrong exported listing for {entry:#x}')
            wrappers[entry] = key, name, code, line, offset, row['sha256']
            line += len(code)
    if pending or not wrappers:
        raise ValueError('missing wrapper listings')
    return wrappers


def checked_inputs(root, manifest, index, export):
    inputs = {}
    for path in (index, index.with_suffix('.jsonl.gz'), index.with_suffix('.jsonl.verification.json'),
                 export/'functions.tsv', export/'pseudocode.c'):
        key = path.relative_to(root).as_posix()
        with path.open('rb') as fp:
            digest = file_digest(fp, 'sha256').hexdigest()
        if digest != manifest['sha256']['Instruction-maps-20261214/Decompiled/'+key]:
            raise ValueError(f'changed input {key}')
        inputs[key] = digest
    return inputs


def compare_image(archive, manifest, label, image, revision, export):
    root = archive/'Decompiled'
    index = root/'Indexes'/f'{revision}-20261214.sqlite'
    inputs = checked_inputs(root, manifest, index, root/export)
    source = index.with_suffix('.jsonl.gz')
    proof = json.loads(index.with_suffix('.jsonl.verification.json').read_bytes())
    calls = checked_json(archive/'verified-instructions-20261213'/f'{label}-calls.calls.json', CALLS[label])
    binary = archive/'26B131-arm64e'/f'{image}.macho'
    data = binary.read_bytes()
    tails = inventory(data, calls)
    survey, = (binary.parent/'userspace-survey').glob(f'{image}-*.symbols.json')
    starts = sorted(set(checked_json(survey, STARTS[image])['function_starts']))
    digest = calls['sha256']
    if (proof['sha256'] != digest or manifest['images'][export]['image'] != digest
            or proof['calls_sha256'] != CALLS[label] or proof['starts'] != STARTS[image]
            or proof['map_sha256'] != inputs['Indexes/'+source.name]):
        raise ValueError('wrong wrapper evidence')
    # Re-enumerate B from every text word, including those outside the revised listings.
    _, ((lo, hi, off, _),) = sections(data)
    found = {}
    for i, (word,) in enumerate(struct.iter_unpack('<I', data[off:off+hi-lo])):
        if word >> 26 == 5:
            pc = lo + 4*i
            _, target = branch(pc, word)
            if not lo <= target < hi:
                found[pc] = target
    if found != tails:
        raise ValueError('external B inventory mismatch')
    labels = {int(k): v for k, v in proof['externals'].items()}
    stubs = {item['stub']: {k: v for k, v in item.items() if k != 'sites'} for item in calls['entries']}
    counts = Counter(wrappers=0, sites=len(tails), direct_sites=0, multi_direct_sites=0,
                     direct_links=0, merged_statements=0, recovered_sites=0)
    sites, groups = [], []
    with closing(sqlite3.connect(index.as_uri()+'?mode=ro&immutable=1', uri=True)) as db:
        summary = json.loads(db.execute('SELECT result FROM summary').fetchone()[0])
        if summary['sha256'] != digest or summary['wrapper_map'] != proof['map_sha256']:
            raise ValueError('wrong index')
        wrappers = exported_wrappers(db, root/export)
        saved = {pc: (target, entry, name, proto, json.loads(lines)) for pc, target, entry, name, proto, lines
                 in db.execute('SELECT pc,target,entry,name,prototype,lines FROM tail')}
        if saved.keys() != tails.keys():
            raise ValueError('wrong index tail set')
        for target in set(tails.values()):
            detail = stubs[target]
            decoded = stub(target, bytes.fromhex(detail['bytes']))
            stored, = db.execute('SELECT detail FROM stub WHERE target=?', (target,)).fetchone()
            if json.loads(stored) != detail or any(detail[k] != v for k, v in decoded.items()):
                raise ValueError(f'different stub at {target:#x}')
        for rec in read_map(source, digest, 'selected'):
            entry, rows = rec['entry'], rec['rows']
            key, owner, code, first, offset, body_hash = wrappers.pop(entry)
            if rec['name'] != owner or rec['code'] != code:
                raise ValueError(f'different wrapper map at {entry:#x}')
            counts['wrappers'] += 1
            local = {}
            for pc, target, name, proto, lines in tail_lines(code, rows, tails, labels):
                i = bisect_right(starts, pc)
                if (not i or starts[i-1] != entry or saved.pop(pc) != (target, entry, name, proto, lines)
                        or db.execute('SELECT target FROM callsite WHERE pc=?', (pc,)).fetchone() != (target,)):
                    raise ValueError(f'different indexed tail at {pc:#x}')
                local.setdefault(target, {})[pc] = lines
                counts['direct_sites'] += bool(lines)
                counts['multi_direct_sites'] += len(lines) > 1
                counts['direct_links'] += len(lines)
            has_gap = any(not all(group.values()) for group in local.values())
            if has_gap:
                # Incoming-edge checks below need the entire revised chunk.
                # Some owners also have separate exception cleanup after it.
                end = entry + 4*len(rows)
                if (rec['chunks'] != [[entry, end]] or [r[0] for r in rows] != list(range(entry, end, 4))
                        or end > starts[bisect_right(starts, entry)]):
                    raise ValueError(f'incomplete or overlapping exit owner at {entry:#x}')
            for target, direct in local.items():
                name = labels[target][0]
                group = None
                if not all(direct.values()):
                    group = merged_exits(code, rows, target, name, direct)
                    n = group['local_line']
                    group.update(entry=hex(entry), owner=owner, listing=key, first_line=first,
                                 listing_sha256=body_hash, line=first+n-1, stub=stubs[target],
                                 chunk_end_exclusive=hex(end), instructions=len(rows),
                                 offset=offset+sum(len(s.encode('utf8'))+1 for s in code[:n-1]))
                    groups.append(group)
                    counts['merged_statements'] += 1
                for pc, lines in direct.items():
                    resolved = lines or [group['local_line']]
                    counts['recovered_sites'] += not lines
                    sites.append((export, hex(entry), key, hex(pc), data[off+pc-lo:off+pc-lo+4].hex(),
                                  hex(target), name, 'direct' if lines else 'merged',
                                  hex(pc) if lines else group['anchor_pc'], lines, resolved,
                                  [first+n-1 for n in resolved]))
            # Cross-check the actual rows used for the correlations against
            # both the independent instruction index and the Mach-O bytes.
            for pc, raw, op, args, head, lines in rows:
                if pc not in tails and not has_gap:
                    continue
                row = db.execute('''SELECT raw,asm,ida_head,lines FROM instruction JOIN reference USING(pc)
                                    WHERE pc=? AND listing=?''', (pc, key)).fetchone()
                if (not row or row[:3] != (bytes.fromhex(raw), (op+' '+args).strip(), head)
                        or json.loads(row[3]) != lines or row[0] != data[off+pc-lo:off+pc-lo+4]):
                    raise ValueError(f'different physical row at {pc:#x}')
        prior = summary['wrappers']
        if (wrappers or saved or counts['wrappers'] != prior['listings'] or counts['sites'] != prior['tails']
                or counts['direct_sites'] != prior['direct_line']):
            raise ValueError('incomplete comparison')
    counts['resolved_sites'] = counts['direct_sites'] + counts['recovered_sites']
    counts['resolved_links'] = counts['direct_links'] + counts['recovered_sites']
    if counts['resolved_sites'] != counts['sites']:
        raise ValueError('unresolved tails')
    return dict(counts=counts, image_sha256=digest, calls_sha256=CALLS[label], starts_sha256=STARTS[image],
                files=inputs, groups=groups), sites


def tsv(header, rows):
    stream = io.StringIO(newline='')
    writer = csv.writer(stream, delimiter='\t', lineterminator='\n')
    writer.writerow(header.split())
    writer.writerows(rows)
    return stream.getvalue().encode('utf8')


def compare(archive):
    archive = archive.resolve()
    manifest = checked_json(archive/'Decompiled'/'Verified-20261214.json', MANIFEST)
    images, totals, sites, recovered = {}, Counter(), [], []
    for spec in IMAGES:
        export = spec[-1]
        result, rows = compare_image(archive, manifest, *spec)
        images[export] = result
        totals.update(result['counts'])
        sites.extend(rows)
        for group in result['groups']:
            for path in group['paths']:
                if not path['branch_anchors']:
                    recovered.append((export, group['entry'], group['listing'], path['pc'], group['target'],
                                      group['callee'], group['anchor_pc'], path['guard'], path['trap'],
                                      group['local_line'], group['line'], group['offset']))
    if len(recovered) != totals['recovered_sites'] or not recovered:
        raise ValueError('missing merged-exit evidence')
    files = {
        'tails.tsv': tsv('image entry listing pc raw target callee kind anchor_pc direct_local_lines local_lines lines',
                         sorted(sites)),
        'recovered.tsv': tsv('image entry listing pc target callee anchor_pc local_guard local_trap local_line line offset',
                             sorted(recovered)),
    }
    report = dict(build='26B131', architecture='arm64e', manifest_sha256=MANIFEST, totals=totals, images=images,
                  coordinates=dict(line='pseudocode.c, one-based', offset='pseudocode.c, zero-based line byte offset',
                                   local_line='wrapper, one-based', guard='wrapper, one-based', trap='wrapper, one-based',
                                   continuation='wrapper lines on non-trapping path, one-based'),
                  sha256={k: sha256(v).hexdigest() for k, v in files.items()})
    files['report.json'] = (json.dumps(report, indent=2, sort_keys=True)+'\n').encode('utf8')
    return files


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('archive', type=Path, help='Instruction-maps-20261214 directory')
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--output', type=Path, help='create a fresh result directory')
    mode.add_argument('--verify', type=Path, help='compare all output bytes against an existing result')
    args = parser.parse_args()
    files = compare(args.archive)
    if args.output:
        args.output.mkdir()
        for name, data in files.items():
            with (args.output/name).open('xb') as fp:
                fp.write(data)
    else:
        for name, data in files.items():
            if (args.verify/name).read_bytes() != data:
                raise ValueError(f'different result in {name}')
    print(json.dumps(dict(totals=json.loads(files['report.json'])['totals'],
                          report_sha256=sha256(files['report.json']).hexdigest())))


if __name__ == '__main__':
    main()
