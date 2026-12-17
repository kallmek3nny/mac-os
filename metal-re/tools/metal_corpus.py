#!/usr/bin/env python3
"""Publish checked Metal instruction maps and build an offline, cross-build listing index."""

import argparse
from collections import Counter
from contextlib import closing
import csv
from hashlib import file_digest, sha256
import heapq
from itertools import groupby
import json
from pathlib import Path
import sqlite3

from instruction_map import sections, verify
from metal_coverage import read_map
from metal_listings import export_rows


def digest(path):
    with path.open('rb') as fp:
        return file_digest(fp, 'sha256').hexdigest()


def inventory(path):
    images = {}
    for key, paths in json.loads(path.read_bytes()).items():
        if not paths:
            raise ValueError(f'missing image for {key}')
        for item in paths:
            image = path.parent / item
            if digest(image) != key:
                raise ValueError(f'wrong image hash for {image}')
        images[key] = image
    if not images:
        raise ValueError('empty inventory')
    return images


def records(path, key, scope):
    for rec in read_map(path, key, scope):
        yield rec['entry'], path.name, rec


def merged(streams, failures, stats):
    """Count successes by address, preserving alternatives and failures from earlier maps."""
    sequence = 0
    rows = heapq.merge(*streams, key=lambda item: item[0])
    for entry, group in groupby(rows, key=lambda item: item[0]):
        versions = list(group)
        success = False
        errors = []
        for _, source, rec in versions:
            if rec.get('error') or not rec.get('code'):
                errors.append((source, rec.get('error') or 'empty listing', len(rec['rows'])))
                continue
            success = True
            sequence += 1
            yield sequence, entry, rec['name'], source, rec['code']
        if errors:
            stats['recovered_entries' if success else 'unresolved_entries'] += 1
            for source, reason, count in errors:
                failures.append([hex(entry), source, reason, count, 'same-entry retry' if success else 'unresolved'])


def publish(image, original, additional, output):
    """Check every map against the splice before exporting any listing."""
    files = [original, *additional]
    if len({f.name for f in files}) != len(files):
        raise ValueError('map filenames must be unique within one image')
    key = digest(image)
    arch, _ = sections(image.read_bytes())
    sources, streams = [], []
    for i, path in enumerate(files):
        scope = 'selected' if i else 'all-functions'
        proof = verify(path, image)
        if proof['scope'] != scope or proof['sha256'] != key:
            raise ValueError(f'wrong map scope or image for {path}')
        sources.append(dict(file=path.name, sha256=digest(path), scope=scope, totals=proof['totals']))
        streams.append(records(path, key, scope))
    stats = Counter(recovered_entries=0, unresolved_entries=0)
    failures = []
    summary = export_rows(merged(streams, failures, stats), output, arch, key)
    with (output/'failures.tsv').open('x', encoding='utf8', newline='') as fp:
        table = csv.writer(fp, delimiter='\t', lineterminator='\n')
        table.writerow(('entry', 'source', 'reason', 'rows', 'status'))
        table.writerows(failures)
    report = dict(**summary, **stats, maps=sources,
                  sha256={name: digest(output/name) for name in ('pseudocode.c', 'functions.tsv', 'failures.tsv', 'summary.json')})
    with (output/'maps.json').open('x', encoding='utf8') as fp:
        json.dump(report, fp, indent=2)
    return dict(**summary, **stats)


