"""Source and real-adapter controls for TGL BCS0 cache setup/restoration."""
import importlib.util
from pathlib import Path
import re
import tempfile
import unittest
from unittest.mock import patch

from test_intel_gt_reg_semantics import method_span, strip_comments

ROOT = Path(__file__).resolve().parent.parent
SPEC = importlib.util.spec_from_file_location('mocs_register_checker', ROOT / 'tools/check-registers.py')
CHECKER = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CHECKER)


class Report:
    def __init__(self):
        self.passes = []
        self.failures = []

    def passed(self, label, detail):
        self.passes.append((label, detail))

    def failed(self, label, detail):
        self.failures.append((label, detail))


class MocsSources(unittest.TestCase):
    SOURCES = ('intel_mocs.c', 'intel_workarounds.c', 'intel_engine_regs.h',
               'intel_gpu_commands.h', 'intel_gt_regs.h', 'intel_engine_types.h',
               'gen8_engine_cs.c', 'intel_lrc.h', 'i915_pci.c')

    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.i915 = self.root / 'reference/i915'
        self.i915.mkdir(parents=True)
        (self.root / 'phase0-kext').mkdir()
        self.hdr = self.root / 'phase0-kext/IntelGtMocs.hpp'
        self.original = (ROOT / 'phase0-kext/IntelGtMocs.hpp').read_text(encoding='utf-8')
        self.hdr.write_text(self.original, encoding='utf-8')
        for name in self.SOURCES:
            (self.i915 / name).write_bytes((ROOT / 'reference/i915' / name).read_bytes())

    def run_check(self):
        report = Report()
        with patch.object(CHECKER, 'ROOT', self.root), patch.object(CHECKER, 'I915', self.i915):
            CHECKER.intel_gt_mocs_checks(report)
        return report

    def change(self, name, before, after, count=1):
        path = self.i915 / name
        source = path.read_text(encoding='utf-8')
        self.assertEqual(source.count(before), count)
        path.write_text(source.replace(before, after, 1), encoding='utf-8')

    def test_live_sources_and_full_check_count(self):
        report = self.run_check()
        self.assertEqual(report.failures, [])
        self.assertEqual(len(report.passes), 32)

    def test_each_cited_constant_has_an_independent_check(self):
        names = re.findall(r'#define\s+(IG_GTM_\w*_I915_\w*)\s+', self.original)
        self.assertGreater(len(names), 20)
        for name in names:
            with self.subTest(name=name):
                changed, count = re.subn(r'(#define\s+' + name + r'\s+)\S+', r'\g<1>0u', self.original)
                self.assertEqual(count, 1)
                self.hdr.write_text(changed, encoding='utf-8')
                report = self.run_check()
                self.assertEqual(len(report.failures), 1, report.failures)
                self.assertTrue(report.failures[0][0].startswith(name + ' vs '))

    def test_every_missing_source_fails_closed(self):
        for name in self.SOURCES:
            with self.subTest(name=name):
                path = self.i915 / name
                contents = path.read_bytes()
                path.unlink()
                report = self.run_check()
                self.assertEqual(len(report.failures), 1)
                self.assertIn(name + ' not found', report.failures[0][1])
                self.assertEqual(report.passes, [])
                path.write_bytes(contents)

    def test_changed_tgl_index_is_detected(self):
        path = self.i915 / 'intel_mocs.c'
        text, count = re.subn(r'(else if \(IS_TIGERLAKE.*?table->uc_index = )3;', r'\g<1>4;',
                              path.read_text(encoding='utf-8'), count=1, flags=re.S)
        self.assertEqual(count, 1)
        path.write_text(text, encoding='utf-8')
        self.assertTrue(any('UC_INDEX' in label for label, _ in self.run_check().failures))

    def test_swapped_l3_lanes_are_detected(self):
        self.change('intel_mocs.c', 'return low | (u32)high << 16;', 'return high | (u32)low << 16;')
        self.assertIn('odd MOCS entry uses high L3 lane', [label for label, _ in self.run_check().failures])

    def test_index_without_encryption_bit_shift_is_detected(self):
        self.change('intel_engine_regs.h', '(write) << 1', '(write) << 0')
        report = self.run_check()
        self.assertEqual(len(report.failures), 1, report.failures)
        self.assertIn('IG_GTM_INDEX_SHIFT_I915_1', report.failures[0][0])

    def test_missing_context_barrier_is_detected(self):
        self.change('intel_workarounds.c', 'ret = rq->engine->emit_flush(rq, EMIT_BARRIER);',
                    'ret = 0;', count=2)
        self.assertIn('context LRI is ordinary and bracketed by barriers',
                      [label for label, _ in self.run_check().failures])

    def test_non_global_tgl_is_detected(self):
        path = self.i915 / 'i915_pci.c'
        text, count = re.subn(r'(#define GEN12_FEATURES.*?\.has_global_mocs = )1', r'\g<1>0',
                              path.read_text(encoding='utf-8'), count=1, flags=re.S)
        self.assertEqual(count, 1)
        path.write_text(text, encoding='utf-8')
        self.assertIn('TGL uses global MOCS', [label for label, _ in self.run_check().failures])


