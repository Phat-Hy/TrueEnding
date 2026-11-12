/* =============================================================================================
 * 5c.46 AP-EZ: the PPC SPR shims and the two compiler intrinsics - the 10 symbols of the 36 that
 * have NO body anywhere in the tree (AP-EZ's provenance census: group D).
 *
 * `PPCHalt`, `PPCMfhid0`, `PPCMfhid2`, `PPCMfl2cr`, `PPCMfmsr`, `PPCMthid2`, `PPCMtl2cr`,
 * `PPCMtmsr`, `__cntlzw`, `__fabs`. The SPR eight are 2-3 lines each: read or write a modelled
 * register that starts at 0 and is only ever written by the guest (part 5 of tls_platform.h).
 * The intrinsics are MWCC's, and `__fabs` is NOT trivial - see the note above its definition.
 *
 * `PPCMtdec`, `PPCMffpscr` and `PPCMtfpscr` are here for a different reason: they are NOT in the
 * link's 224 CODE symbols, and the platform layer defines them because two TRANSCRIBED bodies call
 * them (`src/OSAlarm.c`'s SetTimer -> PPCMtdec, `src/OSError.c`'s OSSetErrorHandler ->
 * PPCMffpscr/PPCMtfpscr). That is the difference between "a symbol the census names" and "a symbol
 * the transcription needs", and it is stated rather than discovered.
 * ============================================================================================= */
#include "tls_platform.h"
#include "tls_be.h"          /* AP-FJ: tls_be32_st, for the scratchpad the dcbz_l model zeroes */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* ---- the modelled register file (part 5): zero at reset, written only by the guest ---------- */
static u32 s_msr;
static u32 s_hid0;
static u32 s_hid2;
static u32 s_l2cr;
static u32 s_fpscr;
static u32 s_dec;

u32  tls_platform_msr(void)            { return s_msr; }
void tls_platform_set_msr(u32 v)       { s_msr = v; }
u32  tls_platform_hid0(void)           { return s_hid0; }
/* 5c.46 AP-FI: the writer. `s_hid0` reads 0 at reset, which is what makes a cache-enable routine
 * conclude "the caches are off" and turn them on - the correct reading for a port whose memory is
 * coherent and whose caches are the host's. */
void tls_platform_set_hid0(u32 v)      { s_hid0 = v; }
u32  tls_platform_hid2(void)           { return s_hid2; }
void tls_platform_set_hid2(u32 v)      { s_hid2 = v; }
u32  tls_platform_l2cr(void)           { return s_l2cr; }
void tls_platform_set_l2cr(u32 v)      { s_l2cr = v; }
u32  tls_platform_fpscr(void)          { return s_fpscr; }
void tls_platform_set_fpscr(u32 v)     { s_fpscr = v; }
u32  tls_platform_decrementer(void)    { return s_dec; }
void tls_platform_set_decrementer(u32 v) { s_dec = v; }

/* ---- MSR: the guest model ---------------------------------------------------------------- */
/* mfmsr / mtmsr. MSR bit 15 (0x8000) is EE and is ALIASED to the interrupt model, so
 * OSDisableInterrupts and a bare PPCMtmsr(msr & ~0x8000) cannot disagree. MSR bit 13 (0x2000) is
 * FP, which OSSetCurrentContext raises and lowers (src/OSContext.c). Nothing else in the register
 * is modelled: the port has no translation, protection or endianness (MSR[LE]) state to represent,
 * and every guest read of it is a test of exactly those two bits. */
