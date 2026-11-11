/* =============================================================================================
 * 5c.46 AP-EZ (2): the boot harness's loader - map the regions, put the retail image in them,
 * derive the stack symbols, write the boot info block. See tls_platform_boot.h for the image choice
 * (`orig/main.dol`, the retail one, because that is what the accepted reference loads) and for the
 * DOL header's field order (column-major; `textSize` at 0x090).
 * ============================================================================================= */
#include "tls_platform_boot.h"

#include <stdio.h>

/* read-only file access without <stdio.h>'s FILE ABI assumptions is not worth it; the loader runs
 * once per process, so a plain fread is fine - but see tls_platform_os.c: this TU includes
 * <stdio.h> only, never <string.h> or <windows.h>, because `include/types.h` owns memcpy/memset in
 * this include set. */
static tls_boot_state s_state;
static char s_error[256];

static void set_error(const char* what, const char* detail) {
    unsigned i = 0;
    if (what) while (what[i] && i < sizeof(s_error) - 1) { s_error[i] = what[i]; ++i; }
    if (detail && i < sizeof(s_error) - 3) {
        s_error[i++] = ':'; s_error[i++] = ' ';
        while (*detail && i < sizeof(s_error) - 1) s_error[i++] = *detail++;
    }
    s_error[i] = 0;
}

const char* tls_boot_last_error(void) { return s_error; }
const tls_boot_state* tls_boot_get(void) { return s_state.image_loaded ? &s_state : 0; }

/* a big-endian word out of a raw file buffer - the DOL header is big-endian PowerPC data */
static u32 dol_be32(const unsigned char* p) {
    return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | (u32)p[3];
}

static int in_region(u32 addr) {
    if (addr >= TLS_GUEST_MEM1_BASE && addr < TLS_GUEST_MEM1_BASE + TLS_GUEST_MEM1_SIZE) return 1;
    if (addr >= TLS_GUEST_MEM2_BASE && addr < TLS_GUEST_MEM2_BASE + TLS_GUEST_MEM2_SIZE) return 2;
    return 0;
}

int tls_boot_map_regions(void) {
    if (s_state.region_mapped) return 1;
    if (!tls_host_map_guest(TLS_GUEST_MEM1_BASE, (u64)TLS_GUEST_MEM1_SIZE)) {
        set_error("MEM1 could not be mapped", "VirtualAlloc at 0x80000000 failed");
        return 0;
    }
    if (!tls_host_map_guest(TLS_GUEST_MEM2_BASE, (u64)TLS_GUEST_MEM2_SIZE)) {
        set_error("MEM2 could not be mapped", "VirtualAlloc at 0x90000000 failed");
        return 0;
    }
    /* AP-FJ: the locked L1 scratchpad, at its guest address. The runner maps this range to a
     * dedicated 64 KiB buffer (`g_locked_cache`, cpu.h; `resolve_guest_pointer` in
     * recomp/replacements.c), so a transliterated `dcbz_l` (tls_platform_ppc.c) writes into real
     * memory that a later guest load at 0xE0000000 sees. It is NOT part of MEM1 or MEM2, and the
     * data layer's "all placements inside MEM1" rule is unaffected. */
    if (!tls_host_map_guest(TLS_GUEST_LOCKED_BASE, (u64)TLS_GUEST_LOCKED_SIZE)) {
        set_error("the locked L1 scratchpad could not be mapped", "VirtualAlloc at 0xE0000000 failed");
        return 0;
    }
    tls_platform_lc_reset();
    s_state.region_mapped = 1;
    return 1;
}

u32 tls_boot_timebase_hz(void) {
    u32 bus;
    if (!tls_host_guest_committed(TLS_GUEST_MEM1_BASE)) return 0;
    bus = tls_guest_ld32(TLS_GUEST_BOOTINFO_BUS_CLOCK);
    if (bus < 4000000u || bus > 1000000000u) return 0;   /* not a plausible clock */
    return bus / 4u;
}

/* ---------------------------------------------------------------------------------------------
 * 5c.46 AP-FG: the arena model, PUBLISHED into `src/OSArena.c`'s own statics.
 *
 * `OSArena.c` compiles in the 990 (`nm build/port_be/OSArena.o` lists all four getters), so the port
 * has no getters to write - only the four VALUES to set before a transliterated body reads them.
 * See `tls_platform_boot.h` for the ledger, including the fact that the retail never assigns the
 * MEM2 pair at all (zero `bl OSSetMEM2Arena*` sites in `src/`), which is why `fn_80082CAC`'s SMALL
 * branch is the live one and its LARGE branch - `span - 0x4100000`, negative for any MEM2 below
 * 65 MiB - is dead.
 * ------------------------------------------------------------------------------------------- */
