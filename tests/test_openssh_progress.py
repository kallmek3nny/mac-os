"""Progress reports must reflect observed milestones, not invent percentages."""
import contextlib
import importlib.util
import io
import json
from pathlib import Path
import subprocess
import tempfile
from types import SimpleNamespace
import unittest
from unittest import mock
import zipfile

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("openssh_progress", ROOT / "tools/check-openssh-progress.py")
progress = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(progress)


def sample():
    return {"query": {"exit_code": 0}, "server_file_present": False, "ssh_service": None,
            "listeners": [], "servicing_processes": [{"name": "TiWorker.exe", "pid": 10, "created": "now",
              "cpu_ticks": 10000000, "read_bytes": 100, "write_bytes": 50}],
            "logs": {"CBS": {"bytes": 1000, "modified_ns": 10, "age_seconds": 1, "tail": "OpenSSH pending\n"}}}


class ProgressChecks(unittest.TestCase):
    def test_files_service_and_listener_are_distinct(self):
        data = sample()
        self.assertIn("NOT PRESENT", progress.milestone(data))
        data["server_file_present"] = True
        self.assertIn("FILES ARE PRESENT", progress.milestone(data))
        data["ssh_service"] = {"State": "Start Pending", "ProcessId": 20}
        self.assertIn("IS STARTING", progress.milestone(data))
        data["ssh_service"]["State"] = "Running"
        self.assertIn("NOT YET CONFIRMED", progress.milestone(data))
        data["listeners"] = [{"LocalPort": 22, "OwningProcess": 999}]
        self.assertIn("NOT YET CONFIRMED", progress.milestone(data))
        data["listeners"][0]["OwningProcess"] = 20
        self.assertEqual(progress.milestone(data), "SSH IS RUNNING AND LISTENING")

    def test_unavailable_query_does_not_mean_absent_server(self):
        self.assertIn("INCOMPLETE", progress.milestone({"query": {"exit_code": None}}))
        self.assertIn("INCOMPLETE", progress.milestone({"query": {"exit_code": 0}, "parse_error": "bad"}))
        self.assertIn("INCOMPLETE", progress.milestone({"query": {"exit_code": 0}, "errors": ["service query failed"]}))

    def test_no_movement_is_not_declared_a_hang(self):
        before, after = sample(), sample()
        self.assertEqual(progress.movement(before, after), [])
        summary = "\n".join(progress.report_lines(before, after))
        self.assertIn("Windows may be waiting", summary)
        self.assertNotIn("stalled", summary.lower())

    def test_process_and_log_deltas_are_observed(self):
        before, after = sample(), sample()
        after["servicing_processes"][0]["cpu_ticks"] += 2500000
        after["servicing_processes"][0]["write_bytes"] += 42
        after["logs"]["CBS"]["bytes"] += 100
        changes = progress.movement(before, after)
        self.assertIn("CPU +0.250s", changes[0])
        self.assertIn("wrote +42 bytes", changes[0])
        self.assertIn("CBS log changed: +100 bytes", changes)

    def test_reused_pid_does_not_compare_unrelated_counters(self):
        before, after = sample(), sample()
        after["servicing_processes"][0]["created"] = "later"
        self.assertEqual(progress.movement(before, after), ["TiWorker.exe process appeared (PID 10)"])

    def test_tail_is_bounded_and_decodes_utf16(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "log.txt"
            content = b"older line\n" * 1000 + b"OpenSSH latest\n"
            path.write_bytes(content)
            data = progress.read_tail(path, 200)
            self.assertEqual(data["bytes"], len(content))
            self.assertLessEqual(len(data["tail"].encode()), 202)
            self.assertTrue(data["tail"].endswith("OpenSSH latest\n"))
            path.write_bytes("OpenSSH latest\n".encode("utf-16"))
            self.assertIn("OpenSSH latest", progress.read_tail(path)["tail"])
            self.assertIn("error", progress.read_tail(Path(tmp) / "absent"))

    def test_timeout_is_retained_as_status_failure(self):
        runner = mock.Mock(side_effect=subprocess.TimeoutExpired("status", 30, output=b"partial"))
        result = progress.run_capture(["fake"], runner=runner)
        self.assertIsNone(result["exit_code"])
        self.assertEqual(result["stdout"], "partial")
        self.assertIn("installer was not touched", result["stderr"])

    def test_two_samples_are_saved_in_report_zip(self):
        with tempfile.TemporaryDirectory() as tmp, contextlib.redirect_stdout(io.StringIO()):
            snapshots = [sample(), sample()]
            runner = mock.Mock(return_value=SimpleNamespace(returncode=0, stdout=b"VPN status", stderr=b""))
            sleeper = mock.Mock()
            with mock.patch.object(progress, "snapshot", side_effect=snapshots):
                archive = progress.collect(tmp, runner=runner, sleeper=sleeper)
            sleeper.assert_called_once_with(5)
            with zipfile.ZipFile(archive) as saved:
                self.assertEqual(json.loads(saved.read("sample-before.json")), snapshots[0])
                self.assertEqual(json.loads(saved.read("sample-after.json")), snapshots[1])
                self.assertIn("SUMMARY.txt", saved.namelist())


if __name__ == "__main__":
    unittest.main()
