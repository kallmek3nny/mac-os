#!/usr/bin/env python3
"""Run the real presenter against a simulated PCI provider and saved display registers."""
from pathlib import Path
import runpy
import subprocess
import tempfile


HERE = Path(__file__).resolve().parent
REPO = HERE.parents[2]


def main():
    capture = runpy.run_path(str(HERE / 'test-pipe-timing.py'))['capture_input']()
    with tempfile.TemporaryDirectory() as directory:
        root = Path(directory)
        # Use the checked IOFramebuffer declarations. Only the transport and
        # service base classes are replaced by the fixture.
        for header in ('IOLib.h', 'IOService.h', 'IOTypes.h', 'IOMemoryDescriptor.h',
                       'IODeviceMemory.h', 'pci/IOPCIDevice.h'):
            path = root / 'IOKit' / header
            path.parent.mkdir(parents=True, exist_ok=True)
            path.touch()
        binary = root / 'presenter'
        subprocess.run(['clang++', '-std=c++17', '-Wall', '-Wextra', '-Werror',
                        '-fsanitize=address,undefined', '-I', str(root),
                        '-I', str(REPO / 'tests/kextshim'), '-I', str(REPO / 'phase0-kext'),
                        str(HERE / 'test-presenter.cpp'), '-o', str(binary)], check=True, cwd=root)
        subprocess.run([binary], input=capture, text=True, check=True, cwd=root)


if __name__ == '__main__':
    main()
