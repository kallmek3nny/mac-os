#!/usr/bin/python3
"""Prepare, select or restore the Tahoe 25G342 Intel panel trial on the Stage 4 laptop."""
import argparse
import datetime
import os
from pathlib import Path
import plistlib
import re
import runpy
import subprocess
import tempfile


HERE = Path(__file__).resolve().parent
LINK_DIR = HERE.parent / 'display-link'
boot = runpy.run_path(str(LINK_DIR / 'display-boot.py'))
check, verified, create = boot['check'], boot['verified'], boot['create']
BASE = boot['CONNECT_PROFILE']
TRIAL = 'config.panel-trial.plist'
LINK = 'IntelGtDisplayLinkPanel.kext'
LINK_SHA = 'edf911532240b9b61b12b87682ff69b82d31902bd81dec7bd2ec9101e7e329a1'
TRIAL_SHA = '50c9a39e8e3ef8bd7e4b667463f2a12f4c9edbdce48c457b98b38b538b8634c4'
PANEL_ID = 'local.nv3050.IntelGtPanel'
PANEL_UUID = 'B833E6CA-7CD7-312B-94D6-83E6D75CED9E'
BRIDGE_ID = 'local.nv3050.IntelGtAcceleratorBridge'
BRIDGE_UUID = 'F04F6257-193C-3B41-BA6F-4D0F9FE9C149'
NVRAM = '7C436110-AB2A-4BBB-A880-FE41995C9F82'


def trial_bytes(base):
    check(boot['sha'](base) == boot['CONNECT'], 'Expected the verified Stage 4 connector configuration')
    config = plistlib.loads(base)
    entry = config['Kernel']['Add'][-1]
    check(entry['Enabled'] and entry['BundlePath'] == boot['CONNECT_LINK'], 'Missing connector link')
    entry.update(BundlePath=LINK,
                 Comment='Stage 4 display link supporting the inherited Intel panel and boot framebuffer')
    config['NVRAM']['Add'][NVRAM]['boot-args'] += ' iggt-panel-trial=1'
    data = plistlib.dumps(config, sort_keys=False)
    check(boot['sha'](data) == TRIAL_SHA, 'Profile differs from the ocvalidate-checked trial')
    return data


def check_base(oc):
    base = verified(oc / BASE, boot['CONNECT'])
    boot['check_link'](oc / 'Kexts' / boot['CONNECT_LINK'], boot['CONNECT_SHA'])
    verified(oc / 'Kexts/IntelGtAccelFullMetal.kext/Contents/MacOS/IntelGtAccel', boot['GT_SHA'])
    for entry in plistlib.loads(base)['Kernel']['Add']:
        if entry['Enabled']:
            for key in ('ExecutablePath', 'PlistPath'):
                path = oc / 'Kexts' / entry['BundlePath'] / entry[key]
                check(not entry[key] or path.is_file(), f'Missing enabled extension file {path}')
    return base


def prepare(oc, source):
    active = oc / 'config.plist'
    verified(active, boot['CONNECT'])
    data = trial_bytes(check_base(oc))
    boot['check_link'](source, LINK_SHA)
    dest = oc / 'Kexts' / LINK
    if not dest.exists():
        # Create each directory under its permanent FAT parent. In particular,
        # never move the bundle out of a temporary subdirectory of Kexts.
        dest.mkdir()
        (dest / 'Contents/MacOS').mkdir(parents=True)
    for name, digest in [('Contents/Info.plist', boot['INFO_SHA']), ('Contents/MacOS/IntelGtDisplayLink', LINK_SHA)]:
        if not (dest / name).exists():
            create(dest / name, verified(source / name, digest))
        verified(dest / name, digest)
    if not (oc / TRIAL).exists():
        create(oc / TRIAL, data)
    verified(oc / TRIAL, TRIAL_SHA)
    verified(active, boot['CONNECT'])
    print('Verified inactive panel trial and original Stage 4 profile', flush=True)


def check_collection(listing):
    # An entry in the system or boot section cannot satisfy this check. Match
    # both UUIDs, since the bridge also needs to survive the AuxKC rebuild.
    auxiliary = False
    found = {}
    for line in listing.splitlines():
        if re.match(r'^\w+ (?:kernel|kext) collection at ', line):
            auxiliary = line.startswith('auxiliary kext collection at /Library/KernelCollections/AuxiliaryKernelExtensions.kc ')
        elif auxiliary:
            row = re.fullmatch(r'(\S+)\s+\S+\s+.+\s+\(([0-9a-fA-F-]{36})\)\s*', line)
            if row and row[1] in (PANEL_ID, BRIDGE_ID):
                check(row[1] not in found, f'Ambiguous AuxKC entry for {row[1]}')
                found[row[1]] = row[2].upper()
    for name, expected in [(PANEL_ID, PANEL_UUID), (BRIDGE_ID, BRIDGE_UUID)]:
        check(found.get(name) == expected, f'Expected {name} UUID {expected} in AuxKC, found {found.get(name)}')
    print('Verified panel and accelerator bridge UUIDs in the auxiliary collection')


def collection():
    return subprocess.check_output(['/usr/bin/kmutil', 'inspect', '-V', 'release', '-M', '--show-kext-uuids'],
                                   text=True, timeout=45)


def switch(oc, target):
    check(target in (BASE, TRIAL), 'Unexpected target')
    active = oc / 'config.plist'
    old, new = (boot['CONNECT'], TRIAL_SHA) if target == TRIAL else (TRIAL_SHA, boot['CONNECT'])
    before = verified(active, old)
    base = check_base(oc)
    if target == TRIAL:
        check_collection(collection())
        boot['check_link'](oc / 'Kexts' / LINK, LINK_SHA)
        check(verified(oc / target, new) == trial_bytes(base), 'Trial profile mismatch')
    # Restoration only depends on the original Stage 4 files. The trial
    # extension, trial plist and auxiliary collection may all be unavailable.
    after = verified(oc / target, new)
    saved = oc / ('config.plist.bak-' + datetime.datetime.now().strftime('%Y%m%d-%H%M%S'))
    create(saved, before)
    print(f'backup: {saved}', flush=True)
    with tempfile.NamedTemporaryFile(dir=oc, prefix='panel-', delete=False) as output:
        pending = Path(output.name)
    try:
        with pending.open('wb') as output:
            output.write(after)
            output.flush()
            os.fsync(output.fileno())
        verified(pending, new)
        verified(saved, old)
        verified(active, old)
        os.replace(pending, active)
        os.sync()
        verified(active, new)
    finally:
        pending.unlink(missing_ok=True)
    print('Selected', target, new)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('action', choices=('collection', 'prepare', 'select', 'restore'))
    action = parser.parse_args().action
    if action == 'collection':
        check_collection(collection())
        return
    boot['check_volume']()
    if action == 'prepare':
        prepare(boot['OC'], LINK_DIR / 'build' / boot['LINK'])
    else:
        switch(boot['OC'], TRIAL if action == 'select' else BASE)


if __name__ == '__main__':
    main()
