"""The host-tested CSB wait is the real Bringup adapter's single decision owner."""
from pathlib import Path
import re
import unittest

from test_intel_gt_reg_semantics import method_span, strip_comments

ROOT = Path(__file__).resolve().parent.parent
SHELL = ROOT / "phase0-kext" / "IntelGtBringup.cpp"
HEADER = ROOT / "phase0-kext" / "IntelGtCsb.hpp"


def audit(shell, header):
    failures = []
    code = strip_comments(shell, keep_strings=False)
    span = method_span(code, 'waitForRetirement')
    if span is None:
        return ['method']
    body = re.sub(r'\s+', '', code[span[0]:span[1]])
    call = 'igGtCsbWaitBcs0(&io,fContextId,fCsbHead,&result)'
    head = 'fCsbHead=result.head;'
    guard = 'if(!igGtCsbWaitSucceeded(verdict))returnfalse;'
    retire = 'fRetired=true;'
    pending = 'fSubmissionPending=false;'
    if body.count(call) != 1:
        failures.append('wait-call')
    if (body.count('returnstatic_cast<IntelGtBringup*>(context)->read32(offset);') != 1 or
            body.count('returnstatic_cast<IntelGtBringup*>(context)->write32(offset,value);') != 1):
        failures.append('io-callbacks')
    if body.count('static_cast<IntelGtBringup*>(context)->sleepForInterrupt(IrqContextSwitch);') != 1:
        failures.append('sleep-callback')
    if body.count(head) != 1:
        failures.append('accepted-head')
    if (body.count(guard) != 1 or body.count(retire) != 1 or body.count(pending) != 1 or
            not body.endswith('returntrue;}')):
        failures.append('retirement-guard')
    if all(token in body for token in (call, head, guard, retire, pending)):
        positions = [body.index(token) for token in (call, head, guard, retire, pending)]
        if positions != sorted(positions):
            failures.append('commit-order')
    if any(token in body for token in (
            'for(', 'while(', 'igGtCsbParseTgl(', 'igGtCsbEntryReadAction(',
            'igGtCsbReadPointerAckWord(', 'igGtCsbEventRetiresContext(')):
        failures.append('thin-adapter')
    # One definition and one call in the header; the shell must not carry a
    # second parsing path alongside the callback wait.
    parsed_header = strip_comments(header, keep_strings=False)
    if (len(re.findall(r'\bigGtCsbParseTgl\s*\(', parsed_header)) != 2 or
            re.search(r'\bigGtCsbParseTgl\s*\(', code)):
        failures.append('single-parser')
    return failures


class CsbWaitAdapter(unittest.TestCase):
    def setUp(self):
        self.shell = SHELL.read_text(encoding='utf-8')
        self.header = HEADER.read_text(encoding='utf-8')

    def mutate_wait(self, before, after):
        start, end = method_span(self.shell, 'waitForRetirement')
        body = self.shell[start:end]
        self.assertEqual(body.count(before), 1)
        return self.shell[:start] + body.replace(before, after) + self.shell[end:]

    def test_live_adapter(self):
        self.assertEqual(audit(self.shell, self.header), [])

    def test_missing_wait_is_detected(self):
        changed = self.mutate_wait('igGtCsbWaitBcs0(', 'unrelatedWait(')
        self.assertIn('wait-call', audit(changed, self.header))

    def test_wrong_submitted_context_is_detected(self):
        changed = self.mutate_wait('&io,fContextId,fCsbHead,&result', '&io,0u,fCsbHead,&result')
        self.assertIn('wait-call', audit(changed, self.header))

    def test_wrong_initial_head_is_detected(self):
        changed = self.mutate_wait('&io,fContextId,fCsbHead,&result', '&io,fContextId,0u,&result')
        self.assertIn('wait-call', audit(changed, self.header))

    def test_ack_must_return_the_real_write_verdict(self):
        changed = self.mutate_wait('return static_cast<IntelGtBringup *>(context)->write32(offset,value);',
                                   'static_cast<IntelGtBringup *>(context)->write32(offset,value); return true;')
        self.assertIn('io-callbacks', audit(changed, self.header))

    def test_sleep_must_wait_on_context_switch_irq(self):
        changed = self.mutate_wait('sleepForInterrupt(IrqContextSwitch)', 'sleepForInterrupt(IrqUser)')
        self.assertIn('sleep-callback', audit(changed, self.header))

    def test_failed_ack_candidate_cannot_become_committed_head(self):
        changed = self.mutate_wait('fCsbHead=result.head;', 'fCsbHead=result.slot;')
        self.assertIn('accepted-head', audit(changed, self.header))

    def test_completion_requires_wait_success(self):
        changed = self.mutate_wait('if (!igGtCsbWaitSucceeded(verdict)) return false;', '')
        self.assertIn('retirement-guard', audit(changed, self.header))

    def test_pending_cannot_clear_before_success_guard(self):
        changed = self.mutate_wait('if (!igGtCsbWaitSucceeded(verdict)) return false;\n    fRetired=true; fSubmissionPending=false;',
                                   'fSubmissionPending=false; if (!igGtCsbWaitSucceeded(verdict)) return false; fRetired=true;')
        self.assertIn('commit-order', audit(changed, self.header))

    def test_parallel_shell_decoder_is_detected(self):
        changed = self.mutate_wait('IGGtCsbWaitResult result={};',
                                   'IGGtCsbWaitResult result={}; igGtCsbParseTgl(0,0,0,nullptr);')
        self.assertIn('thin-adapter', audit(changed, self.header))
        self.assertIn('single-parser', audit(changed, self.header))

    def test_callback_wait_must_use_the_existing_parser(self):
        before = 'out->parseVerdict = igGtCsbParseTgl('
        self.assertEqual(self.header.count(before), 1)
        changed = self.header.replace(before, 'out->parseVerdict = anotherDecoder(')
        self.assertIn('single-parser', audit(self.shell, changed))


if __name__ == '__main__':
    unittest.main()
