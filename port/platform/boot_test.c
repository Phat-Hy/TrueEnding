/* =============================================================================================
 * 5c.46 AP-EZ (2): the BOOT test - the data layer meets the actual image.
 *
 * `tools/port_defsym.py` proves every one of the 352 placed data symbols is INSIDE MEM1. That is an
 * address test, and an address test cannot tell "this symbol is the guest's own data" from "this
 * symbol is a plausible address in an empty region". This test closes that gap by loading the RETAIL
 * image into MEM1 and then measuring against the bytes the image actually has there.
 *
 * What it checks, and why each one is not a tautology:
 *
 *  1. THE LOAD ITSELF. 10 sections, all in MEM1, 0 outside, the section bytes land where the header
 *     says, and the ENTRY WORD is a plausible PowerPC instruction (not zero, not 0xFFFFFFFF).
 *  2. THE THREE NUMBERS THE ACCEPTED REFERENCE PRINTS. `logs_ap/gate_b101_penult_ship.log` reads
 *     `BSS: 0x807C66C0 - 0x808893B0` and `stackBase=0x808993B0 stackEnd=0x808893B0`; the derivation
 *     from `asm/ldscript.lcf` must reproduce all three, and the test asserts them as literals.
 *  3. THE BSS ORDER, BOTH HALVES. A section that lives INSIDE the bss range (`data6` at 0x8087D6C0)
 *     must be NON-ZERO after the load (i.e. the copy came after the zeroing) while an address that is
 *     only .bss must be ZERO. A loader with the wrong order passes one and fails the other.
 *  4. THE PLACED SYMBOLS LAND ON REAL DATA. Each sample symbol's address must be inside a loaded
 *     section or inside the bss range - and for the ones inside a section, the word there must equal
 *     the word the FILE has at that address, read independently out of the DOL. THAT is the check the
 *     data layer could not make by itself.
 *  5. `__OSErrorTable` IS 17 NULL HANDLERS after the load. It is in .bss (0x807CB2B0 is inside the
 *     bss range and in no section), and it is the table `OSSetErrorHandler` writes - so this is the
 *     precondition the platform layer's error path needs, measured.
 *  6. THE BOOT INFO BLOCK drives the platform layer's clock: `tls_boot_timebase_hz()` must read
 *     60 750 000 = 243 MHz / 4 out of 0x800000F8, which is the guest's own `OS_TIMER_CLOCK`.
 *  7. `OSGetStackPointer()` returns `_stack_addr` after the load, because the boot parameters are what
 *     the platform layer's part 4 exposes.
 *
 * The image path comes from `TLS_GUEST_IMAGE`, defaulting to `orig/main.dol`.
 * ============================================================================================= */
#include "tls_platform_boot.h"

#include <stdio.h>

#define REF_BSS_ADDR    0x807C66C0u   /* gate_b101_penult_ship.log: "BSS: 0x807C66C0 - 0x808893B0" */
#define REF_STATIC_END  0x808893B0u
#define REF_STACK_ADDR  0x808993B0u

static int s_pass, s_fail;
static void check(const char* what, int cond) {
    if (cond) ++s_pass;
    else { ++s_fail; printf("  FAIL  %s\n", what); }
}
static void check_eq(const char* what, unsigned long long got, unsigned long long want) {
    if (got == want) ++s_pass;
    else { ++s_fail; printf("  FAIL  %s: got 0x%llx want 0x%llx\n", what, got, want); }
}

/* read a big-endian word straight out of the DOL file, so the comparison in check 4 does not go
 * through the loader that wrote memory */
static int file_word_at(FILE* f, u32 addr, u32* out) {
    const tls_boot_state* st = tls_boot_get();
    u32 i;
    if (!st || !f) return 0;
    for (i = 0; i < st->section_count; ++i) {
        u32 a = st->sections[i].addr, s = st->sections[i].size;
        if (addr >= a && addr + 4 <= a + s) {
            u32 w;
            if (fseek(f, (long)(st->sections[i].file_offset + (addr - a)), SEEK_SET) != 0) return 0;
            if (fread(&w, 1, 4, f) != 4) return 0;
            /* `w` is the raw host word of the four FILE bytes, and `tls_guest_ld32` is the raw host
             * word of the four MEMORY bytes - so they are equal iff the bytes are equal, on any
             * host endianness. An earlier version assembled `w` big-endian and compared it against
             * the raw memory word, which mismatched on every symbol for a reason that had nothing
             * to do with the loader. */
            *out = w;
            return 1;
        }
    }
    return 0;
}

static int in_a_section(u32 addr, u32* out_index) {
    const tls_boot_state* st = tls_boot_get();
    u32 i;
    if (!st) return 0;
    for (i = 0; i < st->section_count; ++i) {
        if (addr >= st->sections[i].addr && addr < st->sections[i].addr + st->sections[i].size) {
            if (out_index) *out_index = i;
            return 1;
        }
    }
    return 0;
}

