#!/usr/bin/env python3
'''Self-check for this workspace: every file a document names must exist, and the generated
header must still match its generator.

The failure this exists to catch is specific. This tree is a pile of measurement notes, and a
note that cites `docs/07-...` or `abi/objc/Foo.json` for a file that was later renamed reads
exactly like a note that cites a file that is there. Nothing else in the repository would notice.
'''

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
# Only tokens that name an actual file: an extension present, or a trailing slash. Bare forms
# like `docs/06` and `docs/07` are cross-references in prose, not filenames, and the checker
# failing on those would be the checker being wrong rather than the tree.
# Extensions the citation check resolves. Kept as a list rather than a wildcard because the point is
# to name what the tree can cite; `tsv` was missing for a whole session after abi/token-tables.tsv
# landed, which meant a document could cite a non-existent table and the gate stayed green. Adding an
# extension is therefore part of adding a new kind of file, not an afterthought.
EXT = r'(?:md|json|py|h|hpp|c|cpp|m|swift|txt|tsv|sh|bat|cmd|rev|sample)'
_CITED = r'`((?:docs|abi|tools)/[A-Za-z0-9_./-]+(?:[.]' + EXT + r'|/))`'
CITED = re.compile(_CITED)


def cited_but_missing():
    missing = []
    for doc in sorted(ROOT.glob('*.md')) + sorted((ROOT / 'docs').glob('*.md')):
        for token in CITED.findall(doc.read_text(encoding='utf-8')):
            if token.endswith('/') or '*' in token:
                continue
            if not (ROOT / token).exists() and not (ROOT.parent / token).exists():
                missing.append(f'{doc.relative_to(ROOT)} cites {token}')
    return missing


def header_in_sync():
    header = ROOT / 'abi/include/IntelMTLTokens.h'
    if not header.exists():
        return ['abi/include/IntelMTLTokens.h is missing']
    before = header.read_text(encoding='utf-8')
    proc = subprocess.run([sys.executable, str(ROOT / 'tools/gen_icl_tokens.py')],
                          capture_output=True, text=True)
    if proc.returncode != 0:
        return ['gen_icl_tokens.py failed: ' + proc.stderr.strip()[:200]]
    after = header.read_text(encoding='utf-8')
    return [] if before == after else ['abi/include/IntelMTLTokens.h is stale; regenerate it']


def tables_agree():
    """The size gates quoted in docs/11 must be the ones in abi/token-tables.tsv.

    Two directions, deliberately. A claim in the prose that the table does not support means a number
    was typed rather than extracted; a row in the table that the prose never mentions means a range was
    measured and then quietly dropped from the document. Both have happened in this project's other
    tracks, and neither is visible by reading either file alone.
    """
    tsv = ROOT / 'abi/token-tables.tsv'
    doc = ROOT / 'docs/11-intel-mtl-token-stream.md'
    if not tsv.exists() or not doc.exists():
        return []
    tabled = set()
    for line in tsv.read_text(encoding='utf-8').splitlines():
        if line.startswith('#') or not line or line.startswith('generation'):
            continue
        gen, cls, token, size = (line.split('\t') + [''])[:4]
        if cls == 'render' and size:
            tabled.add((int(token, 16), int(size)))
    # Row-wise, not a global regex: the render tables put three (token, size) pairs on one line, so a
    # single-consumption pattern pairs a token with the wrong cell as soon as one row has a blank size.
    quoted = set()
    for line in doc.read_text(encoding='utf-8').splitlines():
        cells = [c.strip() for c in line.split('|')]
        for i, cell in enumerate(cells[:-1]):
            m = re.fullmatch(r'`(0x1[0-9a-f]{4})`', cell)
            if not m:
                continue
            nxt = cells[i + 1]
            # Cells may carry a footnote marker (`16‡`), so take the leading digits rather than
            # requiring the whole cell to be numeric -- otherwise a documented size with a footnote
            # reads as undocumented.
            digits = re.match(r'(\d+)', nxt)
            if not digits:
                continue
            size = int(digits.group(1))
            # The ICL-vs-KBL handler-name table has columns `token | token | delta`, so a token cell
            # can be followed by another token and then a small number. A real minimum size is never
            # below 8 (the header itself) and never sits in a row whose previous cell is a token.
            if size < 8 or (i > 0 and re.fullmatch(r'`0x1[0-9a-f]{4}`', cells[i - 1])):
                continue
            quoted.add((int(m.group(1), 16), size))
    problems = []
    for token, size in sorted(quoted - tabled):
        problems.append('docs/11 says render 0x%05x needs %d bytes; abi/token-tables.tsv disagrees'
                        % (token, size))
    for token, size in sorted(tabled - quoted):
        problems.append('abi/token-tables.tsv has render 0x%05x at %d bytes; docs/11 does not quote it'
                        % (token, size))
    return problems


def tools_documented():
    """Every tool in tools/ must be named in README.md.

    Measured when this check was added: README named 7 of the 19 tools on disk. The twelve it
    omitted were the oldest and most load-bearing ones (dyldcache, decompile, macho_splice), which is
    exactly the drift a reader hits first: the file that explains how to reproduce the work did not
    mention the tools that did it.
    """
    tools_dir = ROOT / 'tools'
    readme = ROOT / 'README.md'
    if not tools_dir.is_dir() or not readme.exists():
        return []
    text = readme.read_text(encoding='utf-8')
    return ['tools/%s exists but README.md never names it' % p.name
            for p in sorted(tools_dir.glob('*.py'))
            if 'tools/%s' % p.name not in text]


def counts_in_status():
    """STATUS.md states how many docs and tools the tree has; check that it is still true.

    Only the literal `N docs / M tools` shape is checked, and prose that quotes a *past* value has to
    be spelled out in words ("twelve docs and sixteen tools") rather than in that shape -- otherwise
    the check reddens on its own history, which is exactly what happened the first time it ran.

    Written after finding three stale counts in one pass -- a "122 addresses" that was 123, a
    "12 docs / 16 tools" that was 20, and a "7 of 19 tools" that described a measurement rather than
    the current state. Counts that describe the tree are cheap to verify and embarrassing to leave.
    """
    status = ROOT / 'STATUS.md'
    if not status.exists():
        return []
    text = status.read_text(encoding='utf-8')
    docs = len(list((ROOT / 'docs').glob('*.md')))
    tools = len(list((ROOT / 'tools').glob('*.py')))
    problems = []
    for ndocs, ntools in re.findall(r'(\d+)\s*docs?\s*/\s*(\d+)\s*tools', text):
        if int(ndocs) != docs or int(ntools) != tools:
            problems.append('STATUS.md says %s docs / %s tools; the tree has %d / %d'
                            % (ndocs, ntools, docs, tools))
    return problems


def main():
    problems = (cited_but_missing() + header_in_sync() + tables_agree()
                + tools_documented() + counts_in_status())
    docs = len(list(ROOT.glob('docs/*.md')))
    tools = len(list(ROOT.glob('tools/*.py')))
    print(f'docs {docs}, tools {tools}')
    for problem in problems:
        print('  FAIL ' + problem)
    print(f'{len(problems)} problem(s)')
    return 1 if problems else 0


if __name__ == '__main__':
    sys.exit(main())
