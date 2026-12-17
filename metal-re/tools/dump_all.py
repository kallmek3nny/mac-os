#!/usr/bin/env python3
'''Dump the ObjC ABI of the whole Metal / GPU-driver stack in one run.

Writes, per image, a JSON dump and a rendered Markdown page under
metal-re/abi/objc/, plus abi/objc/SUMMARY.md with the decode statistics for
every image so a low decode rate is visible instead of buried.

An image whose ObjC metadata fails to parse is reported as such and the run
continues: this is a survey of a stack, not a single measurement.
'''

import json
import sys
import time
import traceback
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import dyldcache as dc  # noqa: E402
import objc_dump as od  # noqa: E402

CACHE_DIR = Path('D:/metalre-scratch/dyld/System/Library/dyld')
OUT = HERE.parent / 'abi' / 'objc'

TARGETS = [
    ('Metal', '/System/Library/Frameworks/Metal.framework/Versions/A/Metal'),
    ('MetalTools', '/System/Library/PrivateFrameworks/MetalTools.framework/Versions/A/MetalTools'),
    ('MetalSerializer', '/System/Library/PrivateFrameworks/MetalSerializer.framework/Versions/A/MetalSerializer'),
    ('MetalFX', '/System/Library/Frameworks/MetalFX.framework/Versions/A/MetalFX'),
    ('MTLCompiler', '/System/Library/PrivateFrameworks/MTLCompiler.framework/Versions/32024/MTLCompiler'),
    ('MTLCompilerHelper', '/System/Library/PrivateFrameworks/MTLCompiler.framework/Versions/32024/Libraries/libMTLCompilerHelper.dylib'),
    ('MTLSimImplementation', '/System/Library/PrivateFrameworks/MTLSimImplementation.framework/Versions/A/MTLSimImplementation'),
    ('IOAccelerator', '/System/Library/PrivateFrameworks/IOAccelerator.framework/Versions/A/IOAccelerator'),
    ('IOGPU', '/System/Library/PrivateFrameworks/IOGPU.framework/Versions/A/IOGPU'),
    ('AGXCompilerCore', '/System/Library/PrivateFrameworks/AGXCompilerCore.framework/Versions/A/AGXCompilerCore'),
    ('IntelICLMTLDriver', '/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/MacOS/AppleIntelICLGraphicsMTLDriver'),
    ('IntelKBLMTLDriver', '/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/MacOS/AppleIntelKBLGraphicsMTLDriver'),
    ('AMDMTLBronzeDriver', '/System/Library/Extensions/AMDMTLBronzeDriver.bundle/Contents/MacOS/AMDMTLBronzeDriver'),
    ('AMDRadeonX6000MTLDriver', '/System/Library/Extensions/AMDRadeonX6000MTLDriver.bundle/Contents/MacOS/AMDRadeonX6000MTLDriver'),
    ('GPUCompiler', '/System/Library/PrivateFrameworks/GPUCompiler.framework/Versions/32023/Libraries/libGPUCompiler.dylib'),
    ('libairutility', '/System/Library/PrivateFrameworks/GPUCompiler.framework/Versions/A/Libraries/libairutility.dylib'),
    ('GPUInfo', '/System/Library/PrivateFrameworks/GPUInfo.framework/Versions/A/GPUInfo'),
    ('GPUWrangler', '/System/Library/PrivateFrameworks/GPUWrangler.framework/Versions/A/GPUWrangler'),
]


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    cache = dc.CacheSet(CACHE_DIR)
    print(f'cache     : {cache.stem}, {len(cache.images())} images', flush=True)
    print(f'pointers  : {cache.scheme()!r}', flush=True)
    print(f'selector base: 0x{cache.relative_selector_base() or 0:x}', flush=True)
    rows = []
    for name, path in TARGETS:
        started = time.time()
        try:
            image = cache.image(path)
        except dc.CacheError as exc:
            print(f'{name:22s} MISSING  ({exc})', flush=True)
            rows.append(dict(name=name, path=path, status='missing', detail=str(exc)))
            continue
        try:
            dumper = od.ObjCDumper(image)
            classes = dumper.all_classes()
            protocols = dumper.all_protocols()
            categories = dumper.all_categories()
        except Exception as exc:  # noqa: BLE001 -- keep going, record it
            print(f'{name:22s} FAILED {exc.__class__.__name__}: {exc}', flush=True)
            rows.append(dict(name=name, path=image.path, status='failed',
                             detail=f'{exc.__class__.__name__}: {exc}',
                             traceback=traceback.format_exc(limit=4)))
            continue
        payload = dict(image=image.path, base=image.base, scheme=repr(dumper.scheme),
                       stats=dumper.stats, classes=classes, protocols=protocols,
                       categories=categories)
        (OUT / f'{name}.json').write_text(json.dumps(payload, indent=1))
        rendered = od.render(classes, protocols, categories, image, dumper.stats, dumper.scheme)
        (OUT / f'{name}.md').write_text(rendered)
        rows.append(dict(name=name, path=image.path, status='ok', base=image.base,
                         stats=dumper.stats, seconds=round(time.time() - started, 1)))
        print(f'{name:22s} ok  classes={dumper.stats["classes"]:4d} '
              f'methods={dumper.stats["methods"]:6d} (fail {dumper.stats["method_fail"]}) '
              f'ivars={dumper.stats["ivars"]:5d} protocols={dumper.stats["protocols"]:3d} '
              f'{time.time() - started:.1f}s', flush=True)
    (OUT / 'SUMMARY.json').write_text(json.dumps(rows, indent=1))
    lines = ['# ObjC ABI dump: decode statistics', '',
             f'Cache: `{cache.stem}`, build 24G830 (macOS 15.7.9).',
             f'Rebase pointer scheme: `{cache.scheme()!r}`.',
             f'Shared selector-string base: `0x{cache.relative_selector_base() or 0:x}`.', '',
             '| image | classes | methods | method failures | ivars | protocols | properties | categories |',
             '|---|---:|---:|---:|---:|---:|---:|---:|']
    for row in rows:
        if row['status'] != 'ok':
            lines.append(f'| {row["name"]} | - | - | - | - | - | - | {row["status"]} |')
            continue
        s = row['stats']
        lines.append(f'| [{row["name"]}]({row["name"]}.md) | {s["classes"]} | {s["methods"]} | '
                     f'{s["method_fail"]} | {s["ivars"]} | {s["protocols"]} | '
                     f'{s["properties"]} | {s["categories"]} |')
    (OUT / 'SUMMARY.md').write_text('\n'.join(lines) + '\n')
    print(f'\nwrote {OUT}')


if __name__ == '__main__':
    main()
