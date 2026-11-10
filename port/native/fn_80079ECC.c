/* Port of fn_80079ECC (0x80079ECC, 48 B, game_scenario.c)
 *   ASM: src/game_scenario.c:1162
 * Clears five words of the object at self (0x0, 0x4, 0x8, 0xC, 0x10) and fills five float fields
 * (0x14, 0x18, 0x1C, 0x20) with the .sdata2 constant at 0x80880B40. The stores are interleaved in
 * the assembly and the order is kept: 0x0, 0x4, 0x14, 0x8, 0x18, 0xC, 0x1C, 0x10, 0x20.
 * The constant is read through mem_read32 and written as its raw 32-bit pattern - no float maths.
 *
 *   lfs f0, lbl_80880B40 ; li r0,0
 *   stw r0,0(r3) ; stw r0,4(r3) ; stfs f0,0x14(r3) ; stw r0,8(r3) ; stfs f0,0x18(r3)
 *   stw r0,0xc(r3) ; stfs f0,0x1c(r3) ; stw r0,0x10(r3) ; stfs f0,0x20(r3)
 */
// PORT-ROW: 0x80079ECC  tls_native_fn_80079ECC  void  u32
#include "cpu/cpu.h"

void tls_native_fn_80079ECC(CPUState* cpu, u32 self) {
    ppc_fp_available_inline(cpu, 0x80079ECC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const u32 f = mem_read32(cpu, 0x80880B40u); /* .sdata2 float, raw bits */

    mem_write32(cpu, self + 0x0u, 0u);
    mem_write32(cpu, self + 0x4u, 0u);
    ppc_fp_available_inline(cpu, 0x80079EDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write32(cpu, self + 0x14u, f);
    mem_write32(cpu, self + 0x8u, 0u);
    ppc_fp_available_inline(cpu, 0x80079EE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write32(cpu, self + 0x18u, f);
    mem_write32(cpu, self + 0xCu, 0u);
    ppc_fp_available_inline(cpu, 0x80079EEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write32(cpu, self + 0x1Cu, f);
    mem_write32(cpu, self + 0x10u, 0u);
    ppc_fp_available_inline(cpu, 0x80079EF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write32(cpu, self + 0x20u, f);
}
