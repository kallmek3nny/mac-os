#!/bin/sh
# SPDX-License-Identifier: MIT
# Re-assemble all Tiger Lake 12p1 shaders with IGA, verify exact disasm->asm
# round-trip, and prove byte-for-byte agreement with C++ header arrays.
set -eu

IGA=${IGA:-/Users/kenny/rcs-experiments/intel-rcs3d-20261208.FbjPRG/build/IGAExe/iga64}
DIR=${1:-.}
TMP=$(mktemp -d /tmp/iggt-shader-audit.XXXXXX)
trap 'rm -rf "$TMP"' EXIT

python3 - "$IGA" "$DIR" "$TMP" <<'PY'
import re, struct, subprocess, sys
from pathlib import Path

iga, src_dir, tmp_dir = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3])
checks = [
    ('tgl-triangle-rgb-vs.asm', 'IntelGtRcsTriangleRgb.hpp', 'IG_GTRT_RGB_VS'),
    ('tgl-triangle-rgb-ps.asm', 'IntelGtRcsTriangleRgb.hpp', 'IG_GTRT_RGB_PS'),
    ('tgl-3d-mvp-vs.asm',       'IntelGtRcs3dRender.hpp',    'IG_GTR3D_MVP_VS'),
    ('tgl-3d-tex-ps.asm',       'IntelGtRcs3dRender.hpp',    'IG_GTR3D_TEX_PS'),
    ('tgl-3d-lit-tex-ps.asm',   'IntelGtRcs3dRender.hpp',    'IG_GTR3D_LIT_TEX_PS'),
]

for asm_name, hdr_name, sym in checks:
    asm_path = src_dir / asm_name
    bin_path = tmp_dir / f'{sym}.bin'
    dis_path = tmp_dir / f'{sym}.disasm'
    rt_path  = tmp_dir / f'{sym}.rt.bin'
    subprocess.check_call([str(iga), '-a', '-p=12p1', str(asm_path), '-o', str(bin_path)])
    dis = subprocess.check_output([str(iga), '-d', '-p=12p1', str(bin_path)])
    dis_path.write_bytes(dis)
    subprocess.check_call([str(iga), '-a', '-p=12p1', str(dis_path), '-o', str(rt_path)])
    raw = bin_path.read_bytes()
    assert raw == rt_path.read_bytes(), f'{asm_name}: round-trip mismatch'
    expected = list(struct.unpack(f'<{len(raw)//4}I', raw))

    hdr = (src_dir / hdr_name).read_text()
    m = re.search(rf'static const IGU32 {sym}\[\]\s*=\s*\{{([^}}]+)\}}', hdr)
    assert m, f'{sym} not found in {hdr_name}'
    actual = [int(tok, 16) for tok in re.findall(r'0x[0-9A-Fa-f]+', m.group(1))]
    assert actual == expected, f'{sym} in {hdr_name} differs from assembled {asm_name}!'
    print(f'SHADER_AUDIT_OK: {asm_name} ({len(raw)} B) == {hdr_name}:{sym} ({len(actual)} dwords, roundtrip=EXACT)')

print(f'ALL_{len(checks)}_TGL_12P1_SHADERS_EXACT_MATCH=PASS')
PY
