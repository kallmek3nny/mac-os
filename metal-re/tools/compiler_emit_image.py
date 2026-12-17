#!/usr/bin/env python3
"""Replay the 26B131 AIRNT emitImage wrapper through ownership transfer and cleanup."""

import argparse
from hashlib import sha256
import json
from pathlib import Path
import struct

import unicorn as uc
from unicorn import arm64_const as arm, x86_const as x86

from compiler_recovery import ARM, ROSETTA, SURVEYS
from instruction_map import sections


KINDS = ('emitExecutableImage', 'diagnostic', 'emitDylibImage', 'emitCompanionImage')
SELF, SLOT, OBJ, STREAM, VT = 0x100000, 0x100100, 0x100200, 0x100300, 0x100400
DELETE, RETURN, STACK = 0x101000, 0x101100, 0x104000
STATUS = 0xd431a0b7


def require(condition, message):
    if not condition:
        raise ValueError(message)


def wrapper(root, is_arm):
    digest = ARM if is_arm else ROSETTA
    folder = root/('26B131-arm64e' if is_arm else '26B131-rosetta')
    data = (folder/'lowering/libGPUCompilerImpl-32023.macho').read_bytes()
    survey, = (folder/'userspace-survey').glob('libGPUCompilerImpl.*symbols.json')
    symbols = survey.read_bytes()
    require(sha256(data).hexdigest() == digest and sha256(symbols).hexdigest() == SURVEYS[digest],
            'wrong 26B131 compiler or survey')
    methods = {}
    for name, pc in json.loads(symbols)['symbols']:
        for method in ('emitImage', KINDS[0], KINDS[2], KINDS[3]):
            if name.startswith(f'__ZN4llvm5airnt10Translator{len(method)}{method}E'):
                require(method not in methods, 'ambiguous translator overload')
                methods[method] = pc
    require(len(methods) == 4, 'missing image emitter')
    methods['diagnostic'] = 0x22898e10c if is_arm else 0x7ffb160a2a1c
    entry = methods.pop('emitImage')
    start, end, off, _ = sections(data)[1][0]
    size = 248 if is_arm else 192  # Rosetta includes four signed table entries.
    require(start <= entry < entry+size <= end, 'wrapper outside text')
    pos = off + entry-start
    return entry, data[pos:pos+size], methods


