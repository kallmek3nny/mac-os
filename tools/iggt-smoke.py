#!/usr/bin/env python3
"""Run one Intel known-answer test with before/after evidence from the same boot.

Requires an already enabled IntelGtBringup stage 3 or 4 and a matching native
iggt-blit executable. This submits COPY/FILL work to private driver buffers. A
PASS combines client byte comparisons with driver-published completion evidence;
it does not establish displayed pixels, desktop acceleration or Metal support.
"""
import argparse
import datetime
import hashlib
import importlib.util
import json
from pathlib import Path
import re
import subprocess
import sys
import uuid


SPEC = importlib.util.spec_from_file_location(
    "iggt_smoke_capture", Path(__file__).with_name("iggt-capture.py"))
CAPTURE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CAPTURE)
BOOT_COMMAND = ("/usr/sbin/sysctl", "-n", "kern.bootsessionuuid")
BEGIN = "SELF-TEST BEGIN backend=IntelGtBringup pattern=v1 cases=8 iterations=3 operations=48"
END = "SELF-TEST PASS cases=8/8 operations=48/48"
# tools/iggt-blit.cpp's versioned v1 transcript includes these exact geometries.
CASES = {"tiny": (1, 1, 4), "tight": (13, 7, 52), "padded": (17, 9, 96),
         "multi-band": (37, 97, 192), "max-64k": (256, 64, 1024),
         "pitch-4096": (17, 16, 4096), "wide-1024": (1024, 16, 4096),
         "tall-1024": (1, 1024, 4)}
CASE = re.compile(r"SELF-TEST PASS case=([\w-]+) size=([0-9]{1,10})x([0-9]{1,10}) "
                  r"pitch=([0-9]{1,10}) bytes=([0-9]{1,10}) COPY=3 FILL=3")


def digest(path):
    value = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(65536), b""):
            value.update(block)
    return value.hexdigest()


def command(argv, timeout, runner):
    try:
        result = runner(list(argv), stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                        timeout=timeout, check=False)
        return {"argv": list(argv), "exit_code": result.returncode,
                "stdout": result.stdout, "stderr": result.stderr, "error": ""}
    except (OSError, subprocess.TimeoutExpired) as error:
        return {"argv": list(argv), "exit_code": None,
                "stdout": getattr(error, "stdout", None) or b"",
                "stderr": getattr(error, "stderr", None) or b"", "error": str(error)}


def save_command(directory, stem, result):
    (directory / (stem + ".stdout.txt")).write_bytes(result["stdout"])
    (directory / (stem + ".stderr.txt")).write_bytes(result["stderr"])
    return {key: value for key, value in result.items() if key not in ("stdout", "stderr")}


def boot_identity(result):
    if result["exit_code"] != 0:
        return None
    try:
        return str(uuid.UUID(result["stdout"].decode("ascii").strip()))
    except (ValueError, UnicodeError):
        return None


def assess_transcript(result):
    """Accept one complete v1 run, never a trailing PASS from mixed logs."""
    if result["exit_code"] is None:
        return "INCOMPLETE"
    if result["exit_code"] != 0 or b"SELF-TEST FAIL" in result["stdout"] + result["stderr"]:
        return "FAIL"
    lines = result["stdout"].decode("utf-8", "replace").splitlines()
    if len(lines) != len(CASES) + 2 or lines[0] != BEGIN or lines[-1] != END:
        return "INCOMPLETE"
    seen = set()
    for line in lines[1:-1]:
        match = CASE.fullmatch(line)
        if not match:
            return "INCOMPLETE"
        name = match[1]
        width, height, pitch, size = map(int, match.group(2, 3, 4, 5))
        if (name in seen or CASES.get(name) != (width, height, pitch) or
                size != (height - 1) * pitch + width * 4):
            return "INCOMPLETE"
        seen.add(name)
    return "PASS" if seen == set(CASES) else "INCOMPLETE"


def check(report, name, status, observed=None, expected=None):
    CAPTURE.check(report, name, status, observed, expected)


