#!/usr/bin/env python3
"""Bundle a library-validated AppKit client and its application-private renderer."""
from pathlib import Path
import plistlib
import shutil
import subprocess
import sys


def bundle(path, binary, identifier, service=False):
    contents = path / 'Contents'
    (contents / 'MacOS').mkdir(parents=True, exist_ok=True)
    info = dict(CFBundleIdentifier=identifier, CFBundleVersion='1', CFBundleInfoDictionaryVersion='6.0',
                CFBundleExecutable=binary.name, CFBundlePackageType='XPC!' if service else 'APPL')
    if service:
        info['XPCService'] = dict(ServiceType='Application')
    (contents / 'Info.plist').write_bytes(plistlib.dumps(info))
    shutil.copy2(binary, contents / 'MacOS' / binary.name)
    options = [] if service else ['--options', 'library']
    subprocess.run(['codesign', '--force', '--sign', '-', *options, path], check=True)


if __name__ == '__main__':
    client, renderer = map(Path, sys.argv[1:])
    app = client.with_suffix('.app')
    bundle(app / 'Contents/XPCServices/Compositor.xpc', renderer, 'local.nv3050.SurfaceApp.Compositor', True)
    bundle(app, client, 'local.nv3050.SurfaceApp')
    subprocess.run(['codesign', '--verify', '--deep', '--strict', app], check=True)
