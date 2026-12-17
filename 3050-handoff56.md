# GA107 GSP-RM 610.57.04 initialization payloads

`phase0-kext/NVGspInitPayload610.hpp` builds the two payloads used by the
existing completion runner. It writes the 952-byte `GspSystemInfo` image
from PCI and host facts for a bare-metal, muxless, secondary GA107. The
memory resources are CPU physical BAR addresses. The encoder preserves
the NVIDIA PCI domain/bus/device encoding and uses the GA107 PCI config
mirror at `0x88000` with a `0x1000`-byte extent. It emits the source's
`OS_HYPERVISOR_UNKNOWN` value for bare metal.

The registry builder measures and encodes a nonempty owner-supplied table
of DWORD, binary and string entries. It emits an 8-byte table header,
16-byte entries, and table-relative name and blob offsets. It rejects
malformed strings, short or overlapping buffers, and input beyond the
completion runner's single-record limit before writing the output. The
validation helper compares the outgoing bytes against the independently
staged output of these builders. The live owner supplies that reference,
its lifetime, and the registry policy.

## Verification

- Compiled size and offset assertions over declarations extracted from
  OpenRM's `gsp_static_config.h`, `gpu_acpi_data.h`, `g_chipset_nvoc.h`, and
  `g_os_nvoc.h`. The assertions covered every system-info offset the encoder
  writes and the registry header and entry layouts on x86_64.
- `tests/test_nv_gsp_boot_completion.cpp` passed 1,039 checks under MSVC
  C++17 with `/W4 /WX`. The simulated completion run placed both encoded
  payloads in the expected command records. A modified registry payload
  stopped both sends before any GPU or queue write.

The profile leaves optional ACPI display data, SR-IOV, simulation, the
notification surface, console reservations, and platform policy fields
zero. Their absence remains a hardware assumption. The runtime owner still
needs live PCI and host inputs from the same 3050 provider, a registry policy,
a complete VBIOS, DMA mappings, and a physical boot test. The capture kext
does not execute either RPC.
