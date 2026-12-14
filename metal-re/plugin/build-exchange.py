#!/usr/bin/env python3
"""Bundle a Metal producer and its per-application NSXPC consumer for the live test."""
from pathlib import Path
import plistlib
import shutil
import subprocess
import sys


def bundle(path, identifier, binary, service=False):
    info = dict(CFBundleIdentifier=identifier, CFBundleVersion='1', CFBundleInfoDictionaryVersion='6.0',
                CFBundleExecutable='exchange', CFBundlePackageType='XPC!' if service else 'APPL')
    if service:
        info['XPCService'] = dict(ServiceType='Application')
    contents = path / 'Contents'
    (contents / 'MacOS').mkdir(parents=True, exist_ok=True)
    (contents / 'Info.plist').write_bytes(plistlib.dumps(info))
    shutil.copyfile(binary, contents / 'MacOS/exchange')
    (contents / 'MacOS/exchange').chmod(0o755)
    subprocess.run(['codesign', '--force', '--sign', '-', path], check=True)


if __name__ == '__main__':
    binary = Path(sys.argv[1])
    app = binary.with_suffix('.app')
    bundle(app / 'Contents/XPCServices/Consumer.xpc', 'local.nv3050.Exchange.Consumer', binary, True)
    bundle(app, 'local.nv3050.Exchange', binary)
    subprocess.run(['codesign', '--verify', '--deep', '--strict', app], check=True)
