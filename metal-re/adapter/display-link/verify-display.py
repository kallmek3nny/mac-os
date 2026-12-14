#!/usr/bin/python3
"""Check display discovery, GPU submissions and client ownership during the glass demo."""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import plistlib
import re
import subprocess
import sys
import time


HERE = Path(__file__).resolve().parent
DEVICE = '/Library/GPUBundles/IntelGtMetalDevice.bundle/Contents/MacOS/IntelGtMetalDevice'
IMAGE_UUID = r'[0-9a-fA-F]{8}(?:-[0-9a-fA-F]{4}){3}-[0-9a-fA-F]{12}'
REJECTED_IMAGE = re.compile(r"code signature in <(" + IMAGE_UUID + r")> '" + re.escape(DEVICE) +
                            r"' not valid for use in process")
PLUGIN = Path.home() / 'rcs-experiments/intel-metal-3d-suite-20261209/plugin/build'
TESTS = {
    'system-metal-suite': 'e90676489ee6a60ec411f3e6fea8e4451001c6dccbf7bc91bd57fb527d53a85c',
    'probe-metallib-air': '3d9e6dd801bb144aa6f78220386e5f2619501c98e1e544334e8c4f7781c2248c',
    'test_air_compute.metallib': '7cded23b8dade8e4c2fca6ddcf6cf83ce79d67ed18aa9ce4061a9ab52926e941',
    'probe-quartzcore-metal': '526de5e8a3523d2b770c537001ed8ce137acaaca5e2a719707fb02aa3edb11ba',
    'macbook-glass-demo': '96299508804cb65ccafb6645225828499131a159b3746b84d7b08659ec960570',
}


def registry(name, timeout=10):
    data = subprocess.check_output(['/usr/sbin/ioreg', '-a', '-l', '-r', '-c', name, '-d', '1'], timeout=timeout)
    return plistlib.loads(data) if data else []


def installed_image():
    try:
        ids = subprocess.check_output(['/usr/bin/dwarfdump', '--uuid', DEVICE],
                                      text=True, stderr=subprocess.DEVNULL, timeout=10)
    except (OSError, subprocess.SubprocessError):
        return None
    matches = re.findall(r'^UUID: (' + IMAGE_UUID + r') \(x86_64\) ', ids, re.M)
    return matches[0].upper() if len(matches) == 1 else None


def boot_events(lines, boot, services, ws_pid):
    # PIDs and registry IDs can repeat after a restart. Bind observations to
    # this boot and the live framebuffer, bridge, link and WindowServer owner.
    times = {}
    rejections = Counter()
    images = Counter()
    for line in lines:
        if not line.strip():
            continue
        event = json.loads(line)
        if event.get('bootUUID') != boot:
            continue
        message = event.get('eventMessage', '')
        pid = event.get('processID')
        # Kernel failures identify a path only. A dyld error can name the
        # image twice in a single event, or mention an unrelated dependency.
        host = Path(event.get('processImagePath') or '').name
        if (host == 'Finder' or (host == 'WindowServer' and pid == ws_pid)) and message.startswith('Error loading ' + DEVICE + ' '):
            for image in {uid.upper() for uid in REJECTED_IMAGE.findall(message)}:
                images[host, image] += 1
        key = None
        if pid == 0:
            published = re.search(r'child (\w+)\((0x[0-9a-fA-F]+)\) published', message)
            if published and services.get(published[1]) == int(published[2], 16):
                key = published[1]
            if f"Library Validation failed: Rejecting '{DEVICE}'" in message:
                owner = re.search(r"for process '(WindowServer|Finder)\((\d+)\)'", message)
                if owner and (owner[1] != 'WindowServer' or int(owner[2]) == ws_pid):
                    rejections[owner[1]] += 1
        elif pid == 1 and f'Successfully spawned WindowServer[{ws_pid}]' in message:
            key = 'WindowServer'
        elif pid == ws_pid and 'IOFBSetDisplayModeAndDepth: Setting mode' in message:
            fb = re.search(r'fbRegID: (0x[0-9a-fA-F]+)', message)
            if fb and int(fb[1], 16) == services.get('IntelGtPanel', services.get('IONDRVFramebuffer')):
                key = 'mode setup'
        if key and type(event.get('machTimestamp')) is int:
            stamp = event['machTimestamp'], event['timestamp']
            if key not in times or stamp < times[key]:
                times[key] = stamp
    return times, rejections, images


