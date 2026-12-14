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
previous=1e7257a4addcaf0317688ecadb18547f3bac2d5578931444a63836a1cdeb3124
new=411e97ca55280e32cd3eb7d582e63f942a6bfb6a396553beaa84edc129f02366
rollback="$support/xpc-textures"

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

# A plugin update works on a running Stage 4 system. Leave an existing
# verified startup job in place across both upgrade and rollback.
check_existing_job() {
    [ ! -L "$job" ] || exit 1
    if [ -e "$job" ]; then
        [ -f "$job" ] && [ "$(stat -f '%u:%Lp' "$job")" = 0:644 ] || exit 1
        write_job | cmp - "$job"
        launchctl print "system/$label" >/dev/null
    elif launchctl print "system/$label" >/dev/null 2>&1; then
        echo 'Startup service is registered without its expected file' >&2
        exit 1
    fi
}

check_startup() {
    check_file "$target" "$new"
    check_file "$rollback" "$previous"
    codesign --verify --deep --strict "$bundle"
    [ "$(stat -f '%u:%Lp' "${bridge%/*}")" = 0:755 ] || exit 1
    check_file "$bridge/Contents/MacOS/IntelGtAcceleratorBridge" c500bc4947cf04a662cba13a247c46e4630957feeee16118b321432c49ea0519
    check_file "$bridge/Contents/Info.plist" d5916ee921e2bc948fa5738afc32f62f312259e0282665d821efbc2a2064d62d
    for file in "$support/job.plist" "$support/start-bridge.sh"; do
        [ -f "$file" ] && [ ! -L "$file" ] && [ "$(stat -f '%u:%Lp' "$file")" = 0:644 ] || exit 1
    done
    plutil -lint "$support/job.plist"
    /bin/sh -n "$support/start-bridge.sh"
    [ ! -e "$job" ] && [ ! -L "$job" ] || { echo "Startup file already exists: $job" >&2; exit 1; }
    if launchctl print "system/$label" >/dev/null 2>&1; then
        echo "Startup service already registered: $label" >&2
        exit 1
    fi
}

disable_startup() {
    [ ! -L "$job" ] || exit 1
    if [ ! -e "$job" ]; then
        if launchctl print "system/$label" >/dev/null 2>&1; then
            echo 'Startup service is registered without its expected file' >&2
            exit 1
        fi
        return 0
    fi
    [ -f "$job" ] || exit 1
    write_job | cmp - "$job"
    disabled="$support/disabled-$(date +%Y%m%d-%H%M%S).plist"
    [ ! -e "$disabled" ] && [ ! -L "$disabled" ] || exit 1
    cp -p "$job" "$disabled"
    cmp "$job" "$disabled"
    printf 'backup: %s\n' "$disabled"
    if launchctl print "system/$label" >/dev/null 2>&1; then launchctl bootout "system/$label"; fi
    cmp "$job" "$disabled"
    rm "$job"
}

if [ "${1:-install}" = manual ]; then
    # Recovery remains available even when the bridge or plugin is missing.
    [ "$(id -u)" = 0 ] && [ -d "$support" ] && [ ! -L "$support" ] &&
        [ "$(stat -f '%u:%Lp' "$support")" = 0:755 ] || exit 1
    disable_startup
    echo 'Automatic bridge startup disabled. Use sudo ~/m on a later Stage 4 boot.'
    exit 0
fi

check_support
case "${1:-install}" in
    check|install)
        candidate=${2:-/Users/kenny/rcs-experiments/iggt-apps-97.riWgtz/plugin/build/IntelGtMetalDevice.bundle}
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
        check_existing_job
        write_job | plutil -lint -
        write_startup | /bin/sh -n
        if [ "${1:-install}" = check ]; then exit 0; fi
        [ "$(id -u)" = 0 ] || exit 1
        backup_binary "$previous"
        if [ ! -e "$rollback" ]; then ln "$saved" "$rollback"; fi
        check_file "$rollback" "$previous"
        replace_binary "$candidate/$binary" "$new"
        /bin/sh "$support/start-bridge.sh"
        echo 'Installed the bundled shader, multi-dispatch and shared texture view build. Bridge requested for this boot.'
        ;;
    startup-check)
        check_startup
        echo 'Verified installed Metal plugin, rollback, bridge and startup files.'
        ;;
    startup)
        [ "$(id -u)" = 0 ] || exit 1
        check_startup
        install -o root -g wheel -m 644 "$support/job.plist" "$job"
        if ! launchctl bootstrap system "$job" || ! launchctl print "system/$label" >/dev/null; then
            echo 'Startup registration failed. Restoring manual startup.' >&2
            disable_startup
            exit 1
        fi
        echo 'Enabled Stage 4 bridge startup.'
        ;;
    undo)
        [ "$(id -u)" = 0 ] || exit 1
        check_file "$target" "$new"
        check_file "$rollback" "$previous"
        check_existing_job
        backup_binary "$new"
        replace_binary "$rollback" "$previous"
        ;;
    *) exit 64 ;;
esac
