"""Source-derived TGL topology controls and plan-only integration boundary."""
import importlib.util
from pathlib import Path
import re
import tempfile
import unittest
from unittest.mock import patch

from test_intel_gt_reg_semantics import method_span, strip_comments

ROOT = Path(__file__).resolve().parent.parent
SPEC = importlib.util.spec_from_file_location('mcr_register_checker', ROOT / 'tools/check-registers.py')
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


class McrSources(unittest.TestCase):
    SOURCES = ('intel_sseu.c', 'intel_sseu.h', 'intel_gt_mcr.c', 'intel_gt_regs.h',
               'intel_workarounds.c', 'i915_pci.c')

    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.i915 = self.root / 'reference/i915'
        self.i915.mkdir(parents=True)
        (self.root / 'phase0-kext').mkdir()
        self.hdr = self.root / 'phase0-kext/IntelGtMcr.hpp'
        self.original = (ROOT / 'phase0-kext/IntelGtMcr.hpp').read_text(encoding='utf-8')
        self.hdr.write_text(self.original, encoding='utf-8')
        for name in self.SOURCES:
            (self.i915 / name).write_bytes((ROOT / 'reference/i915' / name).read_bytes())

    def run_check(self):
        report = Report()
        with patch.object(CHECKER, 'ROOT', self.root), patch.object(CHECKER, 'I915', self.i915):
            CHECKER.intel_gt_mcr_checks(report)
        return report

    def change(self, name, before, after):
        path = self.i915 / name
        source = path.read_text(encoding='utf-8')
        self.assertEqual(source.count(before), 1)
        path.write_text(source.replace(before, after), encoding='utf-8')

    def only_failure(self, label):
        self.assertEqual([name for name, _ in self.run_check().failures], [label])

    def test_live_sources_and_check_count(self):
        report = self.run_check()
        self.assertEqual(report.failures, [])
        self.assertEqual(len(report.passes), 25)

    def test_each_cited_constant_is_independently_checked(self):
        constants = re.findall(r'#define\s+(IG_GTMCR_\w*_I915_\w*)\s+(0x[0-9a-fA-F]+|\d+)u', self.original)
        self.assertEqual(len(constants), 13)
        for name, value in constants:
            with self.subTest(name=name):
                source, count = re.subn(r'(#define\s+' + name + r'\s+)\S+',
                                        r'\g<1>' + hex(int(value, 0) ^ 1) + 'u', self.original)
                self.assertEqual(count, 1)
                self.hdr.write_text(source, encoding='utf-8')
                report = self.run_check()
                self.assertEqual(len(report.failures), 1, report.failures)
                self.assertTrue(report.failures[0][0].startswith(name + ' vs '))

    def test_missing_source_fails_instead_of_skipping(self):
        for name in self.SOURCES:
            with self.subTest(name=name):
                path = self.i915 / name
                content = path.read_bytes()
                path.unlink()
                report = self.run_check()
                self.assertEqual(report.passes, [])
                self.assertEqual(len(report.failures), 1)
                self.assertIn(name + ' not found', report.failures[0][1])
                path.write_bytes(content)

    def test_dss_disable_polarity_cannot_replace_tgl_enable(self):
        self.change('intel_sseu.c', 'g_dss_en = intel_uncore_read(uncore, GEN12_GT_GEOMETRY_DSS_ENABLE);',
                    'g_dss_en = ~intel_uncore_read(uncore, GEN12_GT_GEOMETRY_DSS_ENABLE);')
        self.only_failure('TGL SSEU uses one slice and direct geometry DSS enables')

    def test_tgl_dimension_drift_is_detected(self):
        self.change('intel_sseu.c', 'intel_sseu_set_info(sseu, 1, 6, 16);', 'intel_sseu_set_info(sseu, 1, 8, 16);')
        self.only_failure('IG_GTMCR_TGL_MAX_DSS_I915_6 vs gen12_sseu_info_init max_subslices')

    def test_dss_mask_bound_is_checked(self):
        self.change('intel_sseu.c', 'u32 valid_ss_mask = GENMASK(sseu->max_subslices - 1, 0);',
                    'u32 valid_ss_mask = GENMASK(sseu->max_subslices - 2, 0);')
        self.only_failure('TGL DSS mask is limited by max_subslices independently of EUs')

    def test_l3_enable_polarity_cannot_replace_disable_fuses(self):
        self.change('intel_gt_mcr.c', '~intel_uncore_read(gt->uncore, GEN10_MIRROR_FUSE3)',
                    'intel_uncore_read(gt->uncore, GEN10_MIRROR_FUSE3)')
        self.only_failure('TGL L3 fuse is active-low with no newer-IP bank expansion')

    def test_highest_enabled_dss_is_not_the_minconfig_choice(self):
        self.change('intel_workarounds.c', 'subslice = __ffs(intel_sseu_get_hsw_subslices(sseu, 0));',
                    'subslice = __fls(intel_sseu_get_hsw_subslices(sseu, 0));')
        self.only_failure('default steering uses lowest enabled DSS before testing L3 overlap')

    def test_any_l3_overlap_is_not_enough_for_the_default(self):
        self.change('intel_workarounds.c', 'if (gt->info.l3bank_mask & BIT(subslice))',
                    'if (gt->info.l3bank_mask & intel_sseu_get_hsw_subslices(sseu, 0))')
        self.only_failure('default steering uses lowest enabled DSS before testing L3 overlap')

    def test_l3_fallback_must_use_first_enabled_bank(self):
        self.change('intel_gt_mcr.c', '*instance = __ffs(gt->info.l3bank_mask);',
                    '*instance = __fls(gt->info.l3bank_mask);')
        self.only_failure('separate L3BANK steering uses its lowest enabled bank')

    def test_partial_selector_mask_is_detected(self):
        path = self.i915 / 'intel_gt_regs.h'
        text, count = re.subn(r'(#define\s+GEN11_MCR_SLICE_MASK\s+GEN11_MCR_SLICE\()0xf\)',
                              r'\g<1>0x7)', path.read_text(encoding='utf-8'))
        self.assertEqual(count, 1)
        path.write_text(text, encoding='utf-8')
        self.only_failure('GEN11_MCR_SLICE RMW mask covers the complete field')

    def test_newer_mslice_policy_cannot_be_assumed_for_tgl(self):
        before = '#define GEN12_FEATURES \\\n'
        self.change('i915_pci.c', before, before + '\t.has_mslice_steering = 1, \\\n')
        self.only_failure('TGL is IP 12.0 without Xe_HP mslice steering')

    def test_missing_feature_chain_is_not_an_implicit_tgl_default(self):
        self.change('i915_pci.c', '#define GEN11_FEATURES', '#define REMOVED_FEATURES')
        self.only_failure('TGL is IP 12.0 without Xe_HP mslice steering')


