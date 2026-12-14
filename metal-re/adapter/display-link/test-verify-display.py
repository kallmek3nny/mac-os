#!/usr/bin/env python3
"""Exercise startup attribution without requiring a live login or changing launchd."""
from contextlib import redirect_stdout
from io import StringIO
import json
from pathlib import Path
import runpy
import subprocess
import unittest
from unittest.mock import patch


verify = runpy.run_path(str(Path(__file__).with_name('verify-display.py')))
SERVICES = {'IONDRVFramebuffer': 0x4d7, 'IntelGtAcceleratorBridge': 0x53b, 'IntelGtDisplayLink': 0x53c}


def event(tick, pid, message, boot='current'):
    return json.dumps(dict(bootUUID=boot, processID=pid, eventMessage=message,
                           machTimestamp=tick, timestamp=f'time-{tick}'))


def rejection(process):
    return ("Library Validation failed: Rejecting '/Library/GPUBundles/IntelGtMetalDevice.bundle/"
            f"Contents/MacOS/IntelGtMetalDevice' (Team ID: none, platform: no) for process '{process}'")


class BootCheck(unittest.TestCase):
    def setUp(self):
        self.events = [
            event(1, 1, 'Successfully spawned WindowServer[198] because ipc (mach)'),
            event(2, 0, 'child IONDRVFramebuffer(0x4d7) published'),
            event(3, 0, 'child IntelGtAcceleratorBridge(0x53b) published'),
            event(6, 198, 'IOFBSetDisplayModeAndDepth: Setting mode 0x0 fbRegID: 0x4d7'),
            event(5, 198, 'IOFBSetDisplayModeAndDepth: Setting mode 0x0 fbRegID: 0x4d7'),
            json.dumps({'finished': True}),
        ]

    def report(self, exit_code=0):
        def registry(name):
            if name == 'IOFramebufferUserClient':
                return [{'IOUserClientCreator': 'pid 198, WindowServer'}]
            return [{'IORegistryEntryID': SERVICES[name], 'IORegistryEntryName': '.Display_boot'}]

        job = subprocess.CompletedProcess([], 0, stdout=f'runs = 1\nlast exit code = {exit_code}\n')
        output = StringIO()
        report = verify['startup_report']
        with patch.dict(report.__globals__, registry=registry), redirect_stdout(output), \
                patch.object(subprocess, 'run', return_value=job), \
                patch.object(subprocess, 'check_output', side_effect=['current\n', '\n'.join(self.events)]):
            return report(), output.getvalue()

    def test_selection_and_denials_are_independent(self):
        self.events += [event(4, 0, 'child IntelGtDisplayLink(0x53c) published'),
                        event(0, 198, 'IOFBSetDisplayModeAndDepth: Setting mode fbRegID: 0x4d8'),
                        event(0, 199, 'IOFBSetDisplayModeAndDepth: Setting mode fbRegID: 0x4d7'),
                        event(7, 0, rejection('WindowServer(198)'), 'earlier'),
                        event(7, 0, rejection('WindowServer(200)')),
                        event(8, 0, rejection('WindowServer(198)')),
                        event(8, 0, rejection('Finder(457)'))]
        early, output = self.report()
        self.assertTrue(early)
        self.assertIn('WindowServer(198)=1 Finder=1', output)
        self.assertIn('time-5 mode setup', output)
        self.assertFalse(self.report(exit_code=1)[0])

    def test_wrong_boot_or_wrong_link_cannot_supply_a_missing_event(self):
        self.events += [event(4, 0, 'child IntelGtDisplayLink(0x53c) published', 'earlier'),
                        event(4, 0, 'child IntelGtDisplayLink(0x54f) published')]
        with self.assertRaisesRegex(SystemExit, 'Incomplete startup log for IntelGtDisplayLink'):
            self.report()

    def test_late_bridge_load_cannot_pass_as_early(self):
        self.events.append(event(7, 0, 'child IntelGtDisplayLink(0x53c) published'))
        early, output = self.report()
        self.assertFalse(early)
        self.assertIn('composition remains unverified', output)


if __name__ == '__main__':
    unittest.main()
