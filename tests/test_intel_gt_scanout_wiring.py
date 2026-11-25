"""Ensure the tested upload/scanout checks guard the real IOKit submit path."""
from pathlib import Path
import re
import unittest

from test_intel_gt_reg_semantics import method_span, strip_comments

ROOT = Path(__file__).resolve().parents[1]


def body(raw, name):
    span = method_span(raw, name)
    return re.sub(r'\s+', '', strip_comments(raw[span[0]:span[1]], keep_strings=False)) if span else ''


def audit(raw):
    failures = []
    upload = body(raw, 'copyScanoutRect32')
    live = body(raw, 'validateScanoutMapping')
    mapping = body(raw, 'mapScanout')
    fill = body(raw, 'fillScanoutRect32')
    if not ('fStage==4&&fCompleted&&fRetired&&!fFaulted&&fCPU&&' in upload and
            'state&&state->presentOk&&state->installed&&!state->unsafe' in upload):
        failures.append('owner')
    if not (0 <= upload.find('IOLockLock(fQueueLock)') < upload.find('igGtScanoutUpload32(') <
            upload.find('IOLockUnlock(fQueueLock)')):
        failures.append('serialized-upload')
    if ('returnstatic_cast<IntelGtBringup*>(context)->validateScanoutMapping();' not in upload or
            'returnstatic_cast<IntelGtBringup*>(context)->submitBatch(sequence);' not in upload):
        failures.append('callback-results')
    if ('if(verdict==IG_GTSU_OK)result=kIOReturnSuccess;' not in upload or
            'if(verdict==IG_GTSU_SUBMIT_FAILED)fFaulted=true;' not in upload):
        failures.append('completion')
    if ('pte!=state->ggttPtes[i]' not in live or
            '!igGtScanoutPageMatches(pte,leaves[i],fPatIndex)' not in live or
            'pd[state->plan.firstPdIndex+i]!=state->pdEntries[i]' not in live):
        failures.append('original-mapping')
    if ('!igGtScanoutPlaneEqual(before,state->plane)' not in live or
            'igGtScanoutPlaneVerdict(&before,&after,' not in live or
            'if(state&&verdict!=IG_GTSL_OK)state->presentOk=false;' not in live):
        failures.append('stale-latch')
    if not (0 <= mapping.find('sampleScanout(&first)') < mapping.find('sampleScanout(&second)') <
            mapping.find('if(liveVerdict!=IG_GTSL_OK)') < mapping.find('IOMalloc(')):
        failures.append('sample-before-allocation')
    if ('state->plane=first;' not in mapping or 'state->ggttPtes=ggttPtes;' not in mapping or
            'if(!validateScanoutMapping()){' not in mapping):
        failures.append('remember-original')
    checks = [m.start() for m in re.finditer(r'!validateScanoutMapping\(\)', fill)]
    if len(checks) != 2 or not (checks[0] < fill.find('submitBatch(fSequence)') < checks[1]):
        failures.append('fill-live-checks')
    code = strip_comments(raw, keep_strings=False)
    if re.search(r'\b(?:write32|irqWrite32)\s*\(', code) or re.search(r'\bggtt\s*\[[^]]+\]\s*=(?!=)', code):
        failures.append('read-only-display')
    return failures


class ScanoutWiring(unittest.TestCase):
    def setUp(self):
        self.raw = (ROOT / 'phase0-kext/IntelGtScanout.cpp').read_text(encoding='utf-8')

    def test_real_adapter_guards_submit(self):
        self.assertEqual(audit(self.raw), [])

    def test_ignored_retirement_result_is_detected(self):
        changed = self.raw.replace('return static_cast<IntelGtBringup *>(context)->submitBatch(sequence);',
                                   'static_cast<IntelGtBringup *>(context)->submitBatch(sequence); return true;')
        self.assertIn('callback-results', audit(changed))

    def test_replaced_original_mapping_is_detected(self):
        changed = self.raw.replace('pte!=state->ggttPtes[i]', 'pte!=pte')
        self.assertIn('original-mapping', audit(changed))

    def test_stale_mapping_cannot_be_retried_as_current(self):
        changed = self.raw.replace('if (state && verdict!=IG_GTSL_OK) state->presentOk=false;', '')
        self.assertIn('stale-latch', audit(changed))

    def test_fill_cannot_skip_live_checks(self):
        changed = self.raw.replace('!validateScanoutMapping()', 'false')
        self.assertIn('fill-live-checks', audit(changed))

    def test_upload_cannot_skip_queue_lock(self):
        changed = self.raw.replace('IOLockLock(fQueueLock);', '')
        self.assertIn('serialized-upload', audit(changed))

    def test_display_or_ggtt_write_is_detected(self):
        for addition in ('void bad() { write32(0x7019c, 0); }',
                         'void bad() { ggtt[index] = 0; }'):
            self.assertIn('read-only-display', audit(self.raw + addition))

    def test_bgra_order_mask_is_from_pinned_i915(self):
        source = (ROOT / 'reference/i915/skl_universal_plane_regs.h').read_text()
        helper = (ROOT / 'phase0-kext/IntelGtScanoutLive.hpp').read_text()
        source_bit = re.search(r'#define\s+PLANE_CTL_ORDER_RGBX\s+REG_BIT\((\d+)\)', source)
        helper_bit = re.search(r'#define\s+IG_GTSL_CTL_ORDER_RGBX_I915_BIT20\s+\(1u << (\d+)\)', helper)
        self.assertIsNotNone(source_bit)
        self.assertIsNotNone(helper_bit)
        self.assertEqual(source_bit[1], helper_bit[1])


if __name__ == '__main__':
    unittest.main()
