"""Check AIRNT results against the 26B131 Rosetta Metal reader and key constructor.

Used by metallib_keys.py --replay. Only the identified spliced Metal image is
executed. The archive is read as data in a separate, non-executable mapping.
"""

from hashlib import sha256
import struct

import unicorn as uc
from unicorn import x86_const as x86

from metallib_native import kc


METAL_SHA256 = 'e583807671d749b1dc2ea9749f3d9f0bcbc488ba9e062238b4a56c06664b5ac1'
READ_HASH_TABLE = 0x7ff8177641d7
DESERIALIZE = 0x7ff817764541
CONTAINER_BLOCK = 0x7ff81776e2ff
AIRNT_BLOCK = 0x7ff81776e523
CONSTRUCTOR = 0x7ff817672d30
MSG_SEND = 0x7ff840055668
RESERVE = 0x7ff817672830
PUSH_ROW = 0x7ff8177650c0
ALLOCATE = 0x7ff8178ba53a
FREE = 0x7ff8178ba468
DELETE = 0x7ff8178ba210
SHA256 = 0x7ff8178b9d6c

SCRATCH = 0x10000000
STACK = SCRATCH + 0x1fff8
ARCHIVE = 0x20000000
STOP = 0x30000000
READ, ERROR, EMIT = STOP + 16, STOP + 32, STOP + 48
ARGS = (x86.UC_X86_REG_RDI, x86.UC_X86_REG_RSI, x86.UC_X86_REG_RDX,
        x86.UC_X86_REG_RCX, x86.UC_X86_REG_R8, x86.UC_X86_REG_R9)


