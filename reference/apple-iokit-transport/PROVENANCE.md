# Apple user-client structure transport

Read from Apple open-source releases on 2026-11-15. These pinned sources establish
the transport contract; they are not a native build of this project's kext.

| Source | Pinned revision | Relevant lines |
| --- | --- | --- |
| [IOKitUser IOKitLib.c](https://github.com/apple-oss-distributions/IOKitUser/blob/399a99c15580c1907bc515d06e92a9b4886614c0/IOKitLib.c#L1815-L1900) | IOKitUser-100150.120.2, `399a99c15580c1907bc515d06e92a9b4886614c0` | 1841–1847 selects input inline/OOL; 1875–1881 selects output independently; 1893–1897 returns the selected output length |
| [XNU IOUserClient.cpp](https://github.com/apple-oss-distributions/xnu/blob/43a90889846e00bfb5cf1d255cdc0a701a1e05a4/iokit/Kernel/IOUserClient.cpp#L5060-L5105) | xnu-11417.140.69, `43a90889846e00bfb5cf1d255cdc0a701a1e05a4` | 5061–5067 creates input descriptor with kIODirectionOut; 5075–5083 creates output descriptor with kIODirectionIn and publishes its capacity; 5091–5097 dispatches and returns updated length |
| [XNU device_types.h](https://github.com/apple-oss-distributions/xnu/blob/43a90889846e00bfb5cf1d255cdc0a701a1e05a4/osfmk/device/device_types.h#L94-L98) | same XNU revision | 98 declares the 4096-byte io_struct_inband_t |
| [XNU IOMemoryDescriptor.h](https://github.com/apple-oss-distributions/xnu/blob/43a90889846e00bfb5cf1d255cdc0a701a1e05a4/iokit/IOKit/IOMemoryDescriptor.h#L687-L707) | same XNU revision | 689 requires a prepared kIODirectionOut descriptor for readBytes; 700 requires prepared kIODirectionIn for writeBytes; 695–696 and 706–707 give exact signatures |

Consequences for the current Intel ABI:

- COPY request is 65552 bytes and response 65536 bytes: both arrive through
  descriptors, even for a tiny rectangle, because the ABI structures are fixed.
- FILL request is 20 bytes and response 65536 bytes: inline input, descriptor
  output. The persistent-handle and scanout requests/responses fit inline.
- Descriptor pointers are borrowed from XNU for the call. The driver prepares
  and completes the transfers it performs, but does not release those objects.
- Output descriptor capacity and getLength are checked independently before
  narrowing to ABI sizes. Zero-length in-band pointer placeholders are allowed;
  nonempty simultaneous in-band and OOL representations are refused.
- Descriptor input is copied into owned CPU staging. GPU work receives the
  existing fixed ABI, never a user-supplied address or a descriptor directly.
- Descriptor output is copied back only after successful dispatch, with exact
  byte counts checked. A transfer/complete failure is reported as an error.
