#!/usr/bin/python3
"""Prepare the Tahoe 25G342 display link and its early-start connector update."""
import argparse
import datetime
import hashlib
import os
from pathlib import Path
import plistlib
import shutil
import subprocess
import tempfile


HERE = Path(__file__).resolve().parent
OC = Path('/Volumes/OPENCORE/EFI/OC')
DISK = '37CB4B3C-8707-4643-BD84-0560461E24B0'
LABEL = 'local.nv3050.iggt-display-86'
AGENT = Path.home() / 'Library/LaunchAgents' / (LABEL + '.plist')
PROFILE = 'config.windowserver-metal.plist'
SAFE = 'config.before-whateverxe.plist'
LINK = 'IntelGtDisplayLink.kext'
STAGE1 = 'b3693df788ed65c5e2c93dc19ec7f0ce7fe45305ffa3ae2bb5f189ac67071059'
STAGE4 = 'b85fb3d6e7cfa502caa620ce5abfe838aec673c6d1a690daa59e797526b2ae3c'
TRIAL = '060843131fbf3b822e3c033438a86bb93d0b11326a14306f3874097bbf67935d'
GT_SHA = 'bb11a99010f761a9180aceac6a8a48ae8754ea9ffe01726ef52dcceb58d91006'
PLUGIN_SHA = '1ea67aacf1e107661360c8032ac40aae6ed69504b64f8ad44ee59031aa037bb0'
LINK_SHA = 'b9291ce3b909ca18b9db1ec84994368d21eec1cbd05c9ed431923593ad5630de'
INFO_SHA = '2212d56870c620146d86b664800b02efc979dc1056f8fea03a04e0d336c032a7'
CONNECT_LINK = 'IntelGtDisplayLinkConnect.kext'
CONNECT_PROFILE = 'config.display-connect.plist'
CONNECT_SHA = '20ba59aefdee2e288e5be51f5f6305fb46557c3762687f5bd66b2b38e5f2fa95'
CONNECT = '2be84c872362a52f6692d561624491a95ae2c6a10bedfe3ad201a565e41de8b7'