def startup_report():
    boot = subprocess.check_output(['/usr/sbin/sysctl', '-n', 'kern.bootsessionuuid'], text=True).strip()
    job = subprocess.run(['/bin/launchctl', 'print', 'system/local.nv3050.iggt-bridge'],
                         capture_output=True, text=True, timeout=10)
    runs = re.search(r'^\s*runs = (\d+)$', job.stdout, re.M)
    code = re.search(r'^\s*last exit code = (\d+)$', job.stdout, re.M)
    print('Boot', boot, 'bridge job runs', runs[1] if runs else 'unknown',
          'exit', code[1] if code else 'unknown', flush=True)
    services = {}
    for name in ('IntelGtAcceleratorBridge', 'IntelGtDisplayLink'):
        entries = registry(name)
        if len(entries) != 1:
            raise SystemExit(f'Expected exactly one {name} for this boot, got {len(entries)}')
        services[name] = entries[0]['IORegistryEntryID']
    frames = [('IONDRVFramebuffer', e) for e in registry('IONDRVFramebuffer')
              if e.get('IORegistryEntryName') == '.Display_boot']
    frames.extend(('IntelGtPanel', e) for e in registry('IntelGtPanel'))
    if len(frames) != 1:
        raise SystemExit(f'Expected one panel or boot framebuffer, got {len(frames)}')
    name, frame = frames[0]
    if name == 'IntelGtPanel' and frame.get('IGGTPanelABI') != 1:
        raise SystemExit('Unrecognized IntelGtPanel ABI')
    services[name] = frame['IORegistryEntryID']
    print('Active framebuffer', name, hex(services[name]), flush=True)
    owners = {int(m[1]) for entry in registry('IOFramebufferUserClient')
              if (m := re.fullmatch(r'pid (\d+), WindowServer', entry.get('IOUserClientCreator', '')))}
    if len(owners) != 1:
        raise SystemExit('Cannot identify a unique live WindowServer framebuffer owner')
    ws_pid = owners.pop()
    predicate = ('(process == "kernel" AND (eventMessage CONTAINS "child IntelGt" OR '
                 'eventMessage CONTAINS "child IONDRVFramebuffer(" OR '
                 '(eventMessage CONTAINS "IntelGtMetalDevice" AND eventMessage CONTAINS "Library Validation failed"))) '
                 'OR (process == "WindowServer" AND eventMessage CONTAINS "IOFBSetDisplayModeAndDepth: Setting mode") '
                  'OR ((process == "WindowServer" OR process == "Finder") AND '
                  'eventMessage CONTAINS "IntelGtMetalDevice" AND eventMessage CONTAINS "code signature in <") '
                  'OR (process == "launchd" AND eventMessage CONTAINS "Successfully spawned WindowServer[")')
    logs = subprocess.check_output(['/usr/bin/log', 'show', '--last', 'boot', '--style', 'ndjson',
                                    '--predicate', predicate], text=True, timeout=30)
    events, rejected, images = boot_events(logs.splitlines(), boot, services, ws_pid)
    for key, (_, timestamp) in sorted(events.items(), key=lambda item: item[1]):
        print(timestamp, key, hex(services[key]) if key in services else f'pid {ws_pid}')
    print('IntelGtMetalDevice library validation failures this boot:',
          f'WindowServer({ws_pid})={rejected["WindowServer"]} Finder={rejected["Finder"]}')
    installed = installed_image()
    print('Installed x86_64 Metal plugin UUID', installed or 'unavailable')
    for (host, image), count in sorted(images.items()):
        relation = 'unknown' if not installed else 'installed' if image == installed else 'other build'
        print(f'{host} signature errors for {image} ({relation}) = {count}')
    if installed and images['WindowServer', installed]:
        print('WindowServer rejected the installed image UUID on this boot.')
    elif rejected['WindowServer'] or any(host == 'WindowServer' for host, _ in images):
        print('WindowServer rejected the plugin path. No rejection tied to the installed UUID. '
              'WindowServer composition remains unverified.')
    else:
        print('No rejection observed. WindowServer composition remains unverified.')
    missing = (set(services) | {'WindowServer', 'mode setup'}) - events.keys()
    if missing:
        raise SystemExit('Incomplete startup log for ' + ', '.join(sorted(missing)))
    # On this x86_64 Tahoe target the Mach timebase is 1 ns per tick.
    lead = events['mode setup'][0] - events['IntelGtDisplayLink'][0]
    print(f'Display link publication relative to first logged mode setup: {-lead / 1e6:+.3f} ms', flush=True)
    return (job.returncode == 0 and runs and int(runs[1]) > 0 and code and int(code[1]) == 0 and lead > 0)


