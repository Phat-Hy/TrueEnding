/* Aurora LIVE host side - see aurora_live_host.h for what this is and why it exists. */
#include "aurora_live_host.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The guest page dirty bitmap (5c.46 AP-BU §3, DolRecomp patch 0002). Included for the bitmap and
 * its arm/reset pair - the host is the only other end of it. */
#include "cpu/cpu.h"

#ifdef _WIN32
#include <windows.h>
#endif

int tls_aurora_live_on = 0;

/* The runner's guest planes, registered once and mapped into aurora once. */
static const void* s_mem1;
static uint32_t s_mem1_size;
static const void* s_mem2;
static uint32_t s_mem2_size;
static int s_mapped;

/* ============================================================================================
 * DIRTY-PAGE GUEST-PLANE RESYNC (5c.46 AP-BU §3-4, landed as this session's AP-BW).
 *
 * THE PROBLEM. map_guest_region() gives aurora a COPY of MEM1/MEM2 (128 MB) at the guest's own
 * addresses, and the DLL re-copies both planes over it before every fed frame: 10.44 ms per fed
 * frame (measured: Gfx 53.53 -> 43.09 ms with TLS_AURORA_NO_RESYNC=1) to deliver the ~2.1 MB that
 * actually changed. Only 1.64 % of the 32 768 pages change per field frame.
 *
 * WHY NOT PAGE-DIFF. Built and measured: comparing 128 MB with memcmp costs about what copying it
 * costs (it reads BOTH sides), and the copy still runs on top - total 98.51 ms against 88.52. The
 * measurements are in the handover; the code is not kept.
 *
 * WHAT THIS DOES. The guest's own stores already call tls_store_note() unconditionally (every
 * inline mem_write8/16/32 and every lifted store), so DolRecomp marks the 4 KiB page there and the
 * host - which knows the source pointers and the destination addresses - copies only the marked
 * pages into the mirror, then clears the bitmap. The DLL's copy is disarmed from the host (see
 * dirty_baseline(): re-registering tls_aurora_live_map() with size 0, because the documented
 * TLS_AURORA_NO_RESYNC switch only works when it is set before the process starts), so the DLL is
 * untouched.
 *
 * THE HAZARD, AND THE INSTRUMENT FOR IT. Not every guest-RAM write is a store: the DMA
 * replacements memcpy into it, mmio_external_write() writes MEM1 below 0x04000000 directly, the
 * loader fills it at boot. Those are marked explicitly (tls_dirty_mark_range) where they are known,
 * and a MISS would be a silent stale-texture bug - so the shadow below is compared against the
 * source at the end of every run and reports the missed pages BY ADDRESS. The shadow is updated
 * only from the pages the bitmap named, so a writer that bypasses the bitmap shows up as a page
 * whose shadow copy still holds the old bytes.
 *
 * ORDER MATTERS. dirty_sync() runs immediately BEFORE the frame is handed to the DLL (the same
 * instant the DLL's own resync ran), and clears the bitmap after copying, so nothing the guest
 * stores later in that frame is lost.
 * ============================================================================================ */
#define AURORA_MIRROR1 ((uint8_t*)(uintptr_t)0x80000000u)
#define AURORA_MIRROR2 ((uint8_t*)(uintptr_t)0x90000000u)

static int s_dirty_mode = -1;   /* -1 undecided, 0 = the DLL's blind copy, 1 = host dirty pages */
static int s_dirty_nosync;      /* TLS_AURORA_DIRTY_NOSYNC=1: mark only (prices the marker) */
/* The DLL's map entry point, needed here (before its own declaration below) to disarm the DLL's
 * per-frame copy - see dirty_baseline(). Assigned in load(), used after the map. */
static int (*s_dll_map)(const void*, uint32_t, const void*, uint32_t);
static uint8_t* s_shadow1;
static uint8_t* s_shadow2;
static unsigned long s_dirty_frames;
static unsigned long s_dirty_pages_total;
static unsigned long s_dirty_pages_max;
static unsigned long s_dirty_bytes_total;
static unsigned long s_dirty_calls_total;

/* Publish-path profiling accumulators (5c.46 AP-BX, see the block above x_pub_prof usage): filled in
 * tls_aurora_publish_frame(), reported at end of run from tls_aurora_dirty_report(). Declared here
 * because that report is defined above the publish function. */
static double s_pub_ms_dirty, s_pub_ms_feed, s_pub_ms_read;
static unsigned long s_pub_prof_n;
static double s_pub_win_dirty, s_pub_win_feed, s_pub_win_read;
static unsigned long s_pub_win_n;

/* TLS_AURORA_DIRTY_TRACE=0x80CA2000 watches ONE page: the first time its shadow stops agreeing with
 * the source, the frame number and the first few differing bytes are printed. That is how a missed
 * writer is pinned to a moment, which the end-of-run report alone cannot do. Costs a 4 KiB memcmp
 * per fed frame while the page is still clean, and nothing at all otherwise. */
static uint32_t s_probe_page;
static int s_probe_on;
static int s_probe_hits;
static int s_probe_done;

