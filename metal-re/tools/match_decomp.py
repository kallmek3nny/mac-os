#!/usr/bin/env python3
"""Instruction-matching decompilation compiler and verifier for Apple ARM64e Metal/AGX/IOGPU binaries."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from hashlib import sha256
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import tempfile

from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

from instruction_map import sections


DEFAULT_CLANG = Path(r'C:\Program Files\Windhawk\Compiler\bin\clang++.exe')
INLINE_ASM_RE = re.compile(r'\b(?:__asm(?:__)?|asm)\b|\.(?:inst|byte|word|long)\b')

def find_clang():
    env = os.environ.get('METAL_CLANG')
    if env:
        p = Path(env)
        if p.is_file():
            return p
        raise FileNotFoundError(f'METAL_CLANG not found: {p}')
    if DEFAULT_CLANG.is_file():
        return DEFAULT_CLANG
    raise FileNotFoundError('clang++ not found; set METAL_CLANG')


def check_pure_source(path):
    """Reject inline assembly or raw byte directives so every match comes from genuine C/C++ codegen."""
    text = path.read_text(encoding='utf8')
    # Strip C/C++ comments before checking.
    stripped = re.sub(r'//[^\n]*|/\*.*?\*/', '', text, flags=re.S)
    match = INLINE_ASM_RE.search(stripped)
    if match:
        raise ValueError(f'{path.name} contains forbidden inline assembly token {match.group(0)!r}')


def parse_macho_object(data):
    """Extract __TEXT,__text bytes, per-offset relocation map, and sorted function symbol extents from a Mach-O .o."""
    magic, _, _, _, ncmds, _, _, _ = struct.unpack_from('<8I', data, 0)
    if magic != 0xfeedfacf:
        raise ValueError(f'expected 64-bit Mach-O object, got {magic:#x}')
    pos = 32
    text_sec = None
    symtab = None
    for _ in range(ncmds):
        cmd, cmdsize = struct.unpack_from('<2I', data, pos)
        if cmd == 0x19:  # LC_SEGMENT_64
            nsects, = struct.unpack_from('<I', data, pos + 64)
            spos = pos + 72
            for idx in range(nsects):
                sname = data[spos:spos + 16].split(b'\0', 1)[0].decode()
                segname = data[spos + 16:spos + 32].split(b'\0', 1)[0].decode()
                addr, size, offset, _, reloff, nreloc = struct.unpack_from('<2Q4I', data, spos + 32)
                if segname == '__TEXT' and sname == '__text':
                    text_sec = dict(index=idx + 1, addr=addr, size=size, offset=offset,
                                    reloff=reloff, nreloc=nreloc)
                spos += 80
        elif cmd == 0x2:  # LC_SYMTAB
            symoff, nsyms, stroff, strsize = struct.unpack_from('<4I', data, pos + 8)
            symtab = dict(symoff=symoff, nsyms=nsyms, stroff=stroff, strsize=strsize)
        pos += cmdsize
    if text_sec is None or symtab is None:
        raise ValueError('Mach-O object missing __TEXT,__text or LC_SYMTAB')

    text_raw = data[text_sec['offset']:text_sec['offset'] + text_sec['size']]
    relocs = {}
    for i in range(text_sec['nreloc']):
        r_addr, r_info = struct.unpack_from('<iI', data, text_sec['reloff'] + 8 * i)
        r_type = (r_info >> 28) & 0xf
        relocs[r_addr] = r_type

    syms = []
    for i in range(symtab['nsyms']):
        n_strx, n_type, n_sect, n_desc, n_value = struct.unpack_from('<IBBHQ', data, symtab['symoff'] + 16 * i)
        if n_sect == text_sec['index'] and (n_type & 0x0e) == 0x0e:
            end = data.find(b'\0', symtab['stroff'] + n_strx)
            name = data[symtab['stroff'] + n_strx:end].decode('utf8', 'replace')
            if not name.startswith('ltmp'):
                syms.append((n_value - text_sec['addr'], name))
    syms.sort()
    funcs = {}
    for idx, (off, name) in enumerate(syms):
        nxt = syms[idx + 1][0] if idx + 1 < len(syms) else text_sec['size']
        f_relocs = {r - off: t for r, t in relocs.items() if off <= r < nxt}
        funcs[name] = (text_raw[off:nxt], f_relocs)
    return funcs


_IMAGE_CACHE = {}
_ARM64_CS = Cs(CS_ARCH_ARM64, CS_MODE_ARM)


def extract_target_bytes(image_path, expected_sha256, entry, size):
    st = image_path.stat()
    cache_key = (str(image_path), st.st_mtime_ns, st.st_size)
    cached = _IMAGE_CACHE.get(cache_key)
    if cached is None:
        data = image_path.read_bytes()
        actual = sha256(data).hexdigest()
        arch, regs = sections(data)
        cached = (data, actual, arch, regs)
        _IMAGE_CACHE[cache_key] = cached
    else:
        data, actual, arch, regs = cached
    if expected_sha256 and actual != expected_sha256:
        raise ValueError(f'{image_path.name} SHA-256 mismatch: {actual} != {expected_sha256}')
    if arch != 'arm64':
        raise ValueError(f'expected arm64 target, got {arch}')
    for lo, hi, off, _ in regs:
        if lo <= entry and entry + size <= hi:
            start = off + (entry - lo)
            if start + size > len(data):
                raise ValueError(f'truncated instruction range at {entry:#x} in {image_path.name}')
            return data[start:start + size]
    raise ValueError(f'range {entry:#x}+{size} outside instruction sections of {image_path.name}')


_IMM12_MEM_OPS = frozenset((
    0xf9400000, 0xb9400000, 0x3dc00000, 0xfd400000, 0xbd400000, 0x7d400000, 0x3d400000,  # ldr
    0x39400000,  # ldrb
    0xb9800000,  # ldrsw
    0xf9000000, 0xb9000000, 0x3d800000, 0xfd000000, 0xbd000000, 0x7d000000, 0x3d000000,  # str
    0x39000000,  # strb
))


def _word_matches_reloc(cw, tw, kind):
    """Fast bitwise check for ARM64 relocation-slot matches + Apple ld64 relaxation."""
    # b / bl imm26
    op6 = cw & 0xfc000000
    if op6 in (0x14000000, 0x94000000):
        return kind == 2 and (tw & 0xfc000000) == op6  # BRANCH26
    # adrp
    if (cw & 0x9f000000) == 0x90000000:
        return kind in (3, 5) and (tw & 0x9f00001f) == (cw & 0x9f00001f)
    # PAGEOFF12 or GOT_LOAD_PAGEOFF12. A GOT load must be a 64-bit load.
    op10 = cw & 0xffc00000
    if kind != 4 and not (kind == 6 and op10 == 0xf9400000):
        return False
    if op10 in (0x11000000, 0x91000000):
        return (tw & 0xffc003ff) == (cw & 0xffc003ff)
    # unsigned-offset imm12 ldr/ldrb/ldrsw/str/strb
    if op10 in _IMM12_MEM_OPS:
        if (tw & 0xffc003ff) == (cw & 0xffc003ff):
            return True
        # Apple ld64 / dyld_shared_cache relaxes 64-bit GOT/ObjC-ref
        # `ldr Xt, [Xn, #pageoff]` (0xf9400000) -> `add Xt, Xn, #pageoff` (0x91000000).
        if op10 == 0xf9400000 and (tw & 0xffc00000) == 0x91000000 and (cw & 0x3ff) == (tw & 0x3ff):
            return True
    return False


def _describe_word(data, off):
    word = data[off:off + 4]
    if not word:
        return '<missing>'
    insn = next(_ARM64_CS.disasm(word, off), None)
    if insn is None:
        return f'{word.hex()}  <undecoded>'
    return f'{word.hex()}  {insn.mnemonic:8s} {insn.op_str}'


def compare_arm64(compiled_bytes, target_bytes, relocs, mode='raw'):
    """Compare every ARM64 word. A decoder stopping early cannot shorten a match."""
    if mode not in ('raw', 'reloc'):
        raise ValueError(f'unknown match mode: {mode}')
    if not target_bytes or len(target_bytes) % 4 or len(compiled_bytes) % 4:
        raise ValueError('expected a nonempty ARM64 target and whole 4-byte instructions')
    total_target = len(target_bytes) // 4
    compiled_count = len(compiled_bytes) // 4
    raw_matched = inst_matched = 0
    diffs = []
    for off in range(0, max(len(compiled_bytes), len(target_bytes)), 4):
        if off >= min(len(compiled_bytes), len(target_bytes)):
            diffs.append((off, _describe_word(compiled_bytes, off), _describe_word(target_bytes, off)))
            continue
        cw, = struct.unpack_from('<I', compiled_bytes, off)
        tw, = struct.unpack_from('<I', target_bytes, off)
        if cw == tw:
            raw_matched += 1
            inst_matched += 1
            continue
        if mode == 'reloc' and _word_matches_reloc(cw, tw, relocs.get(off)):
            inst_matched += 1
            continue
        diffs.append((off, _describe_word(compiled_bytes, off), _describe_word(target_bytes, off)))
    return dict(
        mode=mode,
        compiled_insns=compiled_count,
        target_insns=total_target,
        raw_matched_insns=raw_matched,
        inst_matched_insns=inst_matched,
        match_pct=round(100.0 * inst_matched / total_target, 2),
        exact=not diffs,
        diffs=diffs,
    )


def _compile_unit_source(clang, src, flags):
    check_pure_source(src)
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / (src.stem + '.o')
        if src.suffix == '.c':
            lang = ['-x', 'c']
        elif src.suffix == '.m':
            lang = ['-x', 'objective-c']
        elif src.suffix == '.mm':
            lang = ['-x', 'objective-c++']
        else:
            lang = []
        cmd = [str(clang), *lang, *flags, '-c', str(src), '-o', str(obj)]
        proc = subprocess.run(cmd, text=True, capture_output=True)
        if proc.returncode != 0:
            raise RuntimeError(f'compile failed for {src.name}:\n{proc.stderr}')
        return parse_macho_object(obj.read_bytes())


def verify_manifest(manifest_path, root_override=None, show_diffs=False, target_filter=None):
    manifest = json.loads(manifest_path.read_text(encoding='utf8'))
    clang = find_clang()
    base_dir = manifest_path.parent
    archive_root = Path(root_override) if root_override else Path(
        os.environ.get('METAL_CORPUS_INPUTS', manifest.get('default_inputs_root', ''))
    )
    active_units = [u for u in manifest['units'] if not target_filter or target_filter in u['name']]
    if not active_units:
        raise ValueError(f'no units selected in {manifest_path.name} (filter={target_filter!r})')
    unique_jobs = {}
    entries = set()
    for unit in active_units:
        if not unit['functions'] or not re.fullmatch(r'[0-9a-f]{64}', unit.get('image_sha256') or ''):
            raise ValueError(f"{unit['name']}: expected functions and a SHA-256 image pin")
        for fn in unit['functions']:
            address = int(fn['target_entry'], 0)
            key = (unit['image_sha256'], address)
            if key in entries:
                raise ValueError(f"{unit['name']}: duplicate target entry {address:#x}")
            entries.add(key)
            size = fn['target_size']
            if address % 4 or size <= 0 or size % 4:
                raise ValueError(f"{unit['name']}: invalid ARM64 range {address:#x}+{size}")
        src = base_dir / unit['source']
        ck = (str(src.resolve()), tuple(unit['flags']))
        if ck not in unique_jobs:
            unique_jobs[ck] = (src, unit['flags'])

    compile_cache = {}
    if len(unique_jobs) > 1:
        workers = min(len(unique_jobs), max(1, os.cpu_count() or 1), 8)
        with ThreadPoolExecutor(max_workers=workers) as ex:
            futs = {ck: ex.submit(_compile_unit_source, clang, src, fl) for ck, (src, fl) in unique_jobs.items()}
            for ck, fut in futs.items():
                compile_cache[ck] = fut.result()
    else:
        for ck, (src, fl) in unique_jobs.items():
            compile_cache[ck] = _compile_unit_source(clang, src, fl)

    results = []
    for unit in active_units:
        src = base_dir / unit['source']
        compiled_funcs = compile_cache[(str(src.resolve()), tuple(unit['flags']))]
        img_path = archive_root / unit['target_image']
        unit_results = []
        for fn in unit['functions']:
            sym = fn['symbol']
            if sym not in compiled_funcs:
                raise ValueError(f'symbol {sym} not emitted by {src.name}; got {sorted(compiled_funcs)}')
            c_bytes, relocs = compiled_funcs[sym]
            # Trim trailing clang alignment NOP padding past target size only if trailing words are NOPs.
            tsize = fn['target_size']
            if len(c_bytes) > tsize and (len(c_bytes) - tsize) % 4 == 0:
                tail = c_bytes[tsize:]
                if all(w == 0xd503201f for w, in struct.iter_unpack('<I', tail)):
                    c_bytes = c_bytes[:tsize]
            t_bytes = extract_target_bytes(img_path, unit['image_sha256'], int(fn['target_entry'], 0), tsize)
            cmp_res = compare_arm64(c_bytes, t_bytes, relocs, mode=fn.get('mode', 'raw'))
            min_pct = fn.get('min_match_pct')
            item = dict(unit=unit['name'], symbol=sym, entry=fn['target_entry'],
                        apple_name=fn.get('apple_name', sym),
                        min_match_pct=min_pct,
                        meets_floor=(min_pct is None or cmp_res['match_pct'] >= min_pct),
                        **cmp_res)
            unit_results.append(item)
            if show_diffs and item['diffs']:
                print(f"\n--- DIFF {unit['name']} :: {sym} ({item['inst_matched_insns']}/{item['target_insns']}, {item['match_pct']}%) ---")
                for off, c_str, t_str in item['diffs'][:35]:
                    print(f"  +{off:03x}  GOT: {c_str:44s} | EXP: {t_str}")
                if len(item['diffs']) > 35:
                    print(f"  ... ({len(item['diffs']) - 35} more diffs)")
        results.extend(unit_results)
    total_insns = sum(r['target_insns'] for r in results)
    matched_insns = sum(r['inst_matched_insns'] for r in results)
    exact_funcs = sum(1 for r in results if r['exact'])
    floor_ok_funcs = sum(1 for r in results if r['meets_floor'])
    return dict(
        compiler=str(clang),
        functions=len(results),
        exact_functions=exact_funcs,
        floor_ok_functions=floor_ok_funcs,
        total_insns=total_insns,
        matched_insns=matched_insns,
        overall_pct=round(100.0 * matched_insns / total_insns, 2) if total_insns else 0.0,
        items=[{k: v for k, v in r.items() if k != 'diffs'} for r in results],
    )


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('manifest', type=Path, help='decomp/manifest.json')
    parser.add_argument('--inputs', type=Path, help='Corpus-inputs root override')
    parser.add_argument('--filter', help='substring filter on unit name')
    parser.add_argument('--diff', action='store_true', help='print side-by-side instruction diffs')
    parser.add_argument('--allow-near-match', action='store_true',
                        help='check per-function min_match_pct floors instead of requiring 100%% exact match')
    parser.add_argument('--json', action='store_true', help='print JSON summary report')
    args = parser.parse_args()
    rep = verify_manifest(args.manifest, args.inputs, show_diffs=args.diff, target_filter=args.filter)
    if args.json:
        print(json.dumps(rep, indent=2))
    else:
        for it in rep['items']:
            if it['exact']:
                tag = 'MATCH'
            elif args.allow_near_match and it['meets_floor']:
                tag = 'FLOOR'
            else:
                tag = 'DIFF '
            extra = f" floor>={it['min_match_pct']}%" if it['min_match_pct'] is not None else ''
            print(f"[{tag}] {it['unit']:26s} {it['entry']:18s} {it['apple_name']:48s} {it['inst_matched_insns']:3d}/{it['target_insns']:3d} ({it['match_pct']:6.2f}%) mode={it['mode']}{extra}")
        print(f"\nTOTAL: {rep['exact_functions']}/{rep['functions']} functions exact | {rep['matched_insns']}/{rep['total_insns']} instructions ({rep['overall_pct']:.2f}%)")
    if args.allow_near_match:
        if rep['floor_ok_functions'] != rep['functions']:
            raise SystemExit(1)
    elif rep['exact_functions'] != rep['functions']:
        raise SystemExit(1)
