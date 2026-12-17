#!/usr/bin/env python3
"""Compute exact deduplicated byte and line coverage across the 34-image Metal corpus."""

import argparse
from contextlib import closing
import gzip
from hashlib import file_digest
import json
from pathlib import Path
import sqlite3

from instruction_map import sections


def file_sha256(path):
    with path.open('rb') as fp:
        return file_digest(fp, 'sha256').hexdigest()


class ImageAccumulator:
    """Track unique physical bytes covered by successful listings and direct pseudocode lines."""

    def __init__(self, key, label, regions):
        self.key = key
        self.label = label
        self.regions = regions
        # Per-section byte state: 0 = uncovered, 1 = in successful listing, 2 = has direct line.
        self.marks = [bytearray(end - start) for start, end, _, _ in regions]
        self.sources = []
        self.entries = set()
        self.failed_only = set()
        self.succeeded = set()

    def _mark(self, pc, size, state):
        for (start, end, _, _), marks in zip(self.regions, self.marks):
            if start <= pc < end:
                if pc + size > end or size <= 0:
                    raise ValueError(f'{self.label}: instruction {pc:#x}+{size} leaves section')
                off = pc - start
                for i in range(off, off + size):
                    if state > marks[i]:
                        marks[i] = state
                return
        raise ValueError(f'{self.label}: instruction {pc:#x} outside instruction sections')

    def add_map(self, path):
        with gzip.open(path, 'rb') as fp:
            header = json.loads(next(fp))
            if header.get('sha256') != self.key:
                raise ValueError(f'{path.name} image hash mismatch for {self.label}')
            has_trailer = False
            for line in fp:
                rec = json.loads(line)
                if 'totals' in rec:
                    has_trailer = True
                    continue
                entry = rec['entry']
                self.entries.add(entry)
                if rec.get('error') or not rec.get('code'):
                    if entry not in self.succeeded:
                        self.failed_only.add(entry)
                    continue
                self.succeeded.add(entry)
                self.failed_only.discard(entry)
                for row in rec['rows']:
                    pc, raw, mnem, _, _, lines = row
                    if not mnem or not raw:
                        continue
                    self._mark(pc, len(raw) // 2, 2 if lines else 1)
            if not has_trailer:
                raise ValueError(f'{path.name} is missing its verification trailer')
        self.sources.append(dict(kind='map', path=str(path), sha256=file_sha256(path)))

    def add_sqlite(self, path):
        with closing(sqlite3.connect(path.resolve().as_uri() + '?mode=ro', uri=True)) as db:
            summary = json.loads(db.execute('SELECT result FROM summary').fetchone()[0])
            if summary.get('sha256') != self.key:
                raise ValueError(f'{path.name} sqlite hash mismatch for {self.label}')
            for entry, err, code_len in db.execute(
                    "SELECT entry, error, length(code) FROM listing"):
                self.entries.add(entry)
                if err is None and code_len > 2:
                    self.succeeded.add(entry)
                    self.failed_only.discard(entry)
                elif entry not in self.succeeded:
                    self.failed_only.add(entry)
            # Every physical instruction linked to at least one successful listing contributes once.
            for pc, size, linked in db.execute('''
                SELECT i.pc, length(i.raw),
                       max(CASE WHEN r.lines != '[]' THEN 1 ELSE 0 END)
                FROM instruction i
                JOIN reference r ON r.pc = i.pc
                JOIN listing l ON l.id = r.listing
                WHERE l.error IS NULL AND l.code != '[]'
                GROUP BY i.pc
            '''):
                self._mark(pc, size, 2 if linked else 1)
        self.sources.append(dict(kind='sqlite', path=str(path), sha256=file_sha256(path)))

    def summary(self):
        section_bytes = sum(len(m) for m in self.marks)
        line_bytes = sum(m.count(2) for m in self.marks)
        listing_bytes = line_bytes + sum(m.count(1) for m in self.marks)
        return dict(
            image=self.key,
            label=self.label,
            section_bytes=section_bytes,
            listing_bytes=listing_bytes,
            line_bytes=line_bytes,
            listing_pct=round(100.0 * listing_bytes / section_bytes, 2) if section_bytes else 0.0,
            line_pct=round(100.0 * line_bytes / section_bytes, 2) if section_bytes else 0.0,
            entries=len(self.entries),
            succeeded_entries=len(self.succeeded),
            failed_only_entries=len(self.failed_only),
            sources=self.sources,
        )


def aggregate(rows):
    def bucket(name, items):
        sec = sum(r['section_bytes'] for r in items)
        lst = sum(r['listing_bytes'] for r in items)
        ln = sum(r['line_bytes'] for r in items)
        return dict(
            scope=name,
            images=len(items),
            section_bytes=sec,
            listing_bytes=lst,
            line_bytes=ln,
            listing_pct=round(100.0 * lst / sec, 2) if sec else 0.0,
            line_pct=round(100.0 * ln / sec, 2) if sec else 0.0,
            failed_only_entries=sum(r['failed_only_entries'] for r in items),
        )

    return [
        bucket('Four Metal.framework images', [r for r in rows if r['label'].endswith('/Metal.macho')]),
        bucket('26B131 excluding libLLVM',
               [r for r in rows if r['label'].startswith('26B131-') and 'libLLVM' not in r['label']]),
        bucket('26B131 including libLLVM',
               [r for r in rows if r['label'].startswith('26B131-')]),
        bucket('All builds excluding libLLVM',
               [r for r in rows if 'libLLVM' not in r['label']]),
        bucket('All 34 images', rows),
    ]


def collect_sources(archive, inputs_json):
    """Map each image SHA-256 in inputs.json to its active SQLite indexes and verified maps."""
    inputs = json.loads(inputs_json.read_bytes())
    release = archive / 'Decompiled'
    by_hash = {key: [] for key in inputs}

    # 1. Authoritative SQLite indexes (26B131 Metal arm64e/rosetta, IOGPU, G13G-backends,
    #    26B131 Compiler arm64e/rosetta, 25G83 G13G).
    sqlite_paths = [
        release / 'Indexes' / 'Metal-owner-20261214.sqlite',
        archive.parent / 'Instruction-maps-20261213' / 'verified-instructions-20261213' / 'Metal-rosetta.sqlite',
        release / 'Indexes' / 'IOGPU-owner-20261214.sqlite',
        release / 'Indexes' / 'G13G-backends-20261214.sqlite',
        archive / 'G13G-25G83-20261214.sqlite',
        release / '26B131-Compiler-arm64e.sqlite',
        release / '26B131-Compiler-rosetta.sqlite',
    ]
    indexed_hashes = set()
    for sp in sqlite_paths:
        if not sp.is_file():
            continue
        with closing(sqlite3.connect(sp.resolve().as_uri() + '?mode=ro', uri=True)) as db:
            key = json.loads(db.execute('SELECT result FROM summary').fetchone()[0])['sha256']
        if key in by_hash:
            by_hash[key].append(('sqlite', sp))
            indexed_hashes.add(key)

    # 2. All verified maps in Corpus-maps, Corpus-25G342-Impl, Corpus-25G83-Impl, Corpus-G17P,
    #    Corpus-LLVM, Corpus-retries, Corpus-starts-20261216, and verified LLVM starts prefixes.
    map_dirs = [
        archive / 'Corpus-maps',
        archive / 'Corpus-25G342-Impl',
        archive / 'Corpus-25G83-Impl',
        archive / 'Corpus-G17P',
        archive / 'Corpus-LLVM',
        archive / 'Corpus-retries',
        archive / 'Corpus-starts-20261216',
        archive / 'Full-coverage',
    ]
    seen_files = set()
    for d in map_dirs:
        if not d.is_dir():
            continue
        for mp in sorted(d.rglob('*.jsonl.gz')):
            # Skip unsealed/interrupted streams and superseded prefixes.
            if mp.name in ('25G342-llvm-verified-prefix.jsonl.gz',):
                continue
            if d.name in ('Corpus-retries', 'Corpus-starts-20261216', 'Full-coverage'):
                if not mp.with_suffix('.verification.json').is_file():
                    continue
            rp = mp.resolve()
            if rp in seen_files:
                continue
            seen_files.add(rp)
            with gzip.open(mp, 'rb') as fp:
                hdr = json.loads(next(fp))
            key = hdr.get('sha256')
            if key in by_hash and key not in indexed_hashes:
                by_hash[key].append(('map', mp))
    return inputs, by_hash


def measure(archive, inputs_json, output=None):
    inputs, by_hash = collect_sources(archive, inputs_json)
    rows = []
    for key, paths in sorted(inputs.items(), key=lambda kv: kv[1][0]):
        image = inputs_json.parent / paths[0]
        if file_sha256(image) != key:
            raise ValueError(f'input splice digest mismatch for {paths[0]}')
        _, regions = sections(image.read_bytes())
        acc = ImageAccumulator(key, paths[0], regions)
        for kind, src in by_hash[key]:
            if kind == 'sqlite':
                acc.add_sqlite(src)
            else:
                acc.add_map(src)
        rows.append(acc.summary())
    report = dict(
        inputs=str(inputs_json),
        images=rows,
        scopes=aggregate(rows),
    )
    if output:
        with output.open('x', encoding='utf8', newline='\n') as fp:
            json.dump(report, fp, indent=2)
            fp.write('\n')
    return report


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('archive', type=Path, help='Instruction-maps-20261214 folder')
    parser.add_argument('inputs', type=Path, help='Corpus-inputs/inputs.json')
    parser.add_argument('--output', type=Path, help='fresh JSON report path')
    args = parser.parse_args()
    res = measure(args.archive, args.inputs, args.output)
    for sc in res['scopes']:
        print(f"{sc['scope']:32s} | {sc['section_bytes']:11,d} | {sc['listing_bytes']:11,d} ({sc['listing_pct']:5.2f}%) | {sc['line_bytes']:11,d} ({sc['line_pct']:5.2f}%) | fails={sc['failed_only_entries']}")
