#!/bin/sh
# SPDX-License-Identifier: MIT
# Safe Stage 1 <-> Stage 4 isolated Live On-Screen Metal 3D Spinning Cube wrapper with crash capture.
set -eu

efi=/Volumes/OPENCORE/EFI/OC
work=/Users/kenny/rcs-experiments/intel-metal-3d-suite-20261209
bundle="$work/plugin/build/IntelGtMetalDevice.bundle"
probe="$work/plugin/build/live-cube"
collector=/Users/kenny/iggt-metal-triangle-capture-validation/plugin/capture-crash.sh

stage1_sha=b3693df788ed65c5e2c93dc19ec7f0ce7fe45305ffa3ae2bb5f189ac67071059
live_cfg_sha=ca2f4790d1a1b06323c74a574ed132ab47126f1e3e751dd98c856cbec67ee40e
kext_sha=eb085e2f41bd6cf87375e260ec2e60f758aa00c3afb64cbb2f6f5bbdc32d7963
bundle_sha=6cf00a336026584a420c1f3d811ac18480eb70f8f640aaebfad8ea8da25ca477
probe_sha=964878073bc40fb2ff47b6e646e93cd68aeae8cf734b8508c9a9a7ec8df70632

usage() {
    cat >&2 <<'EOF'
Usage:
  ~/iggt-metal-live-cube stage              # Arm Stage 4 config.plist for live on-screen 3D Metal cube boot
  ~/iggt-metal-live-cube restore            # Restore Stage 1 config.plist immediately
  sudo ~/iggt-metal-live-cube run [frames]  # In Stage 4: restore Stage 1, then render live spinning 3D cube on screen!
  ~/iggt-metal-live-cube recover [dir]      # Collect reports/logs from an interrupted capture directory
EOF
    exit 64
}

sha_of() {
    /usr/bin/shasum -a 256 "$1" | /usr/bin/awk '{print $1}'
}

atomic_install_config() {
    src=$1
    expected=$2
    tag=$3
    [ "$(sha_of "$src")" = "$expected" ] || {
        echo "Refusing: source profile $src does not match expected SHA-256." >&2
        exit 1
    }
    pending=$(/usr/bin/mktemp "$efi/config.metal-live3d-$tag.XXXXXX")
    trap '/bin/rm -f "$pending"' EXIT HUP INT TERM
    /bin/cp "$src" "$pending"
    [ "$(sha_of "$pending")" = "$expected" ] || {
        echo "Refusing: copied profile failed SHA-256 check." >&2
        exit 1
    }
    /usr/bin/plutil -lint "$pending" >/dev/null
    /bin/mv -f "$pending" "$efi/config.plist"
    /bin/sync
    [ "$(sha_of "$efi/config.plist")" = "$expected" ] || {
        echo "Refusing: active EFI config failed final SHA-256 check." >&2
        exit 1
    }
    trap - EXIT HUP INT TERM
}

verify_artifacts() {
    [ "$(sha_of "$efi/config.before-whateverxe.plist")" = "$stage1_sha" ] || {
        echo 'Refusing: saved Stage 1 config hash mismatch.' >&2
        exit 1
    }
    [ "$(sha_of "$efi/Kexts/IntelGtAccelRcsLive3d.kext/Contents/MacOS/IntelGtAccel")" = "$kext_sha" ] || {
        echo 'Refusing: IntelGtAccelRcsLive3d.kext binary hash mismatch.' >&2
        exit 1
    }
    [ "$(sha_of "$bundle/Contents/MacOS/IntelGtMetalDevice")" = "$bundle_sha" ] || {
        echo 'Refusing: IntelGtMetalDevice.bundle binary hash mismatch.' >&2
        exit 1
    }
    /usr/bin/codesign --verify --strict "$bundle"
    [ "$(sha_of "$probe")" = "$probe_sha" ] || {
        echo 'Refusing: live-cube probe binary hash mismatch.' >&2
        exit 1
    }
    [ ! -e /Library/GPUBundles/IntelGtMetalDevice.bundle ] &&
        [ ! -L /Library/GPUBundles/IntelGtMetalDevice.bundle ] || {
            echo 'Refusing: system-wide IntelGtMetalDevice.bundle is present.' >&2
            exit 1
        }
}

[ "$#" -ge 1 ] || usage
cmd=$1
shift

