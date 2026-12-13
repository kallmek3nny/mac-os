#!/usr/bin/env python3
"""Replay the saved Tiger Lake register capture with the actual service and timer callback."""
from pathlib import Path
import re
import subprocess
import tempfile


HERE = Path(__file__).resolve().parent
REPO = HERE.parents[2]
CAPTURE = REPO / 'igpu-results/tgl-final-capture-2026-08-18-201412.txt'


def capture_input():
    text = CAPTURE.read_text(encoding='utf-8').split('READING NOTES', 1)[0]
    words = {}
    for line in text.splitlines():
        if not re.match(r'^\s+0x[\da-fA-F]{6}\s+0x[\da-fA-F]{8}\b', line):
            continue
        for key, value in re.findall(r'\b0x([\da-fA-F]{6})\s+0x([\da-fA-F]{8})\b', line):
            words[int(key, 16)] = int(value, 16)
    if words.get(0x70040) != 36 or words.get(0x70000) != 219:
        raise ValueError('Missing August pipe A counter readings')
    return ''.join(f'{offset} {value}\n' for offset, value in sorted(words.items()))


def main():
    with tempfile.TemporaryDirectory() as directory:
        root = Path(directory)
        for header in ('IOKit/IOService.h', 'IOKit/IOMemoryDescriptor.h', 'IOKit/IOWorkLoop.h',
                       'IOKit/IOTimerEventSource.h', 'libkern/c++/OSNumber.h', 'kern/clock.h'):
            (root / header).parent.mkdir(parents=True, exist_ok=True)
            (root / header).touch()
        binary = root / 'test-pipe-timing'
        subprocess.run(['clang++', '-std=c++17', '-Wall', '-Wextra', '-Werror',
                        '-fsanitize=address,undefined', '-I', str(root), '-I', str(REPO / 'phase0-kext'),
                        str(HERE / 'test-pipe-timing.cpp'), '-o', str(binary)], check=True)
        subprocess.run([binary], input=capture_input(), text=True, check=True)


if __name__ == '__main__':
    main()
