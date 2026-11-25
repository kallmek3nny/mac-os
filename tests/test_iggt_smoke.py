"""Exercise known-answer collection, including mixed/failed/stale evidence."""
import hashlib
import importlib.util
import json
from pathlib import Path
import plistlib
import subprocess
import tempfile
from types import SimpleNamespace
import unittest
from unittest import mock


ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("iggt_smoke", ROOT / "tools/iggt-smoke.py")
smoke = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(smoke)
BOOT = b"4afe621c-2a2e-4cc5-a157-8903127f76c3\n"


def transcript():
    return b"""SELF-TEST BEGIN backend=IntelGtBringup pattern=v1 cases=8 iterations=3 operations=48
SELF-TEST PASS case=tiny size=1x1 pitch=4 bytes=4 COPY=3 FILL=3
SELF-TEST PASS case=tight size=13x7 pitch=52 bytes=364 COPY=3 FILL=3
SELF-TEST PASS case=padded size=17x9 pitch=96 bytes=836 COPY=3 FILL=3
SELF-TEST PASS case=multi-band size=37x97 pitch=192 bytes=18580 COPY=3 FILL=3
SELF-TEST PASS case=max-64k size=256x64 pitch=1024 bytes=65536 COPY=3 FILL=3
SELF-TEST PASS case=pitch-4096 size=17x16 pitch=4096 bytes=61508 COPY=3 FILL=3
SELF-TEST PASS case=wide-1024 size=1024x16 pitch=4096 bytes=65536 COPY=3 FILL=3
SELF-TEST PASS case=tall-1024 size=1x1024 pitch=4 bytes=4096 COPY=3 FILL=3
SELF-TEST PASS cases=8/8 operations=48/48
"""


def snapshot(service=200, fault=False):
    return plistlib.dumps([{
        "IORegistryEntryID": 100, "vendor-id": 0x8086, "device-id": 0x9A68,
        "IORegistryEntryChildren": [{
            "IOObjectClass": "IntelGtBringup", "IORegistryEntryID": service,
            "GTBringupStage": 3, "GTBlitterCopyCompleted": True,
            "GTBringupMocsCaptureVerdict": 1, "GTBringupMocsSnapshotValid": True,
            "GTBringupMocsApplyVerdict": 1, "GTBringupMocsDispatchVerdict": 1,
            "GTBringupMocsPrefixVerdict": 1, "GTBringupMocsCommandAttempted": True,
            "GTBringupCsbRetired": True, "GTBringupCsbAckAttempted": True,
            "GTBringupCsbAckAccepted": True, "GTBringupCsbWaitVerdict": 1,
            "GTQueueFaulted": fault}]}])


class TranscriptChecks(unittest.TestCase):
    def assess(self, stdout=None, stderr=b"", code=0):
        return smoke.assess_transcript({"stdout": transcript() if stdout is None else stdout,
                                        "stderr": stderr, "exit_code": code})

    def test_complete_run(self):
        self.assertEqual(self.assess(), "PASS")

    def test_exit_status_and_explicit_failure_override_pass(self):
        self.assertEqual(self.assess(code=1), "FAIL")
        self.assertEqual(self.assess(code=None), "INCOMPLETE")
        self.assertEqual(self.assess(stderr=b"SELF-TEST FAIL IOServiceClose\n"), "FAIL")

    def test_truncated_mixed_and_duplicate_transcripts_do_not_pass(self):
        good = transcript()
        lines = good.splitlines(keepends=True)
        for bad in (b"", (smoke.END + "\n").encode(), good + good, b"old output\n" + good,
                    b"".join(lines[:-1]), b"".join(lines[:1] + [lines[1]] * 8 + lines[-1:]),
                    good.replace(b"pattern=v1", b"pattern=v2")):
            with self.subTest(output=bad):
                self.assertEqual(self.assess(stdout=bad), "INCOMPLETE")

    def test_case_payload_must_be_complete_and_bounded(self):
        good = transcript()
        for old, new in ((b"COPY=3", b"COPY=2"), (b"size=1x1", b"size=0x1"),
                         (b"pitch=4", b"pitch=3"), (b"bytes=4", b"bytes=65537"),
                         (b"size=13x7 pitch=52 bytes=364", b"size=1x1 pitch=4 bytes=4"),
                         (b"case=tiny", b"case=unknown")):
            self.assertEqual(self.assess(good.replace(old, new)), "INCOMPLETE")