case "$cmd" in
    recover)
        if [ "$#" -eq 0 ]; then
            user=${SUDO_USER:-$(/usr/bin/id -un)}
            home=$(/usr/bin/dscl . -read "/Users/$user" NFSHomeDirectory |
                /usr/bin/sed -n 's/^NFSHomeDirectory: //p')
            logs=
            for candidate in $(/bin/ls -td "$home"/iggt-metal-live-cube.* 2>/dev/null); do
                if [ -f "$candidate/started" ]; then
                    logs=$candidate
                    break
                fi
            done
            if [ -z "$logs" ]; then
                echo 'No interrupted live-cube capture directory was found.' >&2
                exit 1
            fi
            set -- "$logs"
        fi
        exec /bin/sh "$collector" recover "$@"
        ;;

    restore)
        [ "$#" -eq 0 ] || usage
        atomic_install_config "$efi/config.before-whateverxe.plist" "$stage1_sha" restore
        echo "Stage 1 EFI config restored ($stage1_sha)."
        exit 0
        ;;

    stage)
        [ "$#" -eq 0 ] || usage
        live=$(/usr/sbin/ioreg -r -c IntelGtBringup -d 1 -l -w0)
        printf '%s\n' "$live" | /usr/bin/grep -Fq 'class IntelGtAcceleratorBridge' && {
            echo 'Refusing: disable IntelGtAcceleratorBridge before staging.' >&2
            exit 1
        }
        current=$(sha_of "$efi/config.plist")
        [ "$current" = "$stage1_sha" ] || [ "$current" = "$live_cfg_sha" ] || {
            echo "Refusing: unexpected active EFI config hash $current." >&2
            exit 1
        }
        verify_artifacts
        atomic_install_config "$efi/config.rcs-live-3d.plist" "$live_cfg_sha" stage
        echo 'Isolated Stage 4 Live On-Screen Metal 3D Cube profile staged.'
        echo 'Reboot, then run: sudo ~/iggt-metal-live-cube run   within 300 seconds.'
        echo 'Stage 1 EFI config will be restored automatically before any GPU submission.'
        exit 0
        ;;

    run)
        frames=180
        if [ "$#" -eq 1 ]; then frames=$1; elif [ "$#" -gt 1 ]; then usage; fi
        live=$(/usr/sbin/ioreg -r -c IntelGtBringup -d 1 -l -w0)
        printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTBringupStage" = 4' || {
            echo 'Boot the isolated Stage 4 Live 3D profile before running this demo.' >&2
            exit 1
        }
        printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTRcsLivePresentSupported" = Yes' || {
            echo 'Refusing: active Stage 4 kext does not advertise GTRcsLivePresentSupported.' >&2
            exit 1
        }
        printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTExperimentalRuntimeState" = "open"' || {
            echo 'Refusing: experimental runtime window is not open.' >&2
            exit 1
        }
        printf '%s\n' "$live" | /usr/bin/grep -Fq 'class IntelGtAcceleratorBridge' && {
            echo 'Refusing: IntelGtAcceleratorBridge is matched.' >&2
            exit 1
        }
        [ "$(/usr/bin/id -u)" -eq 0 ] || {
            echo 'Run with sudo: sudo ~/iggt-metal-live-cube run' >&2
            exit 1
        }
        verify_artifacts
        if [ -f "$efi/config.plist" ]; then
            current=$(sha_of "$efi/config.plist")
            if [ "$current" = "$live_cfg_sha" ]; then
                atomic_install_config "$efi/config.before-whateverxe.plist" "$stage1_sha" restore
                echo "Restored Stage 1 EFI config ($stage1_sha) before GPU submission."
            elif [ "$current" != "$stage1_sha" ]; then
                echo "Refusing: unexpected active EFI config hash $current." >&2
                exit 1
            fi
        fi
        user=${SUDO_USER:-$(/usr/bin/id -un)}
        home=$(/usr/bin/dscl . -read "/Users/$user" NFSHomeDirectory |
            /usr/bin/sed -n 's/^NFSHomeDirectory: //p')
        umask 007
        logs=$(/usr/bin/mktemp -d "$home/iggt-metal-live-cube.XXXXXX")
        /usr/bin/chgrp admin "$logs" 2>/dev/null || :
        /bin/chmod 2770 "$logs"
        status=0
        /bin/sh "$collector" run "$logs" "$probe" "$bundle" "$frames" || status=$?
        echo "=== Capture directory: $logs (exit $status) ==="
        if [ -f "$logs/probe.log" ]; then /bin/cat "$logs/probe.log"; fi
        echo "=== Key driver properties (after) ==="
        if [ -f "$logs/driver-after.txt" ]; then
            /usr/bin/grep -E 'GTRcs|GTScanout|GTExperimentalRuntime|GTTeardown|GTBringupError|GTBringupStage' \
                "$logs/driver-after.txt" || true
        fi
        exit "$status"
        ;;

    *)
        usage
        ;;
esac
