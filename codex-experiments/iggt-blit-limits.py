#!/usr/bin/env python3
"""Bounded Stage-3 BCS0 size and connection-churn stress runner.

This must only be run on the Mac during an already-open Stage-3 experimental
runtime window. It repeats the existing client self-test, sweeps 4 KiB and
64 KiB boundaries with verified copy/fill results, then repeats operations
until the time cap, operation cap, or tested runtime expiry. It never reboots
or submits raw GPU commands. Use --dry-run on another OS to inspect geometry.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import math
import os
import platform
import re
import shutil
import struct
import subprocess
import sys
import time
from dataclasses import asdict, dataclass
from pathlib import Path
from typing import Any


MAX_BYTES = 64 * 1024
MAX_DIMENSION = 1024
MAX_PITCH = 4096
DEFAULT_BUILD = "25G342"
DEFAULT_BUNDLE_UUID = "B1175765-E78A-37C5-9276-427BEE94E74A"
EXPECTED_RUNTIME_WINDOW_MS = 600000
DEFAULT_DURATION_SECONDS = 420
MAX_DURATION_SECONDS = 420
DEFAULT_MAX_OPERATIONS = 16384
MAX_OPERATIONS = 16384
RUNTIME_POLL_EVERY_OPERATIONS = 16


@dataclass(frozen=True)
class Geometry:
    name: str
    width: int
    height: int
    pitch: int

    @property
    def byte_count(self) -> int:
        # Matches iggt-blit's actual payload extent: the last row ends at its
        # final pixel, so there is no trailing pitch padding after that row.
        return (self.height - 1) * self.pitch + self.width * 4


GEOMETRIES = (
    Geometry("one-pixel", 1, 1, 4),
    Geometry("tight-small", 13, 7, 52),
    Geometry("padded-small", 17, 9, 96),
    Geometry("below-4k", 1023, 1, 4092),
    Geometry("exact-4k", 1024, 1, 4096),
    Geometry("above-4k", 2, 2, 4092),
    Geometry("multi-band", 37, 97, 192),
    Geometry("max-64k", 256, 64, 1024),
    Geometry("tight-64k", 512, 32, 2048),
    Geometry("padded-64k", 255, 64, 1024),
    Geometry("near-64k", 1023, 16, 4092),
    Geometry("max-width", 1024, 16, 4096),
    Geometry("max-height", 1, 1024, 4),
    Geometry("max-pitch-short", 1, 16, 4096),
    Geometry("max-height-padded", 1, 1024, 64),
    Geometry("wide-padded", 511, 32, 2048),
    Geometry("below-64k-max-width-padded", 1023, 16, 4096),
)

FILL_COLORS = (0x00000000, 0xFFFFFFFF, 0xFF000000, 0x000000FF,
               0x00FF00FF, 0xA53C79C5)


def validate_geometry(geometry: Geometry) -> None:
    if not (1 <= geometry.width <= MAX_DIMENSION):
        raise ValueError("width outside the current client limit: " + geometry.name)
    if not (1 <= geometry.height <= MAX_DIMENSION):
        raise ValueError("height outside the current client limit: " + geometry.name)
    if not (4 <= geometry.pitch <= MAX_PITCH) or geometry.pitch % 4:
        raise ValueError("pitch outside the current client limit: " + geometry.name)
    if geometry.width * 4 > geometry.pitch:
        raise ValueError("row bytes exceed pitch: " + geometry.name)
    if not (0 < geometry.byte_count <= MAX_BYTES):
        raise ValueError("surface exceeds the current 64 KiB ABI: " + geometry.name)


def geometry_matrix() -> tuple[Geometry, ...]:
    seen: set[tuple[int, int, int]] = set()
    for geometry in GEOMETRIES:
        validate_geometry(geometry)
        key = (geometry.width, geometry.height, geometry.pitch)
        if key in seen:
            raise ValueError("duplicate geometry: " + geometry.name)
        seen.add(key)
    return GEOMETRIES


def make_input(geometry: Geometry, seed: int) -> bytes:
    data = bytearray(geometry.byte_count)
    for y in range(geometry.height):
        row = y * geometry.pitch
        for x in range(geometry.width):
            value = ((x + 1) * 0x9E3779B9) ^ ((y + 1) * 0x85EBCA6B) ^ (seed * 0xC2B2AE35)
            value &= 0xFFFFFFFF
            value ^= value >> 16
            value = (value * 0x7FEB352D) & 0xFFFFFFFF
            value ^= value >> 15
            struct.pack_into("<I", data, row + x * 4, value & 0xFFFFFFFF)
        padding_start = row + geometry.width * 4
        padding_end = min(row + geometry.pitch, geometry.byte_count)
        data[padding_start:padding_end] = b"\xA5" * (padding_end - padding_start)
    return bytes(data)


def expected_copy(geometry: Geometry, source: bytes) -> bytes:
    if len(source) != geometry.byte_count:
        raise ValueError("source byte length does not match geometry")
    expected = bytearray(geometry.byte_count)
    row_bytes = geometry.width * 4
    for y in range(geometry.height):
        start = y * geometry.pitch
        expected[start:start + row_bytes] = source[start:start + row_bytes]
    return bytes(expected)


def expected_fill(geometry: Geometry, color: int) -> bytes:
    if not (0 <= color <= 0xFFFFFFFF):
        raise ValueError("color outside u32 range")
    row_bytes = struct.pack("<I", color) * geometry.width
    expected = bytearray(geometry.byte_count)
    for y in range(geometry.height):
        start = y * geometry.pitch
        expected[start:start + len(row_bytes)] = row_bytes
    return bytes(expected)


def performance_summary(rows: list[dict[str, Any]]) -> dict[str, Any]:
    result: dict[str, Any] = {}
    for operation in ("copy", "fill"):
        selected = [row for row in rows if row["operation"] == operation]
        if not selected:
            result[operation] = {"operations": 0}
            continue
        elapsed = sorted(float(row["elapsed_ms"]) for row in selected)
        total_seconds = sum(elapsed) / 1000.0
        total_bytes = sum(int(row["bytes"]) for row in selected)
        p95_index = max(0, math.ceil(0.95 * len(elapsed)) - 1)
        result[operation] = {
            "operations": len(selected),
            "payload_bytes": total_bytes,
            "mean_ms": round(sum(elapsed) / len(elapsed), 3),
            "p50_ms": round(elapsed[(len(elapsed) - 1) // 2], 3),
            "p95_ms": round(elapsed[p95_index], 3),
            "max_ms": round(elapsed[-1], 3),
            "end_to_end_mib_per_second": round(
                total_bytes / (1024.0 * 1024.0 * total_seconds), 3
            ) if total_seconds else None,
        }
    return result


def run_readonly(command: list[str], timeout: float = 8.0) -> str:
    result = subprocess.run(command, capture_output=True, text=True, timeout=timeout, check=False)
    if result.returncode != 0:
        raise RuntimeError("read-only preflight failed: " + " ".join(command) + "\n" + result.stderr.strip())
    return result.stdout


def property_value(text: str, name: str) -> str | None:
    match = re.search(r'"' + re.escape(name) + r'"\s*=\s*(?:"([^"]*)"|([^\r\n]+))', text)
    if not match:
        return None
    return (match.group(1) if match.group(1) is not None else match.group(2)).strip()


def collect_preflight(expected_build: str, expected_uuid: str) -> dict[str, Any]:
    if platform.system() != "Darwin":
        raise RuntimeError("hardware mode only runs on macOS; use --dry-run here")
    if os.geteuid() != 0:
        raise RuntimeError("hardware mode must run as root so IOServiceOpen has administrator privilege")

    version = run_readonly(["/usr/bin/sw_vers", "-productVersion"]).strip()
    build = run_readonly(["/usr/bin/sw_vers", "-buildVersion"]).strip()
    boot_args = run_readonly(["/usr/sbin/sysctl", "-n", "kern.bootargs"]).strip()
    registry = run_readonly(["/usr/sbin/ioreg", "-lw0", "-r", "-c", "IntelGtBringup"])
    loaded = run_readonly(["/usr/bin/kmutil", "showloaded"])

    checks = {
        "product_version": version,
        "build_version": build,
        "boot_args": boot_args,
        "stage": property_value(registry, "GTBringupStage"),
        "runtime_state": property_value(registry, "GTExperimentalRuntimeState"),
        "runtime_requested": property_value(registry, "GTExperimentalRuntimeRequested"),
        "runtime_window_ms": property_value(registry, "GTExperimentalRuntimeWindowMs"),
        "bundle_uuid": expected_uuid if expected_uuid in loaded else None,
    }
    required_args = ("iggt-bringup=3", "iggt-experimental-cache=2", "iggt-experimental-runtime=1")
    missing_args = [token for token in required_args if token not in boot_args.split()]
    failures = []
    if build != expected_build:
        failures.append("unexpected macOS build")
    if checks["stage"] != "3":
        failures.append("IntelGtBringup is not at stage 3")
    if checks["runtime_state"] != "open":
        failures.append("Stage-3 runtime window is not open")
    if checks["runtime_requested"] not in ("Yes", "1", "true"):
        failures.append("driver does not report requesting the runtime window")
    if checks["runtime_window_ms"] not in (str(EXPECTED_RUNTIME_WINDOW_MS), "600000 (600 seconds)"):
        failures.append("runtime window length differs from the tested 600 seconds")
    if missing_args:
        failures.append("required boot arguments missing: " + ", ".join(missing_args))
    if checks["bundle_uuid"] is None:
        failures.append("expected loaded bundle UUID not found")
    if failures:
        raise RuntimeError("Stage-3 preflight refused: " + "; ".join(failures) + "\n" + json.dumps(checks, sort_keys=True))
    return checks


def append_jsonl(path: Path, row: dict[str, Any]) -> None:
    with path.open("a", encoding="utf-8") as stream:
        stream.write(json.dumps(row, sort_keys=True) + "\n")


def runtime_snapshot() -> dict[str, str | None]:
    registry = run_readonly(["/usr/sbin/ioreg", "-lw0", "-r", "-c", "IntelGtBringup"])
    return {
        "stage": property_value(registry, "GTBringupStage"),
        "runtime_state": property_value(registry, "GTExperimentalRuntimeState"),
        "runtime_released": property_value(registry, "GTExperimentalRuntimeReleased"),
        "runtime_window_ms": property_value(registry, "GTExperimentalRuntimeWindowMs"),
    }


def runtime_state_is_open(snapshot: dict[str, str | None]) -> bool:
    return snapshot.get("stage") == "3" and snapshot.get("runtime_state") == "open"


def runtime_state_is_expired(snapshot: dict[str, str | None]) -> bool:
    return snapshot.get("stage") == "3" and snapshot.get("runtime_state") in (
        "expired-released", "expired-release-unverified"
    )


def runtime_poll_due(operation_count: int) -> bool:
    return operation_count % RUNTIME_POLL_EVERY_OPERATIONS == 0


def runtime_can_continue() -> bool:
    snapshot = runtime_snapshot()
    if runtime_state_is_open(snapshot):
        return True
    if runtime_state_is_expired(snapshot):
        return False
    raise RuntimeError("Stage-3 runtime state became unconfirmed: " + json.dumps(snapshot, sort_keys=True))


def run_client(binary: Path, args: list[str], timeout: float) -> subprocess.CompletedProcess[str]:
    return subprocess.run([str(binary), *args], capture_output=True, text=True, timeout=timeout, check=False)


def perform_one(binary: Path, geometry: Geometry, operation: str, seed: int,
                scratch: Path, log_path: Path) -> dict[str, Any]:
    input_path = scratch / ("input-%06d.bgra" % seed)
    output_path = scratch / ("output-%06d.bgra" % seed)
    source = make_input(geometry, seed)
    color: int | None = None
    if operation == "copy":
        input_path.write_bytes(source)
        command = [str(input_path), str(output_path), str(geometry.width),
                   str(geometry.height), str(geometry.pitch)]
        expected = expected_copy(geometry, source)
    elif operation == "fill":
        color = FILL_COLORS[(seed // 2) % len(FILL_COLORS)]
        command = ["--fill", str(output_path), str(geometry.width),
                   str(geometry.height), str(geometry.pitch), hex(color)]
        expected = expected_fill(geometry, color)
    else:
        raise ValueError("unknown operation: " + operation)

    began = time.monotonic()
    try:
        result = run_client(binary, command, timeout=8.0)
    except subprocess.TimeoutExpired as error:
        row = {
            "kind": "client-operation",
            "operation": operation,
            "geometry": asdict(geometry),
            "bytes": geometry.byte_count,
            "seed": seed,
            "elapsed_ms": round((time.monotonic() - began) * 1000.0, 3),
            "return_code": None,
            "verified": False,
            "timeout_seconds": error.timeout,
            "stdout": str(error.stdout or ""),
            "stderr": str(error.stderr or ""),
        }
        append_jsonl(log_path, row)
        raise RuntimeError("%s timed out for %s (%u bytes)" %
                           (operation, geometry.name, geometry.byte_count)) from error
    elapsed = time.monotonic() - began
    actual = output_path.read_bytes() if output_path.is_file() else b""
    passed = result.returncode == 0 and actual == expected
    row = {
        "kind": "client-operation",
        "operation": operation,
        "geometry": asdict(geometry),
        "bytes": geometry.byte_count,
        "fill_color": "0x%08x" % color if color is not None else None,
        "seed": seed,
        "elapsed_ms": round(elapsed * 1000.0, 3),
        "return_code": result.returncode,
        "expected_sha256": hashlib.sha256(expected).hexdigest(),
        "actual_sha256": hashlib.sha256(actual).hexdigest(),
        "verified": passed,
        "stdout": result.stdout.strip(),
        "stderr": result.stderr.strip(),
    }
    append_jsonl(log_path, row)
    try:
        output_path.unlink()
        if operation == "copy":
            input_path.unlink()
    except FileNotFoundError:
        pass
    if not passed:
        raise RuntimeError("%s failed verification for %s (%u bytes)" %
                           (operation, geometry.name, geometry.byte_count))
    return row


def wait_for_expiry(timeout_seconds: int = 240) -> tuple[bool, dict[str, str | None]]:
    deadline = time.monotonic() + timeout_seconds
    last: dict[str, str | None] = {}
    while time.monotonic() < deadline:
        registry = run_readonly(["/usr/sbin/ioreg", "-lw0", "-r", "-c", "IntelGtBringup"])
        last = {
            "stage": property_value(registry, "GTBringupStage"),
            "runtime_state": property_value(registry, "GTExperimentalRuntimeState"),
            "runtime_released": property_value(registry, "GTExperimentalRuntimeReleased"),
            "engine_idle": property_value(registry, "GTExperimentalCacheGtIdle"),
            "pending_restore_mask": property_value(registry, "GTExperimentalCachePendingRestoreMask"),
        }
        if last["runtime_state"] != "open":
            return last["runtime_state"] == "expired-released" and last["runtime_released"] in ("Yes", "1", "true"), last
        time.sleep(1.0)
    return False, last


def run_hardware(args: argparse.Namespace) -> int:
    binary = Path(args.binary).expanduser().resolve()
    capture_script = Path(args.capture_script).expanduser().resolve()
    output = Path(args.output).resolve()
    if not binary.is_file() or not os.access(binary, os.X_OK):
        raise RuntimeError("iggt-blit binary is missing or not executable: " + str(binary))
    if not capture_script.is_file():
        raise RuntimeError("iggt-capture.py is missing: " + str(capture_script))
    if output.exists():
        raise RuntimeError("output directory already exists; refusing to overwrite: " + str(output))
    output.mkdir(parents=True)
    log_path = output / "client-operations.jsonl"
    begin = time.monotonic()
    deadline = begin + args.duration_seconds
    summary: dict[str, Any] = {
        "test": "iggt-blit-limits",
        "status": "INCOMPLETE",
        "binary": str(binary),
        "binary_sha256": hashlib.sha256(binary.read_bytes()).hexdigest(),
        "duration_cap_seconds": args.duration_seconds,
        "max_operations": args.max_operations,
        "scope": "Stage-3 BCS0 64 KiB copy/fill stress; no render/compute dispatch",
    }
    (output / "configuration.json").write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")

    preflight = collect_preflight(args.expected_build, args.expected_uuid)
    summary["preflight"] = preflight
    (output / "preflight.json").write_text(json.dumps(preflight, indent=2, sort_keys=True) + "\n", encoding="utf-8")

    baseline_ok = False
    failure: str | None = None
    with (output / "baseline-self-test.txt").open("w", encoding="utf-8") as stream:
        try:
            baseline = run_client(binary, ["--self-test"], timeout=min(70.0, args.duration_seconds))
            stream.write("exit_code=%d\n" % baseline.returncode)
            stream.write(baseline.stdout)
            stream.write(baseline.stderr)
        except subprocess.TimeoutExpired as error:
            stream.write("timeout=%s\n" % error.timeout)
            failure = "existing --self-test exceeded its time limit"
        else:
            baseline_ok = baseline.returncode == 0
            if not baseline_ok:
                failure = "existing --self-test failed"
                summary["baseline_stdout"] = baseline.stdout
                summary["baseline_stderr"] = baseline.stderr

    passed_operations: list[dict[str, Any]] = []
    completed_cases: set[str] = set()
    stopped_for_expiry = False
    failure_runtime_state: dict[str, str | None] | None = None
    failure_elapsed_seconds: float | None = None
    scratch_path = output / "scratch"
    scratch_path.mkdir()
    count = 0
    stress_operations = 0
    try:
        if not baseline_ok:
            try:
                stopped_for_expiry = runtime_state_is_expired(runtime_snapshot())
            except Exception:
                stopped_for_expiry = False
            raise RuntimeError(failure or "baseline self-test failed")
        for geometry in geometry_matrix():
            for operation in ("copy", "fill"):
                if time.monotonic() >= deadline or count >= args.max_operations:
                    break
                if runtime_poll_due(count) and not runtime_can_continue():
                    stopped_for_expiry = True
                    break
                row = perform_one(binary, geometry, operation, 1000 + count, scratch_path, log_path)
                passed_operations.append(row)
                count += 1
            if geometry.name in {row["geometry"]["name"] for row in passed_operations} and all(
                any(row["geometry"]["name"] == geometry.name and row["operation"] == op for row in passed_operations)
                for op in ("copy", "fill")
            ):
                completed_cases.add(geometry.name)
            if stopped_for_expiry or time.monotonic() >= deadline or count >= args.max_operations:
                break

        by_name = {geometry.name: geometry for geometry in geometry_matrix()}
        stress_geometry = (by_name["max-64k"], by_name["max-width"],
                           by_name["max-pitch-short"])
        index = 0
        while not stopped_for_expiry and time.monotonic() < deadline and count < args.max_operations:
            if runtime_poll_due(count) and not runtime_can_continue():
                stopped_for_expiry = True
                break
            geometry = stress_geometry[index % len(stress_geometry)]
            operation = "fill" if index & 1 else "copy"
            row = perform_one(binary, geometry, operation, 100000 + count, scratch_path, log_path)
            passed_operations.append(row)
            count += 1
            index += 1
            stress_operations += 1
    except (RuntimeError, subprocess.TimeoutExpired) as error:
        failure = str(error)
        failure_elapsed_seconds = round(time.monotonic() - begin, 3)
        try:
            failure_runtime_state = runtime_snapshot()
            if runtime_state_is_expired(failure_runtime_state):
                stopped_for_expiry = True
        except Exception as diagnostic_error:
            failure_runtime_state = {"diagnostic_error": str(diagnostic_error)}

    released, runtime_evidence = wait_for_expiry()
    summary.update({
        "verified_operations": len(passed_operations),
        "performance": performance_summary(passed_operations),
        "repeated_stress_operations": stress_operations,
        "completed_geometry_cases": sorted(completed_cases),
        "geometry_case_count": len(geometry_matrix()),
        "stopped_for_runtime_expiry": stopped_for_expiry,
        "failure_elapsed_seconds": failure_elapsed_seconds,
        "failure_runtime_state": failure_runtime_state,
        "runtime_release_evidence": runtime_evidence,
        "runtime_released_cleanly": released,
        "elapsed_seconds": round(time.monotonic() - begin, 3),
    })

    capture_dir = output / "stage3-capture"
    capture = subprocess.run([sys.executable, str(capture_script), "--stage", "3", "--output", str(capture_dir)],
                             capture_output=True, text=True, timeout=45.0, check=False)
    (output / "capture-command.txt").write_text(
        "exit_code=%d\n%s%s" % (capture.returncode, capture.stdout, capture.stderr), encoding="utf-8")
    report_path = capture_dir / "report.txt"
    report_text = report_path.read_text(encoding="utf-8") if report_path.is_file() else ""
    summary["capture_status"] = "PASS" if capture.returncode == 0 and "Intel GT stage 3: PASS" in report_text else "FAIL"
    if failure:
        summary["failure"] = failure
    if (failure and not stopped_for_expiry) or not released or capture.returncode != 0:
        summary["status"] = "FAIL"
    elif failure or len(completed_cases) != len(geometry_matrix()) or stress_operations < 16:
        summary["status"] = "INCOMPLETE"
    else:
        summary["status"] = "PASS"
    (output / "summary.json").write_text(json.dumps(summary, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    print(json.dumps(summary, indent=2, sort_keys=True))
    return 0 if summary["status"] == "PASS" else 1


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--dry-run", action="store_true", help="validate and print the geometry matrix without macOS or GPU access")
    parser.add_argument("--binary", help="absolute path to the built iggt-blit client on macOS")
    parser.add_argument("--capture-script", help="path to tools/iggt-capture.py on macOS")
    parser.add_argument("--output", help="new output directory; must not already exist")
    parser.add_argument("--expected-build", default=DEFAULT_BUILD)
    parser.add_argument("--expected-uuid", default=DEFAULT_BUNDLE_UUID)
    parser.add_argument("--duration-seconds", type=int, default=DEFAULT_DURATION_SECONDS)
    parser.add_argument("--max-operations", type=int, default=DEFAULT_MAX_OPERATIONS)
    args = parser.parse_args()

    if args.duration_seconds < 10 or args.duration_seconds > MAX_DURATION_SECONDS:
        parser.error("--duration-seconds must be between 10 and %u (Stage-3 window is 600 seconds)" %
                     MAX_DURATION_SECONDS)
    if args.max_operations < 1 or args.max_operations > MAX_OPERATIONS:
        parser.error("--max-operations must be between 1 and %u" % MAX_OPERATIONS)
    if args.dry_run:
        matrix = [asdict(item) | {"byte_count": item.byte_count} for item in geometry_matrix()]
        print(json.dumps({"status": "PASS", "scope": "offline geometry validation only", "gpu_submission": False,
                          "hardware_run_limits": {"duration_seconds": args.duration_seconds,
                                                  "max_operations": args.max_operations},
                          "runtime_poll_every_client_operations": RUNTIME_POLL_EVERY_OPERATIONS,
                          "geometry_case_count": len(matrix), "cases": matrix}, indent=2, sort_keys=True))
        return 0
    if not args.binary or not args.capture_script or not args.output:
        parser.error("hardware mode requires --binary, --capture-script, and --output")
    try:
        return run_hardware(args)
    except Exception as error:
        print(json.dumps({"status": "FAIL", "error": str(error), "scope": "preflight or execution stopped"}, indent=2), file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
