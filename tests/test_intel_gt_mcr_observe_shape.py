"""Read-only MCR startup hook, truthful publication and forcewake provenance."""
from pathlib import Path
import re
import unittest

from test_intel_gt_reg_semantics import method_span, strip_comments
from test_intel_gt_mcr_source_checks import read_only_observer_audit, read_only_owner_audit

ROOT = Path(__file__).resolve().parent.parent


def bare_call(code, position):
    if position < 0:
        return False
    before = code[:position]
    if before.count('{') - before.count('}') != 1:
        return False
    boundary = max(before.rfind(';'), before.rfind('{'), before.rfind('}'))
    return not before[boundary + 1:].strip()


def wiring_audit(raw):
    failures = read_only_owner_audit(raw)
    code = strip_comments(raw, keep_strings=False)
    start_span = method_span(code, 'start')
    owner_span = method_span(raw, 'observeMcr')
    if not start_span or not owner_span:
        return failures + ['methods']
    start = code[start_span[0]:start_span[1]]
    compact_start = re.sub(r'\s+', '', start)
    owner = re.sub(r'\s+', '', strip_comments(raw[owner_span[0]:owner_span[1]]))
    identity = 'constUInt32vendorId=fPCI->configRead16(0),deviceId=fPCI->configRead16(2);'
    identity_guard = 'if(vendorId!=0x8086||deviceId!=0x9a68)'
    if not (0 <= compact_start.find(identity) < compact_start.find(identity_guard)):
        failures.append('read-identity')
    call = re.search(r'\bobserveMcr\s*\(\s*vendorId\s*,\s*deviceId\s*\)\s*;', start)
    all_calls = re.findall(r'(?<![:\w])observeMcr\s*\(', code)
    if len(all_calls) != 1 or not call or not bare_call(start, call.start()):
        failures.append('once-unconditional')
    wake = compact_start.find('if(!fMMIO||fBarBytes<0x1000000||')
    wake_end = compact_start.find('}', wake)
    hook = compact_start.find('observeMcr(vendorId,deviceId);')
    stage1 = compact_start.find('if(fStage==1){releaseWake();')
    if not (0 <= wake < wake_end < hook < stage1):
        failures.append('startup-order')
    wake_guard = compact_start[wake:wake_end] if wake >= 0 and wake_end >= 0 else ''
    # The property is that a refused wake LEAVES start() before the hook. Until
    # 2026-12-03 the only spelling of that was `return false;`. A refusal now
    # leaves through refusedStart(), which reports, cleans up, keeps the
    # service registered so its verdicts stay readable, and returns -- so both
    # spellings are an exit, and a guard holding neither is still caught.
    leaves = 'returnfalse;' in wake_guard or 'returnrefusedStart(' in wake_guard
    if ('!acquireWake(0xa188,0x130044,fGTWake)' not in wake_guard or
            '!acquireWake(0xa278,0xd84,fRenderWake)' not in wake_guard or
            not leaves):
        failures.append('validated-forcewake')
    required_prerequisites = ('constIGGtMcrObservePrerequisitesprerequisites={vendorId,deviceId,'
                              'fStage!=0,fOpened&&fPCI,fMMIO&&fBarMap,fBarBytes,fGTWake,fRenderWake};')
    if required_prerequisites not in owner:
        failures.append('real-prerequisites')
    if ('*value=static_cast<IntelGtBringup*>(context)->read32(offset);return*value!=0xffffffffu;' not in owner or
            owner.count('->read32(') != 1):
        failures.append('real-read-result')
    if owner.count('igGtMcrObserveTgl(&io,&prerequisites,&result)') != 1:
        failures.append('observer-call')
    # This publication adapter has no branches: even refusal gets the raw
    # markers and separate verdicts, with steering-applied explicitly false.
    if 'if(' in owner:
        failures.append('unconditional-report')
    for key, value in (
            ('ObserveVerdict', 'verdict'), ('DecodeVerdict', 'result.decodeVerdict'),
            ('PlanVerdict', 'result.planVerdict'), ('ReadCount', 'result.readCount'),
            ('ReadableMask', 'result.readableMask')):
        if f'setProperty("GTBringupMcr{key}",{value},32);' not in owner:
            failures.append('truthful-verdicts')
    for sample in (0, 1):
        for name, field in (('SliceEnable', 'SLICE'), ('DssEnable', 'DSS'), ('L3Fuse', 'L3'), ('Selector', 'SELECTOR')):
            if f'setProperty("GTBringupMcr{name}{sample}",result.reads[{sample}][IG_GTMCO_{field}].value,32);' not in owner:
                failures.append('raw-samples')
    for key, value in (('SamplesStable', 'result.samplesStable'), ('DecodeValid', 'result.decodeValid'),
                       ('PlanValid', 'result.planValid'), ('SteeringApplied', 'false')):
        if f'setProperty("GTBringupMcr{key}",{value});' not in owner:
            failures.append('validity-publication')
    if ('result.planValid?result.plan.writeValue:IG_GT_BASE_INVALID' not in owner or
            'result.decodeValid?result.topology.defaultSubslice:IG_GT_BASE_INVALID' not in owner):
        failures.append('unavailable-plan-values')
    return failures


