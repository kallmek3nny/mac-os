#!/usr/bin/env python3
"""Capture read-only macOS evidence for one IntelGtBringup boot stage.

PASS describes the driver's published milestone, not independent proof of GPU
execution or Metal support. Missing, ambiguous and ill-typed evidence is
INCOMPLETE. The requested stage is never inferred from another stage's flags.
"""
import argparse
import datetime
import hashlib
import json
from pathlib import Path
import plistlib
import subprocess
from xml.parsers.expat import ExpatError


COMMANDS = (
    ("ioreg-pci.plist", ("/usr/sbin/ioreg", "-a", "-l", "-p", "IOService",
                         "-r", "-c", "IOPCIDevice", "-d", "2")),
    ("boot-args.txt", ("/usr/sbin/sysctl", "-n", "kern.bootargs")),
    ("system-version.txt", ("/usr/bin/sw_vers",)),
    ("driver-log.txt", ("/usr/bin/log", "show", "--last", "10m", "--style", "syslog",
                        "--predicate", 'eventMessage CONTAINS "IntelGtBringup:" OR '
                        'eventMessage CONTAINS "IntelGtScanout:"')),
)
EXIT_CODES = {"PASS": 0, "FAIL": 1, "INCOMPLETE": 2}
IRQ_BITS = 0x101  # IntelGtBringup.cpp: IrqUser | IrqContextSwitch (i915_reg.h:572,578).


def pci_id(value):
    if isinstance(value, bytes) and len(value) == 4:
        return int.from_bytes(value, "little")
    if type(value) is int and 0 <= value <= 0xFFFF:
        return value
    return None


def check(report, name, status, observed=None, expected=None, detail=""):
    report["checks"].append(dict(name=name, status=status, observed=observed,
                                 expected=expected, detail=detail))


def finish(report):
    states = {item["status"] for item in report["checks"]}
    report["status"] = "FAIL" if "FAIL" in states else (
        "INCOMPLETE" if "INCOMPLETE" in states or not states else "PASS")
    return report


def property_equals(report, properties, key, expected):
    value = properties.get(key)
    if key not in properties or type(value) is not type(expected):
        status = "INCOMPLETE"
    else:
        status = "PASS" if value == expected else "FAIL"
    check(report, key, status, value, expected)