/* the placed data symbols this test samples. `__OSErrorTable` and `__GXData` come from the symbol map
 * (the 9 map placements); the rest carry their address in the name. */
static const struct { const char* name; u32 addr; } SAMPLE[] = {
    { "__GXData",            0x80888718u },
    { "__OSFpscrEnableBits", 0x8087E770u },
    { "__OSErrorTable",      0x807CB2B0u },
    { "gTRKState",           0x80831F90u },
    { "gTRKCPUState",        0x80832038u },
    { "_dtors",              0x8072D440u },
    { "__global_destructor_chain", 0x808803DCu },
    { "Scb_807CB600",        0x807CB600u },
    { "s_libState_80880120", 0x80880120u },
    { "IpcBufferHi_8087FC68", 0x8087FC68u },
};

int main(void) {
    tls_boot_state st;
    const char* path;
    FILE* f;
    u32 i;
    int in_section = 0, in_bss = 0, outside = 0, compared = 0, mismatched = 0;

    printf("=== boot harness test (AP-EZ 2) ===\n");
    path = getenv("TLS_GUEST_IMAGE");
    if (!path || !path[0]) path = "orig/main.dol";

    /* ---- 1. the load -------------------------------------------------------------------- */
    if (!tls_boot_load(path, &st)) {
        printf("  FAIL  tls_boot_load(%s): %s\n", path, tls_boot_last_error());
        return 2;
    }
    ++s_pass;
    printf("  ok    loaded %s\n", st.image_path);
    check_eq("regions mapped", (unsigned long long)st.region_mapped, 1);
    check_eq("10 sections", (unsigned long long)st.section_count, 10);
    check_eq("sections in MEM1", (unsigned long long)st.sections_in_mem1, 10);
    check_eq("sections in MEM2", (unsigned long long)st.sections_in_mem2, 0);
    check_eq("sections outside a mapped region", (unsigned long long)st.sections_outside, 0);
    check_eq("entry point", (unsigned long long)st.entry, 0x80004050ull);
    {
        u32 first = tls_guest_ld32(st.entry);
        check("the ENTRY WORD is a real PowerPC instruction (not 0 / not 0xFFFFFFFF)",
              first != 0u && first != 0xFFFFFFFFu);
        printf("  note  entry word 0x%08X\n", first);
    }

    /* ---- 2. the accepted reference's three numbers -------------------------------------- */
    check_eq("bss address == the gate log's 0x807C66C0", (unsigned long long)st.bss_addr, REF_BSS_ADDR);
    check_eq("static end == the gate log's 0x808893B0", (unsigned long long)st.static_end, REF_STATIC_END);
    check_eq("_stack_end == the gate log's stackEnd", (unsigned long long)st.stack_end, REF_STATIC_END);
    check_eq("_stack_addr == the gate log's stackBase", (unsigned long long)st.stack_addr, REF_STACK_ADDR);
    check_eq("_db_stack_addr = _stack_addr + 0x2000",
             (unsigned long long)st.db_stack_addr, (unsigned long long)(REF_STACK_ADDR + 0x2000));
    check_eq("__ArenaLo = (_db_stack_addr + 0x1f) & ~0x1f",
             (unsigned long long)st.arena_lo, 0x8089B3C0ull);
    check_eq("__ArenaHi = the linker script's 0x81700000", (unsigned long long)st.arena_hi, 0x81700000ull);

    /* ---- 3. the BSS order, both halves -------------------------------------------------- */
    check_eq("2 sections live INSIDE the bss range", (unsigned long long)st.bss_covered_sections, 2);
    check("a section inside the bss range is NON-ZERO after the load (0x8087D6C0)",
          tls_guest_ld32(0x8087D6C0u) != 0u);
    check("an address that is only .bss is ZERO (0x80800000)",
          tls_guest_ld32(0x80800000u) == 0u);

    /* ---- 4. the placed symbols land on real data ---------------------------------------- */
    f = fopen(path, "rb");
    if (!f) { printf("  FAIL  cannot reopen %s for the byte comparison\n", path); return 2; }
    for (i = 0; i < sizeof(SAMPLE) / sizeof(SAMPLE[0]); ++i) {
        u32 addr = SAMPLE[i].addr, fw = 0, mw;
        u32 idx;
        mw = tls_guest_ld32(addr);   /* the raw host word of the BYTES at that address */
        if (in_a_section(addr, &idx)) {
            ++in_section;
            if (file_word_at(f, addr, &fw)) {
                ++compared;
                if (fw != mw) ++mismatched;
            }
            if (mw != fw) {
                printf("  FAIL  %s at 0x%08X: memory 0x%08X, file 0x%08X\n",
                       SAMPLE[i].name, addr, mw, fw);
                ++s_fail;
            } else {
                ++s_pass;
            }
        } else if (addr >= st.bss_addr && addr < st.static_end) {
            ++in_bss;
            check(SAMPLE[i].name, mw == 0u);               /* .bss starts zeroed */
        } else {
            ++outside;
            printf("  FAIL  %s at 0x%08X is in NEITHER a section NOR the bss range\n",
                   SAMPLE[i].name, addr);
            ++s_fail;
        }
    }
    fclose(f);
    printf("  note  %d of %d sampled symbols are in a loaded section, %d in .bss, %d outside ;"
           " %d word(s) compared against the FILE, %d mismatch(es)\n",
           in_section, (int)(sizeof(SAMPLE) / sizeof(SAMPLE[0])), in_bss, outside, compared, mismatched);
    check_eq("every sampled symbol is in a section or in .bss", (unsigned long long)outside, 0);
    check_eq("no sampled symbol's word disagrees with the image file", (unsigned long long)mismatched, 0);
    check_eq("the byte comparison actually ran", (unsigned long long)compared, (unsigned long long)in_section);

    /* ---- 5. __OSErrorTable is 17 NULL handlers ----------------------------------------- */
    {
        int ok = 1;
        for (i = 0; i < 17; ++i) {
            if (tls_guest_ld32(0x807CB2B0u + i * 4u) != 0u) ok = 0;
        }
        check("__OSErrorTable is 17 NULL handlers after the load", ok);
    }

    /* ---- 6. the boot info block drives the clock --------------------------------------- */
    check_eq("OS_BUS_CLOCK (0x800000F8) is 243 MHz",
             (unsigned long long)tls_guest_ld32(TLS_GUEST_BOOTINFO_BUS_CLOCK), 243000000ull);
    check_eq("OS_TIMER_CLOCK (0x800000FC) is 60.75 MHz",
             (unsigned long long)tls_guest_ld32(0x800000FCu), 60750000ull);
    check_eq("the platform layer reads its timebase rate out of the boot info",
             (unsigned long long)tls_boot_timebase_hz(), 60750000ull);
    check_eq("and tls_platform_timebase_hz() IS that value once MEM1 carries the boot info",
             (unsigned long long)tls_platform_timebase_hz(), 60750000ull);
    check_eq("OSBootInfo ArenaLo (0x80000030) is the derived __ArenaLo",
             (unsigned long long)tls_guest_ld32(0x80000030u), 0x8089B3C0ull);
    check_eq("BI2 MEM1 ArenaLo (0x8000310C) is the derived __ArenaLo",
             (unsigned long long)tls_guest_ld32(0x8000310Cu), 0x8089B3C0ull);
    check_eq("__OSCurrentThread (0x800000E4) is NULL", (unsigned long long)tls_guest_ld32(0x800000E4u), 0);

    /* ---- 7. the boot parameters reached the platform layer ---------------------------- */
    check_eq("OSGetStackPointer() == _stack_addr after the load",
             (unsigned long long)OSGetStackPointer(), (unsigned long long)st.stack_addr);
    check_eq("tls_platform_guest_stack_end() == the measured static end",
             (unsigned long long)tls_platform_guest_stack_end(), (unsigned long long)st.static_end);

    /* ---- 8. THE SDA PAIR (AP-FA item (b)) --------------------------------------------- */
    /* derived from the two file-backed sections inside the bss range + the EABI's 0x8000, and
     * cross-checked against the retail code's own r2/r13 displacements in tools/port_image.py */
    check_eq(".sdata is the first file-backed section above .bss", (unsigned long long)st.sdata_addr,
             0x8087D6C0ull);
    check_eq(".sdata2 is the second", (unsigned long long)st.sdata2_addr, 0x808805A0ull);
    check_eq("_SDA_BASE_ = .sdata + 0x8000", (unsigned long long)st.sda_base, 0x808856C0ull);
    check_eq("_SDA2_BASE_ = .sdata2 + 0x8000", (unsigned long long)st.sda2_base, 0x808885A0ull);
    check_eq("tls_platform_guest_r13() is _SDA_BASE_", (unsigned long long)tls_platform_guest_r13(),
             0x808856C0ull);
    check_eq("tls_platform_guest_r2() is _SDA2_BASE_", (unsigned long long)tls_platform_guest_r2(),
             0x808885A0ull);
    /* the point of the pair: a code sequence's `lfs f1, -80(r2)` (0x805F919C in the retail image,
     * inside PSMTXQuat) must reach the 1.0 constant the decomp tree names lbl_80888550 */
    if (st.sda2_base) {
        u32 ea = st.sda2_base - 80u;
        u32 word = tls_be32_ld((void*)(uintptr_t)ea);   /* guest DATA: big-endian bytes */
        check_eq("r2 - 80 reaches 0x80888550 (the 1.0 constant)", (unsigned long long)ea, 0x80888550ull);
        check_eq("and the word there is 0x3F800000 (big-endian 1.0)", (unsigned long long)word,
                 0x3F800000ull);
    } else {
        check_eq("the SDA pair is set after a load", 0ull, 1ull);
    }

    printf("\n=== %d passed, %d failed ===\n", s_pass, s_fail);
    return s_fail == 0 ? 0 : 1;
}
