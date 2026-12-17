#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Link the isolated test personality with the exact Tahoe Stage 4 backend."""
import hashlib
import mmap
from pathlib import Path
import plistlib
import runpy
import subprocess
import sys
import tempfile


BASE = 'fa65ae7a55ea486138a54d57cefa9a586bfa22d3956e1170c4214922ce9dcc64'
BASE_INFO = '9dcba0aa62cb11ac5da79393bce1287316239001598812e23562158d61e06473'
SOURCE = 'af3098e985e604da5165e4adfe7649be22c3661359b7ad54d443d6dfe115ee36'
BOOT = '/System/Library/KernelCollections/BootKernelExtensions.kc'
OBJECTS = ('IntelGtBringup', 'IntelGtBringupSurface', 'IntelGtPersistentSurfaces', 'IntelGtFill',
           'IntelGtBlitUserClient', 'IntelGtScanout', 'IntelGtPresent', 'gt/IntelGtAccel_info')


def check(condition, message):
    if not condition:
        raise SystemExit(message)


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def imports(binary, symbols):
    needed = set(subprocess.check_output(['nm', '-ju', binary], text=True).splitlines())
    check(needed, 'Empty import table')
    kc = runpy.run_path(str(symbols))
    names = ('com.apple.kernel', 'com.apple.iokit.IOPCIFamily', 'com.apple.iokit.IOSurface')
    with open(BOOT, 'rb') as f, mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ) as buf:
        _, records = kc['load_images'](buf)
        for name in names:
            record, = (r for r in records if r['id'] == name)
            check(not record['error'], record['error'])
            exports = {s['name'] for s in kc['read_symbols'](buf, record, [], False, False)
                       if s['external'] and s['type'] in ('SECT', 'ABS')}
            print(name, len(needed & exports), 'matching external definitions')
            needed -= exports
    check(not needed, 'Unresolved imports: ' + ', '.join(sorted(needed)))


def build(gt, checker, symbols):
    check(subprocess.check_output(['sw_vers', '-buildVersion'], text=True).strip() == '25G342',
          'This candidate requires the measured Tahoe 25G342 build')
    sources = sorted(p for p in gt.glob('Intel*') if p.is_file() and p.suffix in ('.hpp', '.cpp', '.inc', '.h', '.plist'))
    fingerprint = hashlib.sha256(b''.join(p.name.encode() + p.read_bytes().replace(b'\r\n', b'\n') for p in sources))
    check(fingerprint.hexdigest() == SOURCE, 'Use the generated 20261209 Stage 4 source directory as GT_DIR')
    out = Path(tempfile.mkdtemp(dir='build', prefix='candidate.')).resolve()
    with (out / 'gt.log').open('xb') as log:
        result = subprocess.run(['make', '-s', '-C', gt, 'BUILD_DIR=' + str(out), 'gt-kext'],
                                stdout=log, stderr=subprocess.STDOUT)
    check(not result.returncode, f'Stage 4 build failed, see {out}/gt.log')
    base = out / 'IntelGtAccel.kext/Contents'
    check(digest(base / 'MacOS/IntelGtAccel') == BASE and digest(base / 'Info.plist') == BASE_INFO,
          'Unmodified Stage 4 build differs from the measured unsigned baseline')
    bundle = out / 'IntelGtAccelNativeTest.kext'
    binary = bundle / 'Contents/MacOS/IntelGtAccel'
    binary.parent.mkdir(parents=True)
    info = plistlib.loads((base / 'Info.plist').read_bytes())
    extra = plistlib.loads(Path('Info.plist').read_bytes())
    check(extra['CFBundleIdentifier'] == info['CFBundleIdentifier'] and extra['IOClass'] == 'IntelGtNativeTest'
          and extra['IOMatchCategory'] == 'IntelGtNativeTest' and extra['IOProviderClass'] == 'IntelGtBringup',
          'Unexpected native personality')
    info['IOKitPersonalities']['IntelGtNativeTest'] = extra
    info.setdefault('OSBundleLibraries', {})['com.apple.iokit.IOSurface'] = '1.0'
    plist = bundle / 'Contents/Info.plist'
    plist.write_bytes(plistlib.dumps(info))
    sdk = subprocess.check_output(['xcrun', '--sdk', 'macosx', '--show-sdk-path'], text=True).strip()
    subprocess.run(['xcrun', 'clang++', '-arch', 'x86_64', '-isysroot', sdk, '-nostdlib', '-Xlinker', '-kext',
                    '-lkmod', '-lcc_kext', '-o', binary, *[out / (name + '.o') for name in OBJECTS],
                    'build/IntelGtNativeTest.o'], check=True)
    subprocess.run(['plutil', '-lint', plist], check=True)
    subprocess.run(['codesign', '--sign', '-', bundle], check=True)
    subprocess.run(['codesign', '--verify', '--strict', bundle], check=True)
    subprocess.run([sys.executable, checker, bundle, '--opencore'], check=True)
    imports(binary, symbols)
    subprocess.run(['dwarfdump', '--uuid', binary], check=True)
    print('Verified candidate', bundle, 'executable', digest(binary), 'plist', digest(plist), flush=True)


if __name__ == '__main__':
    build(*map(Path, sys.argv[1:]))
