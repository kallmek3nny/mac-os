"""Windows setup must preserve keys and report failures instead of claiming SSH."""
import base64
import contextlib
import importlib.util
import io
import json
import os
from pathlib import Path
import subprocess
import tempfile
from types import SimpleNamespace
import unittest
from unittest import mock
import zipfile

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("intel_laptop_setup", ROOT / "tools/setup-intel-laptop.py")
setup = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(setup)


def inventory():
    return {"identity": "LAPTOP\\kenny", "username": "kenny", "computer": "LAPTOP",
            "user_sid": "S-1-5-21-111-222-333-1001", "profile": r"C:\Users\kenny",
            "programdata": r"C:\ProgramData", "network": [
                {"InterfaceAlias": "Wi-Fi", "IPAddress": "192.168.0.180", "PrefixLength": 24}],
            "gpu": [{"Name": "Intel UHD", "PNPDeviceID": r"PCI\VEN_8086&DEV_9A68&SUBSYS_00000000"}]}


EFFECTIVE = "port 22\npubkeyauthentication yes\nauthorizedkeysfile __PROGRAMDATA__/ssh/administrators_authorized_keys\n"


class PublicKeyTests(unittest.TestCase):
    def test_embedded_key_matches_build_pc_fingerprint(self):
        self.assertEqual(setup.public_key_fingerprint(),
                         "SHA256:EdcUg6G+XmFcW9obRW30cn93RgDfQCPDYIQmwFAAvHs")

    def test_append_preserves_existing_bytes_and_is_idempotent(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            path = root / "authorized_keys"
            previous = b"# existing user's keys\r\nssh-rsa AAAA old-user"
            path.write_bytes(previous)
            self.assertTrue(setup.append_public_key(path, root))
            self.assertEqual((root / "authorized_keys.before").read_bytes(), previous)
            expected = previous + b"\r\n" + setup.PUBLIC_KEY.encode() + b"\r\n"
            self.assertEqual(path.read_bytes(), expected)
            self.assertFalse(setup.append_public_key(path, root))
            self.assertEqual(path.read_bytes(), expected)

    def test_new_file_and_comment_only_key(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            path = root / ".ssh/authorized_keys"
            self.assertTrue(setup.append_public_key(path, root))
            self.assertEqual(path.read_bytes(), setup.PUBLIC_KEY.encode() + b"\r\n")
            self.assertFalse((root / "authorized_keys.before").exists())
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            path = root / "authorized_keys"
            path.write_text("# " + setup.PUBLIC_KEY + "\n")
            self.assertTrue(setup.append_public_key(path, root))
            self.assertEqual(len(path.read_text().splitlines()), 2)

    def test_existing_restricted_key_is_not_replaced_by_unrestricted_duplicate(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            path = root / "authorized_keys"
            previous = ('from="192.168.0.0/24" ' + setup.PUBLIC_KEY + "\n").encode()
            path.write_bytes(previous)
            self.assertFalse(setup.append_public_key(path, root))
            self.assertEqual(path.read_bytes(), previous)

    def test_binary_or_utf16_key_file_is_preserved(self):
        for previous in (b"\xff\xfeK\0", b"abc\0def", b"\xffinvalid"):
            with self.subTest(previous=previous), tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                path = root / "authorized_keys"
                path.write_bytes(previous)
                with self.assertRaises(setup.SetupError):
                    setup.append_public_key(path, root)
                self.assertEqual(path.read_bytes(), previous)

    def test_malformed_embedded_key_never_reaches_file(self):
        for key in ("ssh-rsa AAAA", "ssh-ed25519 !!!", "ssh-ed25519 AAAA"):
            with self.subTest(key=key), tempfile.TemporaryDirectory() as tmp:
                path = Path(tmp) / "authorized_keys"
                with self.assertRaises(setup.SetupError):
                    setup.append_public_key(path, tmp, key)
                self.assertFalse(path.exists())


class ConfigurationTests(unittest.TestCase):
    def test_effective_admin_path_and_port(self):
        settings, port = setup.parse_sshd_settings(EFFECTIVE)
        self.assertEqual(port, 22)
        self.assertEqual(setup.authorized_key_target(settings, inventory()),
                         (r"C:\ProgramData\ssh\administrators_authorized_keys", True))

    def test_effective_user_path_with_spaces_and_case(self):
        facts = inventory()
        facts["profile"] = r"C:\Users\Some User"
        for path in (".ssh/authorized_keys", '"%h/.ssh/authorized_keys"',
                     '"C:/Users/Some User/.ssh/authorized_keys"', "~/.ssh/authorized_keys"):
            settings = {"authorizedkeysfile": [path]}
            self.assertEqual(setup.authorized_key_target(settings, facts),
                             (r"C:\Users\Some User\.ssh\authorized_keys", False))

    def test_unknown_key_paths_are_not_written(self):
        for path in ("none", r"C:/Windows/System32/arbitrary", "../../other/authorized_keys", "%u/keys"):
            with self.subTest(path=path), self.assertRaises(setup.SetupError):
                setup.authorized_key_target({"authorizedkeysfile": [path]}, inventory())

    def test_bad_config_is_not_assumed_working(self):
        for text in ("", EFFECTIVE.replace("yes", "no"), EFFECTIVE.replace("22", "0"),
                     EFFECTIVE.replace("22", "65536"), EFFECTIVE + "port 2222\n"):
            with self.subTest(text=text), self.assertRaises(setup.SetupError):
                setup.parse_sshd_settings(text)

    def test_local_and_domain_identity(self):
        self.assertEqual(setup.ssh_login(inventory()), "kenny")
        facts = inventory()
        facts["identity"] = "DOMAIN\\kenny"
        self.assertEqual(setup.ssh_login(facts), "DOMAIN\\kenny")
        facts["identity"] = "BAD,DOMAIN\\kenny"
        with self.assertRaises(setup.SetupError):
            setup.ssh_login(facts)

    def test_acl_uses_numeric_principals_and_quotes_literal_paths(self):
        text = setup.key_acl_script(r"C:\Users\O'Brien\.ssh\authorized_keys", False, inventory()["user_sid"])
        self.assertIn("O''Brien", text)
        self.assertIn("SetAccessRuleProtection($true, $false)", text)
        self.assertIn("S-1-5-18", text)
        self.assertIn("S-1-5-32-544", text)
        self.assertIn("S-1-5-21-111-222-333-1001", text)
        for bad in (None, "S-1-", "S-1--5", "S-1-5;bad"):
            with self.subTest(bad=bad), self.assertRaises(setup.SetupError):
                setup.key_acl_script("file", True, bad)

    def test_port_cannot_inject_a_powershell_command(self):
        for value in ("22; Write-Host bad", True, 0, 65536):
            for function in (setup.firewall_script, setup.verify_script):
                with self.subTest(value=value, function=function), self.assertRaises(setup.SetupError):
                    function(value)
        self.assertIn("-RemoteAddress LocalSubnet", setup.firewall_script(2222))
        self.assertIn("-LocalPort 2222", setup.firewall_script(2222))

    def test_encoded_command_preserves_unicode_and_quotes(self):
        source = "Write-Output " + setup.ps_literal("Some user's \u00e9 file")
        command = setup.powershell_command(source)
        self.assertEqual(base64.b64decode(command[-1]).decode("utf-16le"), setup.PS_PREFIX + source)
        self.assertIn("-NoProfile", command)
        self.assertIn("-NonInteractive", command)


class FakeRecorder:
    def __init__(self, directory, fail=None, config=EFFECTIVE, listener="0.0.0.0"):
        self.directory = Path(directory)
        self.fail = fail
        self.config = config
        self.listener = listener
        self.journal = []

    def run(self, name, command, timeout=60):
        self.journal.append(name)
        if name == self.fail:
            raise setup.SetupError("injected " + name)
        if name == "sshd-effective-config":
            self.command = command
            return self.config
        return ""

    def json_ps(self, name, body, timeout=60):
        self.run(name, [body], timeout)
        if name == "verify-local-ssh":
            return {"service": "Running", "listeners": [{"LocalAddress": self.listener, "LocalPort": 22}]}
        return {}


class SetupWorkflowTests(unittest.TestCase):
    def test_key_then_permissions_then_firewall_then_verified_listener(self):
        with tempfile.TemporaryDirectory() as tmp:
            recorder = FakeRecorder(tmp)
            def key_writer(path, backup):
                self.assertEqual(path, r"C:\ProgramData\ssh\administrators_authorized_keys")
                recorder.journal.append("append-key")
                return True
            result = setup.configure_ssh(recorder, inventory(), key_writer)
            self.assertEqual(recorder.journal, ["install-and-start-openssh", "sshd-effective-config", "append-key",
                "authorize-public-key-permissions", "sshd-config-test", "allow-local-network-ssh", "verify-local-ssh"])
            self.assertEqual(result["ssh_user"], "kenny")
            self.assertEqual(result["port"], 22)
            self.assertIn("addr=192.168.0.237", recorder.command[-1])

    def test_failed_install_does_not_authorize_key_or_open_firewall(self):
        with tempfile.TemporaryDirectory() as tmp:
            recorder = FakeRecorder(tmp, fail="install-and-start-openssh")
            key_writer = mock.Mock()
            with self.assertRaises(setup.SetupError):
                setup.configure_ssh(recorder, inventory(), key_writer)
            key_writer.assert_not_called()
            self.assertEqual(recorder.journal, ["install-and-start-openssh"])

    def test_bad_effective_config_never_changes_keys(self):
        with tempfile.TemporaryDirectory() as tmp:
            recorder = FakeRecorder(tmp, config=EFFECTIVE.replace("yes", "no"))
            key_writer = mock.Mock()
            with self.assertRaises(setup.SetupError):
                setup.configure_ssh(recorder, inventory(), key_writer)
            key_writer.assert_not_called()

    def test_permission_or_firewall_failure_never_reports_readiness(self):
        for fail in ("authorize-public-key-permissions", "sshd-config-test", "allow-local-network-ssh"):
            with self.subTest(fail=fail), tempfile.TemporaryDirectory() as tmp:
                recorder = FakeRecorder(tmp, fail=fail)
                with self.assertRaises(setup.SetupError):
                    setup.configure_ssh(recorder, inventory(), lambda *args: True)
                self.assertNotIn("verify-local-ssh", recorder.journal)

    def test_loopback_only_is_not_network_ready(self):
        for address in ("127.0.0.1", "::1"):
            with self.subTest(address=address), tempfile.TemporaryDirectory() as tmp:
                recorder = FakeRecorder(tmp, listener=address)
                with self.assertRaises(setup.SetupError):
                    setup.configure_ssh(recorder, inventory(), lambda *args: True)

    def test_timeout_log_preserves_partial_output(self):
        with tempfile.TemporaryDirectory() as tmp, contextlib.redirect_stdout(io.StringIO()):
            runner = mock.Mock(side_effect=subprocess.TimeoutExpired("command", 60, output=b"partial", stderr=b"download stalled"))
            recorder = setup.Recorder(tmp, runner)
            with self.assertRaises(setup.SetupError):
                recorder.run("download", ["fake"])
            log = (Path(tmp) / "download.log").read_text()
            self.assertIn("partial", log)
            self.assertIn("download stalled", log)
            self.assertIn("Timed out", log)
            self.assertIsNone(recorder.steps[0]["exit_code"])

    def test_failed_setup_still_produces_diagnostic_zip(self):
        calls = []
        def runner(command, **options):
            calls.append(command)
            if len(calls) == 1:
                return SimpleNamespace(returncode=0, stdout=json.dumps(inventory()).encode(), stderr=b"")
            if len(calls) == 2:
                return SimpleNamespace(returncode=1, stdout=b"", stderr=b"feature download unavailable")
            return SimpleNamespace(returncode=0, stdout=b"boot entries", stderr=b"")
        with tempfile.TemporaryDirectory() as tmp, contextlib.redirect_stdout(io.StringIO()):
            key_writer = mock.Mock()
            report, archive = setup.run_setup(tmp, runner=runner, key_writer=key_writer)
            key_writer.assert_not_called()
            self.assertEqual(report["status"], "SETUP_INCOMPLETE")
            self.assertTrue(report["target_intel_gpu_seen"])
            self.assertEqual(len(calls), 4)
            with zipfile.ZipFile(archive) as saved:
                self.assertIn("boot-firmware.log", saved.namelist())
                self.assertIn("boot-manager.log", saved.namelist())
                summary = saved.read("SUMMARY.txt").decode()
                self.assertIn("192.168.0.180", summary)
                self.assertIn("feature download unavailable", summary)
                self.assertNotIn("Status: LOCAL_SSH_READY", summary)
                self.assertEqual(json.loads(saved.read("report.json"))["status"], "SETUP_INCOMPLETE")

    def test_report_only_never_calls_ssh_setup(self):
        calls = []
        def runner(command, **options):
            calls.append(command)
            data = json.dumps(inventory()).encode() if len(calls) == 1 else b"boot entries"
            return SimpleNamespace(returncode=0, stdout=data, stderr=b"")
        with tempfile.TemporaryDirectory() as tmp, contextlib.redirect_stdout(io.StringIO()):
            key_writer = mock.Mock()
            report, archive = setup.run_setup(tmp, report_only=True, runner=runner, key_writer=key_writer)
            self.assertEqual(report["status"], "REPORT_ONLY")
            self.assertEqual(len(calls), 3)
            self.assertTrue(archive.is_file())
            key_writer.assert_not_called()

    def test_single_network_object_still_prints_address(self):
        report = {"status": "LOCAL_SSH_READY", "inventory": inventory(), "ssh": {}, "errors": []}
        report["inventory"]["network"] = report["inventory"]["network"][0]
        self.assertIn("192.168.0.180 (Wi-Fi)", setup.make_summary(report))


@unittest.skipUnless(os.name == "nt", "Windows PowerShell syntax parser")
class PowerShellSyntaxTests(unittest.TestCase):
    def test_every_embedded_script_parses_without_executing_setup(self):
        scripts = [setup.INVENTORY_PS, setup.INSTALL_PS, setup.firewall_script(22), setup.verify_script(22),
                   setup.key_acl_script(r"C:\Users\O'Brien\.ssh\authorized_keys", False, inventory()["user_sid"])]
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "scripts.json"
            path.write_text(json.dumps(scripts), encoding="utf-8")
            parse = """
$scripts = Get-Content -Raw -LiteralPath %s | ConvertFrom-Json
foreach ($script in $scripts) {
    $tokens = $null
    $errors = $null
    [void][System.Management.Automation.Language.Parser]::ParseInput($script, [ref]$tokens, [ref]$errors)
    if ($errors.Count) { $errors | Out-String | Write-Output; exit 1 }
}
""" % setup.ps_literal(path)
            result = subprocess.run(setup.powershell_command(parse), capture_output=True, text=True, timeout=30)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)


if __name__ == "__main__":
    unittest.main()
