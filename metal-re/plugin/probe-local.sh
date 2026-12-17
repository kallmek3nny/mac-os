#!/bin/sh
set -eu

root=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
programs=${IGGT_METAL_BUILD_DIR:-"$root/build"}
bundle="$programs/IntelGtMetalDevice.bundle"
if [ -e /Library/GPUBundles/IntelGtMetalDevice.bundle ] ||
   [ -L /Library/GPUBundles/IntelGtMetalDevice.bundle ]; then
    echo 'Move the previous IntelGt plugin out of /Library/GPUBundles before the isolated test.' >&2
    exit 1
fi

case ${1:-} in
    probe|compute) ;;
    *) exit 64 ;;
esac
command=$1
shift
exec /usr/bin/env -i PATH=/usr/bin:/bin IGGT_EXPERIMENTAL_METAL=1 \
    IGGT_PROBE_PLUGIN_NAME=IntelGtMetalDevice IGGT_PROBE_PLUGIN_CLASS=IntelGtMetalDevice \
    IGGT_PROBE_PLUGIN_BUNDLE="$bundle" DYLD_INSERT_LIBRARIES="$programs/trace.dylib" \
    "$programs/$command" "$@"
