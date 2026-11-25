#!/usr/bin/env python3
"""Quick, read-only Windows OpenSSH installation progress check.

Shows server-file/service/listener milestones, two servicing-activity samples,
recent DISM/CBS messages and Mullvad's current status. Saves a report ZIP beside
this script. It does not start another optional-feature installation/query.
"""
import argparse
import base64
import ctypes
import datetime
import json
import os
from pathlib import Path
import subprocess
import sys
import time
import zipfile


SNAPSHOT_PS = r"""
$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
[Console]::OutputEncoding = New-Object System.Text.UTF8Encoding($false)
$r = [ordered]@{captured_utc=[DateTime]::UtcNow.ToString('o'); errors=@()}
try {
    $service = Get-CimInstance Win32_Service -Filter "Name='sshd'"
    $r.ssh_service = if ($service) { $service | Select-Object Name,State,StartMode,ProcessId,ExitCode,PathName } else { $null }
} catch { $r.errors += 'sshd service: ' + $_.Exception.Message }
$server = Join-Path $env:WINDIR 'System32/OpenSSH/sshd.exe'
$r.server_file_present = Test-Path -LiteralPath $server
$r.config_present = Test-Path -LiteralPath (Join-Path $env:ProgramData 'ssh/sshd_config')
try {
    $r.listeners = @(Get-NetTCPConnection -State Listen -ErrorAction SilentlyContinue | Where-Object {
        $_.LocalPort -eq 22 -or ($service -and $service.ProcessId -gt 0 -and $_.OwningProcess -eq $service.ProcessId)
    } | Select-Object LocalAddress,LocalPort,OwningProcess)
} catch { $r.errors += 'listeners: ' + $_.Exception.Message }
try {
    $names = @('TiWorker.exe','TrustedInstaller.exe','Dism.exe','DismHost.exe')
    $r.servicing_processes = @(Get-CimInstance Win32_Process | Where-Object { $_.Name -in $names } | ForEach-Object {
        [pscustomobject]@{name=$_.Name; pid=$_.ProcessId; created=$_.CreationDate.ToUniversalTime().ToString('o');
            cpu_ticks=([UInt64]$_.KernelModeTime + [UInt64]$_.UserModeTime);
            read_bytes=[UInt64]$_.ReadTransferCount; write_bytes=[UInt64]$_.WriteTransferCount}
    })
} catch { $r.errors += 'servicing processes: ' + $_.Exception.Message }
try {
    $r.update_services = @(Get-CimInstance Win32_Service | Where-Object {
        $_.Name -in @('TrustedInstaller','wuauserv','BITS','DoSvc','UsoSvc')
    } | Select-Object Name,State,StartMode,ProcessId)
} catch { $r.errors += 'update services: ' + $_.Exception.Message }
try {
    $r.background_transfers = @(Get-BitsTransfer -AllUsers -ErrorAction Stop | Where-Object {
        $_.DisplayName -match 'OpenSSH|Windows Update|WU Client'
    } | Select-Object DisplayName,JobState,BytesTransferred,BytesTotal)
} catch { $r.errors += 'BITS: ' + $_.Exception.Message }
try {
    $r.network = @(Get-NetIPAddress -AddressFamily IPv4 -ErrorAction Stop | Where-Object {
        $_.AddressState -eq 'Preferred' -and $_.IPAddress -ne '127.0.0.1'
    } | Select-Object InterfaceAlias,IPAddress)
} catch { $r.errors += 'network: ' + $_.Exception.Message }
$r | ConvertTo-Json -Depth 7
"""


def tool_path(relative):
    root = Path(os.environ.get("WINDIR", r"C:\Windows"))
    base = root / "Sysnative" if (root / "Sysnative").exists() else root / "System32"
    return base / relative


def ps_command(script):
    encoded = base64.b64encode(script.encode("utf-16le")).decode("ascii")
    return [str(tool_path("WindowsPowerShell/v1.0/powershell.exe")), "-NoProfile",
            "-NonInteractive", "-ExecutionPolicy", "Bypass", "-EncodedCommand", encoded]


def decode(value):
    return value.decode("utf-8-sig", "replace") if isinstance(value, bytes) else value or ""