def snapshot():
    services = registry('IntelGtBringup')
    if len(services) != 1:
        raise SystemExit(f'Expected one GT service, got {len(services)}')
    gt = services[0]
    state = gt.get('GTExperimentalRuntimeState')
    count = gt.get('GTExperimentalRuntimeSubmissions')
    print('GT stage', gt.get('GTBringupStage'), 'state', state, 'submissions', count,
          'error', gt.get('GTBringupError'), flush=True)
    for name in ('IOFramebufferUserClient', 'IntelGtBlitUserClient'):
        owners = [client.get('IOUserClientCreator', 'unknown') for client in registry(name)]
        print(name, 'total', len(owners), 'WindowServer', [x for x in owners if x.endswith(', WindowServer')], flush=True)
    if (gt.get('GTBringupStage') != 4 or gt.get('GTRcsFullMetalMultiClient') is not True or
            gt.get('GTRcsFullMetalSupported') is not True or gt.get('GTExperimentalRuntimePersistent') is not True or
            state not in ('open', 'render-idle') or 'GTBringupError' in gt or type(count) is not int):
        return None
    return count


def observe_glass(command):
    # The owner name may be truncated to 16 characters. The PID survives.
    # Count at most one observation per process per sample, even with N queues.
    samples = 0
    owners = Counter()
    deadline = time.monotonic() + 45
    with subprocess.Popen(command) as proc:
        try:
            while proc.poll() is None:
                remaining = deadline - time.monotonic()
                if remaining <= 0:
                    raise subprocess.TimeoutExpired(command, 45)
                clients = registry('IntelGtBlitUserClient', timeout=min(10, remaining))
                if proc.poll() is not None:
                    break
                samples += 1
                owners.update({c.get('IOUserClientCreator', 'unknown') for c in clients})
                try:
                    proc.wait(timeout=0.10)
                except subprocess.TimeoutExpired:
                    pass
        finally:
            if proc.poll() is None:
                proc.kill()
        if proc.returncode:
            raise subprocess.CalledProcessError(proc.returncode, command)
    demo = sum(n for owner, n in owners.items() if owner.startswith(f'pid {proc.pid}, '))
    ws = sum(n for owner, n in owners.items() if owner.endswith(', WindowServer'))
    print(f'IntelGtBlitUserClient samples={samples} demoPid={proc.pid} demo={demo} '
          f'WindowServer={ws} owners={dict(owners)}', flush=True)
    if not demo:
        raise SystemExit('Inconclusive GPU ownership sample, demo client never observed')


def panel_sample():
    frames = registry('IntelGtPanel')
    if len(frames) != 1:
        raise SystemExit('IntelGtPanel is absent or ambiguous. Check the trial flag and auxiliary collection.')
    power = registry('IODisplayWrangler')
    if len(power) != 1 or power[0].get('IOPowerManagement', {}).get('CurrentPowerState') != 4:
        raise SystemExit('Wake the display before measuring the panel')
    return frames[0]