class MetalReplay:
    def __init__(self, path):
        binary = path.read_bytes()
        if sha256(binary).hexdigest() != METAL_SHA256:
            raise ValueError('expected 26B131 Rosetta Metal 48F171CD-FACE-36BC-B493-35D09729952E splice')
        self.verified = 0
        self.machine = machine = uc.Uc(uc.UC_ARCH_X86, uc.UC_MODE_64)
        for segment in kc.parse_image(binary, 0)['segments']:
            if segment['name'] not in ('__TEXT', '__DATA_CONST'):
                continue
            address, offset, size = (segment[k] for k in ('vmaddr', 'fileoff', 'filesize'))
            page = address & ~4095
            flags = uc.UC_PROT_READ | (uc.UC_PROT_EXEC if segment['name'] == '__TEXT' else 0)
            machine.mem_map(page, (address - page + size + 4095) & ~4095, flags)
            machine.mem_write(address, binary[offset:offset + size])
        machine.mem_map(SCRATCH, 0x20000, uc.UC_PROT_READ | uc.UC_PROT_WRITE)
        machine.mem_map(ARCHIVE, 0x800000, uc.UC_PROT_READ)
        machine.mem_map(STOP, 4096, uc.UC_PROT_EXEC)
        machine.mem_map(MSG_SEND & ~4095, 4096, uc.UC_PROT_READ)
        # The only message sent by these two methods is ReadHashTable:... .
        machine.mem_write(MSG_SEND, struct.pack('<Q', READ_HASH_TABLE))
        for address in (READ, ERROR, EMIT, ALLOCATE, FREE, DELETE, RESERVE, PUSH_ROW, SHA256):
            machine.hook_add(uc.UC_HOOK_CODE, self.helper, None, address, address)

    def helper(self, machine, address, size, user):
        sp = machine.reg_read(x86.UC_X86_REG_RSP)
        first, second, third, fourth, fifth, sixth = (machine.reg_read(r) for r in ARGS)
        result = 0
        if address == READ:
            if second + third > self.limit:
                raise ValueError('Metal requested data past the slice')
            result = ARCHIVE + second
        elif address == ERROR:
            raise ValueError(f'Metal reported AIRNT error {second}')
        elif address == PUSH_ROW:
            # First vector insertion, with one parent pending per child call.
            if any(machine.mem_read(first, 24)):
                raise ValueError('unexpected AIRNT path depth')
            slot = SCRATCH + 0x500
            machine.mem_write(slot, bytes(machine.mem_read(second, 8)))
            machine.mem_write(first, struct.pack('<QQQ', slot, slot + 8, slot + 8))
            result = slot + 8
        elif address == ALLOCATE:
            if first not in (192, 24):
                raise ValueError(f'unexpected Metal component allocation {first}')
            result = SCRATCH + (0x1000 if first == 192 else 0x1100)
        elif address == EMIT:
            # The two real forwarding blocks have applied the hash-width check
            # and rearranged the arguments for loadAirntBlocksForSlice.
            count, hashes, tools, pos = third, fourth, fifth, sixth
            if count != 4:
                raise ValueError(f'Metal emitted {count} components')
            ranges = (pos, *struct.unpack('<3Q', machine.mem_read(sp + 8, 24)))
            if ranges in self.emitted:
                raise ValueError('Metal emitted a duplicate executable')
            self.emitted[ranges] = (bytes(machine.mem_read(hashes, 32 * count)),
                                    bytes(machine.mem_read(tools, 4 * count)))
            result = 1
        elif address == RESERVE:
            if second != 4:
                raise ValueError('unexpected key vector capacity')
            vector = SCRATCH + 0x2000
            machine.mem_write(first, struct.pack('<QQQ', vector, vector, vector + 32 * second))
        elif address == SHA256:
            if second != 128:
                raise ValueError(f'Metal hashed {second} bytes')
            machine.mem_write(third, sha256(machine.mem_read(first, second)).digest())
            result = third
        # FREE and DELETE release fixed scratch slots reused on the next call.
        machine.reg_write(x86.UC_X86_REG_RAX, result)
        machine.reg_write(x86.UC_X86_REG_RSP, sp + 8)
        machine.reg_write(x86.UC_X86_REG_RIP, struct.unpack('<Q', machine.mem_read(sp, 8))[0])

    def call(self, entry, *args):
        machine = self.machine
        for register, value in zip(ARGS, args):
            machine.reg_write(register, value)
        # System V AMD64 entry stack alignment and overflow arguments.
        sp = STACK - 0x100
        machine.reg_write(x86.UC_X86_REG_RSP, sp)
        stack = (STOP, *args[6:])
        machine.mem_write(sp, struct.pack(f'<{len(stack)}Q', *stack))
        try:
            machine.emu_start(entry, STOP, count=500_000)
        except uc.UcError as exc:
            raise ValueError(f'Metal stopped at {machine.reg_read(x86.UC_X86_REG_RIP):#x}: {exc}') from exc
        if machine.reg_read(x86.UC_X86_REG_RIP) != STOP:
            raise ValueError('Metal replay exceeded instruction budget')
        return machine.reg_read(x86.UC_X86_REG_RAX)

    def __call__(self, data, hash_offset, paths):
        from metallib_keys import function_key

        self.emitted = {}
        self.limit = len(data)
        if self.limit > 0x800000:
            raise ValueError('slice exceeds Metal replay mapping')
        machine = self.machine
        machine.mem_write(ARCHIVE, data)
        # Supply each block's invoke pointer and the captured downstream block.
        reader, error, handler, bridge, output = (SCRATCH + i * 64 for i in range(5))
        for block, invoke, next_block in ((reader, READ, 0), (error, ERROR, 0),
                                           (handler, CONTAINER_BLOCK, bridge),
                                           (bridge, AIRNT_BLOCK, output), (output, EMIT, 0)):
            machine.mem_write(block + 16, struct.pack('<QQQ', invoke, 0, next_block))
        # Start at the actual LC_NOTE payload, in separate-header mode.
        if not self.call(DESERIALIZE, 0, 0, hash_offset, 16, 0, reader, error, handler):
            raise ValueError('Metal rejected the hash table')
        if not paths or self.emitted.keys() != paths.keys():
            raise ValueError('Metal executable and reflection ranges differ from parsed ranges')
        key, hashes, tags = SCRATCH + 0x3000, SCRATCH + 0x3100, SCRATCH + 0x3200
        for ranges, (payload, tools) in self.emitted.items():
            components = paths[ranges]
            if (payload != b''.join(h for _, h in components)
                    or struct.unpack('<4I', tools) != tuple(t for t, _ in components)):
                raise ValueError('Metal component bytes or tool order disagree')
            machine.mem_write(hashes, payload)
            machine.mem_write(tags, tools)
            machine.mem_write(key, bytes(80))
            self.call(CONSTRUCTOR, key, hashes, tags, 4)
            mask, = struct.unpack('<Q', machine.mem_read(key, 8))
            if (mask, machine.mem_read(key + 24, 32).hex()) != function_key(components):
                raise ValueError('Metal constructor mask or digest mismatch')
            self.verified += 1