def run_capture(command, timeout=30, runner=subprocess.run):
    try:
        result = runner(command, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                        timeout=timeout, check=False)
        return {"exit_code": result.returncode, "stdout": decode(result.stdout), "stderr": decode(result.stderr)}
    except subprocess.TimeoutExpired as error:
        return {"exit_code": None, "stdout": decode(error.stdout),
                "stderr": decode(error.stderr) + "\nStatus query timed out; installer was not touched."}
    except OSError as error:
        return {"exit_code": None, "stdout": "", "stderr": str(error)}


def read_tail(path, limit=128 * 1024):
    """Bounded read with a stable size snapshot; never locks or rewrites the log."""
    path = Path(path)
    try:
        with path.open("rb") as source:
            stat = os.fstat(source.fileno())
            prefix = source.read(2)
            offset = max(0, stat.st_size - limit)
            if prefix in (b"\xff\xfe", b"\xfe\xff"):
                offset -= offset % 2
            source.seek(offset)
            data = source.read(limit + 2)
        encoding = "utf-16le" if prefix == b"\xff\xfe" else "utf-16be" if prefix == b"\xfe\xff" else "utf-8-sig"
        text = data.decode(encoding, "replace")
        if offset:
            text = text.partition("\n")[2]  # discard a partial first line
        return {"path": str(path), "bytes": stat.st_size, "modified_ns": stat.st_mtime_ns,
                "age_seconds": max(0, round(time.time() - stat.st_mtime)), "tail": text}
    except OSError as error:
        return {"path": str(path), "error": str(error)}


def snapshot(runner=subprocess.run):
    captured = run_capture(ps_command(SNAPSHOT_PS), runner=runner)
    result = {"query": captured}
    if captured["exit_code"] == 0:
        try:
            data = json.loads(captured["stdout"])
            if isinstance(data, dict):
                result.update(data)
            else:
                result["parse_error"] = "Status response was not an object"
        except ValueError as error:
            result["parse_error"] = str(error)
    root = Path(os.environ.get("WINDIR", r"C:\Windows"))
    result["logs"] = {name: read_tail(root / relative) for name, relative in
                      (("DISM", "Logs/DISM/dism.log"), ("CBS", "Logs/CBS/CBS.log"))}
    return result


def milestone(data):
    if data.get("query", {}).get("exit_code") != 0 or data.get("parse_error") or "ssh_service" not in data:
        return "STATUS QUERY INCOMPLETE; SEE REPORT"
    service = data.get("ssh_service") or {}
    state = service.get("State", "not registered")
    pid = service.get("ProcessId")
    listening = any(isinstance(item, dict) and pid and item.get("OwningProcess") == pid
                    for item in data.get("listeners", []))
    if state == "Running" and listening:
        return "SSH IS RUNNING AND LISTENING"
    if state == "Running":
        return "SSH SERVICE RUNNING; LISTENER NOT YET CONFIRMED"
    if state == "Start Pending":
        return "SSH SERVICE IS STARTING"
    if service:
        return "SSH SERVICE EXISTS: " + state
    if data.get("server_file_present"):
        return "SERVER FILES ARE PRESENT; SSH SERVICE NOT REGISTERED"
    return "SERVER FILES AND SERVICE ARE NOT PRESENT YET"


def movement(before, after):
    changes = []
    previous = {(item.get("pid"), item.get("created")): item for item in before.get("servicing_processes", [])}
    for item in after.get("servicing_processes", []):
        old = previous.get((item.get("pid"), item.get("created")))
        if not old:
            changes.append("%s process appeared (PID %s)" % (item.get("name"), item.get("pid")))
            continue
        deltas = {key: int(item.get(key, 0)) - int(old.get(key, 0))
                  for key in ("cpu_ticks", "read_bytes", "write_bytes")}
        if any(value > 0 for value in deltas.values()):
            changes.append("%s PID %s: CPU +%.3fs, read +%d bytes, wrote +%d bytes" %
                           (item.get("name"), item.get("pid"), deltas["cpu_ticks"] / 10000000,
                            deltas["read_bytes"], deltas["write_bytes"]))
    for name, log in after.get("logs", {}).items():
        old = before.get("logs", {}).get(name, {})
        if "bytes" in log and "bytes" in old and (log["bytes"], log["modified_ns"]) != (old["bytes"], old["modified_ns"]):
            changes.append("%s log changed: %+d bytes" % (name, log["bytes"] - old["bytes"]))
    if milestone(before) != milestone(after):
        changes.append("SSH milestone changed: " + milestone(after))
    return changes


