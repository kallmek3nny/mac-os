#!/usr/bin/env python3
"""Build a separate OpenCore profile for the two passive GA107 observers."""
import argparse
import hashlib
from pathlib import Path
import plistlib
import subprocess
import tempfile


APPLE = '7C436110-AB2A-4BBB-A880-FE41995C9F82'
CAPTURE_ARGS = ('nvvbios-capture=1', 'nvvbios-capture-prom=1', 'nvvbios-boot-facts=1')
OBSERVERS = ('NVGa107Probe', 'NVVbiosCapture')


def profile(base):
    config = plistlib.loads(base)
    nvram = config['NVRAM']
    apple = nvram['Add'][APPLE]
    args = apple['boot-args'].split()
    if 'boot-args' not in nvram['Delete'][APPLE]:
        raise ValueError('The existing NVRAM policy would retain the prior boot arguments')
    if args.count('-wegnoegpu') != 1 or any(a.startswith('nvvbios-') for a in args):
        raise ValueError('Expected one -wegnoegpu and no existing capture arguments')
    entries = config['Kernel']['Add']
    names = {name.lower() + '.kext' for name in OBSERVERS}
    for entry in entries:
        bundle = entry['BundlePath'].split('/')[0].lower()
        if bundle in names or (entry['Enabled'] and bundle == 'nv3050probe.kext'):
            raise ValueError('Conflicting NVIDIA observer in Kernel/Add')
    args.remove('-wegnoegpu')
    apple['boot-args'] = ' '.join([*args, *CAPTURE_ARGS])
    for name in OBSERVERS:
        entries.append(dict(Arch='x86_64', BundlePath=name + '.kext',
                            Comment='GA107 passive diagnostics', Enabled=True,
                            ExecutablePath='Contents/MacOS/' + name,
                            MinKernel='25.0.0', MaxKernel='25.99.99',
                            PlistPath='Contents/Info.plist'))
    return plistlib.dumps(config, sort_keys=False)


def generate(source, destination, expected_hash, validator):
    base = source.read_bytes()
    if hashlib.sha256(base).hexdigest() != expected_hash.lower():
        raise ValueError('Source config differs from the selected EFI readback')
    data = profile(base)
    with tempfile.TemporaryDirectory() as tmp:
        staged = Path(tmp) / 'config.plist'
        staged.write_bytes(data)
        subprocess.run([str(validator), str(staged)], check=True)
    with destination.open('xb') as output:
        output.write(data)
    print(f'{hashlib.sha256(data).hexdigest()}  {destination}')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('destination', type=Path)
    parser.add_argument('--base-sha256', required=True)
    parser.add_argument('--ocvalidate', required=True, type=Path)
    args = parser.parse_args()
    try:
        generate(args.source, args.destination, args.base_sha256, args.ocvalidate)
    except (OSError, KeyError, ValueError, plistlib.InvalidFileException,
            subprocess.CalledProcessError) as exc:
        parser.exit(1, f'Profile creation failed: {exc}\n')


if __name__ == '__main__':
    main()