def replay(root, is_arm):
    entry, code, methods = wrapper(root, is_arm)
    if is_arm:
        vm = uc.Uc(uc.UC_ARCH_ARM64, uc.UC_MODE_ARM)
        pc, sp, arg0, arg1, arg2, arg3 = (arm.UC_ARM64_REG_PC, arm.UC_ARM64_REG_SP,
            arm.UC_ARM64_REG_X0, arm.UC_ARM64_REG_X1, arm.UC_ARM64_REG_X2, arm.UC_ARM64_REG_X3)
        result = arg0
    else:
        vm = uc.Uc(uc.UC_ARCH_X86, uc.UC_MODE_64)
        pc, sp, arg0, arg1, arg2, arg3 = (x86.UC_X86_REG_RIP, x86.UC_X86_REG_RSP,
            x86.UC_X86_REG_RDI, x86.UC_X86_REG_RSI, x86.UC_X86_REG_RDX, x86.UC_X86_REG_RCX)
        result = x86.UC_X86_REG_RAX
    for page in {address & ~4095 for address in [entry, entry+len(code)-1, *methods.values()]}:
        vm.mem_map(page, 4096)
    vm.mem_map(SELF, STACK-SELF)
    vm.mem_write(entry, code)
    substitutions = {}
    if is_arm:
        # The synthetic object uses ordinary pointers. Substitute only the
        # authenticated instructions inside the private emulator image.
        for offset, old, new in [(0, '7f2303d5', '1f2003d5'), (0xe0, 'ff0f5fd6', 'c0035fd6'),
                *((off, '301ac1da', '1f2003d5') for off in (0x50, 0x8c, 0xb8)),
                *((off, '10093fd7', '00013fd6') for off in (0x98, 0xc8))]:
            require(code[offset:offset+4].hex() == old, 'unexpected authenticated instruction')
            substitutions[hex(entry+offset)] = [old, new]
            vm.mem_write(entry+offset, bytes.fromhex(new))

    def store(at, value):
        vm.mem_write(at, struct.pack('<Q', value))

    def load(at):
        return struct.unpack('<Q', vm.mem_read(at, 8))[0]

    reg = vm.reg_read
    write = vm.reg_write
    store(OBJ, VT)
    store(VT+8, DELETE)
    store(SELF, 0x11111111)
    store(SELF+16, 0x22222222)
    helpers = {addr: name for name, addr in methods.items()}
    events, visited = [], set()

    def on_instruction(machine, address, size, context):
        if entry <= address < entry+len(code):
            visited.add(address)
            return
        if address == DELETE:
            require(reg(arg0) == OBJ, 'wrong cleanup receiver')
            events.append('cleanup')
            write(result, 0xabcdef01)
        else:
            method = helpers.get(address)
            require(method is not None and load(SLOT) == 0, 'unknown emitter or source slot retained')
            events.append(method)
            if method == 'diagnostic':
                require((reg(arg1), reg(arg2)) == (load(SELF+16), load(SELF)), 'wrong diagnostic fields')
                machine.emu_stop()
                return
            local = reg(arg1)
            require(reg(arg0) == SELF and reg(arg3) == STREAM and reg(sp) <= local < STACK-8
                    and load(local) == OBJ, 'incorrect helper arguments or local owner')
            require(reg(arg2) == (architecture if is_arm or method == KINDS[3] else architecture & 255),
                    'wrong architecture forwarding')
            if consumed:
                store(local, 0)
            write(result, STATUS)
        # Only the helper result and the unique_ptr state are simulated.
        if is_arm:
            write(pc, reg(arm.UC_ARM64_REG_LR))
        else:
            top = reg(sp)
            write(sp, top+8)
            write(pc, load(top))

    vm.hook_add(uc.UC_HOOK_CODE, on_instruction)
    cases = []
    for kind, name in enumerate(KINDS):
        for flags in (0, 1, 0xff00, 0xff01):
            for architecture in (0, 0x34, 0xff, 0x1234):
                for consumed in ((False, True) if kind == 0 else (False,)):
                    events.clear()
                    store(SLOT, OBJ)
                    vm.mem_write(OBJ+0x46, struct.pack('<H', flags | kind << 1))
                    for register, value in zip((arg0, arg1, arg2, arg3), (SELF, SLOT, architecture, STREAM)):
                        write(register, value)
                    if is_arm:
                        write(sp, STACK)
                        write(arm.UC_ARM64_REG_LR, RETURN)
                    else:
                        write(sp, STACK-8)
                        store(STACK-8, RETURN)
                    vm.emu_start(entry, RETURN, count=96)
                    expected = [name] + ([] if consumed or kind == 1 else ['cleanup'])
                    require(events == expected and load(SLOT) == 0, f'unexpected ownership path for {name}')
                    status = None
                    if kind != 1:
                        status = reg(result) & 0xffffffff
                        require(reg(pc) == RETURN and reg(sp) == STACK and status == (0 if kind == 3 else STATUS),
                                'wrapper failed to restore stack or preserve status')
                    cases.append(dict(kind=kind, flags=flags, architecture=architecture, consumed=consumed,
                                      calls=events.copy(), status=status))
    return dict(entry=hex(entry), sha256=sha256(code).hexdigest(), visited=len(visited),
                helpers={k: hex(v) for k,v in methods.items()}, substitutions=substitutions, cases=cases)


def compare(root):
    native, rosetta = (replay(root, flag) for flag in (True, False))
    require(native['cases'] == rosetta['cases'], 'dispatch, cleanup or status mismatch')
    return dict(arm64e=native, rosetta=rosetta, matching_cases=len(native['cases']))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('root', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    report = compare(args.root)
    with args.output.open('x', encoding='utf8') as fp:
        json.dump(report, fp, indent=2)
    print(json.dumps(dict(cases_per_architecture=report['matching_cases'],
                          instructions=[report[k]['visited'] for k in ('arm64e', 'rosetta')])))
