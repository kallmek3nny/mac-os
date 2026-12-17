# Experimental Tiger Lake cache bootstrap

The Intel-only bundle attached to the laptop's Tiger Lake iGPU (`8086:9a68`)
and passed stage 1. The existing stage 2 diagnostic build captured the cache
settings on the same laptop and completed a memory/context rehearsal without
submitting GPU work.

| Register | Observed | Experimental value |
| --- | --- | --- |
| PAT index 3, `0x480c` | `0x00000003`, as for all eight PAT entries | `0x00000000`, uncached |
| Global MOCS entry 3, `0x400c` | `0x00000031` | `0x00000005` |
| L3 MOCS pair, `0xb024` | `0x00170013` | `0x00100013`, with the neighboring lower lane preserved |

[Physical laptop diagnostic capture](artifacts/intel-live-20261203-202541/diagnostic-stage2-204249.log)

## Experimental scopes

| Boot argument | Allowed stages | What it tests |
| --- | --- | --- |
| `iggt-experimental-cache=1` | 2 | Headless cache write/readback, memory/context preparation, and restore |
| `iggt-experimental-cache=2` | 2, 3, 4 | The same transaction with inherited firmware scanout, then the boot self-copy and optional on-screen rectangle |

Intel's Tiger Lake PRM describes display fetch through GGTT, whose client
PTEs have no PAT selector. The experiment programs the PRM's PAT 3 and
MOCS 3 for the driver's private copy mappings, preserves the neighboring L3
lane, and leaves the displayable MOCS entry 61 and hardware-reserved entries
alone. This is the architectural basis for testing mode 2 with the panel
active. The firmware-display coexistence path has no physical test yet.
[Intel Tiger Lake PRM volume 6, pages 20–25](https://cdrdv2-public.intel.com/703060/intel-gfx-prm-osrc-tgl-vol06-memory_views-rev2.pdf#page=24)

The driver requires the target PCI ID, exclusive PCI open, no accelerator,
both GT/render forcewake domains, GuC in reset, cold render/copy rings, and
cold rings for each fuse-enabled TGL media engine. No GuC reset is issued.
Media ring reads use the engine's dedicated forcewake domain. Mode 1
additionally requires every display transcoder to be inactive. Both paths
require the exact stable firmware register values in the table above and
recheck each word before its store. A mismatch publishes a refusal.

Each store incurs a restore obligation before issuance. The driver checks
full-word readback, preserves the original words, and restores attempted
words in reverse order. If a word contains neither the original nor the
value this transaction wrote, it leaves the word alone and reports an
unverified restore. For stages 3 and 4 the existing engine release path must
prove stop, empty ring and retirement or validated recovery before the
bootstrap is released. The driver latches the queue off before publishing
the service. Mode 2 is a one-shot boot test, with no runtime blit client.

Pool and scanout table segments must be identical to their host-physical
ranges under the current mapper policy. Both use the PRM's 39-bit client
address limit. The borrowed scanout PTEs are checked against that ceiling
before private leaves are installed.

## Hardware acceptance

1. In the source root on macOS, run `make -C phase0-kext gt-kext gt-blit-tool`
   and `python3 tools/check-kext-macho.py phase0-kext/build/IntelGtAccel.kext --opencore`.
   Keep the known-good stage 1 EFI config and bundle as a recovery pair. Use
   the preexisting OpenCore setup with `DisableIoMapper=true`, the Intel-only
   kext enabled, and `iggt-surface-install=1` absent.
2. Boot `iggt-bringup=2 iggt-experimental-cache=2` and run
   `python3 tools/iggt-capture.py --stage 2`. A pass requires successful
   cache bootstrap, DMA identity, memory/context preparation, cache restore,
   and forcewake release. If refused, capture the full IORegistry properties
   before changing the configuration. The error, blocked ring, GuC status
   and media fuse properties identify which check stopped the pass.
3. After stage 2 passes, boot `iggt-bringup=3 iggt-experimental-cache=2` and
   run `python3 tools/iggt-capture.py --stage 3`. Expect a 4096-byte verified
   copy, fence and CSB retirement, and verified one-shot cleanup.
4. After stage 3 passes, boot `iggt-bringup=4 iggt-experimental-cache=2` and
   run `python3 tools/iggt-capture.py --stage 4`. Verify the white 128-by-128
   rectangle at (32,32) by sight. The capture requires proof that the mapping
   was valid at the fill and that it was dismantled afterward. WindowServer
   may overwrite the one-shot rectangle after the fill.

Stage 5 interrupt submission, persistent surfaces and the long-lived
stage 4 client remain outside the experimental modes. The December 3
register dump came from the earlier diagnostic build.

## Scanout pixel proof and verbose-console interference

For a stage 4 proof boot add `iggt-scanout-verify=1` and temporarily remove
`-v` so the kernel's white text does not paint over the same firmware
framebuffer during readback. Before restarting, tell the operator to watch
for a 128×128 magenta square near (32,32) followed by a white square.

The proof reads RGB pixels and the one-pixel border through a read-only
BAR2 mapping of the original GGTT scanout. This is independent of the GPU's
private PPGTT write. It verifies a magenta transition before trying white.
If the color BLT completes with mismatched pixels while the mapping and
border remain stable, the proof tries the existing copy/upload path. A
mapping or border change stops the run. An intact border and all 16,384 RGB
words in each color are required for PASS.

On the fifth hardware boot, the operator saw a clean magenta square and
identified the scrolling white text crossing it. BAR2 readback matched
16,343 of 16,384 pixels and the border changed. The driver refused the
white phase, so its absence was expected. Cache and DMA cleanup still
passed. The known-good stage 1 configuration was restored for the next
reboot. [Pixel-proof capture](artifacts/intel-live-pixel-proof-20261204-194924/stage4-195216/report.txt)
and [restore log](artifacts/intel-live-pixel-proof-20261204-194924/deploy-stage1.log).
[Intel Tiger Lake Copy Engine reference](https://cdrdv2-public.intel.com/705824/intel-gfx-prm-osrc-tgl-vol-10-copy-engine.pdf)

The quiet retest passed. All 16,384 RGB values matched in both phases, the
one-pixel border stayed unchanged and the scanout mapping and cache values
were restored. The operator saw the white square. No upload fallback ran.
[Quiet hardware capture](artifacts/intel-runtime-candidate-20261204-195719/stage4-200459/report.txt).

## Experimental repeat-submission window

With `iggt-bringup=3 iggt-experimental-cache=2 iggt-experimental-runtime=1`,
the driver first runs the boot copy self-test. It exposes the existing
administrator-only client for 120 seconds only if the self-test, power
management registration, and timer setup succeed. The experiment uses
owned buffers and excludes scanout and persistent-surface installation.

At expiry, the queue stops admitting new work and releases the engine,
cache and DMA through the existing retirement and stopped-engine checks.
Demand sleep takes the same release path. An accepted submission may
finish its bounded fence wait before the timer can acquire the queue lock.
An unverified release is reported and the remaining hardware state is
quarantined. No runtime flags means the previous one-shot behavior.

Run `sudo phase0-kext/build/iggt-blit --self-test` within the window. Keep its
stdout to verify client payloads. After expiry, run
`python3 tools/iggt-capture.py --stage 3` and verify at least two retired
client submissions and a verified release. The boot copy does not count.
On the physical laptop, the privileged self-test passed all eight cases and
48 copy/fill requests. Banded requests generated 342 retired GPU submissions.
The two-minute expiry passed the stopped-engine and idle checks, restored
the original cache words with zero pending restores, and released forcewake.
The test exercises owned buffers within the experimental runtime window.
It does not exercise display presentation through the runtime API or demand
sleep. [Privileged test output](artifacts/intel-runtime-candidate-20261204-195719/runtime-admin-manual.log)
and [post-expiry stage 3 capture](artifacts/intel-runtime-candidate-20261204-195719/stage3-201139/report.txt).

The laptop was returned to its original OpenCore stage 1 configuration
after these tests. The original bundle attached again over SSH.
[Final recovery capture](artifacts/intel-runtime-candidate-20261204-195719/stage1-201315/report.txt).

## Verification at handoff

During the 15-minute coding session the laptop was off. The results below
separate the offline checks from the subsequent hardware session.

The seven Intel-only C++ translation units and the module-info C file
cross-compiled for x86-64 macOS against MacKernelSDK
`3f750085caa17ec3a7880f11c11bf4f48cd6a164`, using Clang with `-Werror`.
The repository syntax gate passed. The focused cache/PPGTT/capture tests
exercise refusal, partial-store rollback, drift, and evidence for a one-shot
test that released its mapping. The broad Python run encountered a stale
prebuilt fill-test executable reporting 55 checks against a floor of 60.
The same fill suite rebuilt directly from the current source passed all 121
checks.

On the next laptop session, macOS natively linked the experimental bundle
and the OpenCore Mach-O validator passed. Mode 2 stage 2 passed on the
physical Tiger Lake iGPU. The capture shows successful cache programming,
DMA identity and memory setup, a zero pending-restore mask, and verified
forcewake release. [Native build validation](artifacts/intel-live-experimental-20261204-190734/validation.log)
and [stage 2 capture](artifacts/intel-live-experimental-20261204-190734/stage2-190948/report.txt).

Mode 2 stage 3 passed the 4,096-byte copy with CSB retirement and verified
cleanup. Mode 2 stage 4 passed the fill and confirmed the scanout mapping was
valid when used and dismantled afterward. The one-shot test reported no
Metal support. The laptop operator reported seeing a square with smaller
squares, described as a honeycomb. That supports a visible panel change
during the test. A uniform white rectangle was the requested output, and
the report does not establish that the pixels matched it.
[Stage 3 capture](artifacts/intel-live-experimental-20261204-190734/stage3-191157/report.txt)
and [stage 4 capture](artifacts/intel-live-experimental-20261204-190734/stage4-191359/report.txt).

After the three experimental boots, the original OpenCore config was restored
byte for byte and the known-good bundle passed stage 1 again. The existing
per-user HeliPort LaunchAgent now opens the installed app directly at login.
On that recovery boot, launchd reported one run with exit 0, the HeliPort
process started, and SSH was reachable over the laptop's active interface.
[Recovery capture](artifacts/intel-live-experimental-20261204-190734/stage1-191634/report.txt)
and [login verification](artifacts/intel-live-experimental-20261204-190734/heliport-login-verified.log).
