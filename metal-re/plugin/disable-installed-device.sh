#!/bin/sh
set -eu

if [ "$(/usr/bin/id -u)" -ne 0 ]; then
    echo 'Run this command with sudo.' >&2
    exit 1
fi

bundle=IntelGtMetalDevice.bundle
path="/Library/GPUBundles/$bundle"
if [ ! -e "$path" ] && [ ! -L "$path" ]; then
    echo 'The IntelGt Metal prototype is already outside the system search path.'
    exit 0
fi
if [ -L "$path" ]; then
    printf 'Unexpected symlink at %s\n' "$path" >&2
    exit 1
fi
/usr/bin/codesign --verify --strict '-R=identifier "local.nv3050.IntelGtMetalDevice"' "$path"
backup=$(/usr/bin/mktemp -d /Library/.iggt-metal-disabled.XXXXXX)
/bin/mv "$path" "$backup/$bundle"
printf 'Saved the IntelGt Metal prototype at %s\n' "$backup/$bundle"
