#!/usr/bin/env python3
"""Prepare Windows SSH access and save an Intel/OpenCore diagnostic report.

Copy this standalone file to the laptop and run it with Python 3.8 or newer.
Windows requests elevation when needed. Results and a ZIP are saved beside the
script. Only a public SSH key is embedded; its private key stays on the build PC.
"""
import argparse
import base64
import ctypes
import datetime
import hashlib
import json
import os
from pathlib import Path, PureWindowsPath
import shlex
import subprocess
import sys
import zipfile


VERSION = 1
PUBLIC_KEY = "ssh-ed25519 AAAAC3NzaC1lZDI1NTE5AAAAIM8tYek1oOD5aqeQpW7P5fM5/5tMoclXPjPEhsraihRN intel-laptop-setup"
FIREWALL_RULE = "IntelLaptopSetup-SSH-LAN"
FEATURE = "OpenSSH.Server~~~~0.0.1.0"
BUILD_PC_ADDRESS = "192.168.0.237"
PS_PREFIX = """$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
[Console]::OutputEncoding = New-Object System.Text.UTF8Encoding($false)
"""

INVENTORY_PS = r"""
$facts = [ordered]@{}
function Read-Fact($name, [scriptblock]$query) {
    try { $facts[$name] = & $query }
    catch { $facts[$name] = @{error=$_.Exception.Message} }
}
$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$facts.identity = $identity.Name
$facts.user_sid = $identity.User.Value
$facts.username = $env:USERNAME
$facts.computer = $env:COMPUTERNAME
$facts.profile = $env:USERPROFILE
$facts.programdata = $env:ProgramData
Read-Fact 'windows' { Get-CimInstance Win32_OperatingSystem | Select-Object Caption,Version,BuildNumber,OSArchitecture }
Read-Fact 'system' { Get-CimInstance Win32_ComputerSystem | Select-Object Manufacturer,Model,TotalPhysicalMemory }
Read-Fact 'cpu' { @(Get-CimInstance Win32_Processor | Select-Object Name,NumberOfCores,NumberOfLogicalProcessors) }
Read-Fact 'gpu' { @(Get-CimInstance Win32_VideoController | Select-Object Name,PNPDeviceID,DriverVersion) }
Read-Fact 'network' { @(Get-NetIPAddress -AddressFamily IPv4 | Where-Object {
    $_.AddressState -eq 'Preferred' -and $_.IPAddress -ne '127.0.0.1' -and $_.IPAddress -notlike '169.254.*'
} | Select-Object InterfaceAlias,IPAddress,PrefixLength) }
Read-Fact 'secure_boot' { Confirm-SecureBootUEFI }
Read-Fact 'bios' { Get-CimInstance Win32_BIOS | Select-Object Manufacturer,SMBIOSBIOSVersion,ReleaseDate }
Read-Fact 'disks' { @(Get-Disk | Select-Object Number,FriendlyName,BusType,PartitionStyle,Size,IsBoot,IsSystem) }
Read-Fact 'partitions' { @(Get-Partition | Select-Object DiskNumber,PartitionNumber,DriveLetter,Type,GptType,Size,IsBoot,IsSystem) }
Read-Fact 'volumes' { @(Get-Volume | Select-Object DriveLetter,FileSystemLabel,FileSystem,Size,SizeRemaining) }
$facts | ConvertTo-Json -Depth 8
"""

INSTALL_PS = r"""
$capability = Get-WindowsCapability -Online -Name 'OpenSSH.Server~~~~0.0.1.0'
$installedNow = $false
$restartNeeded = $false
if ($capability.State -ne 'Installed') {
    $result = Add-WindowsCapability -Online -Name 'OpenSSH.Server~~~~0.0.1.0'
    $installedNow = $true
    $restartNeeded = [bool]$result.RestartNeeded
}
Set-Service -Name sshd -StartupType Automatic
Start-Service -Name sshd
@{installed_now=$installedNow; restart_needed=$restartNeeded; service=(Get-Service sshd).Status.ToString()} | ConvertTo-Json
"""


class SetupError(RuntimeError):
    pass


def ps_literal(value):
    return "'" + str(value).replace("'", "''") + "'"