static void dirty_probe(void) {
    int plane;
    const uint8_t* src;
    const uint8_t* shadow;
    uint32_t span;
    if (!s_probe_on || s_probe_done) return;
    plane = (s_probe_page & 0x10000000u) ? 1 : 0;
    if (plane) { src = (const uint8_t*)s_mem2; shadow = s_shadow2; span = s_mem2_size; }
    else       { src = (const uint8_t*)s_mem1; shadow = s_shadow1; span = s_mem1_size; }
    if (!src || !shadow) return;
    {
        uint32_t off = (s_probe_page & 0x0FFFFFFFu);
        if (off + TLS_DIRTY_PAGE_SIZE > span) { s_probe_done = 1; return; }
        if (memcmp(src + off, shadow + off, TLS_DIRTY_PAGE_SIZE) == 0) return;
        {
            uint32_t i, ndiff = 0, first = TLS_DIRTY_PAGE_SIZE, last = 0;
            for (i = 0; i < TLS_DIRTY_PAGE_SIZE; i++) {
                if (src[off + i] != shadow[off + i]) { ndiff++; if (first == TLS_DIRTY_PAGE_SIZE) first = i; last = i; }
            }
            printf("[AuroraDirty] probe 0x%08X FIRST DIVERGENCE at fed frame %lu: %u byte(s) differ, "
                   "span +0x%X..+0x%X\n", s_probe_page, s_dirty_frames, ndiff, first, last);
            printf("[AuroraDirty]   new:");
            for (i = first; i < first + 16 && i < TLS_DIRTY_PAGE_SIZE; i++) printf(" %02X", src[off + i]);
            printf("\n[AuroraDirty]   old:");
            for (i = first; i < first + 16 && i < TLS_DIRTY_PAGE_SIZE; i++) printf(" %02X", shadow[off + i]);
            printf("\n");
            fflush(stdout);
        }
        s_probe_hits++;
        if (s_probe_hits >= 1) s_probe_done = 1;
    }
}

/* Decided once, at the same moment the DLL is loaded. */
static void dirty_decide(void) {
    if (s_dirty_mode >= 0) return;
    if (getenv("TLS_AURORA_NO_RESYNC")) { s_dirty_mode = 0; return; }  /* nobody syncs (old A/B) */
    if (getenv("TLS_AURORA_BLIND")) { s_dirty_mode = 0; return; }      /* the DLL's full copy (control) */
    s_dirty_mode = 1;
    s_dirty_nosync = getenv("TLS_AURORA_DIRTY_NOSYNC") ? 1 : 0;
    {
        const char* trace = getenv("TLS_AURORA_DIRTY_TRACE");
        if (trace && *trace) {
            s_probe_page = (uint32_t)strtoul(trace, NULL, 0);
            s_probe_on = 1;
        }
    }
}

/* Called once, right after the DLL mapped the planes: the mirror now holds a full copy of both
 * planes taken at this instant, so that snapshot is the shadow's baseline and every page can be
 * considered clean. */
static void dirty_baseline(void) {
    if (s_dirty_mode != 1) return;
    if (!s_mem1 || !s_mem1_size) return;
    /* DISARM THE DLL'S OWN COPY, from the host, without rebuilding the DLL.
     *
     * The intended switch is TLS_AURORA_NO_RESYNC, and it works when it is in the environment
     * before the process starts (measured: -NoResync gives Gfx 48.71 against 54.32 blind). Setting
     * it from inside the process does NOT work - measured, twice: SetEnvironmentVariableA before
     * LoadLibraryA left the DLL resyncing (Gfx 53.97 with the host copying nothing, i.e. exactly
     * the blind number), because the DLL's C run time reads its own copy of the environment, taken
     * when the DLL was loaded and not updated by the process-wide block. So the host disarms the
     * copy through the one entry point that owns it: tls_aurora_live_map() registers the source
     * pointers AND their sizes, and resync_guest_planes() copies only when a size is non-zero.
     * Re-registering with size 0 therefore turns the DLL's copy into its own early-out, leaves
     * both mappings untouched (`if (mem1 && mem1_size)` skips the map), and touches no other use
     * of those statics - g_src*_size appears nowhere else in the DLL (checked). */
    if (s_dll_map) s_dll_map(s_mem1, 0, s_mem2, 0);
    s_shadow1 = (uint8_t*)malloc(s_mem1_size);
    if (s_shadow1) memcpy(s_shadow1, s_mem1, s_mem1_size);
    if (s_mem2 && s_mem2_size) {
        s_shadow2 = (uint8_t*)malloc(s_mem2_size);
        if (s_shadow2) memcpy(s_shadow2, s_mem2, s_mem2_size);
    }
    tls_dirty_arm(1);
    printf("[AuroraDirty] armed: dirty-page plane copy (MEM1 %u B, MEM2 %u B, shadow %s, copy %s, "
           "dll-copy disarmed via size-0 re-registration)\n",
           s_mem1_size, s_mem2_size, (s_shadow1 && (s_shadow2 || !s_mem2_size)) ? "on" : "OFF",
           s_dirty_nosync ? "OFF (mark only)" : "on");
    fflush(stdout);
}

