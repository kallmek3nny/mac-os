#!/bin/sh
# SPDX-License-Identifier: MIT
# Safe Stage 1 <-> Stage 3 isolated Metal RCS 3D 5-pass render-suite wrapper with crash capture.
set -eu

efi=/Volumes/OPENCORE/EFI/OC
work=/Users/kenny/rcs-experiments/intel-metal-3d-suite-20261209
bundle="$work/plugin/build/IntelGtMetalDevice.bundle"
probe="$work/plugin/build/rcs-3d-suite"
collector=/Users/kenny/iggt-metal-triangle-capture-validation/plugin/capture-crash.sh

stage1_sha=b3693df788ed65c5e2c93dc19ec7f0ce7fe45305ffa3ae2bb5f189ac67071059
suite_cfg_sha=3e6dd10f37bbe3a87f5949c4762742bdb2fca70db8c3e7b499957abcb8aceb7b
kext_sha=6fd6e2741091470d0a2df6d7c0f4d800af082108afb58f0fb87fcc4739edf5da
bundle_sha=1655e55495f320732b18758afc0c79b5402e56c0fe3b9e795400195f8877107d
probe_sha=9aa717bd4217d5e395fe89ee20d828dfb82a45549d671a02b36ab687c8b99ebf

usage() {
    cat >&2 <<'EOF'
Usage:
  ~/iggt-metal-3d-suite stage          # Arm config.plist for one isolated Metal RCS 3D 7-pass boot
  ~/iggt-metal-3d-suite restore        # Restore Stage 1 config.plist immediately
  sudo ~/iggt-metal-3d-suite run       # In Stage 3: restore Stage 1 config, then run 7-pass Metal 3D GPU suite
  ~/iggt-metal-3d-suite recover [dir]  # Collect reports/logs from an interrupted capture directory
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
    pending=$(/usr/bin/mktemp "$efi/config.metal-3d-$tag.XXXXXX")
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
    [ "$(sha_of "$efi/Kexts/IntelGtAccelRcs3d.kext/Contents/MacOS/IntelGtAccel")" = "$kext_sha" ] || {
        echo 'Refusing: IntelGtAccelRcs3d.kext binary hash mismatch.' >&2
        exit 1
    }
    [ "$(sha_of "$bundle/Contents/MacOS/IntelGtMetalDevice")" = "$bundle_sha" ] || {
        echo 'Refusing: IntelGtMetalDevice.bundle binary hash mismatch.' >&2
        exit 1
    }
    /usr/bin/codesign --verify --strict "$bundle"
    [ "$(sha_of "$probe")" = "$probe_sha" ] || {
        echo 'Refusing: rcs-3d-suite probe binary hash mismatch.' >&2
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
            for candidate in $(/bin/ls -td "$home"/iggt-metal-3d-suite.* 2>/dev/null); do
                if [ -f "$candidate/started" ]; then
                    logs=$candidate
                    break
                fi
            done
            if [ -z "$logs" ]; then
                echo 'No interrupted Metal 3D suite capture directory was found.' >&2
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
        [ "$current" = "$stage1_sha" ] || [ "$current" = "$suite_cfg_sha" ] || {
            echo "Refusing: unexpected active EFI config hash $current." >&2
            exit 1
        }
        verify_artifacts
        atomic_install_config "$efi/config.rcs-3d-suite.plist" "$suite_cfg_sha" stage
        echo 'Isolated Metal RCS 3D 7-pass Stage 3 profile staged.'
        echo 'Reboot, then run: sudo ~/iggt-metal-3d-suite run   within 300 seconds.'
        echo 'Stage 1 EFI config will be restored automatically before any GPU submission.'
        exit 0
        ;;

    run)
        [ "$#" -eq 0 ] || usage
        live=$(/usr/sbin/ioreg -r -c IntelGtBringup -d 1 -l -w0)
        printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTBringupStage" = 3' || {
            echo 'Boot the isolated Metal RCS 3D Stage 3 profile before running this probe.' >&2
            exit 1
        }
        printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTRcsTriangleRequested" = Yes' || {
            echo 'Refusing: active Stage 3 boot does not have iggt-rcs-triangle=1.' >&2
            exit 1
        }
        printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTRcsRenderPassSupported" = Yes' || {
            echo 'Refusing: active Stage 3 kext does not advertise GTRcsRenderPassSupported.' >&2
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
            echo 'Run with sudo: sudo ~/iggt-metal-3d-suite run' >&2
            exit 1
        }
        verify_artifacts
        if [ -f "$efi/config.plist" ]; then
            current=$(sha_of "$efi/config.plist")
            if [ "$current" = "$suite_cfg_sha" ]; then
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
        logs=$(/usr/bin/mktemp -d "$home/iggt-metal-3d-suite.XXXXXX")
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
