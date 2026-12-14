"""Check the passive GA107 bundle and its effective code after preprocessing."""
from pathlib import Path
import plistlib
import shutil
import subprocess
import unittest


ROOT = Path(__file__).resolve().parents[1]
KEXT = ROOT / 'phase0-kext'


class PassiveProbeTests(unittest.TestCase):
    def test_match_and_dependencies(self):
        bundle = plistlib.loads((KEXT / 'NVGa107Probe-Info.plist').read_bytes())
        self.assertEqual(bundle['CFBundleExecutable'], 'NVGa107Probe')
        self.assertEqual(bundle['CFBundleIdentifier'], 'local.nv3050.NVGa107Probe')
        self.assertEqual(set(bundle['IOKitPersonalities']), {'NVGa107Probe'})
        match = bundle['IOKitPersonalities']['NVGa107Probe']
        self.assertEqual(match['CFBundleIdentifier'], bundle['CFBundleIdentifier'])
        self.assertEqual(match['IOClass'], 'NV3050Probe')
        self.assertEqual(match['IOProviderClass'], 'IOPCIDevice')
        self.assertEqual(match['IOPCIMatch'], '0x25a210de')
        self.assertEqual(match['IOMatchCategory'], 'NVGa107Probe')
        self.assertEqual({k for k in bundle['OSBundleLibraries'] if not k.startswith('com.apple.kpi.')},
                         {'com.apple.iokit.IOPCIFamily'})

    def test_passive_build_excludes_mutations(self):
        compiler = shutil.which('clang++') or shutil.which('g++')
        if not compiler:
            self.skipTest('C++ preprocessor unavailable')
        args = [compiler, '-std=c++17', '-E', '-P', '-I', str(ROOT / 'tests/kextshim'),
                str(KEXT / 'NV3050Probe.cpp')]

        def probe(*flags):
            output = subprocess.check_output([*args, *flags], text=True)
            return output[output.index('bool NV3050Probe::init('):]

        normal = probe()
        passive = probe('-DNV_GA107_PASSIVE_PROBE')
        for call in ('OSWriteLittleInt32(', '->setBusMasterEnable(', '->setMemoryEnable(', '->enablePCIPowerManagement(',
                     'IODMACommand::withSpecification(', 'OSData *blob = copyGspFirmwareBlob('):
            self.assertIn(call, normal)
            self.assertNotIn(call, passive)
        self.assertIn('nvGa107PciIdentityEligible(', passive)
        self.assertIn('fAllowGspWrites = false', passive)
        for flag in ('-DPANIC_TEST', '-DPHASE4_ALLOW_WRITES'):
            rejected = subprocess.run([*args, '-DNV_GA107_PASSIVE_PROBE', flag],
                                      stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True)
            self.assertNotEqual(rejected.returncode, 0)
            self.assertIn('standalone GA107 probe requires a diagnostic build', rejected.stderr)
