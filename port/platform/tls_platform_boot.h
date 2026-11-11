#ifndef TLS_PLATFORM_BOOT_H
#define TLS_PLATFORM_BOOT_H

/* =============================================================================================
 * 5c.46 AP-EZ (2): THE BOOT HARNESS - the part of Phase 1 item (d) that does not need the code
 * layer. It maps MEM1/MEM2 at their guest addresses, loads the RETAIL image into them, writes the
 * Wii low-memory boot info block, and derives the two symbols the data layer refused to place.
 *
 * WHAT IT PROVES, AND WHY THAT MATTERS. The 352-symbol data layer places every guest DATA symbol at
 * its image address and `tools/port_defsym.py` proves each address is INSIDE MEM1. It cannot prove
 * the symbol lands on the bytes the image actually has there - that needs the image to be loaded.
 * This module loads it, so "the data layer is right" becomes a measurement (`boot_test.c`) instead
 * of an argument from the symbol map.
 *
 * THE IMAGE IS `orig/main.dol` - THE RETAIL ONE. Measured, and it matters:
 *
 *     orig/main.dol              bss 0x807C66C0 + 0xC2CF0 = 0x808893B0   10 sections
 *     logs_ap/gate_b101_...log   "BSS: 0x807C66C0 - 0x808893B0"           <- the accepted reference
 *     build/SLSEXJ/main.dol      bss 0x807B46C0 + 0xC2A14 = 0x808770D4   <- the DECOMP'S REBUILD
 *
 * The rebuild is 73 460 bytes smaller and is NOT what the reference loads, so it is not the load
 * source. `tools/port_image.py` reports both and cross-checks the derivation against the gate log's
 * three numbers.
 *
 * AND THE HEADER IS STANDARD. Two wrong guesses were made before the DOL header was dumped word by
 * word: it is COLUMN-MAJOR (all 7 text offsets, then all 11 data offsets, then the addresses, then
 * the sizes), `textSize` at 0x090 and `dataSize` at 0x0AC. Reading `textSize` at 0x080 is exactly the
 * mistake `tools/dol_peek.py`'s docstring records as "a non-standard section header (textSize[0] reads
 * as 0x8086E140)" - 0x080 is `dataAddress[6]`. The header is fine; that note is a mis-parse.
 * ============================================================================================= */

#include "tls_platform.h"

#ifdef __cplusplus
extern "C" {
#endif

#define TLS_BOOT_MAX_SECTIONS 20

typedef struct tls_boot_section {
    u32 addr;
    u32 size;
    u32 file_offset;
} tls_boot_section;

typedef struct tls_boot_state {
    int  region_mapped;                     /* 1 when MEM1 and MEM2 are mapped at their addresses */
    int  image_loaded;                      /* 1 when the DOL's sections were copied              */
    u32  entry;                             /* the DOL's entry point                              */
    u32  section_count;
    tls_boot_section sections[TLS_BOOT_MAX_SECTIONS];
    u32  sections_in_mem1;
    u32  sections_in_mem2;
    u32  sections_outside;
    u32  file_bytes;
    u32  image_end;                         /* max(addr+size) over the sections                    */
    u32  bss_addr;
    u32  bss_size;
    u32  static_end;                        /* bss_addr + bss_size ; == _stack_end                 */
    u32  bss_covered_sections;              /* sections that live INSIDE the bss range (see .c)    */
    /* the two symbols the data layer refused, DERIVED from `asm/ldscript.lcf` + static_end */
    u32  stack_end;
    u32  stack_addr;
    u32  db_stack_addr;
    u32  arena_lo;
    u32  arena_hi;
    /* AP-FA item (b): the SDA pair, derived the same way. The two FILE-BACKED sections inside the
     * bss range are `.sdata` and `.sdata2` (retail 0x8087D6C0 / 0x808805A0) and the bases are
     * those addresses + 0x8000 - see tls_platform_boot.c for the two cross-checks. */
    u32  sdata_addr;
    u32  sdata2_addr;
    u32  sda_base;                          /* _SDA_BASE_  -> r13 */
    u32  sda2_base;                         /* _SDA2_BASE_ -> r2  */
    u32  timebase_hz;                       /* OS_BUS_CLOCK / 4, read out of the boot info block   */
    char image_path[260];
} tls_boot_state;

/* Map MEM1 and MEM2 at 0x80000000 / 0x90000000. Idempotent. Returns 1 on success. */
int tls_boot_map_regions(void);

/* Map, load `path` (a GameCube/Wii DOL), derive the stack symbols and write the boot info block.
 * Returns 1 on success and fills `out` (which must not be NULL). On failure `out->image_loaded` is 0
 * and `tls_boot_last_error()` says why. */
int tls_boot_load(const char* path, tls_boot_state* out);

/* The state of the last successful load, or NULL. */
const tls_boot_state* tls_boot_get(void);
const char* tls_boot_last_error(void);

/* Write the Wii low-memory boot info block for an already-loaded image. Separate from `tls_boot_load`
 * so an experiment can re-write it (the runner has a `TLS_ARENALO` override for exactly this). */
void tls_boot_write_bootinfo(tls_boot_state* st, u32 arena_lo_override);

/* Read OS_BUS_CLOCK/4 out of the boot info block; 0 when MEM1 is not mapped or the value is not
 * plausible (so the caller can fall back rather than divide by a zero). */
u32 tls_boot_timebase_hz(void);

#ifdef __cplusplus
}
#endif

#endif /* TLS_PLATFORM_BOOT_H */
