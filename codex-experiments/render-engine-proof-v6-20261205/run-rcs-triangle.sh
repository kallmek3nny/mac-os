#!/bin/sh
# SPDX-License-Identifier: MIT
# Safe Stage 1 <-> Stage 3 isolated RCS triangle proof wrapper with crash capture.
set -eu

efi=/Volumes/OPENCORE/EFI/OC
work=/Users/kenny/rcs-experiments/intel-rcs3d-candidate-20261209
bin="$work/iggt-rcs-triangle"
collector=/Users/kenny/iggt-metal-triangle-capture-validation/plugin/capture-crash.sh

stage1_sha=b3693df788ed65c5e2c93dc19ec7f0ce7fe45305ffa3ae2bb5f189ac67071059
tri_cfg_sha=7f1009c62c7339272cb169c5683b81fd398954d4c069ae875e1046ee826b33c9
kext_sha=6661ee7055ec36419ef40b2585fb113e839235eb9508ce45aa9a5c29823c216e
client_sha=0645beeecce82d804aabb3faecc66c09445f30bc69a7d35948dfeffc973cadfe

usage() {
    cat >&2 <<'EOF'
Usage:
  ~/iggt-rcs-triangle stage          # From Stage 1: arm config.plist for one isolated RCS triangle boot
  ~/iggt-rcs-triangle restore        # Restore Stage 1 config.plist immediately
  sudo ~/iggt-rcs-triangle setup     # In Stage 3: restore Stage 1 config, then run setup-only RCS 3D batch
  sudo ~/iggt-rcs-triangle draw      # In Stage 3: restore Stage 1 config, then run setup + GPU triangle draw
  ~/iggt-rcs-triangle recover [dir]  # Collect reports/logs from an interrupted capture directory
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
    pending=$(/usr/bin/mktemp "$efi/config.rcs-triangle-$tag.XXXXXX")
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
            for candidate in $(/bin/ls -td "$home"/iggt-rcs-triangle.* 2>/dev/null); do
                if [ -f "$candidate/started" ]; then
                    logs=$candidate
                    break
                fi
            done
            if [ -z "$logs" ]; then
                echo 'No interrupted RCS triangle capture directory was found.' >&2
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
        printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTBringupStage" = 1' || {
            echo 'Refusing: stage must be run from a verified Stage 1 boot.' >&2
            exit 1
        }
        printf '%s\n' "$live" | /usr/bin/grep -Fq 'class IntelGtAcceleratorBridge' && {
            echo 'Refusing: disable IntelGtAcceleratorBridge before staging.' >&2
            exit 1
        }
        [ ! -e /Library/GPUBundles/IntelGtMetalDevice.bundle ] &&
            [ ! -L /Library/GPUBundles/IntelGtMetalDevice.bundle ] || {
                echo 'Refusing: remove system-wide IntelGtMetalDevice.bundle before staging.' >&2
                exit 1
            }
        current=$(sha_of "$efi/config.plist")
        [ "$current" = "$stage1_sha" ] || [ "$current" = "$tri_cfg_sha" ] || {
            echo "Refusing: unexpected active EFI config hash $current." >&2
            exit 1
        }
        [ "$(sha_of "$efi/config.before-whateverxe.plist")" = "$stage1_sha" ] || {
            echo 'Refusing: saved Stage 1 config hash mismatch.' >&2
            exit 1
        }
        [ "$(sha_of "$efi/Kexts/IntelGtAccelRcsTriangle.kext/Contents/MacOS/IntelGtAccel")" = "$kext_sha" ] || {
            echo 'Refusing: IntelGtAccelRcsTriangle.kext binary hash mismatch.' >&2
            exit 1
        }
        [ "$(sha_of "$bin")" = "$client_sha" ] || {
            echo 'Refusing: iggt-rcs-triangle client binary hash mismatch.' >&2
            exit 1
        }
        atomic_install_config "$efi/config.rcs-triangle.plist" "$tri_cfg_sha" stage
        echo 'Isolated RCS triangle Stage 3 profile staged.'
        echo 'Reboot, then run: sudo ~/iggt-rcs-triangle setup   (or draw) within 300 seconds.'
        echo 'Stage 1 EFI config will be restored automatically before any GPU submission.'
        exit 0
        ;;

    setup|draw)
        [ "$#" -eq 0 ] || usage
        live=$(/usr/sbin/ioreg -r -c IntelGtBringup -d 1 -l -w0)
        printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTBringupStage" = 3' || {
            echo 'Boot the isolated RCS triangle Stage 3 profile before running this probe.' >&2
            exit 1
        }
        printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTRcsTriangleRequested" = Yes' || {
            echo 'Refusing: active Stage 3 boot does not have iggt-rcs-triangle=1.' >&2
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
        [ ! -e /Library/GPUBundles/IntelGtMetalDevice.bundle ] &&
            [ ! -L /Library/GPUBundles/IntelGtMetalDevice.bundle ] || {
                echo 'Refusing: system-wide IntelGtMetalDevice.bundle is present.' >&2
                exit 1
            }
        [ "$(/usr/bin/id -u)" -eq 0 ] || {
            echo "Run with sudo: sudo ~/iggt-rcs-triangle $cmd" >&2
            exit 1
        }
        [ "$(sha_of "$bin")" = "$client_sha" ] || {
            echo 'Refusing: iggt-rcs-triangle client binary hash mismatch.' >&2
            exit 1
        }
        # Restore verified Stage 1 EFI config BEFORE touching the GPU.
        if [ -f "$efi/config.plist" ]; then
            current=$(sha_of "$efi/config.plist")
            if [ "$current" = "$tri_cfg_sha" ]; then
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
        logs=$(/usr/bin/mktemp -d "$home/iggt-rcs-triangle.XXXXXX")
        /usr/bin/chgrp admin "$logs" 2>/dev/null || :
        /bin/chmod 2770 "$logs"
        status=0
        /bin/sh "$collector" run "$logs" "$bin" "$cmd" || status=$?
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
