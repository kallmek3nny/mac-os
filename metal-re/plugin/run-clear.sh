#!/bin/sh
set -eu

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
    echo 'The isolated clear probe requires the accelerator bridge to be inactive.' >&2
    exit 1
fi

root=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
programs=${IGGT_METAL_BUILD_DIR:-"$root/build"}
bundle="$programs/IntelGtMetalDevice.bundle"
backend=$(/usr/sbin/ioreg -r -c IntelGtBringup -d 1 -l -w0)
if ! printf '%s\n' "$backend" | /usr/bin/grep -Fq '"GTExperimentalRuntimeState" = "open"' ||
   printf '%s\n' "$backend" | /usr/bin/grep -Fq '"GTRcsComputeClientRequested" = Yes'; then
    echo 'Boot the BCS runtime test profile before running this probe.' >&2
    exit 1
fi
submissions() {
    /usr/bin/awk '$1 == "\"GTExperimentalRuntimeSubmissions\"" && $3 ~ /^[0-9]+$/ {print $3}'
}
before=$(printf '%s\n' "$backend" | submissions)
test -n "$before"
/usr/bin/codesign --verify --strict "$bundle"

logs=$(/usr/bin/mktemp -d /private/var/tmp/iggt-metal-clear.XXXXXX)
/bin/chmod 755 "$logs"
umask 022
printf 'Clear test logs: %s\n' "$logs"
printf '%s\n' "$backend" > "$logs/driver-before.txt"
status=0
/usr/bin/env -i PATH=/usr/bin:/bin "$programs/clear" "$bundle" > "$logs/clear.log" 2>&1 || status=$?
/bin/cat "$logs/clear.log"
/usr/sbin/ioreg -r -c IntelGtBringup -d 1 -l -w0 > "$logs/driver-after.txt"
test "$status" -eq 0
/usr/bin/grep -Fxq 'PASS: two offscreen Metal clears, 2438 exact BGRA8 pixels and intact row guards' "$logs/clear.log"
after=$(submissions < "$logs/driver-after.txt")
if [ "$after" != "$((before+4))" ] ||
   ! /usr/bin/grep -Fq '"GTBringupCsbRetired" = Yes' "$logs/driver-after.txt"; then
    echo 'Expected four retired BCS jobs for the two banded clears.' >&2
    exit 1
fi
echo 'PASS: four GPU blits and two verified offscreen Metal clears.'