static u32 s_arena_value[4];        /* 0 MEM1 lo, 1 MEM1 hi, 2 MEM2 lo, 3 MEM2 hi */

void tls_boot_apply_arena(const tls_boot_state* st) {
    u32 m1lo, m1hi;
    const u32 m2lo = 0x90002000u, m2hi = 0x93FE0000u;   /* the boot info block's own pair */

    if (!st) {
        st = tls_boot_get();
        if (!st) return;
    }
    m1lo = st->arena_lo;
    m1hi = st->arena_hi;
    OSSetMEM1ArenaLo((void*)(uintptr_t)m1lo);
    OSSetMEM1ArenaHi((void*)(uintptr_t)m1hi);
    OSSetMEM2ArenaLo((void*)(uintptr_t)m2lo);
    OSSetMEM2ArenaHi((void*)(uintptr_t)m2hi);
    s_arena_value[0] = (u32)(uintptr_t)OSGetMEM1ArenaLo();
    s_arena_value[1] = (u32)(uintptr_t)OSGetMEM1ArenaHi();
    s_arena_value[2] = (u32)(uintptr_t)OSGetMEM2ArenaLo();
    s_arena_value[3] = (u32)(uintptr_t)OSGetMEM2ArenaHi();
}

u32 tls_boot_arena_get(int region) {
    if (region < 0 || region > 3) return 0u;
    return s_arena_value[region];
}

/* The loader. Returns 1 on success.
 *
 * ORDER MATTERS AND IT IS MEASURED, NOT ASSUMED: `asm/ldscript.lcf`'s GROUP is
 *     .data .bss .sdata .sbss .sdata2 .sbss2
 * so `.bss` sits in the MIDDLE of the image and two data sections (`data6` at 0x8087D6C0 and `data7`
 * at 0x808805A0 in the retail DOL) live INSIDE the bss range 0x807C66C0..0x808893B0. A loader that
 * copies the sections and then zeroes the whole bss range DESTROYS them. So: zero the bss range
 * FIRST, then copy the sections over it. `boot_test.c` checks both halves - a section above bss is
 * non-zero after the load, and an address that is only .bss is zero.
 */