/* Copy every page the guest marked since the last call, then clear the bitmap. */
static void dirty_sync(void) {
    unsigned long pages = 0;
    unsigned long calls = tls_dirty_calls;
    if (s_dirty_mode != 1 || !s_mapped) return;
    for (int plane = 0; plane < 2; plane++) {
        const uint8_t* src = (const uint8_t*)(plane ? s_mem2 : s_mem1);
        uint32_t size = plane ? s_mem2_size : s_mem1_size;
        uint8_t* dst = plane ? AURORA_MIRROR2 : AURORA_MIRROR1;
        uint8_t* shadow = plane ? s_shadow2 : s_shadow1;
        uint32_t in_plane = size >> TLS_DIRTY_PAGE_SHIFT;
        uint32_t base_word = plane ? (TLS_DIRTY_PLANE_PAGES / 32u) : 0u;
        uint32_t words = (in_plane + 31u) / 32u;
        if (!src || !size) continue;
        for (uint32_t w = 0; w < words; w++) {
            uint32_t v = tls_dirty_bits[base_word + w];
            while (v) {
                uint32_t b = (uint32_t)__builtin_ctz(v);
                uint32_t off;
                v &= v - 1u;
                off = (w * 32u + b) << TLS_DIRTY_PAGE_SHIFT;
                if (off + TLS_DIRTY_PAGE_SIZE > size) continue;
                if (!s_dirty_nosync) {
                    memcpy(dst + off, src + off, TLS_DIRTY_PAGE_SIZE);
                    if (shadow) memcpy(shadow + off, src + off, TLS_DIRTY_PAGE_SIZE);
                }
                pages++;
            }
        }
    }
    tls_dirty_reset();
    s_dirty_frames++;
    s_dirty_calls_total += calls;
    s_dirty_pages_total += pages;
    s_dirty_bytes_total += pages * (unsigned long)TLS_DIRTY_PAGE_SIZE;
    if (pages > s_dirty_pages_max) s_dirty_pages_max = pages;
    /* AFTER the copy, deliberately: a page that the bitmap named is now correct in the shadow, so
     * anything the probe still sees differing is a page that changed without being marked. */
    dirty_probe();
}

/* The verification instrument, called once before the CPU state is released (host_runner.c).
 * Flushes the tail (pages the guest wrote after the last present were never needed for a picture,
 * but comparing them would only report the missing flush), then compares the shadow against the
 * source page by page. Every difference is a page that changed WITHOUT the bitmap naming it. */
void tls_aurora_dirty_report(void) {
    unsigned long bad = 0, shown = 0;
    uint32_t run_start = 0;
    int run_plane = -1;
    uint32_t run_pages = 0;
    int runs_shown = 0;
    if (s_dirty_mode < 0) return;
    if (s_pub_prof_n) {
        printf("[AuroraPublish] run mean over %lu publish(es): dirty %.2f ms, feed %.2f ms, "
               "readback %.2f ms\n", s_pub_prof_n,
               s_pub_ms_dirty / (double)s_pub_prof_n, s_pub_ms_feed / (double)s_pub_prof_n,
               s_pub_ms_read / (double)s_pub_prof_n);
    }
    if (s_dirty_mode == 1 && s_mapped) dirty_sync();
    printf("[AuroraDirty] sync mode=%s frames=%lu pages=%lu avg=%.1f max=%lu bytes=%lu (%.1f MB) "
           "markcalls/frame=%.1f\n",
           s_dirty_mode == 1 ? "host-dirty" : "dll-blind", s_dirty_frames, s_dirty_pages_total,
           s_dirty_frames ? (double)s_dirty_pages_total / (double)s_dirty_frames : 0.0,
           s_dirty_pages_max, s_dirty_bytes_total,
           (double)s_dirty_bytes_total / (1024.0 * 1024.0),
           s_dirty_frames ? (double)s_dirty_calls_total / (double)s_dirty_frames : 0.0);
    if (s_dirty_mode != 1) { fflush(stdout); return; }
    if (s_dirty_nosync) {
        /* The shadow is fed only by the copies, and this mode copies nothing: its diff is the
         * expected result, not a finding. Say so instead of printing 12 000 "MISS" pages. */
        printf("[AuroraDirty] shadow: NOT VERIFIED (mark-only mode copies nothing)\n");
        fflush(stdout);
        return;
    }
    if (!s_shadow1) {
        /* A shadow that failed to allocate must never read as "clean" - that would be a
         * verification claim with no verification behind it. */
        printf("[AuroraDirty] shadow: NOT VERIFIED (shadow allocation failed)\n");
        fflush(stdout);
        return;
    }
    for (int plane = 0; plane < 2; plane++) {
        const uint8_t* src = (const uint8_t*)(plane ? s_mem2 : s_mem1);
        uint32_t size = plane ? s_mem2_size : s_mem1_size;
        const uint8_t* shadow = plane ? s_shadow2 : s_shadow1;
        uint32_t base = plane ? 0x90000000u : 0x80000000u;
        if (!src || !size || !shadow) continue;
        for (uint32_t off = 0; off + TLS_DIRTY_PAGE_SIZE <= size; off += TLS_DIRTY_PAGE_SIZE) {
            uint32_t miss = (memcmp(src + off, shadow + off, TLS_DIRTY_PAGE_SIZE) != 0);
            if (miss) {
                bad++;
                if (run_plane != plane || off != run_start + run_pages * TLS_DIRTY_PAGE_SIZE) {
                    if (run_pages && runs_shown < 12) {
                        printf("[AuroraDirty] MISS run 0x%08X..0x%08X (%u page(s))\n",
                               (run_plane ? 0x90000000u : 0x80000000u) + run_start,
                               (run_plane ? 0x90000000u : 0x80000000u) + run_start +
                                   run_pages * TLS_DIRTY_PAGE_SIZE - 1u, run_pages);
                        runs_shown++;
                    }
                    run_plane = plane; run_start = off; run_pages = 1;
                } else {
                    run_pages++;
                }
                /* Detail on the first few, whatever run they are in: how many bytes moved and
                 * where is what separates a struct write from a bulk copy. */
                if (shown < 4) {
                    uint32_t i, ndiff = 0, first = TLS_DIRTY_PAGE_SIZE, last = 0;
                    for (i = 0; i < TLS_DIRTY_PAGE_SIZE; i++) {
                        if (src[off + i] != shadow[off + i]) {
                            ndiff++;
                            if (first == TLS_DIRTY_PAGE_SIZE) first = i;
                            last = i;
                        }
                    }
                    printf("[AuroraDirty] MISS 0x%08X: %u of 4096 byte(s) differ, span +0x%X..+0x%X; new:",
                           base + off, ndiff, first, last);
                    for (i = first; i < first + 8 && i < TLS_DIRTY_PAGE_SIZE; i++)
                        printf(" %02X", src[off + i]);
                    printf(" old:");
                    for (i = first; i < first + 8 && i < TLS_DIRTY_PAGE_SIZE; i++)
                        printf(" %02X", shadow[off + i]);
                    printf("\n");
                    shown++;
                }
            }
        }
    }
    if (run_pages && runs_shown < 12) {
        printf("[AuroraDirty] MISS run 0x%08X..0x%08X (%u page(s))\n",
               (run_plane ? 0x90000000u : 0x80000000u) + run_start,
               (run_plane ? 0x90000000u : 0x80000000u) + run_start +
                   run_pages * TLS_DIRTY_PAGE_SIZE - 1u, run_pages);
    }
    printf("[AuroraDirty] shadow: %lu page(s) differ -> %s\n", bad,
           bad ? "MISSED WRITER(S): the dirty path is NOT trustworthy yet" : "clean");
    fflush(stdout);
}