class CollectionChecks(unittest.TestCase):
    def run_case(self, directory, client, **settings):
        journal = []
        reads = 0
        identities = 0

        def runner(argv, **options):
            nonlocal reads, identities
            journal.append(argv)
            self.assertNotIn("shell", options)
            code, stderr = 0, b""
            if argv == list(smoke.BOOT_COMMAND):
                identities += 1
                stdout = BOOT if identities == 1 else settings.get("after_boot", BOOT)
                if settings.get("bad_boot"):
                    stdout = b"not a uuid"
            elif argv[0] == str(client):
                self.assertEqual(argv, [str(client), "--self-test"])
                stdout = settings.get("output", transcript())
                code = settings.get("exit_code", 0)
                if settings.get("mutate_client"):
                    client.write_bytes(b"different executable")
                if settings.get("timeout"):
                    raise subprocess.TimeoutExpired(argv, options["timeout"], output=b"partial\n",
                                                    stderr=b"stalled\n")
                if settings.get("missing_exec"):
                    raise OSError("not executable")
            else:
                name = next(name for name, cmd in smoke.CAPTURE.COMMANDS if list(cmd) == argv)
                if name == "ioreg-pci.plist":
                    reads += 1
                    stdout = snapshot(service=settings.get("after_service", 200) if reads > 1 else 200,
                                      fault=bool(settings.get("after_fault") and reads > 1))
                    if settings.get("missing_driver"):
                        stdout = plistlib.dumps([])
                else:
                    stdout = {"boot-args.txt": b"iggt-bringup=3\n",
                              "system-version.txt": b"26.6.2\n", "driver-log.txt": b""}[name]
            return SimpleNamespace(returncode=code, stdout=stdout, stderr=stderr)

        result = smoke.run_smoke(directory, client, 3, runner=runner)
        return result, journal

    def collect(self, **settings):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            client = root / "client's native binary"
            if not settings.pop("missing_client", False):
                client.write_bytes(b"native executable fixture")
            output = root / "evidence"
            output.mkdir()
            report, journal = self.run_case(output, client, **settings)
            saved = {str(path.relative_to(output)).replace("\\", "/"): path.read_bytes()
                     for path in output.rglob("*") if path.is_file()}
            return report, journal, saved

    def test_one_run_bracketed_by_real_capture_pipeline(self):
        report, journal, saved = self.collect()
        self.assertEqual(report["status"], "PASS")
        self.assertTrue(report["attempted"])
        self.assertEqual(len(journal), 11)
        self.assertEqual(journal[5][1:], ["--self-test"])
        self.assertIn("before/ioreg-pci.plist", saved)
        self.assertIn("after/ioreg-pci.plist", saved)
        self.assertEqual(saved["self-test.stdout.txt"], transcript())
        manifest = json.loads(saved["sha256.json"])
        self.assertEqual(set(manifest), set(saved) - {"sha256.json"})
        for path, expected in manifest.items():
            self.assertEqual(hashlib.sha256(saved[path]).hexdigest(), expected)

    def test_baseline_problems_skip_submission(self):
        for settings in ({"bad_boot": True}, {"missing_driver": True}, {"missing_client": True}):
            report, journal, saved = self.collect(**settings)
            self.assertEqual(report["status"], "INCOMPLETE")
            self.assertFalse(report["attempted"])
            self.assertFalse(any("--self-test" in argv for argv in journal))
            self.assertNotIn("after/ioreg-pci.plist", saved)

    def test_failed_timeout_and_unexecutable_client_still_collect_after(self):
        for settings, expected in (({"exit_code": 7}, "FAIL"), ({"timeout": True}, "INCOMPLETE"),
                                   ({"missing_exec": True}, "INCOMPLETE")):
            report, _, saved = self.collect(**settings)
            self.assertEqual(report["status"], expected)
            self.assertIn("after/ioreg-pci.plist", saved)
            if settings.get("timeout"):
                self.assertEqual(saved["self-test.stdout.txt"], b"partial\n")
                self.assertEqual(saved["self-test.stderr.txt"], b"stalled\n")

    def test_stale_boot_service_fault_or_changed_binary_cannot_pass(self):
        for settings in ({"after_boot": b"94059836-33d4-4179-be8b-96283443c6d1"},
                         {"after_service": 300}, {"after_fault": True}, {"mutate_client": True}):
            report, _, _ = self.collect(**settings)
            self.assertEqual(report["status"], "FAIL")

    def test_absent_post_boot_identity_is_incomplete(self):
        report, _, _ = self.collect(after_boot=b"")
        self.assertEqual(report["status"], "INCOMPLETE")

    def test_existing_evidence_is_preserved(self):
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary)
            marker = path / "report.json"
            marker.write_text("old evidence")
            with mock.patch.object(smoke.sys, "platform", "darwin"), mock.patch("sys.stderr"), \
                    mock.patch.object(smoke, "run_smoke") as run:
                with self.assertRaises(SystemExit):
                    smoke.main(["--output", str(path)])
                run.assert_not_called()
            self.assertEqual(marker.read_text(), "old evidence")

    def test_stage_without_userclient_never_runs_commands(self):
        with tempfile.TemporaryDirectory() as temporary:
            runner = mock.Mock()
            directory = Path(temporary)
            for stage in (0, 1, 2, 5, True, "3"):
                with self.assertRaises(ValueError):
                    smoke.run_smoke(directory, directory / "client", stage, runner=runner)
            runner.assert_not_called()
            self.assertEqual(list(directory.iterdir()), [])


if __name__ == "__main__":
    unittest.main()