MCR_USE = re.compile(r'IntelGtMcr(?:Observe)?\.hpp|\bigGtMcr\w+\b|\bIGGtMcr\w+\b|\bIG_GTM(?:CR|CO)_\w+')


def read_only_observer_audit(header):
    failures = []
    code = strip_comments(header, keep_strings=False)
    if re.search(r'\b(?:volatile|IOMemoryMap|IOService|new|reinterpret_cast|const_cast|__asm__|asm)\b'
                 r'|\b(?:write32|write64|writel|writeq|readl|readq|IOLog|setProperty|IOMalloc\w*)\s*\(', code):
        failures.append('physical-io')
    includes = re.findall(r'^\s*#include\s+"([^"]+)"', strip_comments(header), re.M)
    if includes != ['IntelGtMcr.hpp', 'IntelGtForcewake.hpp']:
        failures.append('observer-dependencies')
    io = re.search(r'struct\s+IGGtMcrObserveIo\s*\{([^}]*)\};', code, re.S)
    if not io or re.sub(r'\s+', '', io.group(1)) != 'void*context;bool(*read32)(void*,IGU32,IGU32*);':
        failures.append('read-only-callback')
    return failures


def read_only_owner_audit(source):
    failures = []
    includes = re.findall(r'^\s*#include\s+"([^"]+)"', strip_comments(source), re.M)
    if includes.count('IntelGtMcrObserve.hpp') != 1 or 'IntelGtMcr.hpp' in includes:
        failures.append('owner-include')
    code = strip_comments(source, keep_strings=False)
    span = method_span(code, 'observeMcr')
    if not span:
        return failures + ['owner-method']
    body = code[span[0]:span[1]]
    if re.search(r'\b(?:volatile|reinterpret_cast|const_cast)\b|\b(?:write32|irqWrite32|acquireWake|releaseWake)\s*\(', body):
        failures.append('owner-write')
    for use in MCR_USE.finditer(code):
        if not span[0] <= use.start() < span[1]:
            failures.append('unexpected-owner-use')
    return failures