/* =============================================================================================
 * 5c.46 AP-FJ: THE LOCKED L1 SCRATCHPAD - `ppc_dcbz_l` transcribed, and the ONE place in this layer
 * where a cache instruction is not a no-op.
 *
 * `fn_805ED2C0` (`src/OSCache.c`, retail 0x805ED2C0) ends with 512 `dcbz_l` over
 * 0xE0000000..0xE0004000. In the runner the emitter turns that instruction into
 * `ppc_dcbz_l(cpu, ea, cia)` (`tools/DolRecomp/src/cpu/cpu.c:1027`), whose model is:
 *
 *     if MSR[PR]                  -> program exception (PRIV)
 *     if HID2[LCE] == 0           -> program exception (ILLEGAL)
 *     block = ea & ~31 ; slot = (block >> 5) & 511
 *     hit   = valid[slot] && tag[slot] == block
 *     first = hit && !HID2[DCHERR]
 *     if (hit) { HID2 |= DCHERR ; if (first && HID2[DCHEE] && MSR[EE] && MSR[ME]) MACHINE CHECK }
 *     else     { valid[slot] = 1 ; tag[slot] = block }
 *     zero the 32 bytes at `block`
 *
 * THE THREE DECISIONS, each stated because each is a place a "reasonable" reimplementation differs:
 *
 * 1. THE EAGER ZERO OF MAIN MEMORY IS KEPT. On hardware `dcbz_l` allocates the block in the LOCKED
 *    cache and main memory is untouched until a later eviction; the runner zeroes the mapped
 *    scratchpad bytes immediately, and the port does the same because THE RUNNER IS THE ACCEPTED
 *    REFERENCE. A port that modelled the write-back instead would read different bytes at
 *    0xE0000000 for a while, and this layer has no eviction model to make it converge.
 * 2. THE MACHINE CHECK IS A NAMED FATAL, not an exception (tls_platform.h, part 6). The retail path
 *    cannot take it: `fn_805ED390` disables interrupts before calling, and the check needs MSR[EE].
 * 3. THE PRIVILEGE AND LCE CHECKS ARE NAMED FATALS TOO, for the same reason - on hardware both are
 *    program exceptions and this layer has none. Neither is reachable from the port's own bodies:
 *    `fn_805ED2C0` sets HID2[LCE] itself, three instructions before the first `dcbz_l`.
 *
 * The region is 64 KiB (the runner's `g_locked_cache`) and the tag array covers its first 16 KiB,
 * which is all 512 slots `(block >> 5) & 511` can address.
 * ============================================================================================= */
static u32 s_lc_tag[TLS_LOCKED_CACHE_BLOCKS];
static u8  s_lc_valid[TLS_LOCKED_CACHE_BLOCKS];
/* AP-GL: how many dcbis the layer has executed - LCDisable walks 512 blocks and the count is the
 * only way a case can tell 512 from 511 without reading an array it would have to seed 512 slots of. */
static unsigned s_lc_dcbi_calls;

void tls_platform_lc_reset(void) {
    unsigned i;
    s_lc_dcbi_calls = 0u;
    for (i = 0; i < TLS_LOCKED_CACHE_BLOCKS; ++i) {
        s_lc_tag[i] = 0u;
        s_lc_valid[i] = 0u;
    }
}

u32 tls_platform_lc_valid_count(void) {
    u32 n = 0u, i;
    for (i = 0; i < TLS_LOCKED_CACHE_BLOCKS; ++i)
        if (s_lc_valid[i])
            ++n;
    return n;
}

int tls_platform_lc_valid(int slot) {
    if (slot < 0 || (u32)slot >= TLS_LOCKED_CACHE_BLOCKS) return 0;
    return s_lc_valid[slot] ? 1 : 0;
}

u32 tls_platform_lc_tag(int slot) {
    if (slot < 0 || (u32)slot >= TLS_LOCKED_CACHE_BLOCKS) return 0u;
    return s_lc_tag[slot];
}

/* 5c.46 AP-FV: the DMA queue registers. 5c.46 AP-GC: and THE TRANSFER - see `tls_platform.h` for
 * what each word holds, why U is main memory and L is the locked cache, and why the trigger is the
 * L write. This block is the whole of the engine: ONE primitive that moves bytes, called from the
 * register write that starts it and from the harness's transcription of the tree's `fn_805ED460`. */
static u32 s_dma_u;
static u32 s_dma_l;
static unsigned s_dma_transfers;

