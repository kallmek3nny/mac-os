"""The stage report must never turn absent or mixed GPU evidence into a pass."""
import copy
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
SPEC = importlib.util.spec_from_file_location("iggt_capture", ROOT / "tools/iggt-capture.py")
capture = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(capture)


def snapshot(stage):
    properties = {"IOObjectClass": "IntelGtBringup", "IORegistryEntryID": 200,
                  "GTBringupStage": stage, "GTBlitterCopyCompleted": stage >= 3}
    if stage >= 2:
        properties.update(GTBringupMocsCaptureVerdict=1, GTBringupMocsSnapshotValid=True)
    if stage == 2:
        properties["GTMemorySetupCompleted"] = True
    if stage >= 3:
        properties.update(GTBringupMocsApplyVerdict=1, GTBringupMocsDispatchVerdict=1,
                          GTBringupMocsPrefixVerdict=1, GTBringupMocsCommandAttempted=True)
        properties.update(GTBringupCsbRetired=True, GTBringupCsbAckAttempted=True,
                          GTBringupCsbAckAccepted=True, GTBringupCsbWaitVerdict=1)
    if stage == 4:
        properties.update(GTScanoutMapped=True, GTScanoutFillCompleted=True, GTScanoutFillIOReturn=0)
        properties.update(GTScanoutMappingCurrent=True, GTScanoutLiveVerdict=1)
    if stage == 5:
        properties.update(GTIrqArmed=True, GTIrqLatchedOff=False, GTIrqCount=2, GTIrqObservedBits=0x101)
    return [{"IOObjectClass": "IOPCIDevice", "IORegistryEntryID": 100,
             "vendor-id": bytes.fromhex("86800000"), "device-id": bytes.fromhex("689a0000"),
             "IORegistryEntryChildren": [properties]}]


def driver(entries):
    return entries[0]["IORegistryEntryChildren"][0]