def windows_tool(relative):
    root = Path(os.environ.get("WINDIR", r"C:\Windows"))
    # A 32-bit Python process must invoke the 64-bit system tools through Sysnative.
    base = root / "Sysnative" if (root / "Sysnative").exists() else root / "System32"
    return str(base / relative)


def powershell_command(body):
    encoded = base64.b64encode((PS_PREFIX + body).encode("utf-16le")).decode("ascii")
    return [windows_tool("WindowsPowerShell/v1.0/powershell.exe"),
            "-NoProfile", "-NonInteractive", "-ExecutionPolicy", "Bypass", "-EncodedCommand", encoded]


def text_output(value):
    if isinstance(value, bytes):
        return value.decode("utf-8-sig", "replace")
    return value or ""


class Recorder:
    def __init__(self, directory, runner=subprocess.run):
        self.directory = Path(directory)
        self.runner = runner
        self.steps = []

    def run(self, name, command, timeout=60):
        print("  " + name.replace("-", " ") + "...", flush=True)
        code, stdout, stderr = None, "", ""
        try:
            result = self.runner(command, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                                 timeout=timeout, check=False)
            code = result.returncode
            stdout, stderr = text_output(result.stdout), text_output(result.stderr)
        except subprocess.TimeoutExpired as error:
            stdout = text_output(error.stdout)
            stderr = text_output(error.stderr) + "\nTimed out after %s seconds." % timeout
        except OSError as error:
            stderr = str(error)
        filename = name + ".log"
        (self.directory / filename).write_text(
            "exit_code=%s\n\n%s\n%s" % (code, stdout, stderr), encoding="utf-8")
        self.steps.append({"name": name, "exit_code": code, "log": filename})
        if code != 0:
            detail = stderr.strip() or stdout.strip() or "no command output"
            raise SetupError("%s failed (exit %s): %s" % (name, code, detail[-2000:]))
        return stdout

    def ps(self, name, body, timeout=60):
        return self.run(name, powershell_command(body), timeout)

    def json_ps(self, name, body, timeout=60):
        output = self.ps(name, body, timeout)
        try:
            value = json.loads(output)
        except (ValueError, TypeError) as error:
            raise SetupError("%s returned invalid JSON: %s" % (name, error))
        if not isinstance(value, dict):
            raise SetupError("%s did not return an object" % name)
        return value


def public_key_fingerprint(key=PUBLIC_KEY):
    fields = key.split()
    if len(fields) < 2 or fields[0] != "ssh-ed25519":
        raise SetupError("Invalid embedded SSH public key")
    try:
        raw = base64.b64decode(fields[1], validate=True)
    except ValueError as error:
        raise SetupError("Invalid embedded SSH public key: %s" % error)
    if raw[:4] != b"\x00\x00\x00\x0b" or raw[4:15] != b"ssh-ed25519" or raw[15:19] != b"\x00\x00\x00\x20" or len(raw) != 51:
        raise SetupError("Embedded key is not a 32-byte Ed25519 public key")
    return "SHA256:" + base64.b64encode(hashlib.sha256(raw).digest()).decode("ascii").rstrip("=")


def append_public_key(path, backup_directory, key=PUBLIC_KEY):
    """Keep every existing byte, append once, and retain a pre-change backup."""
    public_key_fingerprint(key)
    path = Path(path)
    original = path.read_bytes() if path.exists() else b""
    if original.startswith((b"\xff\xfe", b"\xfe\xff")) or b"\0" in original:
        raise SetupError("Existing authorized_keys is UTF-16 or binary; preserved for review")
    try:
        text = original.decode("utf-8-sig")
    except UnicodeDecodeError:
        raise SetupError("Existing authorized_keys is not UTF-8; preserved for review")
    key_type, key_data = key.split()[:2]
    for line in text.splitlines():
        if line.lstrip().startswith("#"):
            continue
        fields = line.split()
        if any(fields[i:i + 2] == [key_type, key_data] for i in range(len(fields) - 1)):
            return False
    path.parent.mkdir(parents=True, exist_ok=True)
    if original:
        with (Path(backup_directory) / "authorized_keys.before").open("xb") as backup:
            backup.write(original)
    addition = (b"" if not original or original.endswith(b"\n") else b"\r\n") + key.encode("ascii") + b"\r\n"
    with path.open("ab") as output:
        output.write(addition)
        output.flush()
        os.fsync(output.fileno())
    return True