int tls_boot_load(const char* path, tls_boot_state* out) {
    FILE* f;
    unsigned char* hdr;
    unsigned char hdrbuf[0x100];
    u32 toff[7], taddr[7], tsize[7], doff[11], daddr[11], dsize[11];
    u32 bss_addr, bss_size, entry;
    long fsize;
    u32 i, sec = 0;

    if (!out) return 0;
    tls_platform_zero(out, (unsigned)sizeof(*out));
    if (!path || !path[0]) { set_error("no image path", 0); return 0; }
    if (!tls_boot_map_regions()) { out->region_mapped = 0; return 0; }
    out->region_mapped = 1;

    f = fopen(path, "rb");
    if (!f) { set_error("cannot open the image", path); return 0; }
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); set_error("seek failed", path); return 0; }
    fsize = ftell(f);
    if (fsize < 0x100) { fclose(f); set_error("image is shorter than a DOL header", path); return 0; }
    rewind(f);
    if (fread(hdrbuf, 1, 0x100, f) != 0x100) { fclose(f); set_error("short read of the header", path); return 0; }
    hdr = hdrbuf;
    for (i = 0; i < 7; ++i)  { toff[i]  = dol_be32(hdr + 0x00 + i * 4); }
    for (i = 0; i < 11; ++i) { doff[i]  = dol_be32(hdr + 0x1C + i * 4); }
    for (i = 0; i < 7; ++i)  { taddr[i] = dol_be32(hdr + 0x48 + i * 4); }
    for (i = 0; i < 11; ++i) { daddr[i] = dol_be32(hdr + 0x64 + i * 4); }
    for (i = 0; i < 7; ++i)  { tsize[i] = dol_be32(hdr + 0x90 + i * 4); }
    for (i = 0; i < 11; ++i) { dsize[i] = dol_be32(hdr + 0xAC + i * 4); }
    bss_addr = dol_be32(hdr + 0xD8);
    bss_size = dol_be32(hdr + 0xDC);
    entry    = dol_be32(hdr + 0xE0);

    out->entry = entry;
    out->bss_addr = bss_addr;
    out->bss_size = bss_size;
    out->static_end = bss_addr + bss_size;
    out->image_end = 0;

    /* ---- 1. collect and VALIDATE the sections before touching memory --------------------- */
    for (i = 0; i < 7; ++i) {
        if (!tsize[i]) continue;
        out->sections[sec].addr = taddr[i];
        out->sections[sec].size = tsize[i];
        out->sections[sec].file_offset = toff[i];
        ++sec;
    }
    for (i = 0; i < 11; ++i) {
        if (!dsize[i]) continue;
        out->sections[sec].addr = daddr[i];
        out->sections[sec].size = dsize[i];
        out->sections[sec].file_offset = doff[i];
        ++sec;
    }
    out->section_count = sec;
    for (i = 0; i < sec; ++i) {
        u32 a = out->sections[i].addr, s = out->sections[i].size;
        int reg = in_region(a);
        if (a + s > TLS_GUEST_MEM1_BASE + TLS_GUEST_MEM1_SIZE) reg = 0;
        if (!reg) { ++out->sections_outside; }
        else if (reg == 1) { ++out->sections_in_mem1; } else { ++out->sections_in_mem2; }
        if (out->sections[i].file_offset + s > (u32)fsize) { ++out->sections_outside; }
        out->file_bytes += s;
        if (a + s > out->image_end) out->image_end = a + s;
    }
    if (out->sections_outside) {
        fclose(f);
        set_error("at least one DOL section is unmappable or past the end of the file", path);
        return 0;
    }

    /* ---- 2. ZERO THE WHOLE BSS RANGE FIRST, then copy the sections over it ---------------
     * The order is the whole point. `asm/ldscript.lcf`'s GROUP is `.data .bss .sdata .sbss
     * .sdata2 .sbss2`, so `.bss` is in the MIDDLE and two sections (`data6` at 0x8087D6C0 and
     * `data7` at 0x808805A0 in the retail image) live INSIDE the bss range 0x807C66C0..0x808893B0.
     * Zeroing after the copy would destroy them; zeroing first and copying after is correct, and it
     * needs no sorting of the sections. `boot_test.c` checks BOTH halves. */
    for (i = 0; i < sec; ++i) {
        u32 a = out->sections[i].addr, s = out->sections[i].size;
        if (s && a >= bss_addr && a < bss_addr + bss_size) ++out->bss_covered_sections;
    }
    tls_platform_zero((void*)(uintptr_t)bss_addr, bss_size);

    /* ---- 3. copy the sections ----------------------------------------------------------- */
    for (i = 0; i < sec; ++i) {
        u32 a = out->sections[i].addr, s = out->sections[i].size, off = out->sections[i].file_offset;
        u32 done = 0;
        if (fseek(f, (long)off, SEEK_SET) != 0) { fclose(f); set_error("section seek failed", path); return 0; }
        /* copy through a small staging buffer so a 7 MB section does not need a 7 MB heap block and
         * the read is bounded by what the file actually has */
        {
            static unsigned char stage[64 * 1024];
            while (done < s) {
                u32 n = s - done;
                if (n > sizeof(stage)) n = sizeof(stage);
                if (fread(stage, 1, n, f) != n) {
                    fclose(f);
                    set_error("short read of a section", path);
                    return 0;
                }
                tls_platform_copy((void*)(uintptr_t)(a + done), stage, n);
                done += n;
            }
        }
    }
    fclose(f);

    /* ---- 4. derive the two symbols from asm/ldscript.lcf --------------------------------- */
    out->stack_end = out->static_end;                                  /* _f_sbss2 + SIZEOF(.sbss2) */
    out->stack_addr = (out->stack_end + 0x10000 + 0x7) & ~0x7u;
    out->db_stack_addr = out->stack_addr + 0x2000;
    out->arena_lo = (out->db_stack_addr + 0x1f) & ~0x1fu;
    out->arena_hi = 0x81700000u;                                       /* the script's own constant */

    /* ---- 4b. THE SDA PAIR (AP-FA item (b)): _SDA_BASE_ / _SDA2_BASE_ ----------------------
     * The linker script orders the group `.data .bss .sdata .sbss .sdata2 .sbss2`, and a DOL
     * carries no section NAMES - but the two FILE-BACKED sections that live inside the bss range
     * are `.sdata` and `.sdata2`, in address order (retail 0x8087D6C0 and 0x808805A0). The SDA
     * bases are those two addresses + 0x8000, the EABI small-data-area convention. Two
     * independent checks, both printed by `tools/port_image.py`:
     *   1. THE CONVENTION is validated on the decomp's REBUILD, whose own layout we can read:
     *      `.sdata` 0x8086B390 -> `_SDA_BASE_` 0x80873390 and `.sdata2` 0x8086E280 ->
     *      `_SDA2_BASE_` 0x80876280, i.e. exactly +0x8000 in both cases.
     *   2. THE RESULT is cross-checked against the RETAIL CODE's own displacements: all 41 875
     *      `r2`-relative accesses in the retail text land inside .sdata2 with
     *      _SDA2_BASE_ = 0x808885A0, and all 25 115 `r13`-relative ones inside .sdata/.sbss with
     *      _SDA_BASE_ = 0x808856C0 - the lowest `r13` access being EXACTLY .sdata's first byte.
     * If the two sections are not both present the pair stays 0 (unset), never a guess. */
    {
        u32 inside[4];
        u32 count = 0;
        for (i = 0; i < sec && count < 4u; ++i) {
            u32 a = out->sections[i].addr;
            if (out->sections[i].size && a >= bss_addr && a < bss_addr + bss_size) {
                u32 j = count;
                while (j > 0 && inside[j - 1] > a) { inside[j] = inside[j - 1]; --j; }
                inside[j] = a;
                ++count;
            }
        }
        if (count >= 2u) {
            out->sdata_addr = inside[0];
            out->sdata2_addr = inside[1];
            out->sda_base = inside[0] + 0x8000u;
            out->sda2_base = inside[1] + 0x8000u;
        }
    }

    /* hand them to the platform layer's boot parameters (part 4 of tls_platform.h) */
    tls_platform_set_guest_stack(out->stack_addr, out->stack_end);
    tls_platform_set_guest_sda(out->sda_base, out->sda2_base);

    tls_boot_write_bootinfo(out, 0u);

    out->timebase_hz = tls_boot_timebase_hz();
    out->image_loaded = 1;
    {
        unsigned i2 = 0;
        while (path[i2] && i2 < sizeof(out->image_path) - 1) { out->image_path[i2] = path[i2]; ++i2; }
        out->image_path[i2] = 0;
    }
    s_state = *out;
    return 1;
}

