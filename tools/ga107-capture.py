#!/usr/bin/env python3
"""Collect or replay a GA107 IORegistry capture and export a checked FWSEC ROM."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import plistlib
import subprocess
import sys


def require(ok, message):
    if not ok:
        raise ValueError(message)


def word(record, key):
    value = record.get(key)
    require(type(value) is int and 0 <= value <= 0xffffffff, f'Missing or invalid {key}')
    return value


def capture_record(raw):
    require(raw.strip(), 'NVVbiosCaptureService is absent from this boot')
    data = plistlib.loads(raw)
    if isinstance(data, list):
        require(len(data) == 1, f'Expected one capture service, found {len(data)}')
        data = data[0]
    require(isinstance(data, dict), 'Invalid capture record')
    state = data.get('NVVbiosCaptureState')
    if state != 'complete-image-with-fwsec-published':
        detail = [state, data.get('NVVbiosVerdictName'), data.get('NVVbiosCapturePromSkipped')]
        for i in range(2):
            attempt = data.get(f'NVVbiosCaptureAttempt{i}')
            if isinstance(attempt, dict):
                detail.append(f"{attempt.get('Source')} returned {attempt.get('ImageBytes')} bytes "
                              f"({attempt.get('VerdictName')})")
        raise ValueError('Incomplete capture. ' + ' / '.join(str(v) for v in detail if v))
    return data


def validate(record, checker):
    require(record.get('NVVbiosImageComplete') is True and record.get('NVVbiosFwsecPresent') is True
            and word(record, 'NVVbiosVerdict') == 0 and 'NVVbiosPartialImage' not in record,
            'Contradictory image or FWSEC status')
    require(record.get('NVVbiosCaptureDeviceWritesPossible') is False,
            'Expected a read-only VBIOS capture')
    image = record.get('NVVbiosImage')
    require(isinstance(image, bytes) and 0 < len(image) <= 1 << 20
            and len(image) == word(record, 'NVVbiosImageBytes'), 'Unexpected image size')
    count = word(record, 'NVVbiosCaptureAttemptCount')
    index = word(record, 'NVVbiosCaptureSelectedAttempt')
    require(0 <= index < count <= 2, 'Invalid selected attempt')
    attempt = record.get(f'NVVbiosCaptureAttempt{index}')
    require(isinstance(attempt, dict) and word(attempt, 'Verdict') == 0
            and attempt.get('ChainComplete') is True and attempt.get('FwsecLookupRan') is True
            and word(attempt, 'ImageBytes') == word(attempt, 'ChainBytes') == len(image)
            and word(attempt, 'FetchedBytes') >= len(image) and word(attempt, 'RegisterWrites') == 0,
            'Selected attempt does not describe a complete read-only image')
    source = attempt.get('Source')
    require(source == record.get('NVVbiosSource') and source in ('ACPI _ROM', 'PROM through BAR0'),
            'Unrecognized or inconsistent image source')
    # An IFR header is omitted from the published image. Its original position
    # still determines where NVIDIA PCI extensions align in the PROM window.
    offset = word(attempt, 'PromImageOffset') if source == 'PROM through BAR0' else 0
    facts = record.get('NVVbiosBootFacts')
    require(isinstance(facts, dict) and facts.get('State') == 'sampled',
            'GA107 boot facts unavailable. Check nvvbios-boot-facts and PCI memory decoding')
    require(word(facts, 'PciId') == 0x25a210de and word(facts, 'PciClassRevision') >> 24 == 3
            and word(facts, 'PciFunction') == 0, 'Unexpected GA107 PCI identity')
    require(facts.get('DebugFuseReadable') is True and facts.get('FwsecFuseReadable') is True
            and facts.get('FwsecSignatureVersionPresent') is True,
            'Missing FWSEC fuse data or signature version')
    debug = word(facts, 'DebugFuseRaw')
    require(facts.get('UseDebugFwsec') is ((debug & 1) == 0), 'Debug fuse selection disagrees')
    fields = (offset, word(facts, 'Boot0'), word(facts, 'Boot42'), debug, word(facts, 'FwsecFuseRaw'))
    proc = subprocess.run([str(checker.resolve()), *map(str, fields)], input=image,
                          capture_output=True, timeout=15)
    require(proc.returncode == 0, proc.stderr.decode(errors='replace').strip() or 'ROM check failed')
    parsed = json.loads(proc.stdout)
    for key in ('ImageFnv1a32', 'ImageByteSum8', 'ExpansionRomOffset', 'FwsecDescOffset',
                'FwsecDescVersion', 'FwsecDescSize', 'FwsecAppId'):
        require(word(record, 'NVVbios' + key) == word(parsed, key), f'{key} disagrees with ROM')
    require(word(attempt, 'ImageCount') == word(parsed, 'ImageCount'), 'Image count disagrees with ROM')
    for key in ('FwsecUcodeId', 'FwsecSignatureVersions', 'FwsecFuseRegister', 'FwsecFuseVersion'):
        require(word(facts, key) == word(parsed, key), f'{key} disagrees with FWSEC evidence')
    return image


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--input', type=Path, help='Replay an ioreg capture plist')
    mode.add_argument('--collect', type=Path, help='Save a new capture plist on macOS, including partial results')
    name = 'ga107-vbios-check.exe' if os.name == 'nt' else 'ga107-vbios-check'
    parser.add_argument('--checker', type=Path, default=Path(__file__).with_name(name))
    parser.add_argument('--rom', type=Path, help='Create this file only after successful validation')
    args = parser.parse_args()
    try:
        if args.collect:
            raw = subprocess.check_output(['/usr/sbin/ioreg', '-a', '-r', '-d', '1', '-c',
                                           'NVVbiosCaptureService'], timeout=30)
            if raw.strip():
                with args.collect.open('xb') as output:
                    output.write(raw)
                print(f'Saved {args.collect}')
        else:
            raw = args.input.read_bytes()
        record = capture_record(raw)
        image = validate(record, args.checker)
        if args.rom:
            with args.rom.open('xb') as output:
                output.write(image)
        print(f"Checked {len(image)} bytes from {record['NVVbiosSource']} with FWSEC V3. "
              f"SHA-256 {hashlib.sha256(image).hexdigest()}")
    except (OSError, ValueError, plistlib.InvalidFileException, subprocess.SubprocessError) as exc:
        print(f'Capture unavailable or rejected. {exc}', file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