class StageAssessment(unittest.TestCase):
    def assess(self, entries, stage=3, boot=None):
        return capture.assess(entries, "iggt-bringup=%d" % stage if boot is None else boot, stage)

    def test_each_stage_needs_its_own_complete_evidence(self):
        for stage in range(1, 6):
            with self.subTest(stage=stage):
                self.assertEqual(self.assess(snapshot(stage), stage)["status"], "PASS")

    def test_experimental_display_copy_requires_restoration_and_historical_mapping(self):
        entries = snapshot(4)
        props = driver(entries)
        boot = "iggt-bringup=4 iggt-experimental-cache=2"
        props.update(GTExperimentalCacheMode=2, GTExperimentalCacheGtIdle=True,
                     GTExperimentalCacheBootstrapped=True, GTExperimentalCacheRestored=True,
                     GTExperimentalCachePendingRestoreMask=0,
                     GTBringupDmaIdentityVerified=True, GTBringupForcewakeReleaseVerified=True,
                     GTExperimentalCacheOneShotReleased=True,
                     GTExperimentalCacheScanoutVerifiedAtFill=True,
                     GTScanoutMapped=False, GTScanoutMappingCurrent=False)
        self.assertEqual(self.assess(entries, 4, boot)["status"], "PASS")
        props["GTExperimentalCachePendingRestoreMask"] = 1
        self.assertEqual(self.assess(entries, 4, boot)["status"], "FAIL")
        props["GTExperimentalCachePendingRestoreMask"] = 0
        for key in ("GTExperimentalCacheRestored", "GTExperimentalCacheOneShotReleased",
                    "GTExperimentalCacheScanoutVerifiedAtFill", "GTBringupDmaIdentityVerified"):
            with self.subTest(key=key):
                props[key] = False
                self.assertEqual(self.assess(entries, 4, boot)["status"], "FAIL")
                props[key] = True
        self.assertEqual(self.assess(entries, 4, boot + " iggt-experimental-cache=2")["status"], "FAIL")
        self.assertEqual(self.assess(snapshot(5), 5,
                                     "iggt-bringup=5 iggt-experimental-cache=2")["status"], "FAIL")
        proof_boot = boot + " iggt-scanout-verify=1"
        self.assertEqual(self.assess(entries, 4, proof_boot)["status"], "INCOMPLETE")
        props.update(GTScanoutPixelProofRequested=True, GTScanoutPixelProofPassed=True,
                     GTScanoutPixelProofBorderStable=True, GTScanoutPixelProofMappingCurrentAtRead=True,
                     GTScanoutPixelProofWhiteAttempted=True, GTScanoutPixelProofExpectedPixels=16384,
                     GTScanoutPixelProofSentinelMatches=16384, GTScanoutPixelProofWhiteMatches=16384)
        self.assertEqual(self.assess(entries, 4, proof_boot)["status"], "PASS")
        self.assertEqual(self.assess(entries, 4, boot)["status"], "FAIL")
        props["GTScanoutPixelProofWhiteMatches"] = 16383
        self.assertEqual(self.assess(entries, 4, proof_boot)["status"], "FAIL")

    def test_absent_target_is_incomplete(self):
        self.assertEqual(self.assess([])["status"], "INCOMPLETE")

    def test_runtime_trial_requires_multiple_submissions_and_release(self):
        entries = snapshot(3)
        props = driver(entries)
        boot = "iggt-bringup=3 iggt-experimental-cache=2 iggt-experimental-runtime=1"
        props.update(GTExperimentalCacheMode=2, GTExperimentalCacheGtIdle=True,
                     GTExperimentalCacheBootstrapped=True, GTExperimentalCacheRestored=True,
                     GTExperimentalCachePendingRestoreMask=0, GTBringupDmaIdentityVerified=True,
                     GTBringupForcewakeReleaseVerified=True, GTExperimentalRuntimeRequested=True,
                     GTExperimentalRuntimeReleased=True, GTTeardownState="released",
                     GTExperimentalRuntimeSubmissions=3)
        self.assertEqual(self.assess(entries, 3, boot)["status"], "PASS")
        props["GTExperimentalRuntimeReleased"] = False
        self.assertEqual(self.assess(entries, 3, boot)["status"], "FAIL")
        props["GTExperimentalRuntimeReleased"] = True
        props["GTExperimentalRuntimeSubmissions"] = 1
        self.assertEqual(self.assess(entries, 3, boot)["status"], "FAIL")
        self.assertEqual(self.assess(snapshot(4), 4, boot.replace("bringup=3", "bringup=4"))["status"],
                         "FAIL")

    def test_malformed_plist_root_is_incomplete(self):
        for value in (None, {}, [0], "not a plist"):
            self.assertEqual(self.assess(value)["status"], "INCOMPLETE")

    def test_pci_ids_are_exact_little_endian_values(self):
        for key, value in (("vendor-id", b"\x80\x86\x00\x00"),
                           ("device-id", b"\x68\x9a"), ("vendor-id", True),
                           ("device-id", 0xFFFFFFFF)):
            entries = snapshot(3)
            entries[0][key] = value
            self.assertEqual(self.assess(entries)["status"], "INCOMPLETE")
        entries = snapshot(3)
        entries[0].update({"vendor-id": 0x8086, "device-id": 0x9A68})
        self.assertEqual(self.assess(entries)["status"], "PASS")

    def test_driver_on_another_provider_cannot_supply_evidence(self):
        entries = snapshot(3)
        other = copy.deepcopy(entries[0])
        other["device-id"] = bytes.fromhex("90710000")
        entries[0]["IORegistryEntryChildren"] = []
        entries.append(other)
        self.assertEqual(self.assess(entries)["status"], "INCOMPLETE")

    def test_nested_foreign_provider_is_not_the_target_driver(self):
        entries = snapshot(3)
        entries[0]["IORegistryEntryChildren"] = [{"IOObjectClass": "IOPCIDevice",
                                                  "IORegistryEntryChildren": [driver(snapshot(3))]}]
        self.assertEqual(self.assess(entries)["status"], "INCOMPLETE")

    def test_duplicate_providers_or_drivers_are_not_merged(self):
        entries = snapshot(3)
        entries.append(copy.deepcopy(entries[0]))
        self.assertEqual(self.assess(entries)["status"], "INCOMPLETE")
        entries = snapshot(3)
        entries[0]["IORegistryEntryChildren"].append(copy.deepcopy(driver(entries)))
        self.assertEqual(self.assess(entries)["status"], "INCOMPLETE")

    def test_driver_class_must_match_not_just_property_name(self):
        entries = snapshot(3)
        driver(entries)["IOObjectClass"] = "OtherDriver"
        driver(entries)["IORegistryEntryName"] = "IntelGtBringup"
        self.assertEqual(self.assess(entries)["status"], "INCOMPLETE")

    def test_requested_and_running_and_published_stage_must_agree(self):
        self.assertEqual(self.assess(snapshot(3), boot="iggt-bringup=4")["status"], "FAIL")
        entries = snapshot(3)
        driver(entries)["GTBringupStage"] = 4
        self.assertEqual(self.assess(entries)["status"], "FAIL")

    def test_ambiguous_and_missing_boot_arguments_are_incomplete(self):
        for boot in ("", "iggt-bringup=3 iggt-bringup=3", "iggt-bringup=0x3",
                     "other-iggt-bringup=3", "iggt-bringup=6"):
            self.assertEqual(self.assess(snapshot(3), boot=boot)["status"], "INCOMPLETE")

    def test_unrelated_boot_arguments_do_not_change_the_match(self):
        result = self.assess(snapshot(3), boot="-v keepsyms=1 iggt-bringup=3 debug=0x100")
        self.assertEqual(result["status"], "PASS")

    def test_every_required_property_is_nonvacuous(self):
        for stage in range(1, 6):
            original = snapshot(stage)
            for key in driver(original):
                if not key.startswith("GT"):
                    continue
                entries = copy.deepcopy(original)
                del driver(entries)[key]
                with self.subTest(stage=stage, missing=key):
                    self.assertEqual(self.assess(entries, stage)["status"], "INCOMPLETE")

    def test_false_completion_is_failure_and_strings_cannot_be_truthy(self):
        for value, wanted in ((False, "FAIL"), ("true", "INCOMPLETE"), (1, "INCOMPLETE")):
            entries = snapshot(3)
            driver(entries)["GTBringupCsbAckAccepted"] = value
            self.assertEqual(self.assess(entries)["status"], wanted)

    def test_bool_is_not_a_numeric_success_verdict(self):
        entries = snapshot(3)
        driver(entries)["GTBringupCsbWaitVerdict"] = True
        self.assertEqual(self.assess(entries)["status"], "INCOMPLETE")

    def test_fault_and_quarantine_override_completed_flags(self):
        for key, value in (("GTQueueFaulted", True), ("GTBringupSurfaceQuarantined", True),
                           ("GTScanoutQuarantined", True), ("GTIrqRestoreMismatch", True),
                           ("GTBringupError", "reset failed")):
            entries = snapshot(3)
            driver(entries)[key] = value
            self.assertEqual(self.assess(entries)["status"], "FAIL")

    def test_stage_four_requires_successful_scanout_fill(self):
        for key, value in (("GTScanoutMapped", False), ("GTScanoutFillCompleted", False),
                           ("GTScanoutFillIOReturn", 0xE00002D8),
                           ("GTScanoutMappingCurrent", False), ("GTScanoutLiveVerdict", 10)):
            entries = snapshot(4)
            driver(entries)[key] = value
            self.assertEqual(self.assess(entries, 4)["status"], "FAIL")

    def test_cache_failure_overrides_older_copy_success(self):
        for key, value in (("GTBringupMocsCaptureVerdict", 7),
                           ("GTBringupMocsSnapshotValid", False),
                           ("GTBringupMocsApplyVerdict", 10),
                           ("GTBringupMocsDispatchVerdict", 8),
                           ("GTBringupMocsPrefixVerdict", 3),
                           ("GTBringupMocsCommandAttempted", False)):
            entries = snapshot(3)
            driver(entries)[key] = value
            self.assertEqual(self.assess(entries)["status"], "FAIL")

    def test_stage_five_arming_is_not_delivery(self):
        for count, bits in ((0, 0), (1, 1), (1, 0x100), (True, 0x101)):
            entries = snapshot(5)
            driver(entries).update(GTIrqCount=count, GTIrqObservedBits=bits)
            self.assertEqual(self.assess(entries, 5)["status"], "INCOMPLETE")

    def test_latched_or_disarmed_interrupt_path_fails(self):
        for key, value in (("GTIrqArmed", False), ("GTIrqLatchedOff", True),
                           ("GTIrqObservedBits", 0x103)):
            entries = snapshot(5)
            driver(entries)[key] = value
            self.assertEqual(self.assess(entries, 5)["status"], "FAIL")