/* The Wii low-memory block. Every value mirrors `recomp/host_runner.c`'s `init_wii_low_memory`, which
 * is the ACCEPTED REFERENCE's model - with the one difference that the arena floor is the DERIVED
 * `__ArenaLo` from `asm/ldscript.lcf` rather than a hardcoded 0x8088A000 that AP-... measured to be
 * 0xC50 bytes INSIDE the main thread's stack. The two agree: static_end 0x808893B0 + 0x10000 + 0x2000,
 * rounded up to 0x20, is 0x8089B3C0 on both routes. */
void tls_boot_write_bootinfo(tls_boot_state* st, u32 arena_lo_override) {
    u32 arena_lo = arena_lo_override ? arena_lo_override : st->arena_lo;
    u32 arena_hi = 0x83FE0000u;
    tls_guest_st32(0x80000028u, TLS_GUEST_MEM1_SIZE);   /* MEM1 size: 64 MB            */
    tls_guest_st32(0x8000002Cu, 2u);                    /* console type: Wii           */
    tls_guest_st32(0x80000030u, arena_lo);              /* OSBootInfo ArenaLo          */
    tls_guest_st32(0x80000034u, arena_hi);              /* OSBootInfo ArenaHi          */
    tls_guest_st32(0x800000E4u, 0u);                    /* __OSCurrentThread = NULL    */
    tls_guest_st32(0x800000E8u, 0u);                    /* __OSCurrentContext = NULL   */
    tls_guest_st32(0x800000F0u, TLS_GUEST_MEM2_SIZE);   /* MEM2 size: 64 MB            */
    tls_guest_st32(0x800000F4u, 0u);                    /* Wii mode (no GameCube BI2)  */
    tls_guest_st32(TLS_GUEST_BOOTINFO_BUS_CLOCK, 243000000u);   /* 243 MHz             */
    tls_guest_st32(0x800000FCu, 60750000u);             /* time base: 60.75 MHz        */
    tls_guest_st32(0x800030E4u, 0x90002000u);           /* MEM2 ArenaLo                */
    tls_guest_st32(0x800030E8u, 0x93FE0000u);           /* MEM2 ArenaHi                */
    tls_guest_st32(0x8000310Cu, arena_lo);              /* BI2 MEM1 ArenaLo (OSInit)   */
    tls_guest_st32(0x80003110u, arena_hi);              /* BI2 MEM1 ArenaHi            */
    tls_guest_st32(0x80003124u, 0x90002000u);           /* BI2 MEM2 ArenaLo            */
    tls_guest_st32(0x80003128u, 0x93FE0000u);           /* BI2 MEM2 ArenaHi            */
    tls_guest_st32(0x80003130u, 0x93FE0000u);           /* BI2 IPC Buffer Lo           */
    tls_guest_st32(0x80003134u, 0x94000000u);           /* BI2 IPC Buffer Hi           */
    tls_guest_st32(0x80003138u, TLS_GUEST_MEM2_SIZE);   /* simulated memory size       */
    st->arena_lo = arena_lo;
    st->timebase_hz = tls_boot_timebase_hz();
}