def ssh_login(facts):
    identity, username, computer = (facts.get(name, "") for name in ("identity", "username", "computer"))
    if not all(isinstance(value, str) and value for value in (identity, username, computer)):
        raise SetupError("Windows account identity was not captured")
    domain, separator, _ = identity.partition("\\")
    login = username if separator and domain.casefold() == computer.casefold() else identity
    if any(char in login for char in ",\r\n"):
        raise SetupError("Windows account name cannot be passed to sshd's configuration check")
    return login


def parse_sshd_settings(text):
    settings = {}
    for line in text.splitlines():
        key, separator, value = line.strip().partition(" ")
        if separator:
            settings.setdefault(key.lower(), []).append(value.strip())
    if settings.get("pubkeyauthentication") != ["yes"]:
        raise SetupError("Existing sshd configuration does not confirm public-key authentication")
    ports = settings.get("port", [])
    if len(ports) != 1 or not ports[0].isdigit() or not 1 <= int(ports[0]) <= 65535:
        raise SetupError("Expected one configured SSH port; see sshd-effective-config.log")
    return settings, int(ports[0])


def authorized_key_target(settings, facts):
    """Use the effective Match-block path, not an assumed administrator path."""
    profile, programdata = facts.get("profile"), facts.get("programdata")
    if not isinstance(profile, str) or not isinstance(programdata, str):
        raise SetupError("Windows profile and ProgramData paths are missing")
    home, shared = PureWindowsPath(profile), PureWindowsPath(programdata)
    if not home.is_absolute() or not shared.is_absolute():
        raise SetupError("Windows profile paths are not absolute")
    allowed = {home / ".ssh" / "authorized_keys": False,
               shared / "ssh" / "administrators_authorized_keys": True}
    for value in settings.get("authorizedkeysfile", []):
        for token in shlex.split(value, posix=False):
            token = token.strip('"').replace("__PROGRAMDATA__", str(shared)).replace("%h", str(home))
            if "%" in token or token == "none":
                continue
            if token.startswith("~/") or token.startswith("~\\"):
                token = str(home / token[2:])
            candidate = PureWindowsPath(token)
            if not candidate.is_absolute():
                candidate = home / candidate
            if candidate in allowed:
                return str(candidate), allowed[candidate]
    raise SetupError("Existing sshd uses a custom authorized-key path; its configuration was preserved")


def key_acl_script(path, admin_file, user_sid):
    if not isinstance(user_sid, str) or not user_sid.startswith("S-1-") or any(
            not part.isdigit() for part in user_sid[2:].split("-")):
        raise SetupError("Invalid Windows user SID")
    owner = "S-1-5-32-544" if admin_file else user_sid
    sids = ["S-1-5-18", "S-1-5-32-544"] + ([] if admin_file else [user_sid])
    return """
$path = %s
$before = (Get-Acl -LiteralPath $path).Sddl
$acl = [System.Security.AccessControl.FileSecurity]::new()
$acl.SetAccessRuleProtection($true, $false)
$acl.SetOwner([System.Security.Principal.SecurityIdentifier]::new(%s))
foreach ($sid in @(%s)) {
    $account = [System.Security.Principal.SecurityIdentifier]::new($sid)
    $rule = [System.Security.AccessControl.FileSystemAccessRule]::new($account, 'FullControl', 'Allow')
    $acl.AddAccessRule($rule)
}
Set-Acl -LiteralPath $path -AclObject $acl
@{before_sddl=$before; after_sddl=(Get-Acl -LiteralPath $path).Sddl} | ConvertTo-Json
""" % (ps_literal(path), ps_literal(owner), ",".join(ps_literal(sid) for sid in sids))


def firewall_script(port):
    if type(port) is not int or not 1 <= port <= 65535:
        raise SetupError("Invalid SSH port")
    return """
$name = %s
if (Get-NetFirewallRule -Name $name -ErrorAction SilentlyContinue) {
    Set-NetFirewallRule -Name $name -Enabled True -Direction Inbound -Action Allow -Profile Any -Protocol TCP -LocalPort %d -RemoteAddress LocalSubnet
} else {
    New-NetFirewallRule -Name $name -DisplayName 'Intel laptop setup - SSH from local network' -Enabled True -Direction Inbound -Action Allow -Profile Any -Protocol TCP -LocalPort %d -RemoteAddress LocalSubnet | Out-Null
}
@{rule=$name; port=%d; remote_address='LocalSubnet'} | ConvertTo-Json
""" % (ps_literal(FIREWALL_RULE), port, port, port)