def wiring_audit(raw):
    def body(name):
        span = method_span(raw, name)
        return re.sub(r'\s+', '', strip_comments(raw[span[0]:span[1]], keep_strings=False)) if span else ''

    failures = []
    claim, apply, dispatch = body('claimEngine'), body('submitCopy'), body('submitBatch')
    release, cleanup, start, io = body('releaseOwnedEngine'), body('cleanup'), body('start'), body('mocsIo')
    if 'igGtMocsPrepare(' not in claim or 'igGtMocsApplyCommand(' in claim:
        failures.append('capture-only')
    if not (0 <= start.find('if(fStage==2)') < start.find('boolcopied=submitCopy()')):
        failures.append('stage2')
    if not (0 <= apply.find('fEngineChanged=true;') < apply.find('igGtMocsApplyCommand(') <
            apply.find('if(!igGtMocsSucceeded(cacheVerdict))returnfalse;') < apply.find('write32(BCS+0x80')):
        failures.append('apply-order')
    if not (0 <= dispatch.find('igGtMocsValidateDispatch(') <
            dispatch.find('if(!igGtMocsSucceeded(inherited))returnfalse;') <
            dispatch.find('igGtdWriteBcs0MocsBatchStartToRing(') <
            dispatch.find('if(!igGtMocsNoteDispatch(&fMocs))returnfalse;') < dispatch.find('write32(BCS+0x550,1)')):
        failures.append('dispatch-order')
    if 'IG_GTX_CTXDESC_LEGACY64_I915_3,true)' not in dispatch:
        failures.append('privileged-context')
    if not (0 <= io.find('me->fSubmitRetained=true;me->retain();') < io.find('me->write32(offset,value)')):
        failures.append('retain-before-store')
    if ('igGtMocsReleasePrecheck(&fMocs,igGtTeardownPrecheck(&state))' not in release or
            not (0 <= release.find('if(!igGtTeardownMayRelease(pre,idle))') <
                 release.find('restoreInterruptMasks();') < release.find('igGtMocsRestore(') < release.find('cleanup();')) or
            'idle==IG_GTTD_IDLE_PROVEN,fFaulted,&fMocs' not in release or
            'if(!igGtMocsSucceeded(cacheRestore)){fQuarantined=true;fRestoreUncertain=true;' not in release):
        failures.append('stopped-restore')
    if not (0 <= cleanup.find('if(igGtMocsNeedsRestore(&fMocs))') < cleanup.find('restoreInterruptMasks();')):
        failures.append('cleanup-guard')
    if ('if(!copied&&!fQuarantined){fFaulted=true;' not in start or
            'if(releaseOwnedEngine(' not in start or 'if(fSubmitRetained){fSubmitRetained=false;release();}' not in start):
        failures.append('early-failure-release')
    if 'if(!fSubmitted&&!fSubmitRetained)return;' not in body('armSleepGuard'):
        failures.append('early-ownership-pm')
    return failures


class MocsWiring(unittest.TestCase):
    def setUp(self):
        self.source = (ROOT / 'phase0-kext/IntelGtBringup.cpp').read_text(encoding='utf-8')

    def changed(self, method, before, after):
        start, end = method_span(self.source, method)
        body = self.source[start:end]
        self.assertEqual(body.count(before), 1)
        return self.source[:start] + body.replace(before, after) + self.source[end:]

    def test_live_adapter(self):
        self.assertEqual(wiring_audit(self.source), [])

    def test_missing_dispatch_obligation_is_detected(self):
        changed = self.changed('submitBatch', 'if (!igGtMocsNoteDispatch(&fMocs)) return false;', '')
        self.assertIn('dispatch-order', wiring_audit(changed))

    def test_restoration_requires_real_stop_and_queue_proof(self):
        changed = self.changed('releaseOwnedEngine', 'idle==IG_GTTD_IDLE_PROVEN,fFaulted,&fMocs', 'true,true,&fMocs')
        self.assertIn('stopped-restore', wiring_audit(changed))

    def test_direct_cleanup_cannot_skip_cache_ownership(self):
        changed = self.changed('cleanup', 'if (igGtMocsNeedsRestore(&fMocs))', 'if (false && igGtMocsNeedsRestore(&fMocs))')
        self.assertIn('cleanup-guard', wiring_audit(changed))

    def test_initial_cache_write_is_retained_before_issuance(self):
        changed = self.changed('mocsIo', 'me->fSubmitRetained=true; me->retain();', '')
        self.assertIn('retain-before-store', wiring_audit(changed))

    def test_unsubmitted_cache_changes_cannot_bypass_stop(self):
        changed = self.changed('releaseOwnedEngine', 'igGtMocsReleasePrecheck(&fMocs,igGtTeardownPrecheck(&state))',
                               'igGtTeardownPrecheck(&state)')
        self.assertIn('stopped-restore', wiring_audit(changed))


if __name__ == '__main__':
    unittest.main()