#ifdef _WIN32
typedef int (*tls_aurora_init_fn)(uint32_t, uint32_t);
typedef void (*tls_aurora_frame_fn)(const void*, uint32_t, int, int*, int*);
typedef int (*tls_aurora_readback_fn)(uint8_t*, uint32_t, uint32_t*, uint32_t*);
typedef void (*tls_aurora_shutdown_fn)(void);
typedef int (*tls_aurora_map_fn)(const void*, uint32_t, const void*, uint32_t);
typedef void (*tls_aurora_stats_fn)(uint64_t*, uint64_t*, uint64_t*, uint64_t*, uint64_t*, uint32_t*);

static HMODULE s_mod;
static tls_aurora_init_fn s_init;
static tls_aurora_frame_fn s_frame;
static tls_aurora_readback_fn s_readback;
static tls_aurora_shutdown_fn s_shutdown;
static tls_aurora_map_fn s_map;
static tls_aurora_stats_fn s_stats;

/* The byte buffer for one guest frame. Grown on demand: a full frame of this game is ~1.3 MB and
 * the capture format's own frames are 0.6-1.3 MB, so a 4 MB start avoids a realloc per frame. */
static uint8_t* s_buf;
static size_t s_len, s_cap;

/* The frame to render, from TLS_AURORA_FRAME. -1 = the first frame with a non-empty stream after
 * init (which is what a smoke test wants); the P1 experiment sets it to the gate's content frame. */
static long s_want_frame = -2;
/* A RANGE is what the cave frame needs: a single frame fed into a fresh aurora renders black
 * (measured: mean 1.92 at guest 2800, 22 553 draws translated), exactly the "thin first frame"
 * trap AP-AN documented on the harness side, where the fix is to start at a FULL frame. */
static long s_from = -2, s_to = -2;

/* WHICH FED FRAMES GET A PICTURE, from TLS_AURORA_SHOTS=2794,2795,... (5c.46 AP-BI).
 *
 * The alignment question AP-BD leaves open is "which guest frame is an aurora readback?", and it
 * cannot be answered with one picture per launch: the layer's own neighbouring frames differ by
 * 33-48 mean |d|, so a single aurora frame compared against four layer frames measures the frame
 * offset, not the renderer. The feed is per PRESENT and the guest renders the pair
 * (draws, then copies) as two presents - so the pair's FIRST present is the geometry half and the
 * second is the composite half, and only a readback at each of them can put the two implementations
 * on the same instant. A list, not a single number. Empty/absent = one readback at the first
 * present at/after s_to, the pre-AP-BI behaviour. */
static long s_shots[32];
static int s_nshot;
/* TLS_AURORA_LEGACY_FEED=1: AP-BC's display-boundary feed model (see the comment at its use). */
static int s_legacy_feed = -1;


/* Display-list call skipping: a 0x40 opcode costs 9 bytes and is NOT forwarded. The parser feeds
 * the list's body back through gx_pipeline_feed_byte, so the body is recorded in place. */
static int s_skip;