def verify_script(port):
    if type(port) is not int or not 1 <= port <= 65535:
        raise SetupError("Invalid SSH port")
    return """
$listeners = @(Get-NetTCPConnection -State Listen -LocalPort %d -ErrorAction SilentlyContinue | Select-Object LocalAddress,LocalPort)
$fingerprints = @()
$keygen = Join-Path $env:WINDIR 'System32/OpenSSH/ssh-keygen.exe'
foreach ($key in @(Get-ChildItem -LiteralPath (Join-Path $env:ProgramData 'ssh') -Filter 'ssh_host_*_key.pub')) {
    $fingerprints += (& $keygen -lf $key.FullName | Out-String).Trim()
    if ($LASTEXITCODE -ne 0) { throw 'Could not read an SSH host public-key fingerprint' }
}
@{service=(Get-Service sshd).Status.ToString(); listeners=$listeners; host_key_fingerprints=$fingerprints} | ConvertTo-Json -Depth 5
""" % port


def configure_ssh(recorder, facts, key_writer=append_public_key):
    login = ssh_login(facts)
    install = recorder.json_ps("install-and-start-openssh", INSTALL_PS, timeout=1200)
    sshd = windows_tool("OpenSSH/sshd.exe")
    effective = recorder.run("sshd-effective-config", [sshd, "-T", "-C",
                             "user=%s,host=%s,addr=%s" % (login, BUILD_PC_ADDRESS, BUILD_PC_ADDRESS)])
    settings, port = parse_sshd_settings(effective)
    key_path, admin_file = authorized_key_target(settings, facts)
    acl_script = key_acl_script(key_path, admin_file, facts.get("user_sid"))
    added = key_writer(key_path, recorder.directory)
    acl = recorder.json_ps("authorize-public-key-permissions", acl_script)
    recorder.run("sshd-config-test", [sshd, "-t"])
    firewall = recorder.json_ps("allow-local-network-ssh", firewall_script(port))
    verified = recorder.json_ps("verify-local-ssh", verify_script(port))
    listeners = verified.get("listeners", [])
    if isinstance(listeners, dict):
        listeners = [listeners]
    if verified.get("service") != "Running" or not any(
            isinstance(item, dict) and item.get("LocalPort") == port and
            item.get("LocalAddress") not in (None, "127.0.0.1", "::1") for item in listeners):
        raise SetupError("sshd is not confirmed listening on a network interface")
    return {"ssh_user": login, "port": port, "key_file": key_path, "key_added": added,
            "client_public_key_fingerprint": public_key_fingerprint(), "install": install,
            "key_file_acl": acl, "firewall": firewall, "local_verification": verified}


def make_summary(report):
    facts, ssh = report["inventory"], report.get("ssh", {})
    lines = ["INTEL LAPTOP SETUP", "Status: " + report["status"],
             "Computer: " + str(facts.get("computer", "unknown")),
             "Windows account: " + str(facts.get("identity", "unknown"))]
    if ssh:
        lines += ["SSH username: " + ssh["ssh_user"], "SSH port: " + str(ssh["port"]),
                  "Build-PC public key: " + ssh["client_public_key_fingerprint"]]
    network = facts.get("network", [])
    if isinstance(network, dict) and "IPAddress" in network:
        network = [network]
    if isinstance(network, list):
        for item in network:
            if isinstance(item, dict):
                lines.append("IPv4: %s (%s)" % (item.get("IPAddress", "?"), item.get("InterfaceAlias", "?")))
    lines += ["", "Local readiness is not a remote connection test.",
              "Send this report ZIP back to the coding session."]
    if report["errors"]:
        lines += ["", "Items needing review:"] + ["- " + error for error in report["errors"]]
    return "\n".join(lines) + "\n"