def plan_only_audit(header, consumers):
    failures = []
    code = strip_comments(header, keep_strings=False)
    if re.search(r'\b(?:volatile|IOMemoryMap|IOService|new)\b|\b(?:read32|write32|writel|readl|writeq|IOLog|setProperty)\s*\(', code):
        failures.append('io-in-plan')
    includes = re.findall(r'^\s*#include\s+"([^"]+)"', strip_comments(header), re.M)
    if includes != ['IntelGtCmd.hpp', 'IntelGpuId.hpp']:
        failures.append('dependencies')
    for name, source in consumers.items():
        if name == 'IntelGtMcrObserve.hpp':
            if read_only_observer_audit(source):
                failures.append(name)
        elif name == 'IntelGtBringup.cpp':
            if read_only_owner_audit(source):
                failures.append(name)
        elif MCR_USE.search(strip_comments(source)):
            failures.append(name)
    return failures


class McrPlanBoundary(unittest.TestCase):
    def setUp(self):
        self.header = (ROOT / 'phase0-kext/IntelGtMcr.hpp').read_text(encoding='utf-8')
        self.consumers = {path.name: path.read_text(encoding='utf-8')
                          for path in (ROOT / 'phase0-kext').iterdir()
                          if path.suffix in ('.cpp', '.hpp', '.h') and path.name != 'IntelGtMcr.hpp'}

    def test_only_the_explicit_read_only_owner_consumes_planning(self):
        self.assertEqual(plan_only_audit(self.header, self.consumers), [])

    def test_direct_register_store_is_detected(self):
        mutated = self.header + '\nstatic void poke(volatile IGU32 *reg) { *reg = 0; }\n'
        self.assertIn('io-in-plan', plan_only_audit(mutated, self.consumers))

    def test_direct_planner_consumers_still_require_a_later_owner(self):
        for name in ('IntelGtProbe.cpp', 'IntelGtBringup.cpp'):
            with self.subTest(name=name):
                changed = dict(self.consumers)
                changed[name] += '\n#include "IntelGtMcr.hpp"\n'
                self.assertIn(name, plan_only_audit(self.header, changed))

    def test_observer_cannot_gain_a_store_callback(self):
        changed = dict(self.consumers)
        source = changed['IntelGtMcrObserve.hpp']
        needle = 'bool (*read32)(void *, IGU32, IGU32 *);'
        self.assertEqual(source.count(needle), 1)
        changed['IntelGtMcrObserve.hpp'] = source.replace(needle, needle + '\n    bool (*write32)(void *, IGU32, IGU32);')
        self.assertIn('IntelGtMcrObserve.hpp', plan_only_audit(self.header, changed))

    def test_read_only_method_cannot_store_selector(self):
        changed = dict(self.consumers)
        source = changed['IntelGtBringup.cpp']
        start, _ = method_span(source, 'observeMcr')
        changed['IntelGtBringup.cpp'] = source[:start + 1] + 'write32(0xfdc,0);' + source[start + 1:]
        self.assertIn('IntelGtBringup.cpp', plan_only_audit(self.header, changed))

    def test_other_bringup_methods_cannot_consume_the_plan(self):
        changed = dict(self.consumers)
        source = changed['IntelGtBringup.cpp']
        start, _ = method_span(source, 'claimEngine')
        changed['IntelGtBringup.cpp'] = source[:start + 1] + 'IGGtMcrDefaultPlan unused={}; (void)unused;' + source[start + 1:]
        self.assertIn('IntelGtBringup.cpp', plan_only_audit(self.header, changed))


if __name__ == '__main__':
    unittest.main()