static void load(void) {
    dirty_decide();   /* BEFORE LoadLibraryA: it sets the env the DLL reads at load (see dirty_decide) */
    const char* dll = getenv("TLS_AURORA_DLL");
    if (!dll || !*dll) dll = "G:/Program/aurora-spike/build2/libtls_aurora_live.dll";
    const char* f = getenv("TLS_AURORA_FRAME");
    s_want_frame = (f && *f) ? atol(f) : -1;
    {
        const char* a = getenv("TLS_AURORA_FROM");
        const char* b = getenv("TLS_AURORA_TO");
        s_from = (a && *a) ? atol(a) : (s_want_frame >= 0 ? s_want_frame : -1);
        s_to   = (b && *b) ? atol(b) : (s_want_frame >= 0 ? s_want_frame : -1);
    }
    {
        const char* shots = getenv("TLS_AURORA_SHOTS");
        if (shots && *shots) {
            char buf[512];
            strncpy(buf, shots, sizeof(buf) - 1);
            buf[sizeof(buf) - 1] = '\0';
            for (char* tok = strtok(buf, ","); tok && s_nshot < 32; tok = strtok(NULL, ",")) {
                s_shots[s_nshot++] = atol(tok);
            }
        }
    }
    /* The DLL's own dependencies (webgpu_dawn.dll, SDL3.dll, libpng16.dll, libzlib1.dll) sit next
     * to it, and Windows does NOT search a loaded module's own directory - only the app's, PATH
     * and whatever SetDllDirectory added. Without this, LoadLibrary fails with error 126
     * (ERROR_MOD_NOT_FOUND), which names the missing dependency nowhere. */
    {
        char dir[512];
        size_t n = strlen(dll);
        if (n < sizeof(dir)) {
            memcpy(dir, dll, n + 1);
            char* slash = strrchr(dir, '/');
            char* bslash = strrchr(dir, '\\');
            if (bslash && (!slash || bslash > slash)) slash = bslash;
            if (slash) *slash = '\0';
            SetDllDirectoryA(dir);
        }
    }
    printf("[AuroraLive] LoadLibrary %s ...\n", dll); fflush(stdout);
    s_mod = LoadLibraryA(dll);
    printf("[AuroraLive] handle=%p err=%lu\n", (void*)s_mod, (unsigned long)GetLastError()); fflush(stdout);
    if (!s_mod) {
        printf("[AuroraLive] LoadLibrary(%s) failed: %lu\n", dll, (unsigned long)GetLastError());
        fflush(stdout);
        return;
    }
    s_init = (tls_aurora_init_fn)(void*)GetProcAddress(s_mod, "tls_aurora_live_init");
    s_frame = (tls_aurora_frame_fn)(void*)GetProcAddress(s_mod, "tls_aurora_live_frame");
    s_readback = (tls_aurora_readback_fn)(void*)GetProcAddress(s_mod, "tls_aurora_live_readback");
    s_shutdown = (tls_aurora_shutdown_fn)(void*)GetProcAddress(s_mod, "tls_aurora_live_shutdown");
    s_map = (tls_aurora_map_fn)(void*)GetProcAddress(s_mod, "tls_aurora_live_map");
    s_dll_map = s_map;
    s_stats = (tls_aurora_stats_fn)(void*)GetProcAddress(s_mod, "tls_aurora_live_stats");
    if (!s_init || !s_frame || !s_readback) {
        printf("[AuroraLive] %s is missing the live ABI\n", dll);
        fflush(stdout);
        FreeLibrary(s_mod);
        s_mod = NULL;
        return;
    }
    printf("[AuroraLive] init 640x448 ...\n"); fflush(stdout);
    /* 640x480, not 640x448: the harness's own colour capture reports 640x480, i.e. its EFB is
     * the full NTSC VI size. The cave frame is black at 448 tall (mean 1.92) while the boot plate
     * renders correctly, and depth/viewport state is what differs between them. */
    if (!s_init(640, 480)) {
        printf("[AuroraLive] init failed\n");
        fflush(stdout);
        return;
    }
    printf("[AuroraLive] live path armed (dll=%s, frames %ld..%ld)\n", dll, s_from, s_to);
    fflush(stdout);
    tls_aurora_live_on = 1;
}

static void ensure_cap(size_t need) {
    if (s_cap >= need) return;
    size_t cap = s_cap ? s_cap : (4u << 20);
    while (cap < need) cap *= 2;
    uint8_t* p = (uint8_t*)realloc(s_buf, cap);
    if (!p) return;
    s_buf = p;
    s_cap = cap;
}
#endif

void tls_aurora_tap_byte(uint8_t byte, int idle) {
#ifdef _WIN32
    if (!tls_aurora_live_on) return;
    if (s_skip) {
        if (--s_skip == 0) idle = 1;
        return;
    }
    /* A display-list call starts only from the idle state; its 9 bytes are 0x40 + address + size,
     * so the opcode byte and the eight that follow are dropped together. */
    if (idle && byte == 0x40) {
        s_skip = 8;
        return;
    }
    ensure_cap(s_len + 1);
    if (!s_buf || s_len >= s_cap) return;
    s_buf[s_len++] = byte;
#else
    (void)byte;
    (void)idle;
#endif
}

/* Bulk twin of tls_aurora_tap_byte (5c.46 AP-BR §13 follow-up, the performance session).
 *
 * WHY IT EXISTS. The tap used to be fed one byte at a time because `gx_pipeline_feed_bytes`
 * forced its byte-wise slow path whenever the tap was armed - which cost ~10 ms of CPU per
 * field frame (~1.9 M bytes at ~5 ns each) purely so the tap could see every byte. The tap
 * itself does almost nothing: it appends to a buffer and drops display-list call headers.
 * So the FAST parser (the default path the layer already uses) now taps each command it
 * consumes in one call, and the byte-wise slow path is reserved for the GX capture, which
 * genuinely needs per-byte parser state.
 *
 * EQUIVALENCE, stated precisely, because one wrong byte changes aurora's picture: calling
 * this with `idle_first=1` for a run that begins at a command boundary produces the same
 * buffer as calling tls_aurora_tap_byte() for each byte with idle = 1 for the first byte and
 * 0 for the rest - which is what the slow path did, since the parser is only IDLE before a
 * command's first byte. The two special cases are the only ones:
 *   - a leading 0x40 at idle drops nine bytes (the call header) and leaves s_skip for a run
 *     shorter than nine, so a header split across two feeds still drops correctly;
 *   - every other byte, 0x40 included, is appended verbatim (a mid-command 0x40 is vertex
 *     data, and the slow path appended it too).
 * NOP runs (0x00) are tapped as a group with idle_first=1: each byte would see idle=1 in the
 * slow path, but the flag only matters for a 0x40 byte and a NOP is not one. */