u32  tls_platform_dma_u(void)          { return s_dma_u; }
void tls_platform_set_dma_u(u32 v)     { s_dma_u = v; }
u32  tls_platform_dma_l(void)          { return s_dma_l; }
unsigned tls_platform_dma_transfers(void) { return s_dma_transfers; }

void tls_platform_dma_decode(struct tls_platform_dma* out) {
    u32 blocks = ((s_dma_u & TLS_DMA_U_COUNT) << 2) | ((s_dma_l & TLS_DMA_L_COUNT) >> 2);
    if (blocks == 0u)
        blocks = TLS_DMA_MAX_BLOCKS;              /* 0 IS 128 - `fn_805ED460` relies on it */
    out->blocks = blocks;
    out->bytes  = blocks * TLS_DMA_BLOCK_BYTES;
    out->lc     = s_dma_l & ~(u32)TLS_DMA_L_CTRL;
    out->mem    = TLS_GUEST_MEM1_BASE | (s_dma_u & TLS_DMA_U_ADDR);   /* the physical -> KSEG0 */
    out->load   = (s_dma_l & TLS_DMA_L_LOAD) ? 1 : 0;
    out->started = (s_dma_l & TLS_DMA_L_START) ? 1 : 0;
}

void tls_platform_lc_dma(u32 lc, u32 mem, u32 blocks, int load) {
    u32 lca = lc & ~(u32)TLS_DMA_L_CTRL;   /* the low five bits are fields, never address */
    u64 off, n;
    if (blocks == 0u)
        blocks = TLS_DMA_MAX_BLOCKS;
    else if (blocks > TLS_DMA_MAX_BLOCKS)
        tls_platform_halt("locked-cache DMA: the decoded block count is above 128 - the two fields "
                          "carry 7 bits and this layer's decode produced more, which cannot happen "
                          "from a transcription of the two retail masks");
    n = (u64)blocks * TLS_DMA_BLOCK_BYTES;
    if (lca < TLS_GUEST_LOCKED_BASE || lca >= TLS_GUEST_LOCKED_BASE + TLS_GUEST_LOCKED_SIZE)
        tls_platform_halt("locked-cache DMA: the locked-cache address is outside the 64 KiB "
                          "scratchpad this layer maps at 0xE0000000 (a KSEG0 address in the LX slot "
                          "means the two words were transcribed the wrong way round)");
    off = (u64)lca - TLS_GUEST_LOCKED_BASE;
    if (off + n > (u64)TLS_GUEST_LOCKED_SIZE)
        tls_platform_halt("locked-cache DMA: the transfer runs past the end of the 64 KiB locked "
                          "scratchpad - this layer has no eviction model to absorb it");
    if (!tls_host_guest_committed(mem) || !tls_host_guest_committed(mem + (u32)n - 1u))
        tls_platform_halt("locked-cache DMA: the main-memory range is not committed host memory - "
                          "a guest DMA to nothing is a wild write here, not a differing word");
    if (load)
        tls_platform_copy((void*)(uintptr_t)lca, (const void*)(uintptr_t)mem, (unsigned)n);
    else
        tls_platform_copy((void*)(uintptr_t)mem, (const void*)(uintptr_t)lca, (unsigned)n);
    /* a SYNCHRONOUS engine leaves the queue empty - `fn_805ED5A0`'s only operand is this field */
    s_hid2 &= ~TLS_HID2_DMAQL;
    ++s_dma_transfers;
}

void tls_platform_set_dma_l(u32 v) {
    struct tls_platform_dma d;
    s_dma_l = v;
    tls_platform_dma_decode(&d);
    if (!d.started)
        return;                       /* L written without the enable: the pair is armed only */
    tls_platform_lc_dma(d.lc, d.mem, d.blocks, d.load);
}

u32 tls_platform_lc_dcbi_calls(void) { return (u32)s_lc_dcbi_calls; }

