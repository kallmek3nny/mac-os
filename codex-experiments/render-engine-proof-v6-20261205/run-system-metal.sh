#!/bin/sh
# SPDX-License-Identifier: MIT
# Safe Stage 1 <-> System-Wide Multi-Client Full Metal controller for Tiger Lake macOS Tahoe.
set -eu

efi=/Volumes/OPENCORE/EFI/OC
kdir=/Users/kenny/rcs-experiments/intel-rcs3d-render-kext-20261209
work=/Users/kenny/rcs-experiments/intel-metal-3d-suite-20261209
kext_src="$kdir/phase0-kext/build/IntelGtAccelFullMetal.kext"
bundle="$work/plugin/build/IntelGtMetalDevice.bundle"
syssuite="$work/plugin/build/system-metal-suite"
winapp="$work/plugin/build/metal-window-app"
airprobe="$work/plugin/build/probe-metallib-air"
airlib="$work/plugin/build/test_air_compute.metallib"
qcprobe="$work/plugin/build/probe-quartzcore-metal"
sys_bundle=/Library/GPUBundles/IntelGtMetalDevice.bundle

stage1_sha=b3693df788ed65c5e2c93dc19ec7f0ce7fe45305ffa3ae2bb5f189ac67071059
sys_cfg_sha=b85fb3d6e7cfa502caa620ce5abfe838aec673c6d1a690daa59e797526b2ae3c
kext_sha=bb11a99010f761a9180aceac6a8a48ae8754ea9ffe01726ef52dcceb58d91006
bundle_sha=1ea67aacf1e107661360c8032ac40aae6ed69504b64f8ad44ee59031aa037bb0
syssuite_sha=e90676489ee6a60ec411f3e6fea8e4451001c6dccbf7bc91bd57fb527d53a85c
winapp_sha=e8e27fb2e80ae449dae392ba7448d8e43581d2fd3b1bf959e7cfd4c1f46c137e

usage() {
    cat >&2 <<'EOF'
Usage:
  sudo ~/iggt-system-metal install-v3 # Install v3 kext + v3 .metallib/AIR bundle & stage persistent Metal boot!
  ~/iggt-system-metal stage           # Arm Stage 4 System-Wide Multi-Client Full Metal config.plist
  ~/iggt-system-metal test-local      # Non-root UID 501 test: 2-proc 1080p + CAMetalLayer + NSWindow app
  ~/iggt-system-metal test-air        # Non-root UID 501 test: .metallib LLVM AIR -> Tiger Lake 12p1 silicon!
  sudo ~/iggt-system-metal enable-system  # Install /Library/GPUBundles/IntelGtMetalDevice.bundle & test MTLCreateSystemDefaultDevice()!
  ~/iggt-system-metal window          # Launch interactive draggable macOS NSWindow CAMetalLayer 3D app
  sudo ~/iggt-system-metal disable-system # Remove /Library/GPUBundles bundle & restore Stage 1 config.plist
  ~/iggt-system-metal restore         # Restore Stage 1 config.plist immediately
EOF
    exit 64
}

sha_of() {
    /usr/bin/shasum -a 256 "$1" | /usr/bin/awk '{print $1}'
}

ensure_efi() {
    if [ ! -d "$efi" ]; then
        if ! /usr/sbin/diskutil mount OPENCORE >/dev/null 2>&1; then
            if [ "$(/usr/bin/id -u)" -eq 0 ]; then
                /sbin/fsck_msdos -y /dev/disk0s7 >/dev/null 2>&1 || true
                /usr/sbin/diskutil mount disk0s7 >/dev/null 2>&1 || true
            fi
        fi
    fi
    [ -d "$efi" ] || { echo "Refusing: $efi is not mounted." >&2; exit 1; }
}

atomic_install_config() {
    src=$1
    expected=$2
    tag=$3
    [ "$(sha_of "$src")" = "$expected" ] || {
        echo "Refusing: source profile $src does not match expected SHA-256." >&2
        exit 1
    }
    pending=$(/usr/bin/mktemp "$efi/config.sysmetal-$tag.XXXXXX")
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
    ensure_efi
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
    [ "$(sha_of "$syssuite")" = "$syssuite_sha" ] || {
        echo 'Refusing: system-metal-suite binary hash mismatch.' >&2
        exit 1
    }
    [ "$(sha_of "$winapp")" = "$winapp_sha" ] || {
        echo 'Refusing: metal-window-app binary hash mismatch.' >&2
        exit 1
    }
}

