#!/bin/sh
# SPDX-License-Identifier: MIT
# Safe Stage 1 <-> Stage 3 isolated Metal RCS 3D GPU RGB triangle wrapper with crash capture.
set -eu

efi=/Volumes/OPENCORE/EFI/OC
work=/Users/kenny/rcs-experiments/intel-rcs3d-rgb-candidate-20261209
bundle="$work/metal-re/plugin/build/IntelGtMetalDevice.bundle"
probe="$work/metal-re/plugin/build/rcs-triangle"
collector=/Users/kenny/iggt-metal-triangle-capture-validation/plugin/capture-crash.sh

stage1_sha=b3693df788ed65c5e2c93dc19ec7f0ce7fe45305ffa3ae2bb5f189ac67071059
rgb_cfg_sha=246961d0bbbc198816d94ccbf9550797e41b5061d187cb12640d91302311ebff
kext_sha=bace6ad81aa6b8ef37d11b4edf8315d52cb0868b0e7d3cc5fc4b7a9c3acd26e7
bundle_sha=7db8db8607c4a28795b40845266f4e7a983215efb247293bf647c37d710d5cd8
probe_sha=1b853caafaaf5e46ec4b2a8c6c376492fb4d2fba9cbcf981f232510d6575da65

usage() {
    cat >&2 <<'EOF'
Usage:
  ~/iggt-metal-rcs-triangle stage          # Arm config.plist for one isolated Metal RCS RGB triangle boot
  ~/iggt-metal-rcs-triangle restore        # Restore Stage 1 config.plist immediately
  sudo ~/iggt-metal-rcs-triangle run       # In Stage 3: restore Stage 1 config, then run public Metal RGB GPU triangle
  ~/iggt-metal-rcs-triangle recover [dir]  # Collect reports/logs from an interrupted capture directory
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
    pending=$(/usr/bin/mktemp "$efi/config.metal-rcs-$tag.XXXXXX")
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
    [ "$(sha_of "$efi/Kexts/IntelGtAccelRcsTriangleRgb.kext/Contents/MacOS/IntelGtAccel")" = "$kext_sha" ] || {
        echo 'Refusing: IntelGtAccelRcsTriangleRgb.kext binary hash mismatch.' >&2
        exit 1
    }
    [ "$(sha_of "$bundle/Contents/MacOS/IntelGtMetalDevice")" = "$bundle_sha" ] || {
        echo 'Refusing: IntelGtMetalDevice.bundle binary hash mismatch.' >&2
        exit 1
    }
    /usr/bin/codesign --verify --strict "$bundle"
    [ "$(sha_of "$probe")" = "$probe_sha" ] || {
        echo 'Refusing: rcs-triangle probe binary hash mismatch.' >&2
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
            for candidate in $(/bin/ls -td "$home"/iggt-metal-rcs-triangle.* 2>/dev/null); do
                if [ -f "$candidate/started" ]; then
                    logs=$candidate
                    break
                fi
            done
            if [ -z "$logs" ]; then
                echo 'No interrupted Metal RCS triangle capture directory was found.' >&2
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
        [ "$current" = "$stage1_sha" ] || [ "$current" = "$rgb_cfg_sha" ] || {
            echo "Refusing: unexpected active EFI config hash $current." >&2
            exit 1
        }
        verify_artifacts
        atomic_install_config "$efi/config.rcs-triangle-rgb.plist" "$rgb_cfg_sha" stage
        echo 'Isolated Metal RCS 3D GPU RGB triangle Stage 3 profile staged.'
        echo 'Reboot, then run: sudo ~/iggt-metal-rcs-triangle run   within 300 seconds.'
        echo 'Stage 1 EFI config will be restored automatically before any GPU submission.'
        exit 0
        ;;

    run)
        [ "$#" -eq 0 ] || usage
        live=$(/usr/sbin/ioreg -r -c IntelGtBringup -d 1 -l -w0)
        printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTBringupStage" = 3' || {
            echo 'Boot the isolated Metal RCS RGB triangle Stage 3 profile before running this probe.' >&2
            exit 1
        }
        printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTRcsTriangleRequested" = Yes' || {
            echo 'Refusing: active Stage 3 boot does not have iggt-rcs-triangle=1.' >&2
            exit 1
        }
        printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTRcsTriangleDrawSupported" = Yes' || {
            echo 'Refusing: active Stage 3 kext does not advertise GTRcsTriangleDrawSupported.' >&2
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
            echo 'Run with sudo: sudo ~/iggt-metal-rcs-triangle run' >&2
            exit 1
        }
        verify_artifacts
        if [ -f "$efi/config.plist" ]; then
            current=$(sha_of "$efi/config.plist")
            if [ "$current" = "$rgb_cfg_sha" ]; then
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
        logs=$(/usr/bin/mktemp -d "$home/iggt-metal-rcs-triangle.XXXXXX")
        /usr/bin/chgrp admin "$logs" 2>/dev/null || :
        /bin/chmod 2770 "$logs"
        status=0
        /bin/sh "$collector" run "$logs" "$probe" "$bundle" || status=$?
        echo "=== Capture directory: $logs (exit $status) ==="
        if [ -f "$logs/probe.log" ]; then /bin/cat "$logs/probe.log"; fi
        echo "=== Key driver properties (after) ==="
        if [ -f "$logs/driver-after.txt" ]; then
            /usr/bin/grep -E 'GTRcs|GTExperimentalRuntime|GTTeardown|GTBringupError|GTBringupStage' \
                "$logs/driver-after.txt" || true
        fi
        exit "$status"
        ;;

    *)
        usage
        ;;
esac
