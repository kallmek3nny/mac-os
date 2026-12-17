#!/bin/sh
set -eu

root=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
work=$(mktemp -d /tmp/iggt-metal-entry.XXXXXX)
bundle="$work/IntelGtMetalProbe.bundle"
mkdir -p "$bundle/Contents/MacOS"
cat > "$bundle/Contents/Info.plist" <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
<key>CFBundleIdentifier</key><string>local.nv3050.IntelGtMetalProbe</string>
<key>CFBundleExecutable</key><string>IntelGtMetalProbe</string>
<key>CFBundlePackageType</key><string>BNDL</string>
<key>CFBundleVersion</key><string>1</string>
<key>NSPrincipalClass</key><string>IntelGtMetalProbe</string>
</dict></plist>
PLIST

xcrun clang -Wall -Wextra -Werror -DTRACE_IOKIT -dynamiclib "$root/trace-metal-discovery.m" \
    -framework IOKit -framework CoreFoundation -framework Foundation -o "$work/trace.dylib"
xcrun clang -Wall -Wextra -Werror "$root/trace-metal-discovery.m" \
    -framework Foundation -framework Metal -o "$work/discover"
xcrun clang -Wall -Wextra -Werror -bundle "$root/metal-plugin-fixture.m" \
    -framework Foundation -framework IOKit -o "$bundle/Contents/MacOS/IntelGtMetalProbe"

found=false
for base in _MTLDevice MTLIOAccelDevice; do
    log="$work/$base.log"
    status=0
    IGGT_PROBE_DEVICE_BASE="$base" IGGT_PROBE_PLUGIN_NAME=IntelGtMetalProbe \
        IGGT_PROBE_PLUGIN_CLASS=IntelGtMetalDeviceProbe IGGT_PROBE_PLUGIN_BUNDLE="$bundle" \
        DYLD_INSERT_LIBRARIES="$work/trace.dylib" "$work/discover" >"$log" 2>&1 || status=$?
    cat "$log"
    if [ "$status" -eq 0 ] && grep -Fq 'initWithAcceleratorPort: IntelGtAcceleratorBridge (0x0)' "$log"; then
        found=true
    fi
    printf 'Superclass %s probe exit: %s\n' "$base" "$status"
done
"$found"
