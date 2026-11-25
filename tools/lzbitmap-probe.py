# Read-only LZBITMAP probe for the cryptex dyld .map file (METAL-10, t-bf41d6).
# Opens the Preboot cryptex image read-only, reads the .map file's decmpfs header and
# resource fork, and decodes each 64 KiB chunk three ways: dissect.util's
# lzbitmap.decompress, a faithful reimplementation that records where it stops, and the
# same reimplementation with an end-of-token fix. Nothing is written anywhere.
# Usage: python tools/lzbitmap-probe.py [image.dmg]
import hashlib
import importlib.util
import struct
import sys
from pathlib import Path

from dissect.apfs import APFS
from dissect.util.compression import lzbitmap

sys.stdout.reconfigure(errors='backslashreplace')

HERE = Path(__file__).resolve().parent
_spec = importlib.util.spec_from_file_location('dci', HERE / 'dyld-cache-images.py')
m = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(m)

IMG = sys.argv[1] if len(sys.argv) > 1 else 'C:/Users/Kentl/macos-vm/scratch/sonoma-24G830-preboot-cryptex1-os.dmg'
MAP = '/System/Library/dyld/dyld_shared_cache_x86_64h.map'
MAGIC = b'ZBM' + bytes([9])
CHUNK = 65536
H = struct.Struct('<H')
GPU = (b'MTLDriver', b'GLDriver', b'MTLCompiler', b'Metal.framework', b'IOAccel')


class Exhausted(Exception):
    pass


def u24(b, o):
    return int.from_bytes(b[o:o + 3], 'little')


def xread(x):
    f = getattr(x, 'open', None)
    if callable(f):
        return f().read()
    for a in ('data', 'value'):
        v = getattr(x, a, None)
        if isinstance(v, (bytes, bytearray)):
            return bytes(v)
    raise RuntimeError('no reader for xattr')


def decode_sub(buf, usize, out, tr, fix):
    # One compressed sub-chunk, appended to out. Like dissect, match distances are
    # checked against the whole stream output, and the distance carries across tokens.
    start = len(out)
    doff0, boff0, toff = u24(buf, 6), u24(buf, 9), u24(buf, 12)
    doff, boff, loff = doff0, boff0, 15
    bits = int.from_bytes(buf[-17:], 'little')
    tmap = []
    for i in range(15):
        if i < 3:
            tmap.append((None, i))
        else:
            tmap.append((bits & 0xFF, (bits >> 8) & 3))
            bits >>= 10
    nib = []
    for b in buf[toff:-17]:
        nib.append(b & 0xF)
        nib.append(b >> 4)
    tr.update(doff=doff0, boff=boff0, toff=toff, nibbles=len(nib))
    pos = 0
    dist = 8
    prev = None
    rem = usize
    while rem > 0:
        if prev is None:
            if pos >= len(nib):
                tr['stop'] = 'tokens ended with %d bytes still due' % rem
                break
            idx = nib[pos]
            pos += 1
        else:
            idx = prev
        if idx == 0xF:
            raise ValueError('index nibble 0xF at %d' % (pos - 1))
        if pos >= len(nib):
            if not fix:
                tr.update(fail='repeat nibble read past token end', at_nibble=pos, last_idx=idx,
                          remaining=rem, produced=len(out) - start, tail=nib[-6:])
                raise Exhausted(tr['fail'])
            tr['fix_used'] = 'final index had no follower nibble; repeat=1 with %d bytes due' % rem
            prev = None
            repeat = 1
        else:
            r = nib[pos]
            pos += 1
            if r != 0xF:
                prev = r
                repeat = 1
            else:
                prev = None
                total = 4
                while r == 0xF:
                    if pos >= len(nib):
                        tr.update(fail='token end inside repeat count', remaining=rem,
                                  produced=len(out) - start)
                        raise Exhausted(tr['fail'])
                    r = nib[pos]
                    pos += 1
                    total += r
                repeat = total
        for _ in range(repeat):
            if fix and rem <= 0:
                break
            bm, tok = tmap[idx]
            if idx < 3:
                bm = buf[boff]
                boff += 1
            if tok == 1:
                dist = buf[doff]
                doff += 1
            elif tok == 2:
                (dist,) = H.unpack_from(buf, doff)
                doff += 2
            for _ in range(8):
                if bm & 1:
                    out.append(buf[loff])
                    loff += 1
                else:
                    if dist > len(out):
                        raise ValueError('match distance %d > produced %d' % (dist, len(out)))
                    out.append(out[-dist])
                bm >>= 1
                rem -= 1
                if rem == 0:
                    break
    tr.update(out=len(out) - start, lit_end=loff, dist_end=doff, bm_end=boff, nib_used=pos,
              regions_ok=(loff == doff0 and doff == boff0 and boff == toff))


