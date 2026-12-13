#!/bin/sh
# SPDX-License-Identifier: MIT
# Tahoe 25G342, verified display-link profile. The existing AuxKC bridge needs
# a load request on each boot. Stage 1 has no multi-client device to start.
set -eu
PATH=/usr/bin:/bin:/usr/sbin:/sbin
export PATH

bundle=/Library/GPUBundles/IntelGtMetalDevice.bundle
binary=Contents/MacOS/IntelGtMetalDevice
target="$bundle/$binary"
label=local.nv3050.iggt-bridge
job="/Library/LaunchDaemons/$label.plist"
support='/Library/Application Support/IntelGtMetal'
bridge=/private/var/tmp/iggt-metal-install.qcl8P5/IntelGtAcceleratorBridge.kext
old=1ea67aacf1e107661360c8032ac40aae6ed69504b64f8ad44ee59031aa037bb0
previous=6c9060bb0db713621a9ffa1fa788c687588a8d3df87526f47a8a80608ff6af94
new=a50d7f6f9465854f876fa5cea1e566b3c70ab0becac3cf257d7567f726631b77
rollback="$support/queue-stencil"

check_file() {
    [ -f "$1" ] && [ ! -L "$1" ] && [ "$(shasum -a 256 "$1" | awk '{print $1}')" = "$2" ] || {
        echo "Unexpected file: $1" >&2
        exit 1
    }
}

write_job() {
    cat <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>Label</key><string>local.nv3050.iggt-bridge</string>
    <key>RunAtLoad</key><true/>
    <key>ProgramArguments</key>
    <array>
        <string>/bin/sh</string>
        <string>/Library/Application Support/IntelGtMetal/start-bridge.sh</string>
    </array>
</dict>
</plist>
PLIST
}

write_startup() {
    cat <<'START'
#!/bin/sh
set -eu
bridge=/private/var/tmp/iggt-metal-install.qcl8P5/IntelGtAcceleratorBridge.kext
gt=$(/usr/sbin/ioreg -rc IntelGtBringup -d 1 -lw0)
for flag in '"GTBringupStage" = 4' '"GTRcsFullMetalMultiClient" = Yes' '"GTExperimentalRuntimePersistent" = Yes'; do
    printf '%s\n' "$gt" | /usr/bin/grep -Fq "$flag" || exit 0
done
if /usr/sbin/ioreg -rc IntelGtAcceleratorBridge -d 1 | /usr/bin/grep -Fq 'class IntelGtAcceleratorBridge'; then exit 0; fi
[ "$(/usr/bin/stat -f '%u:%Lp' "${bridge%/*}")" = 0:755 ] || exit 1
[ "$(/usr/bin/shasum -a 256 "$bridge/Contents/MacOS/IntelGtAcceleratorBridge" | /usr/bin/awk '{print $1}')" = c500bc4947cf04a662cba13a247c46e4630957feeee16118b321432c49ea0519 ] || exit 1
[ "$(/usr/bin/shasum -a 256 "$bridge/Contents/Info.plist" | /usr/bin/awk '{print $1}')" = d5916ee921e2bc948fa5738afc32f62f312259e0282665d821efbc2a2064d62d ] || exit 1
exec /usr/bin/kmutil load -p "$bridge"
START
}

backup_binary() {
    saved="$support/IntelGtMetalDevice.bak-$(date +%Y%m%d-%H%M%S)"
    [ ! -e "$saved" ] || exit 1
    cp -p "$target" "$saved"
    check_file "$saved" "$1"
    printf 'backup: %s\n' "$saved"
}

replace_binary() {
    pending=$(mktemp "$support/pending.XXXXXX")
    install -o root -g wheel -m 755 "$1" "$pending"
    check_file "$pending" "$2"
    mv -f "$pending" "$target"
    check_file "$target" "$2"
    codesign --verify --deep --strict "$bundle"
}

check_support() {
    [ -d "$support" ] && [ ! -L "$support" ] && [ "$(stat -f '%u:%Lp' "$support")" = 0:755 ] || exit 1
    check_file "$support/original" "$old"
    write_job | cmp - "$support/job.plist"
    write_startup | cmp - "$support/start-bridge.sh"
}

check_support
case "${1:-install}" in
    check|install)
        candidate=${2:-/Users/kenny/rcs-experiments/iggt-filter-87.aeJayC/plugin/build/IntelGtMetalDevice.bundle}
        check_file "$target" "$previous"
        if [ -e "$rollback" ] || [ -L "$rollback" ]; then
            check_file "$rollback" "$previous"
        fi
        check_file "$candidate/$binary" "$new"
        check_file "$bridge/Contents/MacOS/IntelGtAcceleratorBridge" c500bc4947cf04a662cba13a247c46e4630957feeee16118b321432c49ea0519
        check_file "$bridge/Contents/Info.plist" d5916ee921e2bc948fa5738afc32f62f312259e0282665d821efbc2a2064d62d
        for f in Contents/Info.plist Contents/_CodeSignature/CodeResources; do
            cmp "$bundle/$f" "$candidate/$f"
        done
        codesign --verify --deep --strict "$candidate"
        codesign --verify --deep --strict "$bundle"
        [ ! -L "$support" ] && [ ! -e "$job" ] && [ ! -L "$job" ] || exit 1
        write_job | plutil -lint -
        write_startup | /bin/sh -n
        if [ "${1:-install}" = check ]; then exit 0; fi
        [ "$(id -u)" = 0 ] || exit 1
        backup_binary "$previous"
        if [ ! -e "$rollback" ]; then ln "$saved" "$rollback"; fi
        check_file "$rollback" "$previous"
        replace_binary "$candidate/$binary" "$new"
        /bin/sh "$support/start-bridge.sh"
        echo 'Installed the Core Image affine and Gaussian filter build. Bridge requested for this boot.'
        ;;
    startup)
        [ "$(id -u)" = 0 ] || exit 1
        check_file "$target" "$new"
        check_file "$rollback" "$previous"
        [ ! -e "$job" ] && [ ! -L "$job" ] || exit 1
        install -o root -g wheel -m 644 "$support/job.plist" "$job"
        launchctl bootstrap system "$job"
        echo 'Enabled Stage 4 bridge startup.'
        ;;
    undo)
        [ "$(id -u)" = 0 ] || exit 1
        check_file "$target" "$new"
        check_file "$rollback" "$previous"
        if [ -e "$job" ]; then
            write_job | cmp - "$job"
            disabled="$support/disabled-$(date +%Y%m%d-%H%M%S).plist"
            [ ! -e "$disabled" ] && [ ! -L "$disabled" ] || exit 1
            cp -p "$job" "$disabled"
            cmp "$job" "$disabled"
            printf 'backup: %s\n' "$disabled"
            if launchctl print "system/$label" >/dev/null 2>&1; then launchctl bootout "system/$label"; fi
            rm "$job"
        fi
        backup_binary "$new"
        replace_binary "$rollback" "$previous"
        ;;
    *) exit 64 ;;
esac
