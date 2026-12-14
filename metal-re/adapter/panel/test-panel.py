#!/usr/bin/env python3
"""Replay the recorded panel against the candidate's actual timer and IOFramebuffer methods."""
from pathlib import Path
import plistlib
import runpy
import subprocess
import tempfile


HERE = Path(__file__).resolve().parent
REPO = HERE.parents[2]
PIPE = HERE.parent / 'pipe-timing'


def main():
    info = plistlib.loads((HERE / 'Info.plist').read_bytes())
    personality, = info['IOKitPersonalities'].values()
    assert personality['IOClass'] == 'IntelGtPanel' and personality['IOProviderClass'] == 'IOPCIDevice'
    assert personality['IOMatchCategory'] == 'IOFramebuffer' and personality['IOProbeScore'] > 20000
    assert personality['IOPCIPrimaryMatch'] == '0x9a688086'
    assert 'com.apple.iokit.IOGraphicsFamily' in info['OSBundleLibraries']
    capture = runpy.run_path(str(PIPE / 'test-pipe-timing.py'))['capture_input']()
    with tempfile.TemporaryDirectory() as directory:
        root = Path(directory)
        for header in ('IOKit/IOWorkLoop.h', 'IOKit/IOTimerEventSource.h', 'IntelFbPresentProbe.hpp',
                       'kern/clock.h', 'pexpert/pexpert.h'):
            (root / header).parent.mkdir(parents=True, exist_ok=True)
            (root / header).touch()
        binary = root / 'test-panel'
        subprocess.run(['clang++', '-std=c++17', '-Wall', '-Wextra', '-Werror',
                        '-fsanitize=address,undefined', '-I', str(root), '-I', str(PIPE),
                        '-I', str(REPO / 'phase0-kext'), str(HERE / 'test-panel.cpp'),
                        '-o', str(binary)], cwd=root, check=True)
        subprocess.run([binary], input=capture, text=True, check=True)


if __name__ == '__main__':
    main()
