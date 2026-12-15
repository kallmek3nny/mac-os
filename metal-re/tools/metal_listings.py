#!/usr/bin/env python3
"""Export all successful Metal listings, preserving alternatives and their source IDs."""

import argparse
from contextlib import closing
import csv
from hashlib import sha256
import json
from pathlib import Path
import sqlite3


def export(index, directory):
    with closing(sqlite3.connect(index.resolve().as_uri()+'?mode=ro', uri=True)) as db:
        summary = json.loads(db.execute('SELECT result FROM summary').fetchone()[0])
        query = '''SELECT id,entry,name,source,code FROM listing
                   WHERE error IS NULL AND code != '[]' ORDER BY entry,id DESC'''
        rows = ((key, entry, name, source, json.loads(code))
                for key, entry, name, source, code in db.execute(query))
        return export_rows(rows, directory, summary['architecture'], summary['sha256'])


def export_rows(rows, directory, architecture, digest):
    """Write a sorted stream from SQLite or a checked instruction map, including high kernel addresses."""
    directory.mkdir()
    listing = directory / 'pseudocode.c'
    table = directory / 'functions.tsv'
    entries = count = 0
    previous = -1
    with table.open('x', encoding='utf8', newline='') as fp, listing.open('xb') as out:
        tsv = csv.writer(fp, delimiter='\t', lineterminator='\n')
        tsv.writerow(('entry', 'name', 'source', 'id', 'line', 'offset', 'size', 'sha256', 'jumpout', 'noreturn'))
        out.write(f'// Hex-Rays pseudocode for {architecture} image {digest}\n'.encode())
        line = 2
        for key, entry, name, source, code in rows:
            text = '\n'.join(code)+'\n'
            body = text.encode('utf8')
            if entry < previous or not text.strip() or '\n' in name or '\n' in source:
                raise ValueError(f'invalid listing at {entry:#x}')
            out.write(f'\n// {entry:#x} {name} [{source} #{key}]\n'.encode('utf8'))
            tsv.writerow((hex(entry), name, source, key, line+2, out.tell(), len(body),
                          sha256(body).hexdigest(), text.count('JUMPOUT('), int('__noreturn' in text)))
            out.write(body)
            line += 2 + text.count('\n')
            entries += entry != previous
            previous = entry
            count += 1
    # The line and the byte offset must identify the very same text even for
    # non-ASCII names and large functions. Only complete output gets a summary.
    checked = 0
    with table.open(encoding='utf8', newline='') as fp, listing.open('rb') as stream:
        line = 1
        for row in csv.DictReader(fp, delimiter='\t'):
            while line < int(row['line']):
                if not stream.readline():
                    raise ValueError('truncated pseudocode')
                line += 1
            body = stream.read(int(row['size']))
            if (stream.tell()-len(body) != int(row['offset']) or len(body) != int(row['size'])
                    or sha256(body).hexdigest() != row['sha256']):
                raise ValueError(f"wrong listing at line {line}")
            line += body.count(b'\n')
            checked += 1
        if not checked or checked != count or stream.read(1):
            raise ValueError('listing count mismatch')
    result = dict(image=digest, entries=entries, listings=count, alternatives=count-entries)
    with (directory/'summary.json').open('x', encoding='utf8') as stream:
        json.dump(result, stream, indent=2)
    return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('index', type=Path)
    parser.add_argument('directory', type=Path)
    print(json.dumps(export(**vars(parser.parse_args()))))
