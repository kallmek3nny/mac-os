#!/bin/sh
set -eu

root=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
source_bundle="$root/build/IntelGtAcceleratorBridge.kext"
test -f "$source_bundle/Contents/MacOS/IntelGtAcceleratorBridge"
if [ "$(/usr/bin/id -u)" -ne 0 ]; then
    printf '%s\n' 'Run the bridge probe with sudo.' >&2
    exit 1
fi

backend=$(/usr/sbin/ioreg -r -c IntelGtBringup -d 1 -l -w0)
if ! printf '%s\n' "$backend" | /usr/bin/grep -Fq '"GTRcsComputeClientRequested" = Yes'; then
    printf '%s\n' 'The compute-mode IntelGtBringup backend must be running.' >&2
    exit 1
fi

staging=$(/usr/bin/mktemp -d /private/var/tmp/iggt-bridge.XXXXXX)
bundle="$staging/IntelGtAcceleratorBridge.kext"
/usr/bin/ditto "$source_bundle" "$bundle"
/usr/sbin/chown -R root:wheel "$bundle"
/bin/chmod 755 "$staging"
/bin/chmod -R go-w "$bundle"
/usr/bin/codesign --force --sign - "$bundle"
/usr/bin/codesign --verify --strict "$bundle"
printf 'Testing root-owned bridge at %s\n' "$bundle"
/usr/bin/kmutil load -p "$bundle"
for attempt in 1 2 3 4 5; do
    services=$(/usr/sbin/ioreg -r -c IOAccelerator -d 1 -w0)
    if printf '%s\n' "$services" | /usr/bin/grep -F 'class IntelGtAcceleratorBridge'; then
        printf '%s\n' 'PASS: our bridge matches IOAccelerator.'
        exit 0
    fi
    /bin/sleep 1
done
printf '%s\n' 'The loader returned success but the bridge did not match IOAccelerator.' >&2
exit 1
