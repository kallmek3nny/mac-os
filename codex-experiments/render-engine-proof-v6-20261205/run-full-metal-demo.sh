#!/bin/sh
# SPDX-License-Identifier: MIT
# Safe Stage 1 <-> Stage 4 isolated Tiger Lake Full Metal Showcase wrapper with crash capture.
set -eu

efi=/Volumes/OPENCORE/EFI/OC
work=/Users/kenny/rcs-experiments/intel-metal-3d-suite-20261209
bundle="$work/plugin/build/IntelGtMetalDevice.bundle"
probe="$work/plugin/build/full-metal-demo"
collector=/Users/kenny/iggt-metal-triangle-capture-validation/plugin/capture-crash.sh

stage1_sha=b3693df788ed65c5e2c93dc19ec7f0ce7fe45305ffa3ae2bb5f189ac67071059
full_cfg_sha=8cfc4f070f3b9dbe1d4bae02de1b354f64add7af8b6cf19cb5f4af12f047fed8
kext_sha=256a0e5d842ca2894d76468ab6b3ad655b2f5ac02ce3f14b40408a9f69559362
bundle_sha=769d475b05371e36c73a34378a4775b051af8a1e9ce880359a98782f84170fc3
probe_sha=4064d0420e299f7fe0f884c0897cf11b04951447e976c256e38ce8b0016d7c76

usage() {
    cat >&2 <<'EOF'
Usage:
  ~/iggt-full-metal stage              # Arm Stage 4 Full Metal config.plist
  ~/iggt-full-metal restore            # Restore Stage 1 config.plist immediately
  sudo ~/iggt-full-metal run [frames]  # In Stage 4: restore Stage 1, then run custom MSL Compute + 720p Mandelbrot + Live 720p Plasma/Torus/Cube!
  ~/iggt-full-metal recover [dir]      # Collect reports/logs from an interrupted capture directory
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
    pending=$(/usr/bin/mktemp "$efi/config.full-metal-$tag.XXXXXX")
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
    [ "$(sha_of "$efi/Kexts/IntelGtAccelFullMetal.kext/Contents/MacOS/IntelGtAccel")" = "$kext_sha" ] || {
        echo 'Refusing: IntelGtAccelFullMetal.kext binary hash mismatch.' >&2
        exit 1
    }
    [ "$(sha_of "$bundle/Contents/MacOS/IntelGtMetalDevice")" = "$bundle_sha" ] || {
        echo 'Refusing: IntelGtMetalDevice.bundle binary hash mismatch.' >&2
        exit 1
    }
    /usr/bin/codesign --verify --strict "$bundle"
    [ "$(sha_of "$probe")" = "$probe_sha" ] || {
        echo 'Refusing: full-metal-demo binary hash mismatch.' >&2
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
            for candidate in $(/bin/ls -td "$home"/iggt-full-metal.* 2>/dev/null); do
                if [ -f "$candidate/started" ]; then
                    logs=$candidate
                    break
                fi
            done
            if [ -z "$logs" ]; then
                echo 'No interrupted full-metal capture directory was found.' >&2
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
        [ "$current" = "$stage1_sha" ] || [ "$current" = "$full_cfg_sha" ] || {
            echo "Refusing: unexpected active EFI config hash $current." >&2
            exit 1
        }
        verify_artifacts
        atomic_install_config "$efi/config.full-metal.plist" "$full_cfg_sha" stage
        echo 'Isolated Stage 4 Tiger Lake Full Metal profile staged.'
        echo 'Reboot, then run: sudo ~/iggt-full-metal run   within 600 seconds.'
        echo 'Stage 1 EFI config will be restored automatically before any GPU submission.'
        exit 0
        ;;

    run)
        frames=240
        if [ "$#" -eq 1 ]; then frames=$1; elif [ "$#" -gt 1 ]; then usage; fi
        live=$(/usr/sbin/ioreg -r -c IntelGtBringup -d 1 -l -w0)
        printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTBringupStage" = 4' || {
            echo 'Boot the isolated Stage 4 Full Metal profile before running this demo.' >&2
            exit 1
        }
        printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTRcsFullMetalSupported" = Yes' || {
            echo 'Refusing: active kext does not advertise GTRcsFullMetalSupported.' >&2
            exit 1
        }
        printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTRcsLivePresentSupported" = Yes' || {
            echo 'Refusing: active kext does not advertise GTRcsLivePresentSupported.' >&2
            exit 1
        }
        printf '%s\n' "$live" | /usr/bin/grep -Eq '"GTExperimentalRuntimeState" = "(open|render-idle)"' || {
            echo 'Refusing: experimental runtime window is not open.' >&2
            exit 1
        }
        printf '%s\n' "$live" | /usr/bin/grep -Fq 'class IntelGtAcceleratorBridge' && {
            echo 'Refusing: IntelGtAcceleratorBridge is matched.' >&2
            exit 1
        }
        [ "$(/usr/bin/id -u)" -eq 0 ] || {
            echo 'Run with sudo: sudo ~/iggt-full-metal run' >&2
            exit 1
        }
        verify_artifacts
        if [ -f "$efi/config.plist" ]; then
            current=$(sha_of "$efi/config.plist")
            if [ "$current" = "$full_cfg_sha" ]; then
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
        logs=$(/usr/bin/mktemp -d "$home/iggt-full-metal.XXXXXX")
        /usr/bin/chgrp admin "$logs" 2>/dev/null || :
        /bin/chmod 2770 "$logs"
        status=0
        /bin/sh "$collector" run "$logs" "$probe" "$bundle" "$frames" || status=$?
        echo "=== Capture directory: $logs (exit $status) ==="
        if [ -f "$logs/probe.log" ]; then /bin/cat "$logs/probe.log"; fi
        echo "=== Key driver properties (after) === "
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