void tls_aurora_tap_bytes(const uint8_t* data, uint32_t size, int idle_first) {
#ifdef _WIN32
    if (!tls_aurora_live_on || !data || size == 0) return;
    uint32_t i = 0;
    if (s_skip) {
        uint32_t drop = ((uint32_t)s_skip < size) ? (uint32_t)s_skip : size;
        s_skip -= (int)drop;
        i = drop;
        if (i >= size) return;
    }
    if (idle_first && data[i] == 0x40) {
        uint32_t drop = (size - i < 9u) ? (size - i) : 9u;
        if (drop < 9u) s_skip = (int)(9u - drop);
        i += drop;
        if (i >= size) return;
    }
    ensure_cap(s_len + (size - i));
    if (!s_buf || s_len + (size - i) > s_cap) return;
    memcpy(s_buf + s_len, data + i, size - i);
    s_len += size - i;
#else
    (void)data;
    (void)size;
    (void)idle_first;
#endif
}

void tls_aurora_set_guest_ram(const void* mem1, uint32_t mem1_size, const void* mem2,
                              uint32_t mem2_size) {
    s_mem1 = mem1;
    s_mem1_size = mem1_size;
    s_mem2 = mem2;
    s_mem2_size = mem2_size;
}

void tls_aurora_frame_end(uint32_t guest_frame, int at_present) {
#ifdef _WIN32
    /* ARMED HERE, not in the tap: the parser's tap is gated by the same flag the capture uses
     * (one global test per byte), so the arm decision has to live on the once-per-frame path -
     * the same shape tls_gxcap_frame_begin() uses. */
    if (!tls_aurora_live_on) {
        if (!getenv("TLS_AURORA") || s_mod != NULL) return;
        load();
        if (!tls_aurora_live_on) return;
    }
    if (s_len == 0) return;
    if (!s_mapped) {
        if (!s_map || !s_mem1) {
            printf("[AuroraLive] no guest memory registered; cannot feed aurora\n");
            fflush(stdout);
            tls_aurora_live_on = 0;
            return;
        }
        if (!s_map(s_mem1, s_mem1_size, s_mem2, s_mem2_size)) {
            tls_aurora_live_on = 0;
            return;
        }
        s_mapped = 1;
        dirty_baseline();
    }
    /* Feed the whole requested range; the picture is taken at the first DISPLAY BOUNDARY at or after
     * `s_to`. A range rather than one frame because a single frame into a fresh processor is missing
     * the GX state its draws inherit - the harness has the same trap and answers it with a window.
     *
     * WHY `at or after` AND NOT `== s_to`: a feed can be configured to close only on XFB presents, and
     * the counter that lands exactly on `s_to` may then be a frame that issues only EFB copies. */
    if (s_from >= 0 && (long)guest_frame < s_from) { s_len = 0; return; }
    if (s_to >= 0 && (long)guest_frame > s_to + 8) { s_len = 0; return; }
    if (s_from < 0 && s_len < 4096) { s_len = 0; return; }

    /* THE FEED MODEL, and it is the one measured thing this file has changed on (5c.46 AP-BJ).
     *
     * `at_present` is now three-valued at the call site: 1 = present with an XFB/scanout copy,
     * 2 = present without one, 0 = a mid-frame GXDrawDone flush. Both 1 and 2 END A GUEST FRAME.
     *
     * DEFAULT (feed one aurora frame per guest frame): close on every present, 1 or 2, and let a
     * flush accumulate. This is exactly what the harness does with a recorded capture - one aurora
     * frame per recorded frame - and that model measures **7.66 mean |d|** against the layer's
     * same-run shot at the same guest frame.
     *
     * TLS_AURORA_LEGACY_FEED=1 restores AP-BC's display-boundary model (close only on 1), which
     * merges the pair into one aurora frame: measured **63.14-65.77** against the same layer shots,
     * because the composite half's copies then run over a populated EFB where the layer (and the
     * harness) start from a cleared one. The two numbers are the reason this is a default change
     * and not a switch. */
    if (s_legacy_feed < 0) s_legacy_feed = getenv("TLS_AURORA_LEGACY_FEED") ? 1 : 0;
    if (s_legacy_feed ? (at_present != 1) : (at_present == 0)) {
        if (s_len > (8u << 20)) s_len = 0;   /* safety valve: a loop that never presents is broken */
        return;
    }

    /* One picture per requested fed frame (5c.46 AP-BI). Without a list, keep the old single-shot
     * behaviour: the first display boundary at or after s_to. */
    int want = 0;
    if (s_nshot > 0) {
        for (int i = 0; i < s_nshot; i++) {
            if (s_shots[i] == (long)guest_frame) { want = 1; break; }
        }
    } else {
        want = (s_to < 0) ? 1 : ((long)guest_frame >= s_to);
    }
    int draws = 0, copies = 0;
    dirty_sync();   /* the pages the guest wrote since the last feed, before aurora decodes them */
    s_frame(s_buf, (uint32_t)s_len, want, &draws, &copies);
    /* The readback buffer is reused for every shot; the PPM it is written to is named by the guest
     * frame, so a list of shots leaves one file per frame. */
    static uint8_t* rgba;
    static size_t rgba_cap;
    const size_t need = 640u * 448u * 4u;
    if (rgba_cap < need) {
        rgba = (uint8_t*)realloc(rgba, need);
        rgba_cap = rgba ? need : 0;
    }
    if (!want) {
        /* history frame: fed, no picture yet */
        printf("[AuroraLive] history guest frame %u: fed %zu bytes, %d draw(s), %d copy cmd(s)\n",
               guest_frame, s_len, draws, copies);
        fflush(stdout);
        s_len = 0;
        return;
    }
    uint32_t w = 0, h = 0;
    int bytes = rgba ? s_readback(rgba, (uint32_t)rgba_cap, &w, &h) : 0;
    printf("[AuroraLive] guest frame %u: fed %zu bytes, %d draw(s), %d copy cmd(s), readback %d bytes (%ux%u)\n",
           guest_frame, s_len, draws, copies, bytes, w, h);
    if (bytes > 0 && rgba) {
        char path[128];
        snprintf(path, sizeof(path), "build/recomp/aurora_live_%u.ppm", guest_frame);
        FILE* f = fopen(path, "wb");
        if (f) {
            fprintf(f, "P6\n%u %u\n255\n", w, h);
            unsigned long sum[3] = {0, 0, 0};
            for (uint32_t i = 0; i < w * h; i++) {
                uint8_t r = rgba[i * 4 + 0], g = rgba[i * 4 + 1], b = rgba[i * 4 + 2];
                fputc(r, f);
                fputc(g, f);
                fputc(b, f);
                sum[0] += r;
                sum[1] += g;
                sum[2] += b;
            }
            fclose(f);
            const double n = (double)w * (double)h;
            printf("[AuroraLive] wrote %s  mean=(%.2f,%.2f,%.2f)\n", path, sum[0] / n, sum[1] / n,
                   sum[2] / n);
        }
    }
    fflush(stdout);
    s_len = 0;
#endif
}