def checked_rows(directory, key, arch):
    """Verify offsets, line numbers and identity against the complete byte stream."""
    with (directory/'functions.tsv').open(encoding='utf8', newline='') as fp, \
            (directory/'pseudocode.c').open('rb') as stream:
        if stream.readline() != f'// Hex-Rays pseudocode for {arch} image {key}\n'.encode():
            raise ValueError(f'wrong listing header in {directory}')
        line, previous = 2, -1
        for row in csv.DictReader(fp, delimiter='\t'):
            entry, ident = int(row['entry'], 0), int(row['id'])
            if not previous <= entry < 2**64 or entry < 0:
                raise ValueError('invalid or unordered address')
            previous = entry
            label = f"\n// {entry:#x} {row['name']} [{row['source']} #{ident}]\n".encode('utf8')
            if stream.read(len(label)) != label or line+2 != int(row['line']) or stream.tell() != int(row['offset']):
                raise ValueError(f'incorrect listing position for {entry:#x}')
            size = int(row['size'])
            body = stream.read(size)
            if (size <= 0 or len(body) != size or not body.endswith(b'\n') or
                    sha256(body).hexdigest() != row['sha256'] or
                    body.count(b'JUMPOUT(') != int(row['jumpout']) or
                    int(b'__noreturn' in body) != int(row['noreturn'])):
                raise ValueError(f'incorrect listing body for {entry:#x}')
            # SQLite INTEGER is signed. Fixed-width hex preserves the ordering
            # of uint64 addresses, including the high kernel and firmware VAs.
            yield (key, ident, f'{entry:016x}', row['name'], row['source'], line+2,
                   int(row['offset']), size, row['sha256'], int(row['jumpout']), int(row['noreturn']))
            line += 2 + body.count(b'\n')
        if stream.read(1) or previous == -1:
            raise ValueError('missing or unindexed pseudocode')


def index_image(db, directory, label, key, image, files):
    arch, regions = sections(image.read_bytes())
    summary = json.loads((directory/'summary.json').read_bytes())
    hashes = {name: digest(directory/name) for name in files}
    if hashes != files or summary['image'] != key:
        raise ValueError(f'export digest mismatch for {label}')
    db.executemany('INSERT INTO listing VALUES(?,?,?,?,?,?,?,?,?,?,?)', checked_rows(directory, key, arch))
    entries, count, bodies, jumps = db.execute('''SELECT count(*),sum(n),sum(b),sum(j) FROM
        (SELECT entry,count(*) n,count(DISTINCT sha256) b,min(jumpout)>0 j
         FROM listing WHERE image=? GROUP BY entry)''', (key,)).fetchone()
    if summary != dict(image=key, entries=entries, listings=count, alternatives=count-entries):
        raise ValueError(f'wrong listing count for {label}')
    totals = dict(entries=entries, listings=count, alternatives=count-entries,
                  distinct_bodies=bodies, only_jumpout=jumps, section_bytes=sum(b-a for a,b,_,_ in regions))
    return dict(image=key, architecture=arch, totals=totals, files=hashes)


