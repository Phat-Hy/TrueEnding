# AP-CB Stage 2 — implementation plan (ready to execute)

**Status: LANDED 2026‑11‑14 (AP‑CB).** The shared-texture present is the shipped path: field
**96.2 → 78.8 ms**, deep field **147.0 → 125.0 ms**, present **44 → 14 ms**, picture **max 1 LSB**,
gate **PASS attempt 1** at the deliberately re-recorded references. §Outcome below is the record of
how it got there — including the nine configurations that failed first, because that is what made the
last one a measurement instead of a guess.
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

---

## Outcome (AP-CB, 2026-11-14) — implemented, measured, blocked in Dawn

All three changes were written and built; the feature is behind `TLS_AURORA_SHARED=1` and the shipped
path is unchanged. The GPU→GPU handoff **works up to the last step and then faults inside
`webgpu_dawn.dll`**, and the eight measurements below locate it precisely.

**What landed (inert without `TLS_AURORA_SHARED=1`):**

| file | change |
|---|---|
| `tools/aurora_spike/patches/0010-shared-texture-feature.patch` | fork: request `SharedTextureMemoryDXGISharedHandle` + `SharedFenceDXGISharedHandle` **only** when `TLS_AURORA_SHARED` is set |
| `tools/aurora_spike/aurora_live.cpp` | own `ID3D12Device` → 640×480 RGBA8 shared resource + NT handle; dawn imports it; per-frame EFB copy through `gfx::queue_texture_copy`; `tls_aurora_live_shared` / `_shared_wait` / `_shared_stats` |
| `tools/aurora_spike/spike_target.cmake` | link `d3d12 dxgi`, add `lib/` to the include path (dawn's native C++ API is MSVC-mangled and unlinkable from MinGW — patch 0001's rule) |
| `recomp/aurora_live_host.c/.h` | C ABI shim + `tls_aurora_shared_presented()` / `tls_aurora_shared_wait()` |
| `recomp/gfx_d3d11.c` | `OpenSharedResource1` + `OpenSharedFence`, probe path, full-screen quad, UV constant buffer; CPU blit retained as the fallback |
| `tools/compile_shaders.py` | `VSFullscreen` + `PSCopyBilinear` (`s_gx_vs_full_bytecode` / `s_gx_ps_copy_bytecode` — the names AP-CD's stale `.inl` already used) |
| `tools/invariant.ps1` | `TLS_AURORA_SHARED` added to the gate's scrub list |

**What the measurements say** (each row is one build+run; runner `2CC5E532…`, DLL `D668E99A…`):

| configuration | result | what it proves |
|---|---|---|
| import + `CreateTexture`, nothing else | 400 frames, exit 0 | the NT-handle import is sound |
| `OpenSharedResource1` in D3D11 | `opened ... 640x480 DXGI format 28` | **the two devices are on the same adapter** — AP-CB §5's named risk is retired |
| import without `ALLOW_SIMULTANEOUS_ACCESS` | dawn **rejects**: `Resource did not have D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS flag` | the flag is mandatory, not optional |
| `BeginAccess`/`EndAccess` around an empty frame | 400 frames, exit 0 | the access calls are fine *by themselves* |
| `qdone` callback, no copy | 200 frames, exit 0 | the completion signal is fine *by itself* |
| EFB→shared copy, no drain | 400 frames, exit 0 | the copy is *recorded* without faulting |
| **copy + drain** | **access violation in `webgpu_dawn.dll`** | the fault is in executing a write into a dawn shared texture |
| `EndAccess` after a real write (4 variants) | **access violation**, same site | dawn's shared-texture release faults once the texture has been written |
| own `CommandEncoder` + `g_queue.Submit` (any timing) | `Device lost: D3D12 closing pending command list failed` | the render worker owns the backend's single command list; only `gfx::queue_texture_copy` is legal |

**Verdict: blocked on the Dawn build, not on this tree.** Dawn is a *prebuilt* MSVC DLL
(`webgpu_dawn.dll`, 10.8 MB) with no source in this checkout, so the fix is not available here. The
remaining candidates, in order of cost:

1. **Build dawn from source** with a fix (or with a newer revision where this path works). That is a
   toolchain project on its own — the reason the prebuilt was chosen (patch 0001).
2. **Write the picture with a recorded render pass** instead of a copy (`begin_color_pass` into the
   shared texture's view). Untested; the recorder exposes `begin_color_pass`, but the copy pipeline
   is not reachable as a recorded draw without new fork surface. **This is the cheapest next probe.**
3. **Abandon GPU→GPU** and take the present cost out of the *readback* instead (a smaller prize,
   inside the current Dawn).

**The prize is still on the table** — the numbers in AP-BT §5j are unchanged and phase 1 is still the
right next phase; it now needs (2) or (1) to finish. Until then the shipped tree is exactly the one
the gate verified, and the field is still 8.9 fps.

---

## Resolution (AP-CB, same session) — the write was the problem, not Dawn

The nine failures in the table above were all real, and the fix came from re-reading aurora's own
public API instead of guessing at Dawn's:

> `aurora/gfx.hpp`: **`register_encoder_task_type`** / **`push_encoder_task`** — *"Invoked on the render
> worker thread with the frame's command encoder, positioned between two render passes. The callback
> may begin/end compute passes and record copies on the encoder …"*, plus **`afterSubmit`** — *"Invoked
> on the render worker after the frame command buffer containing the encoder task has been submitted."*

That is the supported way to record GPU work from outside aurora's GX pipeline, and it is what the
stage should have used from the start:

* a host-created `wgpu::CommandEncoder` **always** killed the device (the worker owns the backend's
  single pending command list);
* `gfx::queue_texture_copy` was legal but its execution faulted into a shared texture;
* a copy recorded on **the frame's own encoder, via an encoder task**, executes cleanly.

Two smaller things were needed to make it a present rather than a demo:

1. **A handshake, not a flag.** The task runs on the worker, so at the instant the host asks, the
   frame's command buffer may not be in the queue. Three counters (QUEUED on the host, SUBMITTED in
   `afterSubmit`, COMPLETED in the queue-work-done callback) plus a 50 ms budget make "this frame's
   copy exists" a fact; a frame that misses the budget returns 0 and the layer presents instead.
2. **`wgpuInstanceWaitAny` on the queue-work-done future.** Waiting on the callback's Win32 event
   lands a frame late every time — the callback is only dispatched when the instance's event queue is
   processed — and the counter said so on every single frame: *"did not finish frame 1 (completed 0)"*.
   `WaitAny` blocks on the same completion synchronously and returns 1 immediately.

**Final numbers** (runner `26D07122…`, DLL `24CBBE18…`, one binary, `TLS_PRESENT_SPLIT=1`):

| phase | CPU blit (`TLS_AURORA_SHARED=0`) | shared texture (shipped) |
|---|---|---|
| title 300 | 65.0 ms / 15.4 fps | **29.7 ms / 33.7 fps** |
| field 1890-2190 | 96.2 ms / 10.4 fps | **78.8 ms / 12.7 fps** |
| deep 2400-3400 | 147.0 ms / 6.8 fps | **125.0 ms / 8.0 fps** |
| present per frame | readback 32.6 + blit 11.7 = **44 ms** | copy 9.4 + wait 5.7 = **14 ms** |
| picture vs CPU blit | — | **max 1 LSB** (title: mean |d| 0.0002; field 2863/2864/2865: 0.029/0.033/0.032) |

3000 quad presents, **0 failures, 0 timeouts**. The remaining frame is the guest: CPU 34.6 ms field /
60.2 ms deep, i.e. 44-48 % of it — which is why the critical path now runs through phase 5.