def check(condition, message):
    if not condition:
        raise SystemExit(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def verified(path, digest):
    data = path.read_bytes()
    check(sha(data) == digest, f'Unexpected SHA-256 for {path}')
    return data


def create(path, data):
    with path.open('xb') as f:
        f.write(data)
        f.flush()
        os.fsync(f.fileno())
    verified(path, sha(data))


def candidate(base):
    check(sha(base) == STAGE4, 'Unexpected Stage 4 source')
    config = plistlib.loads(base)
    entries = config['Kernel']['Add']
    check(entries[-1]['BundlePath'] == 'IntelGtAccelFullMetal.kext' and entries[-1]['Enabled'],
          'Missing active Metal backend')
    entries.append(dict(entries[-1], BundlePath=LINK, ExecutablePath='Contents/MacOS/IntelGtDisplayLink',
                        Comment='Tiger Lake display link to the Stage 4 Metal bridge'))
    data = plistlib.dumps(config, sort_keys=False)
    check(sha(data) == TRIAL, 'Profile differs from the ocvalidate-checked copy')
    return data


def check_volume():
    if not OC.is_dir():
        subprocess.run(['/usr/sbin/diskutil', 'mount', DISK], check=True, timeout=20)
    info = plistlib.loads(subprocess.check_output(['/usr/sbin/diskutil', 'info', '-plist', str(OC.parents[1])]))
    check(info.get('DiskUUID') == DISK and info.get('MountPoint') == str(OC.parents[1]),
          'Unexpected OPENCORE partition')


def check_link(bundle, expected=LINK_SHA):
    verified(bundle / 'Contents/MacOS/IntelGtDisplayLink', expected)
    verified(bundle / 'Contents/Info.plist', INFO_SHA)


def connect_profile(base):
    check(sha(base) == TRIAL, 'Unexpected Stage 4 display-link profile')
    config = plistlib.loads(base)
    entry = config['Kernel']['Add'][-1]
    check(entry['BundlePath'] == LINK and entry['Enabled'], 'Missing original display link')
    entry.update(BundlePath=CONNECT_LINK,
                 Comment='Link the inherited Tiger Lake display at framebuffer or connector publication')
    data = plistlib.dumps(config, sort_keys=False)
    check(sha(data) == CONNECT, 'Connector profile differs from the validated copy')
    return data


def check_connect(oc):
    expected = connect_profile(verified(oc / PROFILE, TRIAL))
    check(verified(oc / CONNECT_PROFILE, CONNECT) == expected, 'Unexpected connector profile')
    kexts = oc / 'Kexts'
    check_link(kexts / LINK)
    check_link(kexts / CONNECT_LINK, CONNECT_SHA)
    verified(kexts / 'IntelGtAccelFullMetal.kext/Contents/MacOS/IntelGtAccel', GT_SHA)
    for entry in plistlib.loads(expected)['Kernel']['Add']:
        if entry['Enabled']:
            for key in ('ExecutablePath', 'PlistPath'):
                path = kexts / entry['BundlePath'] / entry[key]
                check(not entry[key] or path.is_file(), f'Missing enabled extension file {path}')


def prepare_connect(oc, source):
    verified(oc / 'config.plist', TRIAL)
    data = connect_profile(verified(oc / PROFILE, TRIAL))
    check_link(source, CONNECT_SHA)
    dest = oc / 'Kexts' / CONNECT_LINK
    if not dest.exists():
        with tempfile.TemporaryDirectory(dir=dest.parent, prefix='pending-') as tmp:
            staged = Path(tmp) / CONNECT_LINK
            (staged / 'Contents/MacOS').mkdir(parents=True)
            for name, digest in [('Contents/Info.plist', INFO_SHA), ('Contents/MacOS/IntelGtDisplayLink', CONNECT_SHA)]:
                create(staged / name, verified(source / name, digest))
            check_link(staged, CONNECT_SHA)
            staged.rename(dest)
    if not (oc / CONNECT_PROFILE).exists():
        create(oc / CONNECT_PROFILE, data)
    check_connect(oc)
    print('Verified connector profile and both display links', CONNECT)


def prepare():
    verified(OC / 'config.plist', STAGE1)
    verified(OC / SAFE, STAGE1)
    verified(OC / 'Kexts/IntelGtAccelFullMetal.kext/Contents/MacOS/IntelGtAccel', GT_SHA)
    plugin = Path('/Library/GPUBundles/IntelGtMetalDevice.bundle')
    verified(plugin / 'Contents/MacOS/IntelGtMetalDevice', PLUGIN_SHA)
    subprocess.run(['/usr/bin/codesign', '--verify', '--deep', '--strict', plugin], check=True)
    profile = candidate((OC / 'config.system-metal.plist').read_bytes())
    source = HERE / 'build' / LINK
    check_link(source)
    dest = OC / 'Kexts' / LINK
    if not dest.exists():
        shutil.copytree(source, dest, copy_function=shutil.copyfile)
    check_link(dest)
    if not (OC / PROFILE).exists():
        create(OC / PROFILE, profile)
    verified(OC / PROFILE, TRIAL)
    subprocess.run(['/usr/bin/plutil', '-lint', OC / PROFILE], check=True)
    print('Verified Stage 1, Stage 4, display profile, backend, link and signed Metal plugin')


def switch(oc, old, new):
    active = oc / 'config.plist'
    check((old, new) in ((STAGE1, TRIAL), (TRIAL, STAGE1), (TRIAL, CONNECT), (CONNECT, TRIAL)),
          'Unexpected profile transition')
    profiles = {STAGE1: SAFE, TRIAL: PROFILE, CONNECT: CONNECT_PROFILE}
    data = verified(oc / profiles[new], new)
    if new == CONNECT:
        check(not AGENT.exists(), 'Retire the earlier Stage 1 restore job first')
        check_connect(oc)
    if old == CONNECT:
        check_link(oc / 'Kexts' / LINK)
    verified(active, old)
    backup = oc / ('config.plist.bak-' + datetime.datetime.now().strftime('%Y%m%d-%H%M%S'))
    create(backup, active.read_bytes())
    verified(backup, old)
    print(f'backup: {backup}', flush=True)
    with tempfile.NamedTemporaryFile(dir=oc, prefix='iggt86-', delete=False) as f:
        pending = Path(f.name)
        f.write(data)
        f.flush()
        os.fsync(f.fileno())
    try:
        verified(pending, new)
        verified(active, old)
        os.replace(pending, active)
        os.sync()
        verified(active, new)
    finally:
        pending.unlink(missing_ok=True)
    print('Verified active EFI SHA-256', new, flush=True)


def boot_id():
    return subprocess.check_output(['/usr/sbin/sysctl', '-n', 'kern.bootsessionuuid'], text=True).strip()


def agent_data(session):
    return plistlib.dumps(dict(Label=LABEL, RunAtLoad=True, LimitLoadToSessionType='Aqua',
                              ProgramArguments=['/usr/bin/python3', str(HERE / 'display-boot.py'), 'login', session],
                              StandardOutPath=str(HERE / 'restore.log'), StandardErrorPath=str(HERE / 'restore.err')))


def stage():
    prepare()
    session = boot_id()
    check(not AGENT.exists(), f'Existing login job at {AGENT}')
    create(AGENT, agent_data(session))
    subprocess.run(['/usr/bin/plutil', '-lint', AGENT], check=True)
    # The job runs only when the next GUI session begins, after the boot ID changes.
    switch(OC, STAGE1, TRIAL)


def restore(session):
    if session:
        verified(AGENT, sha(agent_data(session)))
        if session == boot_id():
            print('Still on the staging boot')
            return
    if sha((OC / 'config.plist').read_bytes()) != STAGE1:
        switch(OC, TRIAL, STAGE1)
    verified(OC / 'config.plist', STAGE1)
    print('Stage 1 verified for the next boot')
    if AGENT.exists():
        data = AGENT.read_bytes()
        args = plistlib.loads(data)['ProgramArguments']
        if data == agent_data(args[-1]):
            saved = HERE / (LABEL + '-' + args[-1] + '.plist')
            check(not saved.exists(), f'Existing record at {saved}')
            AGENT.rename(saved)
            print('Retired login job', saved)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('action', choices=['prepare', 'stage', 'restore', 'login',
                                           'prepare-connect', 'select-connect', 'restore-connect'])
    parser.add_argument('session', nargs='?')
    args = parser.parse_args()
    check((args.action == 'login') == bool(args.session), 'Only the login job takes a boot ID')
    check_volume()
    if args.action == 'prepare-connect':
        prepare_connect(OC, HERE / 'build' / LINK)
    elif args.action == 'select-connect':
        switch(OC, TRIAL, CONNECT)
    elif args.action == 'restore-connect':
        switch(OC, CONNECT, TRIAL)
    elif args.action == 'prepare':
        prepare()
    elif args.action == 'stage':
        stage()
    else:
        restore(args.session)