def run_smoke(directory, client, stage, timeout=120, runner=subprocess.run):
    """directory is fresh and caller-owned; command failures retain raw evidence."""
    report = {"scope": "known-answer client plus driver-published evidence from one boot",
              "requested_stage": stage, "checks": [], "attempted": False,
              "captured_at_utc": datetime.datetime.now(datetime.timezone.utc).isoformat(),
              "commands": [], "client": str(client)}
    if type(stage) is not int or stage not in (3, 4):
        raise ValueError("known-answer tests require stage 3 or 4; stage 5 has no user client")
    if type(timeout) is not int or not 1 <= timeout <= 600:
        raise ValueError("timeout must be 1..600 seconds")
    before_dir = directory / "before"
    before_dir.mkdir()
    before = CAPTURE.capture(before_dir, stage, runner=runner)
    check(report, "before-stage evidence", before["status"])
    identity = command(BOOT_COMMAND, 10, runner)
    report["commands"].append(save_command(directory, "boot-before", identity))
    boot_before = boot_identity(identity)
    check(report, "boot identity available", "PASS" if boot_before else "INCOMPLETE", boot_before)
    try:
        client_before = digest(client)
    except OSError as error:
        client_before = None
        report["client_error"] = str(error)
    report["client_sha256_before"] = client_before
    check(report, "native client available", "PASS" if client_before else "INCOMPLETE", client_before)
    ids_valid = all(type(before.get(key)) is int and before[key] > 0
                    for key in ("provider_id", "service_id"))
    check(report, "service identity available", "PASS" if ids_valid else "INCOMPLETE")

    if CAPTURE.finish(report)["status"] == "PASS":
        report["attempted"] = True
        result = command((str(client), "--self-test"), timeout, runner)
        report["commands"].append(save_command(directory, "self-test", result))
        check(report, "known-answer transcript", assess_transcript(result), result["exit_code"], 0)
        # Always retain a post-run capture, even after a client failure/timeout.
        after_dir = directory / "after"
        after_dir.mkdir()
        after = CAPTURE.capture(after_dir, stage, runner=runner)
        check(report, "after-stage evidence", after["status"])
        identity = command(BOOT_COMMAND, 10, runner)
        report["commands"].append(save_command(directory, "boot-after", identity))
        boot_after = boot_identity(identity)
        check(report, "same boot", "INCOMPLETE" if not boot_after else
              ("PASS" if boot_before == boot_after else "FAIL"), boot_after, boot_before)
        for key in ("provider_id", "service_id"):
            observed = after.get(key)
            valid = type(observed) is int and observed > 0
            check(report, "same " + key, "INCOMPLETE" if not valid else
                  ("PASS" if observed == before[key] else "FAIL"), observed, before[key])
        try:
            client_after = digest(client)
        except OSError:
            client_after = None
        report["client_sha256_after"] = client_after
        check(report, "same client executable", "INCOMPLETE" if not client_after else
              ("PASS" if client_after == client_before else "FAIL"), client_after, client_before)
    else:
        check(report, "known-answer run skipped", "INCOMPLETE",
              "baseline evidence or client unavailable")
    CAPTURE.finish(report)
    (directory / "report.json").write_text(
        json.dumps(CAPTURE.json_ready(report), indent=2) + "\n", encoding="utf-8")
    lines = ["Intel GT known-answer run: " + report["status"], report["scope"]]
    lines.extend(item["status"] + ": " + item["name"] for item in report["checks"])
    lines.append("This result does not establish displayed pixels, desktop acceleration or Metal.")
    (directory / "report.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    manifest = {str(path.relative_to(directory)).replace("\\", "/"): digest(path)
                for path in sorted(directory.rglob("*")) if path.is_file()}
    (directory / "sha256.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    return report


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--stage", type=int, choices=(3, 4), default=3)
    parser.add_argument("--client", type=Path, default=Path(__file__).with_name("iggt-blit"))
    parser.add_argument("--timeout", type=int, default=120, help="client timeout, 1..600 seconds")
    parser.add_argument("--output", type=Path, help="new directory for all raw evidence")
    args = parser.parse_args(argv)
    if sys.platform != "darwin":
        parser.error("live collection requires macOS")
    if not 1 <= args.timeout <= 600:
        parser.error("timeout must be 1..600 seconds")
    stamp = datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%S%fZ")
    directory = args.output or Path("iggt-smoke-" + stamp)
    try:
        directory.mkdir(parents=True, exist_ok=False)
    except OSError as error:
        parser.error("cannot create new evidence directory: " + str(error))
    report = run_smoke(directory, args.client.resolve(), args.stage, args.timeout)
    print("Intel GT known-answer run: %s; %s" % (report["status"], directory / "report.txt"))
    return CAPTURE.EXIT_CODES[report["status"]]


if __name__ == "__main__":
    raise SystemExit(main())