def catalog(inputs, output, directories, prior=None, indexed=()):
    """Join a complete set by image digest. Each image must have one active export."""
    images = inventory(inputs)
    sources = {}
    if prior:
        manifest = json.loads(prior.read_bytes())
        for name, item in manifest['images'].items():
            folder = prior.parent/name
            files = {f: manifest['sha256'][(folder/f).relative_to(prior.parents[2]).as_posix()]
                     for f in ('functions.tsv', 'pseudocode.c', 'summary.json')}
            if item['image'] in sources or json.loads((folder/'summary.json').read_bytes()) != item:
                raise ValueError(f'invalid previous export for {name}')
            sources[item['image']] = folder, files
    for folder in indexed:
        evidence = json.loads((folder/'evidence.json').read_bytes())
        summary = json.loads((folder/'summary.json').read_bytes())
        key = summary['image']
        if (key in sources or evidence.get('sha256') != key or evidence.get('export') != summary or
                evidence.get('no_listing', 1) != 0):
            raise ValueError(f'duplicate or incomplete indexed export for {folder.name}')
        files = {name: digest(folder/name)
                 for name in ('functions.tsv', 'pseudocode.c', 'summary.json', 'evidence.json')}
        sources[key] = folder, files
    for folder in directories:
        report = json.loads((folder/'maps.json').read_bytes())
        key = report['image']
        if key in sources or not report['maps'] or report['maps'][0]['scope'] != 'all-functions':
            raise ValueError(f'duplicate or incomplete export for {key}')
        required = {'functions.tsv', 'pseudocode.c', 'summary.json', 'failures.tsv'}
        if required != set(report['sha256']):
            raise ValueError(f'missing file hashes for {key}')
        sources[key] = folder, {**report['sha256'], 'maps.json': digest(folder/'maps.json')}
    if sources.keys() != images.keys():
        raise ValueError(f'unmatched image hashes: {sorted(sources.keys() ^ images.keys())}')
    output.mkdir()
    total, exports = Counter(), {}
    dbfile = output/'listings.sqlite'
    with closing(sqlite3.connect(dbfile)) as db:
        db.executescript('''CREATE TABLE image(sha256 TEXT PRIMARY KEY, name TEXT UNIQUE, path TEXT, arch TEXT);
            CREATE TABLE listing(image TEXT, id INTEGER, entry TEXT, name TEXT, source TEXT,
                line INTEGER, offset INTEGER, size INTEGER, sha256 TEXT, jumpout INTEGER,
                noreturn INTEGER, PRIMARY KEY(image,id)) WITHOUT ROWID;
            CREATE INDEX by_entry ON listing(image,entry);''')
        for key in sorted(images):
            folder, hashes = sources[key]
            name = folder.name
            result = index_image(db, folder, name, key, images[key], hashes)
            result['path'] = folder.resolve().relative_to(output.parent.resolve()).as_posix()
            db.execute('INSERT INTO image VALUES(?,?,?,?)', (key, name, result['path'], result['architecture']))
            total.update(result['totals'])
            exports[name] = result
        db.execute('CREATE INDEX by_name ON listing(name COLLATE NOCASE)')
        db.commit()
        if db.execute('PRAGMA quick_check').fetchall() != [('ok',)]:
            raise ValueError('bad listing database')
    result = dict(images=exports, totals=dict(images=len(images), **total), index_sha256=digest(dbfile))
    with (output/'catalog.json').open('x', encoding='utf8') as fp:
        json.dump(result, fp, indent=2)
    return result['totals']


def lookup(index, image, entry):
    with closing(sqlite3.connect(index.resolve().as_uri()+'?mode=ro', uri=True)) as db:
        matches = db.execute('''SELECT path,l.id,l.name,source,line,offset,size,l.sha256 FROM listing l
            JOIN image i ON i.sha256=l.image WHERE i.name=? AND l.entry=? ORDER BY l.id DESC''',
                             (image, f'{entry:016x}')).fetchall()
    if not matches:
        raise ValueError('no listing for that image and entry')
    results = []
    for path, ident, name, source, line, offset, size, expected in matches:
        with (index.parent.parent/path/'pseudocode.c').open('rb') as fp:
            fp.seek(offset)
            body = fp.read(size)
        if len(body) != size or sha256(body).hexdigest() != expected:
            raise ValueError(f'changed pseudocode at {entry:#x}')
        results.append(dict(id=ident, name=name, source=source, line=line, code=body.decode('utf8').splitlines()))
    return results


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(required=True)
    write = commands.add_parser('publish')
    write.set_defaults(run=publish)
    for field in ('image', 'original', 'output'):
        write.add_argument(field, type=Path)
    write.add_argument('additional', nargs='*', type=Path)
    build = commands.add_parser('catalog')
    build.set_defaults(run=catalog)
    build.add_argument('inputs', type=Path)
    build.add_argument('output', type=Path)
    build.add_argument('directories', nargs='*', type=Path)
    build.add_argument('--prior', type=Path)
    build.add_argument('--indexed', nargs='*', default=(), type=Path)
    find = commands.add_parser('lookup')
    find.set_defaults(run=lookup)
    find.add_argument('index', type=Path)
    find.add_argument('image')
    find.add_argument('entry', type=lambda s: int(s, 0))
    args = vars(parser.parse_args())
    run = args.pop('run')
    print(json.dumps(run(**args), indent=2))
