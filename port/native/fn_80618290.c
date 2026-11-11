/* Port of fn_80618290 (0x80618290, 100 B, GXTev.c)
 *   ASM: src/GXTev.c:984
 * GX viewport/projection cache update: copies four floats out of the source record into the GX state
 * block at +0x52C / +0x534 / +0x53C / +0x540 and stores `which` at +0x528, then fills +0x530 and
 * +0x538 from a second pair that depends on `which == 1`, then sets dirty bit 0x08000000. The GX
 * state block is a guest pointer held in .sdata2 at 0x80888718, so it is read, not assumed.
 * Float fields are moved as raw 32-bit patterns; no float arithmetic happens.
 *
 *   lwz r5, __GXData ; lfs f1,0(r3) ; stw r4,0x528(r5) ; lfs f0,0x14(r3) ; stfs f1,0x52c(r5)
 *   lfs f1,0x28(r3) ; stfs f0,0x534(r5) ; lfs f0,0x2c(r3) ; stfs f1,0x53c(r5) ; stfs f0,0x540(r5)
 *   cmpwi r4,1 ; bne else ; [0xc -> 0x530, 0x1c -> 0x538] ; b end ; else [0x8 -> 0x530, 0x18 -> 0x538]
 *   lwz r0,0x5fc(r5) ; oris r0,r0,0x800 ; stw r0,0x5fc(r5)
 */
// PORT-ROW: 0x80618290  tls_native_fn_80618290  void  u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

void tls_native_fn_80618290(CPUState* cpu, u32 src, u32 which) {
    const u32 gx = mem_read32(cpu, 0x80888718u); /* __GXData: a guest pointer in .sdata2 */

    ppc_fp_available_inline(cpu, 0x80618298);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_cr0_s32(cpu, (s32)which, 1);   /* cmpwi r4, 1 */
    u32 v = mem_read32(cpu, src + 0x0u);
    mem_write32(cpu, gx + 0x528u, which);
    ppc_fp_available_inline(cpu, 0x806182A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const u32 f14 = mem_read32(cpu, src + 0x14u);
    ppc_fp_available_inline(cpu, 0x806182A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write32(cpu, gx + 0x52Cu, v);
    ppc_fp_available_inline(cpu, 0x806182A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    v = mem_read32(cpu, src + 0x28u);
    ppc_fp_available_inline(cpu, 0x806182AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write32(cpu, gx + 0x534u, f14);
    ppc_fp_available_inline(cpu, 0x806182B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const u32 f2c = mem_read32(cpu, src + 0x2Cu);
    ppc_fp_available_inline(cpu, 0x806182B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write32(cpu, gx + 0x53Cu, v);
    ppc_fp_available_inline(cpu, 0x806182B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write32(cpu, gx + 0x540u, f2c);

    if (which == 1u) {
    ppc_fp_available_inline(cpu, 0x806182C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        v = mem_read32(cpu, src + 0x0Cu);
    ppc_fp_available_inline(cpu, 0x806182C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        mem_write32(cpu, gx + 0x530u, v);
    ppc_fp_available_inline(cpu, 0x806182C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        v = mem_read32(cpu, src + 0x1Cu);
    ppc_fp_available_inline(cpu, 0x806182CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        mem_write32(cpu, gx + 0x538u, v);
    } else {
    ppc_fp_available_inline(cpu, 0x806182D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        v = mem_read32(cpu, src + 0x8u);
    ppc_fp_available_inline(cpu, 0x806182D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        mem_write32(cpu, gx + 0x530u, v);
    ppc_fp_available_inline(cpu, 0x806182DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        v = mem_read32(cpu, src + 0x18u);
    ppc_fp_available_inline(cpu, 0x806182E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        mem_write32(cpu, gx + 0x538u, v);
    }

    mem_write32(cpu, gx + 0x5FCu, mem_read32(cpu, gx + 0x5FCu) | 0x08000000u);
}