def verify_panel(before, after, output):
    expected = {'IGGTPanelABI': 1, 'IGPresentWidth': 1920, 'IGPresentHeight': 1080,
                'IGPresentBytesPerRow': 7680, 'IGPresentPixelClockKHz': 353800,
                'IGPresentRefresh16_16': 9446967}
    for entry in (before, after):
        for key, value in expected.items():
            if type(entry.get(key)) is not int or entry[key] != value:
                raise SystemExit(f'Missing or unexpected panel property {key}')
        for key in ('IORegistryEntryID', 'IGGTPanelDelivered', 'IGGTPanelMissed'):
            if type(entry.get(key)) is not int or entry[key] < 0:
                raise SystemExit(f'Missing or invalid panel counter or identity {key}')
    fb = re.search(r'^IOKit fb=(0x[0-9a-fA-F]+) link=published ', output, re.M)
    if not fb or not before['IORegistryEntryID'] or not (
            before['IORegistryEntryID'] == after['IORegistryEntryID'] == int(fb[1], 16)):
        raise SystemExit('Panel identity changed or display link was unavailable')
    if 'RESULT framebufferLink=1 defaultMatches=1 displayMatches=1' not in output.splitlines():
        raise SystemExit('Display and Metal device lookup disagree')
    delivered = after['IGGTPanelDelivered'] - before['IGGTPanelDelivered']
    missed = after['IGGTPanelMissed'] - before['IGGTPanelMissed']
    if after.get('IGGTPanelVBLState') != 'pipe-a-polled' or delivered <= 0 or missed < 0:
        raise SystemExit('Panel VBL callbacks stopped or counters reset')
    mode = re.search(r'^CG display=\d+ builtIn=\d size=1920x1080 hz=([\d.]+) ', output, re.M)
    vbl = re.search(r'^IOFB VBL start=(\d+) end=(\d+) elapsed=([\d.]+)s counterHz=([\d.]+)$', output, re.M)
    cv = re.search(r'^CVDisplayLink .* callbacks=361 callbackHz=([\d.]+) timeout=0$', output, re.M)
    if not mode or not vbl or not cv or int(vbl[2]) <= int(vbl[1]):
        raise SystemExit('Incomplete mode, framebuffer VBL or Core Video measurement')
    duration = float(vbl[3])
    if not 2 <= duration <= 5:
        raise SystemExit('Unexpected panel observation interval')
    shared = int(vbl[2]) - int(vbl[1])
    nominal = expected['IGPresentRefresh16_16'] / 65536
    # Acceptance tolerances for the trial. A registry sample can lag the live
    # callback count by 143 frames. The shared block is sampled directly.
    if abs(float(mode[1]) - nominal) > 1 or abs(shared / duration - nominal) > 0.05 * nominal or \
            abs(float(cv[1]) - nominal) > 0.05 * nominal or abs(shared - delivered) > 160:
        raise SystemExit('Panel mode, VBL count and Core Video cadence disagree')
    print(f'Panel timing passed with {shared} shared VBLs in {duration:.3f}s, '
          f'published delivery delta {delivered}, missed delta {missed}. WindowServer GPU use is separate.')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--boot', action='store_true',
                        help='Check launchd and early display link publication. Report WindowServer load errors separately.')
    parser.add_argument('--exercise', action='store_true', help='Run non-root Metal and QuartzCore checks')
    parser.add_argument('--panel', action='store_true', help='Require an active IntelGtPanel and measured 144 Hz delivery')
    parser.add_argument('--glass', action='store_true', help='Show the 180-frame demo and sample GPU client owners')
    args = parser.parse_args()
    if args.glass and not args.exercise:
        parser.error('--glass requires --exercise')
    before = snapshot()
    probe = HERE / 'build/probe-display-metal'
    if args.panel:
        panel = panel_sample()
        result = subprocess.run([probe, '--panel'], stdout=subprocess.PIPE, text=True, timeout=20)
        print(result.stdout, end='', flush=True)
        if result.returncode or before is None:
            raise SystemExit('Panel discovery or Stage 4 runtime check failed')
        verify_panel(panel, panel_sample(), result.stdout)
        status = result.returncode
    else:
        status = subprocess.run([probe] + (['--timing'] if args.boot else []), timeout=20).returncode
    if args.boot and (not startup_report() or before is None):
        raise SystemExit('Early Stage 4 startup could not be verified')
    if not args.exercise:
        return status
    if before is None or status not in (0, 2, 4):
        raise SystemExit('No healthy Stage 4 Metal runtime or default device mismatch')
    if len(registry('IntelGtAcceleratorBridge')) != 1:
        raise SystemExit('No unique IntelGtAcceleratorBridge')
    for name, digest in TESTS.items():
        if hashlib.sha256((PLUGIN / name).read_bytes()).hexdigest() != digest:
            raise SystemExit(f'Unexpected test binary or library {name}')
    tests = [('system-metal-suite',), ('probe-metallib-air', PLUGIN / 'test_air_compute.metallib'),
             ('probe-quartzcore-metal',)]
    if args.glass:
        tests.append(('macbook-glass-demo', '--frames', '180'))
    for name, *arguments in tests:
        print('Running', name, flush=True)
        command = [PLUGIN / name, *arguments]
        if name == 'macbook-glass-demo':
            observe_glass(command)
        else:
            subprocess.run(command, check=True, timeout=45)
        after = snapshot()
        if after is None or after <= before:
            raise SystemExit(f'No healthy, advancing submission counter for {name}')
        print('Device-wide submission delta', after - before, flush=True)
        before = after
    print('Application exercises passed. Initial display probe exit', status, flush=True)
    return subprocess.run([probe], timeout=20).returncode


if __name__ == '__main__':
    sys.exit(main())