check_multi_live() {
    live=$(/usr/sbin/ioreg -r -c IntelGtBringup -d 1 -l -w0)
    printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTBringupStage" = 4' || {
        echo 'Boot the System-Wide Full Metal profile first (~/iggt-system-metal stage && sudo reboot).' >&2
        exit 1
    }
    printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTRcsFullMetalMultiClient" = Yes' || {
        echo 'Refusing: active kext does not advertise GTRcsFullMetalMultiClient.' >&2
        exit 1
    }
    printf '%s\n' "$live" | /usr/bin/grep -Fq '"GTRcsFullMetalSupported" = Yes' || {
        echo 'Refusing: active kext does not advertise GTRcsFullMetalSupported.' >&2
        exit 1
    }
}

[ "$#" -ge 1 ] || usage
cmd=$1
shift

case "$cmd" in
    restore)
        atomic_install_config "$efi/config.before-whateverxe.plist" "$stage1_sha" restore
        echo "Stage 1 EFI config restored ($stage1_sha)."
        if [ -e "$sys_bundle" ] || [ -L "$sys_bundle" ]; then
            echo "Note: $sys_bundle is still present; run 'sudo ~/iggt-system-metal disable-system' to remove it."
        fi
        exit 0
        ;;

    disable-system)
        [ "$(/usr/bin/id -u)" -eq 0 ] || { echo 'Run with sudo: sudo ~/iggt-system-metal disable-system' >&2; exit 1; }
        /bin/rm -rf "$sys_bundle"
        atomic_install_config "$efi/config.before-whateverxe.plist" "$stage1_sha" restore
        echo "Removed $sys_bundle and restored Stage 1 EFI config ($stage1_sha)."
        exit 0
        ;;

    install-v3)
        [ "$(/usr/bin/id -u)" -eq 0 ] || { echo 'Run with sudo: sudo ~/iggt-system-metal install-v3' >&2; exit 1; }
        ensure_efi
        [ "$(sha_of "$kext_src/Contents/MacOS/IntelGtAccel")" = "$kext_sha" ] || {
            echo 'Refusing: built v3 IntelGtAccelFullMetal.kext hash mismatch.' >&2; exit 1;
        }
        [ "$(sha_of "$bundle/Contents/MacOS/IntelGtMetalDevice")" = "$bundle_sha" ] || {
            echo 'Refusing: built v3 IntelGtMetalDevice.bundle hash mismatch.' >&2; exit 1;
        }
        /bin/rm -rf "$efi/Kexts/IntelGtAccelFullMetal.kext"
        /bin/cp -R "$kext_src" "$efi/Kexts/IntelGtAccelFullMetal.kext"
        /bin/rm -rf "$sys_bundle"
        /bin/cp -R "$bundle" "$sys_bundle"
        /usr/sbin/chown -R root:wheel "$sys_bundle"
        /bin/chmod -R a+rX "$sys_bundle"
        /usr/bin/codesign --verify --deep --strict "$sys_bundle"
        verify_artifacts
        atomic_install_config "$efi/config.system-metal.plist" "$sys_cfg_sha" stage
        echo "Installed persistent v3 kext ($kext_sha) + crash-proof v3 .metallib/AIR bundle ($bundle_sha) and staged boot!"
        echo "Run 'sudo reboot' now."
        exit 0
        ;;

    test-air)
        check_multi_live
        verify_artifacts
        echo "=== Non-root UID $(/usr/bin/id -u) .metallib LLVM AIR -> Tiger Lake 12p1 Silicon Test ==="
        "$airprobe" "$airlib"
        exit 0
        ;;

    test-qc)
        check_multi_live
        verify_artifacts
        echo "=== Non-root UID $(/usr/bin/id -u) Apple QuartzCore CARenderer Live Silicon Test ==="
        "$qcprobe"
        exit 0
        ;;

    glass)
        [ "$(/usr/bin/id -u)" -eq 0 ] || { echo 'Run with sudo: sudo ~/iggt-system-metal glass' >&2; exit 1; }
        check_multi_live
        verify_artifacts
        if [ -f "$efi/config.plist" ] && [ "$(sha_of "$efi/config.plist")" = "$sys_cfg_sha" ]; then
            atomic_install_config "$efi/config.before-whateverxe.plist" "$stage1_sha" restore
            echo "Safety: Restored Stage 1 EFI config ($stage1_sha)."
        fi
        /bin/rm -rf "$sys_bundle"
        /bin/cp -R "$bundle" "$sys_bundle"
        /usr/sbin/chown -R root:wheel "$sys_bundle"
        /bin/chmod -R a+rX "$sys_bundle"
        /usr/bin/codesign --verify --deep --strict "$sys_bundle"
        bridge_kext=/private/var/tmp/iggt-metal-install.qcl8P5/IntelGtAcceleratorBridge.kext
        if ! /usr/sbin/ioreg -r -c IntelGtAcceleratorBridge -d 1 | /usr/bin/grep -Fq 'IntelGtAcceleratorBridge'; then
            [ -d "$bridge_kext" ] && /usr/bin/kmutil load -p "$bridge_kext" && /bin/sleep 1
        fi
        user=${SUDO_USER:-kenny}
        /usr/bin/su - "$user" -c "\"$qcprobe\""
        /usr/bin/su - "$user" -c "\"$work/plugin/build/macbook-glass-demo\" --frames 180"
        exit 0
        ;;

    stage)
        [ "$#" -eq 0 ] || usage
        current=$(sha_of "$efi/config.plist")
        [ "$current" = "$stage1_sha" ] || [ "$current" = "$sys_cfg_sha" ] || {
            echo "Refusing: unexpected active EFI config hash $current." >&2
            exit 1
        }
        verify_artifacts
        atomic_install_config "$efi/config.system-metal.plist" "$sys_cfg_sha" stage
        echo 'System-Wide Multi-Client Full Metal profile staged.'
        echo 'Reboot, then run:'
        echo '  1. ~/iggt-system-metal test-local        (non-root 1080p + 2-proc + CAMetalLayer + NSWindow)'
        echo '  2. sudo ~/iggt-system-metal enable-system (installs /Library/GPUBundles & tests MTLCreateSystemDefaultDevice())'
        exit 0
        ;;

    test-local)
        check_multi_live
        verify_artifacts
        echo "=== Step 1: Non-root UID $(/usr/bin/id -u) System-Metal Suite (2-proc 1080p + CAMetalLayer + Frameworks) ==="
        "$syssuite" "$bundle"
        echo "=== Step 2: Native macOS NSWindow + CAMetalLayer 3D App (120 frames automated check) ==="
        "$winapp" "$bundle" --frames 120
        exit 0
        ;;

    window)
        check_multi_live
        verify_artifacts
        exec "$winapp" "$bundle" "$@"
        ;;

    enable-system)
        [ "$(/usr/bin/id -u)" -eq 0 ] || { echo 'Run with sudo: sudo ~/iggt-system-metal enable-system' >&2; exit 1; }
        check_multi_live
        verify_artifacts
        # Restore Stage 1 EFI config first so any unexpected reboot always returns cleanly to Stage 1!
        if [ -f "$efi/config.plist" ] && [ "$(sha_of "$efi/config.plist")" = "$sys_cfg_sha" ]; then
            atomic_install_config "$efi/config.before-whateverxe.plist" "$stage1_sha" restore
            echo "Safety: Restored Stage 1 EFI config ($stage1_sha) before system-wide bundle install."
        fi
        /bin/rm -rf "$sys_bundle"
        /bin/cp -R "$bundle" "$sys_bundle"
        /usr/sbin/chown -R root:wheel "$sys_bundle"
        /bin/chmod -R a+rX "$sys_bundle"
        /usr/bin/codesign --verify --deep --strict "$sys_bundle"
        echo "Installed root-owned signed bundle at $sys_bundle!"
        bridge_kext=/private/var/tmp/iggt-metal-install.qcl8P5/IntelGtAcceleratorBridge.kext
        if ! /usr/sbin/ioreg -r -c IntelGtAcceleratorBridge -d 1 | /usr/bin/grep -Fq 'IntelGtAcceleratorBridge'; then
            if [ -d "$bridge_kext" ]; then
                echo "Loading approved IntelGtAcceleratorBridge.kext..."
                /usr/bin/kmutil load -p "$bridge_kext"
                /bin/sleep 1
            fi
        fi
        /usr/sbin/ioreg -r -c IntelGtAcceleratorBridge -d 1 -l -w0 | /usr/bin/grep -E 'IntelGtAcceleratorBridge|MetalPluginName|MetalPluginClassName|IntelGtBridgeABI' || true

        user=${SUDO_USER:-kenny}
        echo "=== Verifying REAL system-wide MTLCreateSystemDefaultDevice() / MTLCopyAllDevices() as ordinary user $user ==="
        /usr/bin/su - "$user" -c "\"$syssuite\""
        echo "=== Launching native macOS NSWindow + CAMetalLayer via MTLCreateSystemDefaultDevice() as $user ==="
        /usr/bin/su - "$user" -c "\"$winapp\" --frames 180"
        echo "SYSTEM-WIDE FULL METAL LIVE! To keep enabled across reboots, run '~/iggt-system-metal stage'; to disable anytime, run 'sudo ~/iggt-system-metal disable-system'."
        exit 0
        ;;

    *)
        usage
        ;;
esac