class CaptureExecution(unittest.TestCase):
    def run_capture(self, directory, ioreg=None, failed=None):
        journal = []
        outputs = {"ioreg-pci.plist": plistlib.dumps(snapshot(3)) if ioreg is None else ioreg,
                   "boot-args.txt": b"iggt-bringup=3\n", "system-version.txt": b"macOS\n",
                   "driver-log.txt": b""}

        def runner(argv, **options):
            journal.append(argv)
            self.assertEqual(options["timeout"], 30)
            self.assertFalse(options["check"])
            name = next(name for name, expected in capture.COMMANDS if list(expected) == argv)
            if failed == "timeout" and name == "ioreg-pci.plist":
                raise subprocess.TimeoutExpired(argv, 30)
            return SimpleNamespace(returncode=1 if name == failed else 0,
                                   stdout=outputs[name], stderr=b"")

        report = capture.capture(directory, 3, runner=runner)
        self.assertEqual(journal, [list(argv) for _, argv in capture.COMMANDS])
        return report

    def test_raw_evidence_and_exit_statuses_are_saved(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp)
            report = self.run_capture(path)
            self.assertEqual(report["status"], "PASS")
            saved = json.loads((path / "report.json").read_text())
            self.assertEqual(saved["service_id"], 200)
            self.assertEqual(saved["commands"][0]["exit_code"], 0)
            self.assertEqual(plistlib.loads((path / "ioreg-pci.plist").read_bytes()), snapshot(3))

    def test_failed_commands_cannot_pass_even_with_valid_stdout(self):
        for failure in ("ioreg-pci.plist", "boot-args.txt", "timeout"):
            with tempfile.TemporaryDirectory() as tmp:
                self.assertEqual(self.run_capture(Path(tmp), failed=failure)["status"], "INCOMPLETE")

    def test_corrupt_plist_is_reported_without_losing_raw_bytes(self):
        for data in (b"not a plist", b'<?xml version="1.0"?><plist><array>'):
            with tempfile.TemporaryDirectory() as tmp:
                path = Path(tmp)
                report = self.run_capture(path, ioreg=data)
                self.assertEqual(report["status"], "INCOMPLETE")
                self.assertEqual((path / "ioreg-pci.plist").read_bytes(), data)

    def test_optional_log_failure_does_not_erase_registry_evidence(self):
        with tempfile.TemporaryDirectory() as tmp:
            report = self.run_capture(Path(tmp), failed="driver-log.txt")
            self.assertEqual(report["status"], "PASS")
            self.assertEqual(report["commands"][-1]["exit_code"], 1)

    def test_existing_capture_is_never_overwritten(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp)
            marker = path / "report.txt"
            marker.write_text("earlier evidence")
            with mock.patch.object(capture, "capture") as run, mock.patch("sys.stderr"):
                with self.assertRaises(SystemExit) as raised:
                    capture.main(["--stage", "3", "--output", str(path)])
                self.assertEqual(raised.exception.code, 2)
                run.assert_not_called()
            self.assertEqual(marker.read_text(), "earlier evidence")


if __name__ == "__main__":
    unittest.main()
