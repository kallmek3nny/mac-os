#!/bin/sh
set -eu

root=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
programs=${IGGT_METAL_BUILD_DIR:-"$root/build"}
bundle="$programs/IntelGtMetalDevice.bundle"
backend=$(/usr/sbin/ioreg -r -c IntelGtBringup -d 1 -l -w0)
if ! printf '%s\n' "$backend" | /usr/bin/grep -Fq '"GTBringupStage" = 3' ||
   ! printf '%s\n' "$backend" | /usr/bin/grep -Fq '"GTExperimentalRuntimeState" = "open"' ||
   printf '%s\n' "$backend" | /usr/bin/grep -Fq '"GTRcsComputeClientRequested" = Yes'; then
    echo 'Boot the BCS runtime test profile before running this probe.' >&2
    exit 1
fi

if [ "$(/usr/bin/id -u)" -ne 0 ]; then
    echo 'Run this probe with sudo.' >&2
    exit 1
fi
if [ -e /Library/GPUBundles/IntelGtMetalDevice.bundle ] ||
   [ -L /Library/GPUBundles/IntelGtMetalDevice.bundle ]; then
    echo 'Move the old IntelGt plugin out of /Library/GPUBundles before running this probe.' >&2
    exit 1
fi
nodes=$(/usr/sbin/ioreg -r -c IntelGtAcceleratorBridge -d 1 -w0)
if printf '%s\n' "$nodes" | /usr/bin/grep -Fq 'class IntelGtAcceleratorBridge'; then
    echo 'The isolated triangle probe requires the accelerator bridge to be inactive.' >&2
    exit 1
fi
submissions() {
    /usr/bin/awk '$1 == "\"GTExperimentalRuntimeSubmissions\"" && $3 ~ /^[0-9]+$/ {print $3}'
}
before=$(printf '%s\n' "$backend" | submissions)
test -n "$before"
/usr/bin/codesign --verify --strict "$bundle"

home=$(/usr/bin/dscl . -read "/Users/${SUDO_USER:-$(/usr/bin/id -un)}" NFSHomeDirectory |
    /usr/bin/sed -n 's/^NFSHomeDirectory: //p')
test -n "$home"
logs=$(/usr/bin/mktemp -d "$home/iggt-metal-triangle.XXXXXX")
umask 007
printf 'Triangle test logs: %s\n' "$logs"
status=0
/bin/sh "$root/capture-crash.sh" run "$logs" "$programs/triangle" "$bundle" || status=$?
/bin/cat "$logs/probe.log"
if [ "$status" -ne 0 ]; then
    /bin/cat "$logs/summary.txt" 2>/dev/null || :
    echo "Triangle probe exited with status $status. Diagnostics are in $logs." >&2
    exit "$status"
fi
/usr/bin/grep -Eq '^PASS: Metal triangle API path, 357 exact BGRA8 pixels, [0-9]+ covered, BCS copy readback$' "$logs/probe.log"
after=$(submissions < "$logs/driver-after.txt")
if [ "$after" != "$((before+1))" ] ||
   ! /usr/bin/grep -Fq '"GTBringupCsbRetired" = Yes' "$logs/driver-after.txt"; then
    /bin/sh "$root/capture-crash.sh" recover "$logs"
    /bin/cat "$logs/summary.txt"
    echo 'Expected one retired BCS copy for the triangle texture.' >&2
    exit 1
fi
echo 'PASS: Metal triangle API validation, one BCS copy, and exact readback.'