def report_lines(before, after):
    lines = [milestone(after), "", "Activity between the two samples:"]
    changes = movement(before, after)
    lines += changes or ["No counter/log movement observed in this short sample; Windows may be waiting."]
    lines += ["", "This is observed Windows servicing activity, not a made-up installation percentage."]
    for name, log in after.get("logs", {}).items():
        if "error" in log:
            lines.append("%s log: %s" % (name, log["error"]))
            continue
        lines.append("%s log: %d bytes, last updated %s seconds ago" % (name, log["bytes"], log["age_seconds"]))
        relevant = [line for line in log["tail"].splitlines()
                    if any(word in line.lower() for word in ("openssh", "error", "0x800f", "0x8024"))]
        lines.extend("  " + line for line in relevant[-8:])
    for job in after.get("background_transfers", []):
        lines.append("Windows background transfer: %s; %s / %s bytes; state %s" %
                     (job.get("DisplayName"), job.get("BytesTransferred"), job.get("BytesTotal"), job.get("JobState")))
    if after.get("errors"):
        lines += ["", "Some queries were unavailable:"] + after["errors"]
    return lines


def collect(output_root, interval=5, runner=subprocess.run, sleeper=time.sleep):
    stamp = datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%S%fZ")
    directory = Path(output_root).resolve() / ("openssh-progress-" + stamp)
    directory.mkdir(parents=True, exist_ok=False)
    print("Checking installer/service state...", flush=True)
    before = snapshot(runner)
    (directory / "sample-before.json").write_text(json.dumps(before, indent=2) + "\n", encoding="utf-8")
    print(milestone(before), flush=True)
    print("Watching for activity for %s seconds..." % interval, flush=True)
    sleeper(interval)
    after = snapshot(runner)
    (directory / "sample-after.json").write_text(json.dumps(after, indent=2) + "\n", encoding="utf-8")
    vpn = Path(os.environ.get("ProgramW6432", os.environ.get("ProgramFiles", r"C:\Program Files"))) / "Mullvad VPN/resources/mullvad.exe"
    vpn_text = "Mullvad CLI was not found.\n"
    if vpn.is_file():
        states = [run_capture([str(vpn)] + args, timeout=5, runner=runner) for args in (["status"], ["lan", "get"])]
        vpn_text = "\n".join(item["stdout"] + item["stderr"] for item in states)
    (directory / "mullvad-status.txt").write_text(vpn_text, encoding="utf-8")
    summary = "\n".join(report_lines(before, after)) + "\n\nMullvad status (read only):\n" + vpn_text
    (directory / "SUMMARY.txt").write_text(summary, encoding="utf-8")
    archive = directory.with_suffix(".zip")
    with zipfile.ZipFile(archive, "x", compression=zipfile.ZIP_DEFLATED) as output:
        for path in sorted(directory.iterdir()):
            output.write(path, path.name)
    print("\n" + summary, flush=True)
    print("SEND THIS FILE: " + str(archive), flush=True)
    return archive


def elevated():
    return bool(ctypes.windll.shell32.IsUserAnAdmin())


def launch_elevated(arguments):
    execute = ctypes.windll.shell32.ShellExecuteW
    execute.argtypes = [ctypes.c_void_p, ctypes.c_wchar_p, ctypes.c_wchar_p,
                        ctypes.c_wchar_p, ctypes.c_wchar_p, ctypes.c_int]
    execute.restype = ctypes.c_void_p
    params = subprocess.list2cmdline([str(Path(__file__).resolve())] + arguments + ["--elevated"])
    result = execute(None, "runas", sys.executable, params, str(Path(__file__).resolve().parent), 1)
    if not result or result <= 32:
        raise OSError("Windows administrator prompt was cancelled or failed: %s" % result)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--no-pause", action="store_true")
    parser.add_argument("--elevated", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    if os.name != "nt":
        parser.error("Run on the Windows laptop")
    launched = False
    try:
        if not elevated() and not args.elevated:
            print("Accept the administrator prompt so the checker can read servicing logs.", flush=True)
            launch_elevated(sys.argv[1:])
            launched = True
            return 0
        collect(Path(__file__).resolve().parent)
        return 0
    except (OSError, ValueError) as error:
        print("PROGRESS CHECK ERROR: " + str(error), file=sys.stderr)
        return 1
    finally:
        if not launched and not args.no_pause and sys.stdin and sys.stdin.isatty():
            try:
                input("Press Enter to close...")
            except (EOFError, KeyboardInterrupt):
                pass


if __name__ == "__main__":
    raise SystemExit(main())