void tls_aurora_shutdown_host(void) {
#ifdef _WIN32
    if (!tls_aurora_live_on) return;
    if (s_shutdown) s_shutdown();
    tls_aurora_live_on = 0;
    if (s_mod) { FreeLibrary(s_mod); s_mod = NULL; }
#endif
}

/* ============================================================================================
 * P4 PUBLISH (handover 5c.46 AP-BQ). See aurora_live_host.h for why this is not
 * tls_aurora_frame_end(). The differences are deliberate and small:
 *
 *  - it runs at the TOP of d3d11_present(), so the picture belongs to THIS frame;
 *  - it ignores TLS_AURORA_FROM/_TO/_SHOTS (publishing means every present is rendered);
 *  - it never prints a per-frame line: a full-run promotion would emit 3 500 of them, so the
 *    counter it reports is a cumulative one behind TLS_AURORA_STATS instead.
 *
 * Everything else is the same path the P1/P4 measurements used: the frame's bytes go to the DLL,
 * which requests its EFB copy probe and returns the de-tiled 640x448 RGBA8 payload. The probe copy
 * is an extra copy appended INSIDE aurora, which the harness replay also performs, so the picture
 * stays the one AP-BO proved byte-identical across the two paths.
 * ============================================================================ */
static uint8_t* s_pub_buf;
static size_t s_pub_cap;
static uint32_t s_pub_w, s_pub_h;
static int s_pub_ok;
static unsigned long s_pub_frames, s_pub_fail;

/* Observable counters for the long-run question (5c.46 AP-BR). The publish path is deliberately
 * silent (it runs 3 500 times), so the leak hunt needs a way to ask "how many publishes, how many
 * of them fell back to the layer" from outside without parsing a log. */
void tls_aurora_publish_stats(unsigned long* frames, unsigned long* fails) {
    if (frames) *frames = s_pub_frames;
    if (fails) *fails = s_pub_fail;
}

/* The DLL's own long-run counters (5c.46 AP-BR). "readback calls / failures / pumped empty frames
 * / captures issued / captures rejected" is what separates a readback that is falling back from one
 * that is merely slow - the two look identical from the host. */
void tls_aurora_live_probe_stats(unsigned long long* calls, unsigned long long* fails,
                                 unsigned long long* pumps, unsigned long long* captures,
                                 unsigned long long* rejected, unsigned long long* fifo_cap) {
#ifdef _WIN32
    if (calls) *calls = 0;
    if (fails) *fails = 0;
    if (pumps) *pumps = 0;
    if (captures) *captures = 0;
    if (rejected) *rejected = 0;
    if (fifo_cap) *fifo_cap = 0;
    if (s_stats) {
        uint64_t c = 0, f = 0, p = 0, cap = 0, rej = 0;
        uint32_t fifo = 0;
        s_stats(&c, &f, &p, &cap, &rej, &fifo);
        if (calls) *calls = c;
        if (fails) *fails = f;
        if (pumps) *pumps = p;
        if (captures) *captures = cap;
        if (rejected) *rejected = rej;
        if (fifo_cap) *fifo_cap = fifo;
    }
#else
    (void)calls; (void)fails; (void)pumps; (void)captures; (void)rejected; (void)fifo_cap;
#endif
}