def assess(entries, boot_args, stage):
    report = {"requested_stage": stage, "scope": "driver-published boot-stage evidence",
              "checks": [], "properties": {}}
    if type(stage) is not int or stage not in range(1, 6):
        check(report, "requested stage", "INCOMPLETE", stage, "integer 1..5")
        return finish(report)
    if not isinstance(entries, list) or any(not isinstance(n, dict) for n in entries):
        check(report, "IORegistry plist", "INCOMPLETE", expected="array of PCI dictionaries")
        return finish(report)

    # ioreg -r -c IOPCIDevice emits one root per matching PCI provider. Only
    # direct children of the exact target may supply this driver's evidence.
    targets = [n for n in entries if pci_id(n.get("vendor-id")) == 0x8086
               and pci_id(n.get("device-id")) == 0x9A68]
    check(report, "8086:9a68 provider count", "PASS" if len(targets) == 1 else "INCOMPLETE",
          len(targets), 1)
    if len(targets) != 1:
        return finish(report)
    target = targets[0]
    report["provider_id"] = target.get("IORegistryEntryID")
    children = target.get("IORegistryEntryChildren", [])
    if not isinstance(children, list):
        check(report, "provider children", "INCOMPLETE", expected="array")
        return finish(report)
    drivers = [n for n in children if isinstance(n, dict)
               and n.get("IOObjectClass") == "IntelGtBringup"]
    check(report, "IntelGtBringup child count", "PASS" if len(drivers) == 1 else "INCOMPLETE",
          len(drivers), 1)
    if len(drivers) != 1:
        return finish(report)
    driver = drivers[0]
    report["service_id"] = driver.get("IORegistryEntryID")
    properties = {k: v for k, v in driver.items()
                  if k.startswith("GT") or k == "MetalSupported"}
    report["properties"] = properties
    property_equals(report, properties, "GTBringupStage", stage)

    args = boot_args.split() if isinstance(boot_args, str) else []
    tokens = [word.partition("=")[2] for word in args if word.startswith("iggt-bringup=")]
    if len(tokens) != 1 or tokens[0] not in ("1", "2", "3", "4", "5"):
        check(report, "running boot argument", "INCOMPLETE", tokens,
              "one decimal iggt-bringup=1..5 token")
    else:
        observed = int(tokens[0])
        check(report, "running boot argument", "PASS" if observed == stage else "FAIL",
              observed, stage)

    if "GTBringupError" in properties:
        value = properties["GTBringupError"]
        status = "INCOMPLETE" if not isinstance(value, str) else ("FAIL" if value else "PASS")
        check(report, "GTBringupError", status, value, "no reported error")
    for key in sorted(properties):
        if key.endswith("Quarantined") or key in ("GTQueueFaulted", "GTIrqRestoreMismatch"):
            property_equals(report, properties, key, False)

    cache = [word.partition("=")[2] for word in args if word.startswith("iggt-experimental-cache=")]
    experimental = cache in (["1"], ["2"])
    runtime = [word.partition("=")[2] for word in args if word.startswith("iggt-experimental-runtime=")]
    runtime_requested = runtime == ["1"] and stage == 3 and cache == ["2"]
    if runtime and runtime != ["0"]:
        check(report, "experimental runtime boot argument", "PASS" if runtime_requested else "FAIL",
              runtime, "one token set to 1 with stage 3 and experimental cache mode 2")
    if runtime_requested:
        property_equals(report, properties, "GTExperimentalRuntimeRequested", True)
        property_equals(report, properties, "GTExperimentalRuntimeReleased", True)
        property_equals(report, properties, "GTTeardownState", "released")
        count = properties.get("GTExperimentalRuntimeSubmissions")
        status = "INCOMPLETE" if type(count) is not int else "PASS" if count >= 2 else "FAIL"
        check(report, "GTExperimentalRuntimeSubmissions", status, count, "at least two retired client submissions")
    elif properties.get("GTExperimentalRuntimeRequested") is True:
        check(report, "experimental runtime boot argument", "FAIL", runtime,
              "one token set to 1 when the driver reports requesting the runtime window")
    pixel_proof = [word.partition("=")[2] for word in args if word.startswith("iggt-scanout-verify=")]
    if pixel_proof and pixel_proof != ["0"]:
        requested = pixel_proof == ["1"] and stage == 4 and cache == ["2"]
        check(report, "scanout pixel proof boot argument", "PASS" if requested else "FAIL",
              pixel_proof, "one token set to 1 with stage 4 and experimental cache mode 2")
        if requested:
            for key in ("GTScanoutPixelProofRequested", "GTScanoutPixelProofPassed",
                        "GTScanoutPixelProofBorderStable", "GTScanoutPixelProofMappingCurrentAtRead",
                        "GTScanoutPixelProofWhiteAttempted"):
                property_equals(report, properties, key, True)
            for key in ("GTScanoutPixelProofExpectedPixels", "GTScanoutPixelProofSentinelMatches",
                        "GTScanoutPixelProofWhiteMatches"):
                property_equals(report, properties, key, 128 * 128)
    elif properties.get("GTScanoutPixelProofRequested") is True:
        check(report, "scanout pixel proof boot argument", "FAIL", pixel_proof,
              "one token set to 1 when the driver reports requesting proof")
    if cache and cache != ["0"]:
        supported = (cache == ["1"] and stage == 2) or (cache == ["2"] and stage in (2, 3, 4))
        check(report, "experimental cache mode", "PASS" if supported else "FAIL", cache,
              "mode 1 for stage 2 or mode 2 for stages 2 through 4")
    if experimental:
        property_equals(report, properties, "GTExperimentalCacheMode", int(cache[0]))
        for key in ("GTExperimentalCacheGtIdle", "GTExperimentalCacheBootstrapped",
                    "GTExperimentalCacheRestored", "GTBringupDmaIdentityVerified",
                    "GTBringupForcewakeReleaseVerified"):
            property_equals(report, properties, key, True)
        property_equals(report, properties, "GTExperimentalCachePendingRestoreMask", 0)
        if stage >= 3 and not runtime_requested:
            property_equals(report, properties, "GTExperimentalCacheOneShotReleased", True)
    property_equals(report, properties, "GTBlitterCopyCompleted", stage >= 3)
    if stage >= 2:
        property_equals(report, properties, "GTBringupMocsCaptureVerdict", 1)
        property_equals(report, properties, "GTBringupMocsSnapshotValid", True)
    if stage == 2:
        property_equals(report, properties, "GTMemorySetupCompleted", True)
    if stage >= 3:
        for key in ("GTBringupMocsApplyVerdict", "GTBringupMocsDispatchVerdict", "GTBringupMocsPrefixVerdict"):
            property_equals(report, properties, key, 1)
        property_equals(report, properties, "GTBringupMocsCommandAttempted", True)
        # The single C++ wait owns decoding and only commits after accepted ACK.
        # Do not invent a second CSB decoder in this diagnostic tool.
        for key in ("GTBringupCsbRetired", "GTBringupCsbAckAttempted", "GTBringupCsbAckAccepted"):
            property_equals(report, properties, key, True)
        property_equals(report, properties, "GTBringupCsbWaitVerdict", 1)
    if stage == 4:
        if experimental:
            property_equals(report, properties, "GTExperimentalCacheScanoutVerifiedAtFill", True)
        property_equals(report, properties, "GTScanoutMapped", not experimental)
        property_equals(report, properties, "GTScanoutMappingCurrent", not experimental)
        property_equals(report, properties, "GTScanoutLiveVerdict", 1)
        property_equals(report, properties, "GTScanoutFillCompleted", True)
        property_equals(report, properties, "GTScanoutFillIOReturn", 0)
    if stage == 5:
        property_equals(report, properties, "GTIrqArmed", True)
        property_equals(report, properties, "GTIrqLatchedOff", False)
        count = properties.get("GTIrqCount")
        valid = type(count) is int and 0 <= count <= 0xFFFFFFFF
        check(report, "GTIrqCount", "PASS" if valid and count > 0 else "INCOMPLETE",
              count, "positive observed BCS0 interrupt count")
        bits = properties.get("GTIrqObservedBits")
        valid = type(bits) is int and 0 <= bits <= 0xFFFFFFFF
        status = "INCOMPLETE"
        if valid:
            status = "FAIL" if bits & ~IRQ_BITS else ("PASS" if bits == IRQ_BITS else "INCOMPLETE")
        check(report, "GTIrqObservedBits", status, bits, IRQ_BITS,
              "cumulative user and context-switch interrupts; arming alone is insufficient")
    return finish(report)


