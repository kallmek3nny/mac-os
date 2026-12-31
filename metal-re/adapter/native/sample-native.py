#!/usr/bin/env python3
"""Record a bounded, crash-readable time series of Tiger Lake driver counters."""
import argparse
import csv
import os
import plistlib
import subprocess
import time


COUNTERS = (
    'Submissions', 'Render3DPasses', 'ComputeShaders', 'DisplayPipePresented',
    'DisplayPipeFlips', 'DisplayPipeTxNotifies', 'DisplayPipeRejects', 'DisplayPipeLastPresentErr',
    'AllocFails', 'SubmitRejects', 'ExecFails', 'LastExecFailSite', 'LastExecFailDetail',
    'TotalSkippedDraws', 'ScaledTextures', 'ClippedLoads', 'ClippedTileLoads', 'AvoidedTileBytes',
    'RebasedDraws', 'PeakWalkers', 'PeakShaderBytes', 'PeakTranslationBytes', 'RecentMode',
    'RecentDraws', 'RecentWalkers', 'RecentStart', 'RecentEnd', 'LastPass', 'LastFence',
    'PoolMB', 'OpenClients', 'TextureUploadBytes', 'ExternalTextureBytes', 'TextureReuseBytes', 'ReusedSurfaceBytes',
    'TextureReadTicks', 'WritebackTicks', 'SubmitTicks', 'RenderTicks', 'ShaderCacheMisses',
    'TranslatorConnected',
    'PooledColors', 'RenderedSampleBytes', 'AttachmentLoadBytes', 'AttachmentStoreBytes', 'ConcurrentArenaUses',
    'ResidentPasses', 'ResidentLoadSaved', 'ResidentStoreSaved',
    'PaddedReadBytes', 'ResidentReasons',
    'ResidentClippedBytes', 'DisjointSamples', 'UncertainSamples', 'DispatchRejectIndex',
    'BackingCachedBytes', 'BackingCreated', 'BackingReused', 'BackingReusedBytes',
    'BackingUnmapErrors', 'BackingAllocationTicks',
    'BackingPrepared', 'BackingCompleted', 'BackingPrepareErrors', 'BackingCompleteErrors',
    'PairedPlaneReads', 'PairedPlaneBytes',
    'DisplayPipeTimed', 'DisplayPipeWaitTicks', 'DisplayPipeCopyTicks', 'DisplayPipeRunTicks',
    'DisplayPipePresentTicks', 'DisplayPipePresentFails',
    'MediaClientRefusals',
    'PairedPlaneTrials', 'PairedPlaneMapped', 'PairedPlaneFallbacks',
    'PairedPlaneMapTicks', 'PairedPlaneDescriptorTicks', 'PairedPlaneMapActive',
)


def sample():
    raw = subprocess.check_output(
        ['ioreg', '-ar', '-c', 'IntelGtNativeTest', '-d', '1'], timeout=4)
    records = plistlib.loads(raw)
    if len(records) != 1 or 'NativeSubmissions' not in records[0]:
        raise RuntimeError('Expected one active IntelGtNativeTest service')
    # Keep only scalar counters. Do not save raw registry data, command bytes,
    # application names, surface IDs or pixels. Missing values stay blank.
    values = [records[0].get('Native' + name) for name in COUNTERS]
    return [int(value) if isinstance(value, int) else None for value in values]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', help='new CSV file')
    parser.add_argument('--seconds', type=int, default=600)
    args = parser.parse_args()
    if not 1 <= args.seconds <= 3600:
        parser.error('choose a duration from 1 to 3600 seconds')
    start = time.monotonic()
    with open(args.output, 'x', encoding='ascii', newline='') as output:
        writer = csv.writer(output)
        writer.writerow(('epoch', 'elapsed', *COUNTERS))
        for i in range(args.seconds):
            elapsed = time.monotonic()-start
            if elapsed >= args.seconds:
                break
            values = sample()
            writer.writerow((round(time.time(), 3), round(elapsed, 3), *values))
            output.flush()
            os.fsync(output.fileno())
            if i % 60 == 0 or i + 1 == args.seconds:
                print(f'{elapsed:.1f}s:', dict(zip(COUNTERS[:4], values[:4])), flush=True)
            if i + 1 < args.seconds:
                time.sleep(max(0, start + i + 1 - time.monotonic()))


if __name__ == '__main__':
    main()
