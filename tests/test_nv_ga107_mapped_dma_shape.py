"""Structural shape gate for NVGa107MappedDma.hpp: IOMapper ownership release,
clearMemoryDescriptor before DMA object release, zero C++ heap new/delete in
NVGa107IokitBackingPool, and zero raw MMIO writes."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107MappedDma.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"\b(?:OSWriteLittleInt|ioWrite|memoryWrite)\w*\s*\(", source):
        errors.append("DMA backing header must never issue MMIO writes")
    if re.search(r"\b(?:new|delete)\b", source):
        # Allow `= delete;` on copy constructors/assignment operators only.
        non_deleted_ctor = re.sub(r"=\s*delete\s*;", "", source)
        if re.search(r"\b(?:new|delete)\b", non_deleted_ctor):
            errors.append("IOKit backing pool must use static slots without heap new/delete")

    # Both NVGa107MappedDma and NVGa107PagedDma must release their copied IOMapper.
    if source.count("IOMapper::copyMapperForDevice(") != 2 or source.count("mapper->release();") != 2:
        errors.append("both contiguous and paged DMA mappers must pair copyMapperForDevice with mapper->release()")

    # Both release() methods must clear fDMA before calling clearMemoryDescriptor() then release().
    comp = compact(source)
    release_seq = compact("""
        IODMACommand *dma = fDMA;
        IOBufferMemoryDescriptor *backing = fBacking;
        fDMA = nullptr;
        fBacking = nullptr;
    """)
    if comp.count(release_seq) != 2 or comp.count("dma->clearMemoryDescriptor();dma->release();") != 2:
        errors.append("both contiguous and paged DMA release() must null fDMA before clearMemoryDescriptor/release")

    # Backing pool must wire all 6 NVGa107DmaBackingOps callbacks and retain/release provider.
    for token in ("retainProviderOp", "releaseProviderOp", "allocMapContiguousOp",
                  "allocMapPagedOp", "syncOutOp", "releaseMappingOp",
                  "pci->retain();", "pci->release();"):
        if token not in source:
            errors.append("missing backing pool wiring: " + token)

    # UserClient bridge must retain descriptors for clientMemoryForType, refuse
    # SEL_UNREGISTER_BUFFER on VRAM slots, guard VRAM free against quarantine,
    # and keep quarantined IOKit DMA slots pinned across closeClientAndTeardown and quiesce.
    for token in ("desc->retain();",
                  "if(in->slot<kMaxSlots&&extCtx->extState->isVidmemSlot[in->slot])returnNV_GA107_UC_ERR_ARGUMENT;",
                  "if(!anyQuarantined&&extCtx->extState&&extCtx->vram",
                  "if(fSlots[i].inUse&&!extCtx->base.rt->buffers[i].active)releaseSlotBacking(i);",
                  "if(fSlots[i].inUse&&!ctx->rt->buffers[i].active)releaseSlotBacking(i);",
                  "releaseSlotBacking(targetSlot);"):
        if token not in comp:
            errors.append("missing UserClient bridge safety invariant: " + token)

    return errors


class MappedDmaShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_leaked_iomapper_is_caught(self):
        mut = self.text.replace("mapper->release();", "// leaked", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("both contiguous and paged DMA mappers must pair copyMapperForDevice with mapper->release()",
                      audit(mut))

    def test_missing_clear_memory_descriptor_is_caught(self):
        mut = self.text.replace("dma->clearMemoryDescriptor();", "// skipped", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("both contiguous and paged DMA release() must null fDMA before clearMemoryDescriptor/release",
                      audit(mut))

    def test_heap_allocation_in_pool_is_caught(self):
        mut = self.text.replace("pci->retain();", "auto *x = new int; pci->retain();", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("IOKit backing pool must use static slots without heap new/delete", audit(mut))

    def test_unconditional_client_close_release_is_caught(self):
        mut = self.text.replace(
            "if (fSlots[i].inUse && !ctx->rt->buffers[i].active)",
            "if (fSlots[i].inUse)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn(
            "missing UserClient bridge safety invariant: if(fSlots[i].inUse&&!ctx->rt->buffers[i].active)releaseSlotBacking(i);",
            audit(mut),
        )

    def test_unconditional_quiesce_release_is_caught(self):
        mut = self.text.replace(
            "if (fSlots[i].inUse && !extCtx->base.rt->buffers[i].active)",
            "if (fSlots[i].inUse)",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn(
            "missing UserClient bridge safety invariant: if(fSlots[i].inUse&&!extCtx->base.rt->buffers[i].active)releaseSlotBacking(i);",
            audit(mut),
        )

    def test_missing_vram_quarantine_guard_is_caught(self):
        mut = self.text.replace(
            "if (!anyQuarantined && extCtx->extState && extCtx->vram",
            "if (extCtx->extState && extCtx->vram",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn(
            "missing UserClient bridge safety invariant: if(!anyQuarantined&&extCtx->extState&&extCtx->vram",
            audit(mut),
        )


if __name__ == "__main__":
    unittest.main()