def run_setup(output_root, report_only=False, runner=subprocess.run, key_writer=append_public_key):
    stamp = datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%S%fZ")
    output_root = Path(output_root).resolve()
    output_root.mkdir(parents=True, exist_ok=True)
    directory = output_root / ("intel-laptop-report-" + stamp)
    directory.mkdir(exist_ok=False)
    recorder = Recorder(directory, runner)
    report = {"version": VERSION, "created_at_utc": stamp, "status": "SETUP_INCOMPLETE",
              "script_sha256": hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
              "inventory": {}, "ssh": {}, "errors": [], "steps": recorder.steps}
    print("Saving results in " + str(directory), flush=True)
    try:
        report["inventory"] = recorder.json_ps("windows-inventory", INVENTORY_PS)
    except SetupError as error:
        report["errors"].append(str(error))
    if report_only:
        report["status"] = "REPORT_ONLY"
    elif report["inventory"]:
        try:
            report["ssh"] = configure_ssh(recorder, report["inventory"], key_writer)
            report["status"] = "LOCAL_SSH_READY"
        except (SetupError, OSError) as error:
            report["errors"].append(str(error))
    for name, args in (("boot-firmware", ["/enum", "firmware"]),
                       ("boot-manager", ["/enum", "{bootmgr}"])):
        try:
            recorder.run(name, [windows_tool("bcdedit.exe")] + args)
        except SetupError as error:
            report["errors"].append(str(error))
    report["target_intel_gpu_seen"] = "VEN_8086&DEV_9A68" in json.dumps(report["inventory"].get("gpu", [])).upper()
    (directory / "report.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    (directory / "SUMMARY.txt").write_text(make_summary(report), encoding="utf-8")
    archive = directory.with_suffix(".zip")
    with zipfile.ZipFile(archive, "x", compression=zipfile.ZIP_DEFLATED) as output:
        for path in sorted(directory.iterdir()):
            if path.is_file():
                output.write(path, path.name)
    print("\n" + make_summary(report), flush=True)
    print("SEND THIS FILE: " + str(archive), flush=True)
    return report, archive


def is_admin():
    return os.name == "nt" and bool(ctypes.windll.shell32.IsUserAnAdmin())


def elevate(argv):
    executable = Path(sys.executable)
    if executable.name.lower() == "pythonw.exe":
        executable = executable.with_name("python.exe")
    parameters = subprocess.list2cmdline([str(Path(__file__).resolve())] + list(argv) + ["--elevated"])
    shell_execute = ctypes.windll.shell32.ShellExecuteW
    shell_execute.argtypes = [ctypes.c_void_p, ctypes.c_wchar_p, ctypes.c_wchar_p,
                              ctypes.c_wchar_p, ctypes.c_wchar_p, ctypes.c_int]
    shell_execute.restype = ctypes.c_void_p
    result = shell_execute(None, "runas", str(executable), parameters,
                           str(Path(__file__).resolve().parent), 1)
    if not result or result <= 32:
        raise SetupError("Administrator request was cancelled or failed (Windows code %s)" % result)


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=Path(__file__).resolve().parent,
                        help="directory to hold each new report and ZIP (default: beside script)")
    parser.add_argument("--report-only", action="store_true", help="collect diagnostics without configuring SSH")
    parser.add_argument("--no-pause", action="store_true", help="do not wait for Enter at the end")
    parser.add_argument("--elevated", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args(argv)
    if os.name != "nt":
        parser.error("Run this setup script on the Windows laptop")
    launched = False
    try:
        if not args.report_only and not is_admin():
            if args.elevated:
                raise SetupError("The elevated process does not have administrator access")
            print("Accept the Windows administrator prompt to continue.", flush=True)
            # Preserve the original working-directory interpretation of --output.
            elevate(argv + ["--output", str(args.output.resolve())])
            launched = True
            return 0
        report, _ = run_setup(args.output, args.report_only)
        return 0 if report["status"] in ("LOCAL_SSH_READY", "REPORT_ONLY") else 1
    except (SetupError, OSError) as error:
        print("SETUP ERROR: " + str(error), file=sys.stderr, flush=True)
        return 1
    finally:
        if not launched and not args.no_pause and sys.stdin and sys.stdin.isatty():
            try:
                input("Press Enter to close this window...")
            except (EOFError, KeyboardInterrupt):
                pass


if __name__ == "__main__":
    raise SystemExit(main())