void tls_platform_lc_seed_valid(u32 blocks) {
    u32 i;
    if (blocks > TLS_LOCKED_CACHE_BLOCKS) blocks = TLS_LOCKED_CACHE_BLOCKS;
    for (i = 0; i < blocks; ++i) {
        s_lc_valid[i] = 1u;
        s_lc_tag[i] = i;
    }
}

void tls_platform_lc_dcbi(u32 ea) {
    /* `dcbi` on a guest address inside the locked cache INVALIDATES that 32-byte block. The address
     * the retail passes is `0xFFFFE000 + i*32` - the KSEG2 sign-extension of 0xE0000000 - so the
     * offset is taken modulo the 64 KiB region, which is what `dcbz_l` does with its own `(block >> 5)
     * & 511` and what makes the two agree about which slots exist. */
    u32 off = (ea - 0xE0000000u) & (TLS_GUEST_LOCKED_SIZE - 1u);
    u32 slot = off >> 5;
    ++s_lc_dcbi_calls;
    if (slot < TLS_LOCKED_CACHE_BLOCKS) {
        s_lc_valid[slot] = 0u;
        s_lc_tag[slot] = 0u;
    }
}

void tls_platform_lc_dcbz_l(u32 ea, u32 cia) {
    u32 block = ea & ~31u;
    u32 slot = (block >> 5) & (TLS_LOCKED_CACHE_BLOCKS - 1u);
    int hit, first_hit_error;
    u32 i;

    (void)cia;                            /* the model's exception carries it; the halts do not */
    if (s_msr & TLS_MSR_PR)
        tls_platform_halt("dcbz_l: MSR[PR] is set - a privileged instruction in problem state, "
                          "and this layer has no program exception");
    if ((s_hid2 & TLS_HID2_LCE) == 0u)
        tls_platform_halt("dcbz_l: HID2[LCE] is clear - an illegal instruction on the guest, and "
                          "this layer has no program exception");

    hit = s_lc_valid[slot] && s_lc_tag[slot] == block;
    first_hit_error = hit && (s_hid2 & TLS_HID2_DCHERR) == 0u;
    if (hit) {
        s_hid2 |= TLS_HID2_DCHERR;
        if (first_hit_error && (s_hid2 & TLS_HID2_DCHEE) && (s_msr & TLS_MSR_EE) &&
            (s_msr & TLS_MSR_ME))
            tls_platform_halt("dcbz_l: a HIT on an already-locked block with HID2[DCHEE] and "
                              "MSR[EE]|MSR[ME] - the machine check this layer has no model for");
    } else {
        s_lc_valid[slot] = 1u;
        s_lc_tag[slot] = block;
    }

    /* the 32 bytes the instruction zeroes - in the mapped scratchpad, at the guest's own address */
    for (i = 0; i < 32u; i += 4u)
        tls_be32_st((void*)(uintptr_t)(block + i), 0u);
}

/* ---- AP-FJ: the hints and the BAT pair `fn_805ED2C0` touches -------------------------------- */
/* Both are hints with nothing to do on a coherent host, and both are EMPTY CALLS rather than macros
 * so the compiler cannot delete the guest's 1 024-iteration loop and cannot reorder across them. */
void tls_platform_cache_touch(u32 ea)       { (void)ea; }
void tls_platform_cache_block_store(u32 ea) { (void)ea; }

/* DBAT3: modelled registers, written by the guest and read by nothing yet. The runner SKIPS these
 * two instructions (recomp/replacements.c's fallback), so modelling them is a superset of the
 * reference that no compared observable can see; the getters exist for the test. */
static u32 s_dbat3l;
static u32 s_dbat3u;
void tls_platform_set_dbat3l(u32 v) { s_dbat3l = v; }
void tls_platform_set_dbat3u(u32 v) { s_dbat3u = v; }
u32  tls_platform_dbat3l(void)      { return s_dbat3l; }
u32  tls_platform_dbat3u(void)      { return s_dbat3u; }

u32 PPCMfmsr(void) { return tls_platform_msr(); }

void PPCMtmsr(u32 val) { tls_platform_set_msr(val); }

