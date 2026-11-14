# AP-CB Stage 2 — implementation plan (ready to execute)

**Status: approved (owner, 2026-11-14, AP-BT §4/§5h), pre-flighted (AP-BT §5k), not started.**
**Goal:** remove the GPU→CPU→GPU round trip from the present, deleting the readback wait and the
CPU resample. **Measured prize (AP-BT §5j, `TLS_PRESENT_SPLIT`):** readback **5.2–31.5 ms** plus a
**flat 11.7 ms** blit per present = **17 ms at the title, 43 ms in the deep field**. Expected field
frame **127 → ~97 ms** (7.8 → ~10.3 fps) at the window mean, **214 → ~171 ms** at guest 2 100.

## Preconditions — all verified

| precondition | evidence |
|---|---|
| assets boot | `tools/asset_preflight.ps1` PASS (Boot@180, Titl@300, `StoreWatch` 605 564 373, 142 reads) |
| gate green on the current tree | runner `17BFAC11…` PASS attempt 1 (`logs_ap/gate_apbt_instr.log`) |
| the present is measured | `TLS_PRESENT_SPLIT=1` table in §5j |
| the DLL builds from the fork | `ninja -C G:/Program/aurora-spike/build2 libtls_aurora_live.dll` → 355 steps, 67 s, **PASSes the gate attempt 1** at the unchanged references (`logs_ap/gate_dll_rebuild.log`) |
| the re-record is authorised | §4 / §5h, with AP-BR's discipline (two idle-host runs, windows unchanged, `TLS_LAYER=1` re-verified) |

**Two DLL hashes are picture-equivalent:** the gated **`6E7D7182…`** (backed up in
`logs_ap/dll_backup/` and `logs_ap/dll_backup/aurora_runtime/`) and the current rebuild
**`2105601B…`** (58 605 667 B). A source change moves the hash; only the gate decides whether the
picture moved.

## The three changes, in dependency order

### 1. Fork patch: request the feature (aurora is a submodule-like checkout at `G:/Program/aurora-spike/aurora`)

* `lib/webgpu/gpu.cpp` (**verified**: `std::vector<wgpu::FeatureName> requiredFeatures;` at line **881**,
  feature-push chain at **891-896**): add
  `FeatureName::SharedTextureMemoryDXGISharedHandle` **only when an opt-in env var is set**
  (`TLS_AURORA_SHARED=1`). Requesting a feature changes device creation, so the default path must
  stay byte-for-byte the current one until the new path is verified.
* The probe already says the adapter supports it: `shared-texture probe: backend=4
  D3D11Texture2D(adapter=0 …) DXGISharedHandle(adapter=1 …)`. **D3D11-texture sharing is
  unavailable on this adapter**, so Design B (hand aurora the D3D11 back buffer) is out; use Design A
  (a D3D12 shared texture imported by D3D11).
* Capture the edit as `tools/aurora_spike/patches/0010-shared-texture-feature.patch` (the dossier's
  standing rule: an uncommitted fork edit is one `git checkout` from being lost — AP-BW §7).

### 2. DLL side: own the picture in a shared texture (`tools/aurora_spike/aurora_live.cpp`)

* Create a **640×448 RGBA8 `ID3D12Resource`** on `dawn::GetD3D12Device(device)` with
  `ALLOW_SIMULTANEOUS_ACCESS` + `MISC_SHARED_NTHANDLE`; import it through
  `SharedTextureMemory` with the `D3D12Resource` descriptor, then `wgpu::Texture`.
  **Verified**: `GetD3D12Device` at `build\_deps\dawn_prebuilt-src\include\dawn\native\D3D12Backend.h:67`
  and `SharedTextureMemoryD3D12ResourceDescriptor` at `:91` - note Dawn's headers come from the *shared*
  `build\_deps`, not from `build2`.
* Per fed frame, copy `aurora::gfx::efb::present_source()` (reachable via `lib/gfx/efb.hpp:16`, already
  included through `aurora_replay.cpp`) into that texture **on Dawn's queue** — no `Map`, no readback.
* Export the **NT handle** plus a **shared fence** (`ID3D12Fence`, NT handle) and the last signal
  value. New ABI, additive so nothing breaks:
  `tls_aurora_live_shared(uint64_t* texture_handle, uint32_t* w, uint32_t* h, uint64_t* fence_handle)`.
* Keep `tls_aurora_live_readback()` **untouched and working**: `TLS_AURORA_SHOTS`, the harness replay
  readback and `TLS_PRESENT_SPLIT` all still use it (Stage 3 of AP-CB).

### 3. Runner side: open it and draw a quad (`recomp/aurora_live_host.c`, `recomp/gfx_d3d11.c`)

* `OpenSharedResource1` (D3D11.1) on the D3D11 device **once**, re-open only if the handle changes;
  create an SRV. **Check the adapter LUIDs match** between Dawn's D3D12 device and the D3D11 device —
  this is the risk AP-CB §5 named, and if they differ the fix is to create the D3D11 device from
  Dawn's adapter.
* Wait on the shared fence (`ID3D11Device5::OpenSharedFence` + `ID3D11Fence::SetEventOnCompletion`)
  instead of the `Map` wait; if the fence cannot be opened, **fall back to the CPU blit** for that
  frame (never a black frame).
* Draw a full-screen quad: `VSFullscreen` + `PSCopyBilinear` in `tools/compile_shaders.py`, a
  sampler and a dynamic vertex-less draw into the back-buffer RTV. **This is the piece main does not
  have** (the GPU resample lives only on track-b as AP-CD stage 1) - port the idea, not the code.
* Keep everything behind `TLS_AURORA_SHARED=1`; default off, so the shipped path is unchanged and the
  gate stays green while the new path is developed.

## Verification ladder (each rung names its own verdict)

1. `pwsh tools\asset_preflight.ps1` — PASS (unchanged fingerprint).
2. **Picture**: Stage 2 vs the CPU filter on 12 consecutive field frames (`TLS_SHOT_FRAMES`,
   `TLS_SHOT_GUEST=1`), reporting mean |d| and max. **Expect ±1 LSB** (AP-CD measured that for a GPU
   resample on 12/12 frames). Anything larger is a defect, not a re-record.
3. **Re-record** (authorised): two independent runs on an idle host, record both hashes with the
   windows unchanged, and re-verify `TLS_LAYER=1` still reproduces `B4646917…` / `22B1CE31…`.
4. **Gate**: PASS attempt 1 at the new references with the new runner **and** DLL hashes quoted.
5. **Speed**: `pwsh tools\speed_report.ps1 -Log <new run>` — expect the field to move from
   111–127 ms to ~97 ms and the deep-field present from 63 to ~20 ms (feed only).

## Do not

* Do not switch the default path on before rung 4 passes; the shipped tree stays gate-green.
* Do not delete the readback (Stage 3 keeps it).
* Do not accept a picture difference larger than ±1 LSB without treating it as a defect.
* Do not edit the fork without writing the patch first.

## If it stalls on a toolchain detail

The whole prize is 17-43 ms of a 97-127 ms frame; the CPU term (56 ms, still capped at 321 000
blocks) is the other half and is untouched by any of this. A stall here costs one session; the
fallback is always the gated DLL `6E7D7182…` plus the CPU blit, which is exactly the tree as it
stands today.
