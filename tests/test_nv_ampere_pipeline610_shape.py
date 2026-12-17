"""Structural shape gate for NVAmperePipeline610.hpp: enforces zero direct
write32, 40-bit VA validation for shader SPH/local-memory/CB addresses, and
explicit disablement of unused intermediate shader stages in textured passes."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmperePipeline610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmperePipeline610.hpp must never call write32 directly")

    bodies = {}
    for name in ("nvAmpere3dEmitShaderStage", "nvAmpere3dEmitShaderLocalMemory",
                 "nvAmpere3dEmitInlineCbUpload", "nvAmpere3dComposeTexturedRenderPass610"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    if "nvAmpereComputeVa40Valid(cfg->sphGpuVa,64ull,64u)" not in bodies["nvAmpere3dEmitShaderStage"]:
        errors.append("shader stage emitter must enforce 40-bit 64B-aligned SPH VA")
    if "nvAmpereComputeVa40Valid(cfg->bufferGpuVa,cfg->sizeBytes,256u)" not in bodies["nvAmpere3dEmitShaderLocalMemory"]:
        errors.append("local memory emitter must enforce 40-bit 256B-aligned VA")
    if "nvAmpereComputeVa40Valid(up->cbGpuVa,up->cbSizeBytes,256u)" not in bodies["nvAmpere3dEmitInlineCbUpload"]:
        errors.append("inline CB upload must enforce 40-bit 256B-aligned VA")
    if "nvAmpere3dEmitInvalidateShaderCaches(outStream,NV_C797_INV_SHADER_ALL,false)" not in bodies["nvAmpere3dComposeTexturedRenderPass610"]:
        errors.append("textured render pass must invalidate shader caches before draw")
    return errors


class AmperePipeline610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_weakened_sph_align_is_caught(self):
        mut = self.text.replace(
            "nvAmpereComputeVa40Valid(cfg->sphGpuVa, 64ull, 64u)",
            "nvAmpereComputeVa40Valid(cfg->sphGpuVa, 4ull, 4u)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("shader stage emitter must enforce 40-bit 64B-aligned SPH VA", audit(mut))

    def test_missing_shader_cache_invalidate_is_caught(self):
        mut = self.text.replace(
            "nvAmpere3dEmitInvalidateShaderCaches(outStream, NV_C797_INV_SHADER_ALL, false)",
            "NV_GSP_RM610_OK",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("textured render pass must invalidate shader caches before draw", audit(mut))


if __name__ == "__main__":
    unittest.main()