u32 PPCMfhid0(void) { return tls_platform_hid0(); }

/* ==== 5c.46 AP-FI: THE HID0 TRIO'S THREE INTRINSICS ==========================================
 * `DCEnable` / `ICEnable` / `ICFlashInvalidate` (`src/OSCache.c`, retail 0x805ED140 / 0x805ED2A0 /
 * 0x805ED290) each hold their own `mfspr HID0 ... mtspr HID0` pair, and the MWCC builtins they
 * spell are `PPCMthid0`, `PPCSync` and `PPCIsync`. The tree declares the six accessors it uses at
 * the top of `src/OSCache.c` and NOT these three, and a census over `src/` finds zero uses of the
 * names - so this is the layer's own dependency, not the census's (AP-EZ lesson (ppp)).
 *
 * THE BARRIERS ARE EMPTY FUNCTIONS, AND THAT IS A STATEMENT RATHER THAN AN OMISSION. `sync` orders
 * memory accesses and `isync` discards prefetched instructions; on a coherent host neither has
 * anything to do, but the COMPILER must still not move the `PPCMfhid0()` read across the
 * `PPCMthid0()` write. A real (non-inlined) call is that barrier; a macro or an empty inline body
 * would not be. */
void PPCMthid0(u32 v) { tls_platform_set_hid0(v); }
void PPCSync(void) { }
void PPCIsync(void) { }

u32 PPCMfhid2(void) { return tls_platform_hid2(); }
void PPCMthid2(u32 v) { tls_platform_set_hid2(v); }
u32 PPCMfl2cr(void) { return tls_platform_l2cr(); }
void PPCMtl2cr(u32 v) { tls_platform_set_l2cr(v); }

/* The decrementer: a counter, never an exception (part 1). SetTimer programs it; nothing fires. */
void PPCMtdec(u32 val) { tls_platform_set_decrementer(val); }

u32 PPCMffpscr(void) { return tls_platform_fpscr(); }
void PPCMtfpscr(u32 v) { tls_platform_set_fpscr(v); }

/* ---- PPCHalt: `sync; nop; b .` - a stop, and the harness owns what a stop means ------------ */
void PPCHalt(void) { tls_platform_halt("PPCHalt"); }

/* ---- the two MWCC intrinsics -----------------------------------------------------------------
 * `__cntlzw(x)` is the number of leading zero bits of a 32-bit value, with 0 -> 32. MWCC's
 * definition, and `cntlzw 0` is architecturally defined as 32 on the 750CL, so the zero case is not
 * a special case here; it is the definition.
 *
 * `__fabs` IS NOT TRIVIAL, and this is the measured reason it is worth writing down. The decompiled
 * call sites are `f32 f(f32 v) { return __fabs(v); }` and NO unit declares `__fabs` (AP-EZ's
 * provenance scan: it has no body and no prototype anywhere in the tree - MWCC supplied the builtin
 * declaration). Compiled as-is, C's implicit declaration makes it `int __fabs()`, so
 * `tools/w64devkit/bin/gcc.exe -O1` emits
 *       cvtss2sd %xmm0,%xmm0 ; call __fabs ; cvtsi2ss %eax,%xmm0
 * i.e. it reads the double return out of EAX as an INTEGER. That compiles 990/990 and is silently
 * wrong. The fix is the DECLARATION, force-included into every unit by the build
 * (`port/include/tls_port_types.h`), which is the same layer that already supplies the byte-order
 * contract; this definition is its other half. `__fabs` returns f64 and is exact for an f32 input,
 * so the implicit f32 -> f64 -> f32 round trip the decompiled bodies perform is lossless.
 * ------------------------------------------------------------------------------------------- */
u32 __cntlzw(u32 v) {
    if (v == 0u) return 32u;
    {
        u32 n = 0u;
        while ((v & 0x80000000u) == 0u) { v <<= 1; ++n; }
        return n;
    }
}

f64 __fabs(f64 v) { return fabs(v); }
