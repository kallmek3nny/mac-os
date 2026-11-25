# BCS0 cache defaults and combined FWSEC runner — 2026-11-15

Continues `intel-handoff51.md`. NVIDIA runner details: `3050-handoff50.md`.

Reviewed and selectively integrated isolated commit
`e712dce8777f2f8f713ebd5af0a5897b56924411` (t-dc7e41). The setup, ring prefix,
restoration and self-retain changes were integrated together, preserving the
main checkout's IRQ telemetry, reset, scanout and transport changes.

## Cache behavior

- `IntelGtMocs.hpp` validates stable inherited TGL UC3: global entry 0x400c is
  5 and the upper L3 lane at 0xb024 is 0x10. Global cache tables are read only.
- Stage 2 captures cache/default state. Stages 3–5 program CMD_CCTL with the
  source-backed masked value 0x3fff0306 through the semantics writer.
- Every ring dispatch revalidates inheritance. An ordinary BLIT_CCTL LRI
  preserves unrelated bits and is bracketed by both required BCS0 barriers.
  The prefix plus BB_START is 36 dwords / 144 bytes. Existing ring geometry
  owns wrap, free-space checks and atomic refusal.
- Ownership is recorded before writes. Pre-submit cache failures use the
  stopped/empty-engine release proof too. IRQ restoration precedes cache
  restoration and resource cleanup. Uncertain restoration retains the service
  and backing; reset loss of reserved CMD bits is deliberately refused.
- The read-only capture tool now requires the new MOCS evidence and cannot
  count older copy-success flags as a pass after cache failure.

The full initialization audit is `phase0-kext/INTEL-GT-WORKAROUNDS.md`.
New v6.12 references and hashes are recorded in `reference/i915/PROVENANCE.md`.
MCR topology/steering and other global GT initialization remain separate work.

## Integration checks so far

- Strict main g++: MOCS **350 checks**, legacy dispatch **30 checks**, zero failures.
- MOCS source/wiring controls: **14 passed**.
- Register-semantics source/wiring controls: **36 passed**.
- Capture tool: **24 passed**, including cache-failure precedence.
- FWSEC runner was already integrated and passed **108 MSVC C++ suites** and
  the full kext syntax gate before this Intel change.

## Combined validation

- **109/109 MSVC C++ suites passed**.
- Full kext Clang syntax gate passed.
- **439/439 register/source checks passed**, no skips.
- Documented-path suite: **33 passed**.
- Full Python regression passed: **1671 tests run, 31 skipped, no failures**.
  Durable log: `step7-results/host-regression-mocs-fwsec-20261115.log`.

The payload verifies **155 source files** byte-for-byte. Tar: 2396160 bytes,
MD5 `2f9bcd38a4de527bf713182a6e5197c9`, SHA-256
`b275f681588363ba9e0b82e8229b6a59072eacf8043e0211054ab46645ce2000`.
ISO: 2473984 bytes, MD5 `ce230c9ad9666c4b17815d10a08f3ee6`, SHA-256
`50b16ebb61e097eec561b4ac1141524282d6bb8c8f1cb7206966be975e9ad0a5`.

The first native retry hit an SSH banner timeout before building. The restored
VM was found powered off after the harness restart; starting that existing VM
restored key-based SSH. No disk conversion was repeated.

**Native kext build, client build and matching-KDK symbol check all pass**, exit
0. Log: `step7-results/native-build-mocs-fwsec-retry-20261115-185733.log`.
Guest directory: `/Users/kenny/nv3050-native-20261115T185740Z`.
The cache header and both firmware runners also parse together with Apple
kernel-mode flags and warnings as errors; log:
`step7-results/native-mocs-fwsec-headers-20261115.log`.

Retrieved bundle/client: `artifacts/gt-build/native-20261115T185740Z.tar.gz`.
Archive SHA-256: `90ee41afbea184fcd7dc07b794d9ae44e767b47761b424aa97f017b6661a3b59`.
The matching `step7-results/native-manifest-20261115T185740Z.json` records
**156 source hashes** (155 payload files plus the client), verified against
the guest and current checkout. Retrieved binary/plist hashes also match.
Durable host logs: `step7-results/host-msvc-mocs-fwsec-20261115.log` and
`step7-results/host-syntax-mocs-fwsec-20261115.log`.

Real GPU execution remains unverified. Main-checkout integrations are
uncommitted alongside the preserved pre-existing edits.

## Next continuation, isolated from this checkpoint

The user requested further coding while the final gate ran:

- **t-d3fc58, integrated:** source-backed TGL topology decoding and a masked
  MCR steering plan selecting the lowest enabled instance. Current verification
  is in `intel-handoff53.md`; it adds no live global writes.
- **t-24dd4f:** NVIDIA container metadata/release checks are committed as
  `8641b4b40a22bc626a00680ed1555eb60c76e8ed` in the existing NVIDIA worktree.
  They reuse the bounded ELF walker, select version/image/GA10x signature,
  and compare the expected release exactly before selecting the payloads.
  It is now integrated; see `3050-handoff51.md` for current verification.
- **t-579d56, active:** a normal-boot prefix coordinator in the NVIDIA worktree,
  composing FWSEC, source-backed GSP reset/LibOS preparation and SEC2 Booter
  execution. It is separate from the complete checkpoint above.

The isolated metadata suite passes **297 checks**, with **45** RM-image
regression checks and native kernel-mode header syntax passing. The real
recovered image reports 595.84; the new helper accepts an expected 595.84 and
refuses 570.144 and 610.57.04 with unchanged outputs. These checks establish
release identity, not firmware authentication or a compatible complete boot set.