def json_ready(value):
    if isinstance(value, bytes):
        return {"hex": value.hex()}
    if isinstance(value, datetime.datetime):
        return value.isoformat()
    if isinstance(value, dict):
        return {key: json_ready(item) for key, item in value.items()}
    if isinstance(value, (list, tuple)):
        return [json_ready(item) for item in value]
    return value


def capture(directory, stage, runner=subprocess.run):
    results = {}
    commands = []
    for name, argv in COMMANDS:
        try:
            result = runner(list(argv), stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                            timeout=30, check=False)
            code, stdout, stderr = result.returncode, result.stdout, result.stderr
        except (OSError, subprocess.TimeoutExpired) as error:
            code = None
            stdout = getattr(error, "stdout", None) or b""
            stderr = str(error).encode("utf-8", "replace")
        (directory / name).write_bytes(stdout)
        (directory / (name + ".stderr.txt")).write_bytes(stderr)
        results[name] = (code, stdout)
        commands.append({"argv": list(argv), "exit_code": code, "stdout": name,
                         "stderr": name + ".stderr.txt"})

    parse_error = ""
    entries = None
    if results["ioreg-pci.plist"][0] == 0:
        try:
            entries = plistlib.loads(results["ioreg-pci.plist"][1])
        except (ValueError, TypeError, ExpatError, plistlib.InvalidFileException) as error:
            parse_error = str(error)
    boot_code, boot_output = results["boot-args.txt"]
    boot_args = boot_output.decode("utf-8", "replace").strip() if boot_code == 0 else None
    report = assess(entries, boot_args, stage)
    report["captured_at_utc"] = datetime.datetime.now(datetime.timezone.utc).isoformat()
    report["collector_sha256"] = hashlib.sha256(Path(__file__).read_bytes()).hexdigest()
    report["commands"] = commands
    report["running_boot_args"] = boot_args
    for name in ("ioreg-pci.plist", "boot-args.txt"):
        if results[name][0] != 0:
            check(report, "capture " + name, "INCOMPLETE", results[name][0], 0)
    if parse_error:
        check(report, "parse IORegistry", "INCOMPLETE", detail=parse_error)
    finish(report)
    (directory / "report.json").write_text(json.dumps(json_ready(report), indent=2) + "\n",
                                            encoding="utf-8")
    lines = ["Intel GT stage %d: %s" % (stage, report["status"]), report["scope"]]
    lines += ["%s: %s (observed %r; expected %r)" %
              (item["status"], item["name"], item["observed"], item["expected"])
              for item in report["checks"]]
    (directory / "report.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    return report


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--stage", required=True, type=int, choices=range(1, 6))
    parser.add_argument("--output", type=Path, help="new directory for raw evidence and reports")
    args = parser.parse_args(argv)
    stamp = datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%S%fZ")
    directory = args.output or Path("iggt-capture-stage%d-%s" % (args.stage, stamp))
    try:
        directory.mkdir(parents=True, exist_ok=False)
    except OSError as error:
        parser.error("cannot create new capture directory: " + str(error))
    report = capture(directory, args.stage)
    print("Intel GT stage %d: %s; %s" % (args.stage, report["status"], directory / "report.txt"))
    return EXIT_CODES[report["status"]]


if __name__ == "__main__":
    raise SystemExit(main())
