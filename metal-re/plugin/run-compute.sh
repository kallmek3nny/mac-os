#!/bin/sh
set -eu

# Run with sudo on the test laptop during IntelGt's compute window.
if [ "$(/usr/bin/id -u)" -ne 0 ]; then
    echo 'Run this probe with sudo.' >&2
    exit 1
fi
root=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
programs=${IGGT_METAL_BUILD_DIR:-"$root/build"}
if [ -e /Library/GPUBundles/IntelGtMetalDevice.bundle ] ||
   [ -L /Library/GPUBundles/IntelGtMetalDevice.bundle ]; then
    echo 'Move the previous IntelGt plugin out of /Library/GPUBundles before loading the bridge.' >&2
    exit 1
fi
backend=$(/usr/sbin/ioreg -r -c IntelGtBringup -d 1 -l -w0)
if ! printf '%s\n' "$backend" | /usr/bin/grep -Fq '"GTExperimentalRuntimeState" = "open"'; then
    echo 'IntelGt compute window is closed. Boot the staged compute profile before running this test.' >&2
    exit 1
fi
nodes=$(/usr/sbin/ioreg -r -c IntelGtAcceleratorBridge -d 1 -w0)
if [ "${1:-}" = --direct ]; then
    if printf '%s\n' "$nodes" | /usr/bin/grep -Fq 'class IntelGtAcceleratorBridge'; then
        echo 'The direct test requires the system accelerator bridge to be inactive.' >&2
        exit 1
    fi
    echo 'Using the local Metal device and the IntelGtBringup user client.'
    run_compute() {
        /usr/bin/env -i PATH=/usr/bin:/bin IGGT_DIRECT_BUNDLE="$programs/IntelGtMetalDevice.bundle" \
            "$programs/compute" "$@"
    }
else
    if ! printf '%s\n' "$nodes" | /usr/bin/grep -Fq 'class IntelGtAcceleratorBridge'; then
        bridge=${IGGT_APPROVED_BRIDGE:-"$root/IntelGtAcceleratorBridge.kext"}
        test -f "$bridge/Contents/Info.plist"
        /usr/bin/kmutil load -p "$bridge"
        nodes=$(/usr/sbin/ioreg -r -c IntelGtAcceleratorBridge -d 1 -w0)
    fi
    if ! printf '%s\n' "$nodes" | /usr/bin/grep -Fq 'class IntelGtAcceleratorBridge' ||
       printf '%s\n' "$nodes" | /usr/bin/grep -Eq '"MetalPlugin(Name|ClassName)"'; then
        echo 'The isolated test requires the bridge personality without system-wide Metal plugin metadata.' >&2
        exit 1
    fi
    ordinary_status=0
    /usr/bin/env -i PATH=/usr/bin:/bin "$programs/probe" || ordinary_status=$?
    if [ "$ordinary_status" -ne 1 ]; then
        echo 'Expected an active bridge with no device exposed to ordinary Metal processes.' >&2
        exit 1
    fi
    /bin/sh "$root/probe-local.sh" probe
    run_compute() { /bin/sh "$root/probe-local.sh" compute "$@"; }
fi

expected_jobs=9
if printf '%s\n' "$backend" | /usr/bin/grep -Fq '"GTRcsComputeSquareLanesSupported" = Yes'; then
    expected_jobs=7
fi
kernel3=square
if printf '%s\n' "$backend" | /usr/bin/grep -Fq '"GTRcsComputeAbsLanesSupported" = Yes'; then
    kernel3=abs
    expected_jobs=7
fi
logs=$(/usr/bin/mktemp -d /private/var/tmp/iggt-metal-compute.XXXXXX)
# The probe emits device and command status only. Allow SSH diagnostics to
# read those logs without making the directory writable by another user.
/bin/chmod 755 "$logs"
umask 022
for run in 1 2 3; do
    log="$logs/run-$run.log"
    expected=192
    set -- "$run"
    if [ "$run" -eq 3 ]; then
        expected=17
        if [ "$kernel3" = abs ]; then set -- "$run" abs; fi
    fi
    if ! run_compute "$@" >"$log" 2>&1; then
        /usr/bin/tail -20 "$log" >&2
        exit 1
    fi
    if ! /usr/bin/grep -Fxq "PASS: Metal command returned $expected correct GPU results" "$log"; then
        /usr/bin/tail -20 "$log" >&2
        exit 1
    fi
done
backend=$(/usr/sbin/ioreg -r -c IntelGtBringup -d 1 -l -w0)
for property in '"GTRcsComputeClientRequestsCompleted" = 3' \
                "\"GTRcsComputeJobsCompleted\" = $expected_jobs" \
                '"GTRcsComputeReadbackMismatches" = 0' \
                '"GTRcsComputeFenceCompleted" = Yes' \
                '"GTRcsComputeRetired" = Yes' \
                '"GTExperimentalRuntimeReleased" = Yes' \
                '"GTExperimentalRuntimeState" = "compute-released"'; do
    if ! printf '%s\n' "$backend" | /usr/bin/grep -Fq "$property"; then
        printf 'Expected driver result missing: %s. Logs: %s\n' "$property" "$logs" >&2
        exit 1
    fi
done
if [ "$kernel3" = abs ] &&
   ! printf '%s\n' "$backend" | /usr/bin/grep -Fq '"GTRcsComputeClientOperation" = "absolute"'; then
    printf 'Driver did not report the absolute-value operation. Logs: %s\n' "$logs" >&2
    exit 1
fi
printf 'PASS: 3 Metal commands, 401 correct GPU results, %s GPU jobs, and intact output guards. Final kernel: %s. Logs: %s\n' \
    "$expected_jobs" "$kernel3" "$logs"
