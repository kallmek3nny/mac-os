"""Exercise offline capture validation with the driver's synthetic FWSEC image."""
import hashlib
import os
from pathlib import Path
import plistlib
import runpy
import shutil
import subprocess
import sys
import tempfile
import unittest
from unittest import mock


ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / 'tools'
BOOT = runpy.run_path(str(TOOLS / 'ga107-boot.py'))
PROFILE = runpy.run_path(str(TOOLS / 'ga107-profile.py'))
CAPTURE = runpy.run_path(str(TOOLS / 'ga107-capture.py'))


class ProfileTests(unittest.TestCase):
    def setUp(self):
        self.apple = PROFILE['APPLE']
        self.base = {'NVRAM': {'Add': {self.apple: {'boot-args': '-v -wegnoegpu iggt-bringup=4'}},
                               'Delete': {self.apple: ['boot-args']}},
                     'Kernel': {'Add': [{'BundlePath': 'NV3050Probe.kext', 'Enabled': False}]}}

    def test_profile_preserves_existing_entries(self):
        data = plistlib.loads(PROFILE['profile'](plistlib.dumps(self.base)))
        self.assertEqual(data['Kernel']['Add'][0], self.base['Kernel']['Add'][0])
        self.assertEqual([entry['BundlePath'] for entry in data['Kernel']['Add'][1:]],
                         ['NVGa107Probe.kext', 'NVVbiosCapture.kext'])
        self.assertEqual(data['NVRAM']['Add'][self.apple]['boot-args'].split(),
                         ['-v', 'iggt-bringup=4', 'nvvbios-capture=1', 'nvvbios-capture-prom=1',
                          'nvvbios-boot-facts=1'])
        with self.assertRaises(ValueError):
            PROFILE['profile'](plistlib.dumps(data))
        self.base['Kernel']['Add'][0]['Enabled'] = True
        with self.assertRaisesRegex(ValueError, 'Conflicting'):
            PROFILE['profile'](plistlib.dumps(self.base))

    def test_restore_with_missing_bundle_and_same_second_backups(self):
        base = plistlib.dumps(self.base)
        trial = PROFILE['profile'](base)
        digest = lambda data: hashlib.sha256(data).hexdigest()
        binary = 'NVVbiosCapture.kext/Contents/MacOS/NVVbiosCapture'
        pins = {'BASE': digest(base), 'TRIAL': digest(trial), 'FILES': {binary: digest(b'capture')}}
        with tempfile.TemporaryDirectory() as tmp, mock.patch.dict(BOOT['switch'].__globals__, pins), \
                mock.patch.object(BOOT['datetime'], 'datetime') as clock:
            clock.now.return_value.strftime.return_value = '20261214-162031'
            kit, oc = Path(tmp) / 'kit', Path(tmp) / 'OC'
            active = oc / 'config.plist'
            BOOT['create'](active, base)
            BOOT['create'](kit / BOOT['PROFILE'], trial)
            BOOT['create'](kit / 'Kexts' / binary, b'capture')
            BOOT['prepare'](oc, kit)
            self.assertEqual(active.read_bytes(), base)
            BOOT['switch'](oc, False)
            self.assertEqual(active.read_bytes(), trial)
            (oc / 'Kexts' / binary).unlink()
            BOOT['switch'](oc, True)
            self.assertEqual(active.read_bytes(), base)
            self.assertEqual({p.read_bytes() for p in oc.glob('config.plist.bak-*')}, {base, trial})
            active.write_bytes(b'newer Intel profile')
            with self.assertRaises(ValueError):
                BOOT['prepare'](oc, kit)
            self.assertEqual(active.read_bytes(), b'newer Intel profile')


class CaptureTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = shutil.which('g++') or shutil.which('clang++')
        if not compiler:
            raise unittest.SkipTest('C++17 compiler required for offline replay')
        tmp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(tmp.cleanup)
        cls.root = Path(tmp.name)
        suffix = '.exe' if os.name == 'nt' else ''
        cls.checker = cls.root / ('ga107-vbios-check' + suffix)
        builder = cls.root / ('fixture' + suffix)
        args = [compiler, '-std=c++17', '-I', str(ROOT / 'phase0-kext'), '-I', str(ROOT / 'tests')]
        if os.name == 'nt' and Path(compiler).name.startswith('g++'):
            args.append('-static')
        subprocess.run([*args, str(TOOLS / 'ga107-vbios-check.cpp'), '-o', str(cls.checker)], check=True)
        # Compile the same three-image ROM used by the IFR acquisition test.
        source = r'''
            #define main acquisition_suite_main
            #include "test_nv_vbios_acquire.cpp"
            #undef main
            #include <fstream>
            int main(int, char **argv) {
                auto bytes = buildRom(0x404);
                std::ofstream out(argv[1], std::ios::binary);
                out.write(reinterpret_cast<const char *>(bytes.data()), bytes.size());
                return out && !gFailures ? 0 : 1;
            }
        '''
        subprocess.run([*args, '-x', 'c++', '-', '-o', str(builder)], input=source.encode(), check=True)
        rom = cls.root / 'synthetic.rom'
        subprocess.run([str(builder), str(rom)], check=True, stdout=subprocess.PIPE)
        cls.image = rom.read_bytes()

    def setUp(self):
        size = len(self.image)
        self.attempt = dict(Source='PROM through BAR0', PromImageOffset=0x404, ChainComplete=True,
                            FwsecLookupRan=True, ImageBytes=size, ChainBytes=size, FetchedBytes=size,
                            ImageCount=3, Verdict=0, RegisterWrites=0)
        self.facts = dict(State='sampled', PciId=0x25a210de, PciClassRevision=0x030200a1, PciFunction=0,
                          Boot0=0x177000a1, Boot42=0x177010a1, DebugFuseRaw=1, UseDebugFwsec=False,
                          DebugFuseReadable=True, FwsecUcodeId=9, FwsecSignatureVersions=1,
                          FwsecFuseRegister=0x8241e0, FwsecFuseVersion=0, FwsecFuseReadable=True,
                          FwsecFuseRaw=0, FwsecSignatureVersionPresent=True)
        self.record = dict(NVVbiosCaptureState='complete-image-with-fwsec-published',
                           NVVbiosCaptureDeviceWritesPossible=False, NVVbiosImageComplete=True,
                           NVVbiosFwsecPresent=True, NVVbiosImage=self.image, NVVbiosImageBytes=size,
                           NVVbiosVerdict=0, NVVbiosCaptureAttemptCount=2, NVVbiosCaptureSelectedAttempt=1,
                           NVVbiosSource=self.attempt['Source'], NVVbiosImageFnv1a32=729070834,
                           NVVbiosImageByteSum8=237, NVVbiosExpansionRomOffset=0x600,
                           NVVbiosFwsecDescOffset=0x1400, NVVbiosFwsecDescVersion=3,
                           NVVbiosFwsecDescSize=428, NVVbiosFwsecAppId=0x85,
                           NVVbiosBootFacts=self.facts, NVVbiosCaptureAttempt1=self.attempt)

    def test_original_prom_alignment_required(self):
        self.assertEqual(CAPTURE['validate'](self.record, self.checker), self.image)
        self.attempt['PromImageOffset'] = 0
        with self.assertRaisesRegex(ValueError, 'truncated'):
            CAPTURE['validate'](self.record, self.checker)

    def test_cross_checks_observations_and_reparses_rom(self):
        for target, key, value in ((self.record, 'NVVbiosFwsecDescOffset', 0),
                                   (self.record, 'NVVbiosImageFnv1a32', 0),
                                   (self.facts, 'Boot42', 0xffffffff),
                                   (self.facts, 'FwsecFuseRegister', 0x8241e4),
                                   (self.facts, 'FwsecFuseRaw', 1),
                                   (self.attempt, 'ImageCount', 1),
                                   (self.record, 'NVVbiosCaptureSelectedAttempt', True)):
            with self.subTest(key=key), mock.patch.dict(target, {key: value}), self.assertRaises(ValueError):
                CAPTURE['validate'](self.record, self.checker)

    def test_truncated_real_image_cannot_be_exported(self):
        fixture = ROOT / 'reference/ga107-firmware/vbios-ga107.rom'
        if not fixture.exists():
            self.skipTest('GA107 prefix fixture unavailable')
        data = fixture.read_bytes()
        self.record.update(NVVbiosImage=data, NVVbiosImageBytes=len(data))
        self.attempt.update(ImageBytes=len(data), ChainBytes=len(data), FetchedBytes=len(data), PromImageOffset=0)
        capture, output = self.root / 'ioreg.plist', self.root / 'result.rom'
        capture.write_bytes(plistlib.dumps([self.record]))
        result = subprocess.run([sys.executable, str(TOOLS / 'ga107-capture.py'), '--input', str(capture),
                                 '--checker', str(self.checker), '--rom', str(output)], capture_output=True)
        self.assertEqual(result.returncode, 1)
        self.assertIn(b'truncated', result.stderr)
        self.assertFalse(output.exists())

    def test_partial_and_ambiguous_results_are_refused(self):
        self.record['NVVbiosCaptureState'] = 'partial-image-published-see-verdict'
        for obj in (self.record, [], [self.record, self.record]):
            with self.assertRaises(ValueError):
                CAPTURE['capture_record'](plistlib.dumps(obj))