/* ============================================================================================
 * WHERE THE PUBLISH's TIME GOES (5c.46 AP-BX).
 *
 * The field's Gfx term is now ~50 ms and §AP-BW left it as "~5.5 ms layer draw + ~43 ms
 * adapter/GPU submit", where the 43 was the *residual* of Gfx minus two priced terms - i.e. it
 * absorbed any error in either. This splits the publish itself, on the host side, with no DLL
 * change: dirty copy (ours), the DLL's `tls_aurora_live_frame` (its rewrite_frame + feed_fifo +
 * whatever the GPU does on submit), and the EFB readback. Whatever Gfx has left after those three
 * is the layer's own draw + the swap-chain present, which the perf harness already reports
 * separately. QueryPerformanceCounter twice per stage is ~50 ns, i.e. nothing at 16 ms/frame.
 * ============================================================================================ */
#ifdef _WIN32
static double qpc_ms(void) {
    static LARGE_INTEGER freq;
    LARGE_INTEGER now;
    if (!freq.QuadPart) QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&now);
    return 1000.0 * (double)now.QuadPart / (double)freq.QuadPart;
}
#else
static double qpc_ms(void) { return 0.0; }
#endif

const uint8_t* tls_aurora_published(uint32_t* w, uint32_t* h) {
    if (!s_pub_ok) return NULL;
    if (w) *w = s_pub_w;
    if (h) *h = s_pub_h;
    return s_pub_buf;
}

int tls_aurora_publish_frame(void) {
#ifdef _WIN32
    s_pub_ok = 0;
    if (!getenv("TLS_AURORA")) return 0;
    if (getenv("TLS_LAYER")) return 0;          /* the escape hatch wins over TLS_AURORA */
    if (!tls_aurora_live_on) {
        if (s_mod != NULL) return 0;
        load();
        if (!tls_aurora_live_on) return 0;
    }
    if (s_len == 0) return 0;                   /* nothing was emitted for this frame */
    if (!s_mapped) {
        if (!s_map || !s_mem1) return 0;
        if (!s_map(s_mem1, s_mem1_size, s_mem2, s_mem2_size)) return 0;
        s_mapped = 1;
        dirty_baseline();
    }
    const size_t need = 640u * 448u * 4u;
    if (s_pub_cap < need) {
        s_pub_buf = (uint8_t*)realloc(s_pub_buf, need);
        s_pub_cap = s_pub_buf ? need : 0;
        if (!s_pub_buf) return 0;
    }
    int draws = 0, copies = 0;
    double t0 = qpc_ms();
    dirty_sync();   /* the pages the guest wrote since the last feed, before aurora decodes them */
    double t1 = qpc_ms();
    s_frame(s_buf, (uint32_t)s_len, 1, &draws, &copies);
    double t2 = qpc_ms();
    s_len = 0;                                  /* consumed: the end-of-present feed sees empty */
    uint32_t w = 0, h = 0;
    int bytes = s_readback(s_pub_buf, (uint32_t)s_pub_cap, &w, &h);
    double t3 = qpc_ms();
    s_pub_win_dirty += t1 - t0;
    s_pub_win_feed += t2 - t1;
    s_pub_win_read += t3 - t2;
    s_pub_win_n++;
    s_pub_ms_dirty += t1 - t0;
    s_pub_ms_feed += t2 - t1;
    s_pub_ms_read += t3 - t2;
    s_pub_prof_n++;
    s_pub_frames++;
    if (bytes <= 0 || w == 0 || h == 0) {
        s_pub_fail++;
        if (s_pub_fail <= 8 || (s_pub_fail % 200) == 0)
            printf("[AuroraPublish] frame %lu: no readback (%d bytes, %ux%u) - the layer presents this one\n",
                   s_pub_frames, bytes, w, h);
        if ((s_pub_fail % 200) == 0 && s_pub_fail) fflush(stdout);
        return 0;
    }
    s_pub_w = w;
    s_pub_h = h;
    s_pub_ok = 1;
    if (s_pub_frames == 1 || (s_pub_frames % 500) == 0) {
        printf("[AuroraPublish] fed %lu frame(s), %d draw(s), %d copy cmd(s), %ux%u, failures %lu\n",
               s_pub_frames, draws, copies, w, h, s_pub_fail);
        fflush(stdout);
    }
    /* The split, every 100 publishes, tagged with the GUEST frame so a run's field window can be
     * read straight off the log: "feed" is the DLL's tls_aurora_live_frame (adapter + FIFO +
     * submit, undivided), "dirty" is our page copy, "readback" the EFB probe. */
    if (s_pub_win_n >= 100) {
        extern int g_runner_current_frame;
        printf("[AuroraPublish] split guest %d: dirty %.2f ms, feed %.2f ms, readback %.2f ms, "
               "publish %.2f ms/frame\n", g_runner_current_frame,
               s_pub_win_dirty / (double)s_pub_win_n, s_pub_win_feed / (double)s_pub_win_n,
               s_pub_win_read / (double)s_pub_win_n,
               (s_pub_win_dirty + s_pub_win_feed + s_pub_win_read) / (double)s_pub_win_n);
        s_pub_win_dirty = s_pub_win_feed = s_pub_win_read = 0.0;
        s_pub_win_n = 0;
        fflush(stdout);
    }
    return 1;
#else
    return 0;
#endif
}
