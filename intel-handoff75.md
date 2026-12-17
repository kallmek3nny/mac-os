# Intel Metal triangle API path — 2026-12-07

The isolated Metal plugin now accepts a bounded BGRA8 render pipeline with one vertex function, one fragment function, one three-vertex triangle, and one color attachment. The pipeline and encoder enforce device ownership, vertex-buffer bounds, normalized coordinates and colors, one draw, clear/store actions, and post-`endEncoding` rejection. The texture readback path preserves the Metal row and pixel layout.

The current triangle implementation is a preparation layer. It validates and consumes the Metal vertex/fragment API shape, rasterizes the three vertices in the plugin process, and sends the resulting BGRA8 surface through the existing GPU-backed BCS `COPY32` selector. It does not submit Gen12 3D state or vertex/fragment shader packets. The existing RCS path still has only the fixed square compute kernel and no reusable 3D shader binaries.

The macOS Tahoe 25G342 build passed with Apple clang and `-Wall -Wextra -Werror`. Native tests passed for compute, clear, triangle interpolation, BGRA byte order, command rejection, and post-encoder lifecycle. The focused Windows Intel tests `test_intel_gt_compute_request`, `test_intel_gt_copy_plan`, and `test_intel_gt_fill` passed. The bundle was ad-hoc signed and verified with `codesign --verify --strict`.

## Physical test

The laptop is currently in Stage 1 with SHA-256 `b3693df788ed65c5e2c93dc19ec7f0ce7fe45305ffa3ae2bb5f189ac67071059` and no runtime window. The existing BCS runtime profile remains staged as `config.metal-clear.plist` with SHA-256 `9662f702586bbfa0beb9ae3a2d5f69ee82d389da702139c4dae8479ab7062b0a`.

The signed bundle and probes are under `/Users/kenny/rcs-experiments/metal-triangle-check.DIZd2U/metal-re/plugin`. The `~/iggt-metal-triangle` wrapper is installed and syntax-checked on the laptop. Run it once from Stage 1 to select the BCS runtime profile, restart, then run it again within the 120-second window. It restores the Stage 1 config before submitting one triangle copy, checks 357 exact BGRA8 pixels and the BCS submission counter, and leaves the old system-wide plugin disabled. No physical triangle run has happened yet because the laptop is still in Stage 1.

The next driver milestone is a source-backed Gen12 RCS 3D packet rehearsal followed by a real shader binary path. The triangle API and BCS copy path must remain isolated until that path has its own retirement and recovery evidence.