def decode_stream(c, fix, subs):
    if c[:4] != MAGIC:
        raise ValueError('bad magic %r' % c[:4])
    pos = 4
    out = bytearray()
    while True:
        if pos + 6 > len(c):
            subs.append(dict(kind='eof', pos=pos, left=len(c) - pos))
            break
        cs, us = u24(c, pos), u24(c, pos + 3)
        if cs == us + 6:
            subs.append(dict(kind='raw', pos=pos, usize=us))
            out += c[pos + 6:pos + 6 + us]
        elif us == 0:
            subs.append(dict(kind='end', pos=pos, csize=cs, left=len(c) - pos))
            break
        elif cs < 15:
            subs.append(dict(kind='bad', pos=pos, csize=cs, usize=us))
            break
        else:
            tr = dict(kind='lzb', pos=pos, csize=cs, usize=us, short=(pos + cs > len(c)))
            subs.append(tr)
            decode_sub(c[pos:pos + cs], us, out, tr, fix)
        pos += cs
    return bytes(out)


def main():
    with open(IMG, 'rb') as fh:
        fs = list(m._get(APFS(fh), 'volumes'))[0]
        node = fs.get(MAP)
        hdr = xread(node.xattr['com.apple.decmpfs'])
        rsrc = xread(node.xattr['com.apple.ResourceFork'])
    magic, ctype, usize = struct.unpack_from('<4sIQ', hdr)
    n = struct.unpack_from('<I', rsrc)[0] // 4
    offs = struct.unpack_from('<%dI' % n, rsrc)
    chunks = [rsrc[offs[i]:offs[i + 1]] for i in range(n - 1)]
    print('image', IMG)
    print('map decmpfs magic %r type %d uncompressed %d rsrc bytes %d chunks %d' % (magic, ctype, usize, len(rsrc), len(chunks)))
    summary = dict(dissect_fail=[], reimpl_fail=[], fixed_fail=[], reimpl_vs_dissect_mismatch=[],
                   fixed_vs_dissect_mismatch=[], fixed_inconsistent=[])
    parts = []
    for i, c in enumerate(chunks):
        exp = min(CHUNK, usize - i * CHUNK)
        derr = ''
        try:
            o = lzbitmap.decompress(c)
        except Exception as e:
            o = None
            derr = type(e).__name__
            summary['dissect_fail'].append(i)
        subs_a, subs_b = [], []
        try:
            a = decode_stream(c, False, subs_a)
        except Exception:
            a = None
            summary['reimpl_fail'].append(i)
        try:
            b = decode_stream(c, True, subs_b)
        except Exception as e:
            b = None
            summary['fixed_fail'].append(i)
            print('  fixed decoder FAILED on chunk', i, type(e).__name__, e)
        if a is not None and o is not None and a != o:
            summary['reimpl_vs_dissect_mismatch'].append(i)
        if b is not None and o is not None and b != o:
            summary['fixed_vs_dissect_mismatch'].append(i)
        if b is None or len(b) != exp or any(s['kind'] == 'lzb' and not s.get('regions_ok') for s in subs_b):
            summary['fixed_inconsistent'].append(i)
        if o is None:
            dstat = 'FAIL ' + derr
        elif len(o) == exp:
            dstat = 'ok'
        else:
            dstat = 'len %d' % len(o)
        print('chunk %2d in %5d exp %5d dissect=%s fixed_out=%s' % (i, len(c), exp, dstat, None if b is None else len(b)))
        if o is None or i in (1, len(chunks) - 1):
            for s in subs_a:
                if 'fail' in s:
                    print('    unfixed', s)
            for s in subs_b:
                print('    fixed  ', s)
        parts.append(b or b'')
    print('SUMMARY', summary)
    data = b''.join(parts)
    print('decoded total', len(data), 'expected', usize, 'sha256', hashlib.sha256(data).hexdigest())
    textset = set(range(32, 127)) | {9, 10, 13}
    nontext = sum(1 for x in data if x not in textset)
    print('non-text bytes', nontext)
    print('---- head')
    print(data[:400].decode('ascii', 'backslashreplace'))
    print('---- tail')
    print(data[-300:].decode('ascii', 'backslashreplace'))
    print('---- GPU-related lines')
    lines = data.split(bytes([10]))
    for p in GPU:
        hits = [ln for ln in lines if p in ln]
        print(p.decode(), 'lines:', len(hits))
        for ln in hits[:15]:
            print('   ', ln.decode('ascii', 'backslashreplace').strip())
    clean = (not summary['fixed_fail'] and not summary['fixed_inconsistent']
             and not summary['fixed_vs_dissect_mismatch'] and len(data) == usize and nontext == 0)
    print('VERDICT', 'fix decodes every chunk consistently' if clean else 'fix incomplete, see SUMMARY')


if __name__ == '__main__':
    main()