def domain_audit(raw):
    code = strip_comments(raw)
    table = re.search(r'__gen12_fw_ranges\[\]\s*=\s*\{(.*?)\n\};', code, re.S)
    if not table:
        return ['missing-table']
    rows = [(int(a, 0), int(b, 0), domain) for a, b, domain in re.findall(
        r'GEN_FW_RANGE\((0x[0-9a-fA-F]+|\d+),\s*(0x[0-9a-fA-F]+|\d+),\s*(\w+)\)', table.group(1))]
    failures = []
    for offset, expected in ((0x9138, 'FORCEWAKE_GT'), (0x913c, 'FORCEWAKE_GT'),
                             (0x9118, 'FORCEWAKE_GT'), (0xfdc, '0')):
        matches = [domain for first, last, domain in rows if first <= offset and offset + 3 <= last]
        if matches != [expected]:
            failures.append(offset)
    return failures


class McrObservationWiring(unittest.TestCase):
    def setUp(self):
        self.source = (ROOT / 'phase0-kext/IntelGtBringup.cpp').read_text(encoding='utf-8')

    def change(self, method, before, after):
        start, end = method_span(self.source, method)
        body = self.source[start:end]
        self.assertEqual(body.count(before), 1)
        return self.source[:start] + body.replace(before, after) + self.source[end:]

    def test_live_read_only_hook(self):
        self.assertEqual(wiring_audit(self.source), [])
        header = (ROOT / 'phase0-kext/IntelGtMcrObserve.hpp').read_text(encoding='utf-8')
        self.assertEqual(read_only_observer_audit(header), [])

    def test_stage_one_cannot_skip_observation(self):
        changed = self.change('start', 'observeMcr(vendorId,deviceId);', 'if (fStage>1) observeMcr(vendorId,deviceId);')
        self.assertIn('once-unconditional', wiring_audit(changed))

    def test_observation_cannot_move_after_release(self):
        changed = self.change('start', 'observeMcr(vendorId,deviceId);\n    if (fStage==1) { releaseWake(); registerService(); return true; }',
                              'if (fStage==1) { releaseWake(); registerService(); return true; }\n    observeMcr(vendorId,deviceId);')
        self.assertIn('startup-order', wiring_audit(changed))

    def test_identity_must_come_from_pci_reads(self):
        changed = self.change('start', 'vendorId=fPCI->configRead16(0)', 'vendorId=0x8086u')
        self.assertIn('read-identity', wiring_audit(changed))

    def test_hardcoded_observation_target_is_not_the_validated_input(self):
        changed = self.change('start', 'observeMcr(vendorId,deviceId);', 'observeMcr(0x8086,0x9a68);')
        self.assertIn('once-unconditional', wiring_audit(changed))

    def test_unacknowledged_wake_path_cannot_reach_hook(self):
        changed = self.change('start', '!acquireWake(0xa278,0xd84,fRenderWake)', 'false')
        self.assertIn('validated-forcewake', wiring_audit(changed))

    def test_a_wake_guard_that_falls_through_cannot_reach_hook(self):
        changed = self.change('start', 'return refusedStart("BAR/forcewake acquisition failed");',
                              'fail("BAR/forcewake acquisition failed");')
        self.assertIn('validated-forcewake', wiring_audit(changed))

    def test_prerequisites_must_use_actual_ownership_flags(self):
        changed = self.change('observeMcr', 'fBarBytes,fGTWake,fRenderWake', 'fBarBytes,true,true')
        self.assertIn('real-prerequisites', wiring_audit(changed))

    def test_callback_must_propagate_unavailable_read(self):
        changed = self.change('observeMcr', 'return *value!=0xffffffffu;', 'return true;')
        self.assertIn('real-read-result', wiring_audit(changed))

    def test_applied_cannot_be_claimed(self):
        changed = self.change('observeMcr', '"GTBringupMcrSteeringApplied",false', '"GTBringupMcrSteeringApplied",true')
        self.assertIn('validity-publication', wiring_audit(changed))

    def test_failure_publication_cannot_be_guarded_by_success(self):
        changed = self.change('observeMcr', 'setProperty("GTBringupMcrObserveVerdict",verdict,32);',
                              'if (result.planValid) setProperty("GTBringupMcrObserveVerdict",verdict,32);')
        self.assertIn('unconditional-report', wiring_audit(changed))


class McrObservationSource(unittest.TestCase):
    def setUp(self):
        self.uncore = (ROOT / 'reference/i915/intel_uncore.c').read_text(encoding='utf-8')

    def test_full_dwords_have_the_cited_domains(self):
        self.assertEqual(domain_audit(self.uncore), [])

    def test_wrong_fuse_domain_is_detected(self):
        changed, count = re.subn(r'(GEN_FW_RANGE\(0x8500, 0x94cf, )FORCEWAKE_GT', r'\g<1>0', self.uncore)
        self.assertGreater(count, 0)
        self.assertEqual(domain_audit(changed), [0x9138, 0x913c, 0x9118])

    def test_wrong_selector_domain_is_detected(self):
        changed, count = re.subn(r'(GEN_FW_RANGE\(0x0, 0x1fff, )0', r'\g<1>FORCEWAKE_RENDER', self.uncore)
        self.assertGreater(count, 0)
        self.assertEqual(domain_audit(changed), [0xfdc])


if __name__ == '__main__':
    unittest.main()
