#!/usr/bin/env python3
"""Exercise trial selection and rollback with synthetic plists and no real disk."""
import importlib.util
from pathlib import Path
import plistlib
import tempfile
import unittest
from unittest.mock import patch


spec = importlib.util.spec_from_file_location('restore', Path(__file__).with_name('iggt-restore.py'))
r = importlib.util.module_from_spec(spec)
spec.loader.exec_module(r)


class RestoreTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        self.mount = self.root / 'OPENCORE'
        self.oc = self.mount / 'EFI/OC'
        self.path = self.oc / 'config.plist'
        self.archive = self.root / 'before.plist'
        self.binary = self.oc / 'Kexts' / r.BASE / r.BINARY
        self.binary.parent.mkdir(parents=True)
        self.binary.write_bytes(b'original')
        self.driver = dict(BundlePath=r.BASE, Enabled=True, ExecutablePath=r.BINARY,
                           PlistPath='Contents/Info.plist')
        self.name = 'IntelGtTrial1.kext'
        self.nv = {'boot-args': '-v iggt-native-test=1 keepsyms=1'}
        self.data = {'Kernel': {'Add': [self.driver, dict(BundlePath='Other.kext')]},
                     'UEFI': {'Drivers': [dict(Path='Example.efi')]}, 'NVRAM': {'Add': {r.NVRAM: self.nv}}}
        self.safe = plistlib.dumps(self.data, sort_keys=False)
        self.trial = r.trial_plist(self.safe, self.name, True)
        self.path.write_bytes(self.trial)
        self.req = dict(safe=self.safe, name=self.name, desktop=True, safeSHA=r.digest(self.safe),
                        trialSHA=r.digest(self.trial), driverSHA=r.digest(b'original'),
                        disk='disk1s2', partition='partition-A')
        self.req['from'] = 'A'*36

    def test_only_bundle_and_optional_desktop_flags_change(self):
        for desktop in (False, True):
            data = plistlib.loads(r.trial_plist(self.safe, self.name, desktop))
            self.assertEqual(data['Kernel']['Add'][0]['BundlePath'], self.name)
            data['Kernel']['Add'][0]['BundlePath'] = r.BASE
            if desktop:
                args = data['NVRAM']['Add'][r.NVRAM]['boot-args']
                self.assertEqual(tuple(args.split()[-2:]), r.DESKTOP)
                data['NVRAM']['Add'][r.NVRAM]['boot-args'] = args.rsplit(' ', 2)[0]
            self.assertEqual(data, self.data)

    def test_invalid_recipe_is_refused(self):
        for name in ('../IntelGtTrial1.kext', r.BASE, 'IntelGtTrial.kext'):
            with self.assertRaises(ValueError):
                r.trial_plist(self.safe, name, True)
        for key, value in (('Enabled', False), ('PlistPath', 'Other.plist'), ('ExecutablePath', 'x')):
            with patch.dict(self.driver, {key: value}), self.assertRaises(ValueError):
                r.trial_plist(plistlib.dumps(self.data), self.name, True)
        self.nv['boot-args'] += ' iggt-agdc=1'
        with self.assertRaises(ValueError):
            r.trial_plist(plistlib.dumps(self.data), self.name, False)

    def test_backup_before_exact_restore_and_idempotent_retry(self):
        self.assertEqual(r.restore_config(self.req, self.oc, self.archive), 'restored')
        self.assertEqual(self.archive.read_bytes(), self.trial)
        self.assertEqual(self.path.read_bytes(), self.safe)
        self.assertEqual(r.restore_config(self.req, self.oc, self.archive), 'already-safe')
        self.assertEqual(self.binary.read_bytes(), b'original')

    def test_conflict_tamper_or_existing_backup_keeps_live_file(self):
        for key in ('safeSHA', 'trialSHA', 'driverSHA'):
            with self.assertRaises(ValueError):
                r.restore_config(dict(self.req, **{key: 'wrong'}), self.oc, self.archive)
        self.archive.write_bytes(b'keep')
        with self.assertRaises(FileExistsError):
            r.restore_config(self.req, self.oc, self.archive)
        self.assertEqual(self.archive.read_bytes(), b'keep')
        self.assertEqual(self.path.read_bytes(), self.trial)
        self.path.write_bytes(b'other change')
        with self.assertRaises(ValueError):
            r.restore_config(self.req, self.oc, self.archive)
        self.assertEqual(self.path.read_bytes(), b'other change')

    def test_failed_rename_leaves_both_copies(self):
        with patch.object(r.os, 'replace', side_effect=OSError), self.assertRaises(OSError):
            r.restore_config(self.req, self.oc, self.archive)
        self.assertEqual(self.path.read_bytes(), self.trial)
        self.assertEqual(self.archive.read_bytes(), self.trial)

    def test_only_new_boot_matching_partition_can_consume_request(self):
        info = dict(DeviceIdentifier='disk1s2', DiskUUID='partition-A', VolumeName='OPENCORE')
        pending = self.root / 'pending'
        pending.write_bytes(plistlib.dumps(self.req))
        with patch.object(r, 'PENDING', pending), patch.object(r, 'ROOT', self.root), \
                patch.object(r, 'MOUNT', self.mount), patch.object(r, 'disk_info', return_value=info) as query, \
                patch.object(r.subprocess, 'run') as command, patch.object(Path, 'is_mount', return_value=True), \
                patch.object(r.os, 'sync', create=True):
            with self.assertRaises(ValueError):
                r.recover(self.req, self.req['from'])
            query.assert_not_called()
            for key in ('DiskUUID', 'VolumeName', 'MountPoint', 'DeviceIdentifier'):
                with patch.dict(info, {key: 'wrong'}), self.assertRaises(ValueError):
                    r.recover(self.req, 'B'*36)
            command.assert_not_called()
            self.assertTrue(pending.exists())
            query.side_effect = [info, dict(info, MountPoint=str(self.mount))]
            r.recover(self.req, 'B'*36)
            self.assertEqual([c.args[0][1] for c in command.call_args_list], ['mount', 'unmount'])
            self.assertEqual(self.path.read_bytes(), self.safe)
            self.assertFalse(pending.exists())
            self.assertEqual(len(list(self.root.glob('restore-*/request.plist'))), 1)


if __name__ == '__main__':
    unittest.main()
