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
