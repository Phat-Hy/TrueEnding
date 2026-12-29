#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "cpu/cpu.h"
#include "frontend/container/dol.h"
#include "replacements.h"
#include "gx_pipeline.h"

#define DOLRECOMP_ENABLE_REPLACEMENTS 1
#include "generated.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <intrin.h>   /* __rdtsc for the TLS_PERF_SPLIT instrument */
#include "gfx_backend.h"
#include "aurora_live_host.h"
#include "audio_player.h"
#include "tls_sym.h"
#include "gx_fifo_capture.h"
#include "tls_debug.h"

bool g_interactive_mode = false;
bool g_auto_start_game = false; // Default: clean natural boot into Title Screen
int g_runner_current_frame = 0;
/* 2026-11-16 (5z 23): the in-run CPU A/B arm. -1 = off (shipped). Read by
 * dolrecomp_dispatch_replacement in replacements.c; set once per frame from
 * TLS_CPU_AB_TOGGLE. An int so `>= 0` is the whole inert test. */
int g_cpu_ab_arm = -1;
static HWND s_hwnd = NULL;
static bool s_window_closed = false;
static GfxConfig s_gfx_config = {0};

static LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED) {
                gfx_backend_resize(LOWORD(lParam), HIWORD(lParam));
            }
            return 0;
        case WM_SYSKEYDOWN:
            // Alt + Enter toggles fullscreen
            if (wParam == VK_RETURN && (lParam & (1 << 29))) {
                gfx_backend_toggle_fullscreen();
                return 0;
            }
            break;
        case WM_CLOSE:
            s_window_closed = true;
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            s_window_closed = true;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

static bool init_display_window(int width, int height, GfxBackendType backend_type, bool vsync, int target_fps,
                                bool start_minimized) {
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = window_proc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = "TLS_Runner_Class";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    RegisterClassA(&wc);

    RECT r = {0, 0, width, height};
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);

    /* A minimised start is not a cosmetic option: activating a window mid-run steals
     * focus from whatever the user is doing (that cost this project a whole session
     * of Dolphin debugging). Create it hidden in that case and only ever show it
     * minimised without activation, so it never takes the foreground. WM_SIZE ignores
     * SIZE_MINIMIZED, so the swap chain keeps the size it was created with and the
     * back-buffer capture before Present is unaffected. */
    s_hwnd = CreateWindowA(
        "TLS_Runner_Class",
        "Project The Maybe(Not) Last Story - Native PC Port [Hardware Accelerated]",
        WS_OVERLAPPEDWINDOW | (start_minimized ? 0 : WS_VISIBLE),
        CW_USEDEFAULT, CW_USEDEFAULT,
        r.right - r.left, r.bottom - r.top,
        NULL, NULL, GetModuleHandle(NULL), NULL
    );

    if (!s_hwnd) return false;

    s_gfx_config.backend_type = backend_type;
    s_gfx_config.window_width = width;
    s_gfx_config.window_height = height;
    s_gfx_config.render_scale = 2; // 1080p scale
    s_gfx_config.target_fps = target_fps;
    s_gfx_config.vsync = vsync;
    s_gfx_config.fullscreen = false;
    s_gfx_config.aspect_ratio = GFX_ASPECT_16_9;

    if (!gfx_backend_init(s_hwnd, &s_gfx_config)) {
        printf("[Runner] Warning: Failed to initialize graphics backend, window output disabled.\n");
        return false;
    }

    if (start_minimized) {
        /* SW_SHOWMINNOACTIVE: minimised, and explicitly NOT activated. */
        ShowWindow(s_hwnd, SW_SHOWMINNOACTIVE);
    } else {
        ShowWindow(s_hwnd, SW_SHOWNORMAL);
        UpdateWindow(s_hwnd);
        SetForegroundWindow(s_hwnd);
        SetFocus(s_hwnd);
    }

    char title[256];
    snprintf(title, sizeof(title),
             "Project The Maybe(Not) Last Story (TrueEnding) - Native PC Port [%s, %s]",
             gfx_backend_get_name(), vsync ? "VSync ON" : "VSync OFF");
    SetWindowTextA(s_hwnd, title);

    timeBeginPeriod(1);
    printf("[Runner] Display window initialized (%dx%d) using %s%s\n",
           width, height, gfx_backend_get_name(),
           start_minimized ? " [minimized, no focus steal]" : "");
    return true;
}

static bool update_display_window(const u8* yuyv_fb) {
    if (!s_hwnd || s_window_closed) return false;

    MSG msg;
    while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            s_window_closed = true;
            return false;
        }
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    if (s_window_closed) return false;

    // Real-time FPS calculation in title bar
    static LARGE_INTEGER s_last_fps_qpc = {0};
    static LARGE_INTEGER s_qpc_freq = {0};
    static int s_fps_frame_count = 0;
    if (s_qpc_freq.QuadPart == 0) {
        QueryPerformanceFrequency(&s_qpc_freq);
        QueryPerformanceCounter(&s_last_fps_qpc);
    }
    s_fps_frame_count++;
    LARGE_INTEGER now_qpc;
    QueryPerformanceCounter(&now_qpc);
    double elapsed_fps_sec = (double)(now_qpc.QuadPart - s_last_fps_qpc.QuadPart) / (double)s_qpc_freq.QuadPart;
    if (elapsed_fps_sec >= 0.5) {
        double current_fps = (double)s_fps_frame_count / elapsed_fps_sec;
        char title[256];
        snprintf(title, sizeof(title),
                 "The Last Story (TrueEnding PC Port) - [%s | %.1f FPS | %s]",
                 gfx_backend_get_name(), current_fps, s_gfx_config.vsync ? "VSync ON" : "VSync OFF");
        SetWindowTextA(s_hwnd, title);
        s_last_fps_qpc = now_qpc;
        s_fps_frame_count = 0;
    }

    static uint8_t s_black_fb[640 * 480 * 2];
    static bool s_black_fb_inited = false;
    if (!s_black_fb_inited) {
        for (int i = 0; i < 640 * 480 * 2; i += 4) {
            s_black_fb[i + 0] = 16;
            s_black_fb[i + 1] = 128;
            s_black_fb[i + 2] = 16;
            s_black_fb[i + 3] = 128;
        }
        s_black_fb_inited = true;
    }
    const uint8_t* present_fb = yuyv_fb ? yuyv_fb : s_black_fb;
    gfx_backend_present(present_fb, 640, 480);
    return true;
}
#endif


/* End of the DOL's .bss. The OS places the main thread stack immediately above
 * it, so this is the one fact the host needs to compute the same memory map the
 * application's linker script defines (see init_wii_low_memory). */
static u32 s_guest_static_end = 0;

static bool load_dol_into_cpu(CPUState* cpu, const char* path) {
    DOLFile dol;
    if (!dol_load(&dol, path)) {
        fprintf(stderr, "error: failed to load DOL file: %s\n", path);
        return false;
    }

    printf("[Runner] Loaded DOL header from: %s\n", path);
    printf("         Entry Point: 0x%08X\n", dol.header.entry_point);

    // Load text sections
    for (int i = 0; i < DOL_NUM_TEXT; i++) {
        if (dol.header.text_sizes[i] == 0) continue;
        u32 addr = dol.header.text_addresses[i];
        u32 size = dol.header.text_sizes[i];
        const u8* data = dol_get_text_section(&dol, i);
        void* dest = resolve_guest_pointer(cpu, addr);
        if (dest) {
            memcpy(dest, data, size);
            printf("         Text[%d]: 0x%08X - 0x%08X (%u bytes)\n", i, addr, addr + size, size);
        } else {
            fprintf(stderr, "warn: unable to map text section %d at 0x%08X\n", i, addr);
        }
    }

    // Zero BSS prior to loading data so initialized sdata/sdata2 sections are preserved
    if (dol.header.bss_size > 0) {
        void* dest = resolve_guest_pointer(cpu, dol.header.bss_address);
        if (dest) {
            memset(dest, 0, dol.header.bss_size);
            printf("         BSS:     0x%08X - 0x%08X (%u bytes zeroed)\n",
                   dol.header.bss_address, dol.header.bss_address + dol.header.bss_size, dol.header.bss_size);
        }
        s_guest_static_end = dol.header.bss_address + dol.header.bss_size;
    }

    // Load data sections
    for (int i = 0; i < DOL_NUM_DATA; i++) {
        if (dol.header.data_sizes[i] == 0) continue;
        u32 addr = dol.header.data_addresses[i];
        u32 size = dol.header.data_sizes[i];
        const u8* data = dol_get_data_section(&dol, i);
        void* dest = resolve_guest_pointer(cpu, addr);
        if (dest) {
            memcpy(dest, data, size);
            printf("         Data[%d]: 0x%08X - 0x%08X (%u bytes)\n", i, addr, addr + size, size);
        } else {
            fprintf(stderr, "warn: unable to map data section %d at 0x%08X\n", i, addr);
        }
    }

    printf("[DOL CHECK] 0x807785E4 after load = 0x%08X (expected 0x80084F30)\n", mem_read32(cpu, 0x807785E4));
    cpu->pc = dol.header.entry_point;
    dol_free(&dol);
    return true;
}

static void init_wii_low_memory(CPUState* cpu) {
    /* The MEM1 arena low is not a free choice: the guest's OSInit takes it from
     * BI2 (0x8000310C) when that field is non-zero and skips its own computation,
     * and the very first thing the engine does with it is carve a 1 MB heap at
     * OSGetMEM1ArenaLo(). The application's linker script defines the map this
     * value has to respect (asm/ldscript.lcf):
     *
     *     _stack_end   = end of .bss
     *     _stack_addr  = _stack_end + 0x10000        (main thread stack, 64 KB)
     *     _db_stack_addr = _stack_addr + 0x2000      (debugger stack, 8 KB)
     *     __ArenaLo    = (_db_stack_addr + 31) & ~31
     *
     * Both halves were verified in the run: BSS ends at 0x808893B0 and the boot
     * thread reports stackBase=0x808993B0 / stackEnd=0x808893B0.
     *
     * The previous hardcoded 0x8088A000 was 0xC50 bytes above .bss - i.e. inside
     * the main thread's own stack, not above it. Consequences observed, not
     * inferred: the engine's 1 MB heap (arena+8) grew upward through unwritten
     * stack, and at frame 830 an allocation returned 0x80898D60, a live stack
     * address. The caller (fn_800838B8, the game's allocate-through-vtable
     * helper) stored it and then returned through its own clobbered save slot:
     * `lwz r0,0x34(r1); mtlr r0; blr` with r0 = 0xAA, dispatching pc 0xA8. The
     * boot thread then executed string data ("...el/textures/...") as code and
     * never re-entered the frame loop. TLS_WATCH_ADDR on 0x8087E768 showed
     * OSSetMEM1ArenaLo(0x8088A000) at frame 0 from lr=0x805EB7EC, i.e. through
     * the BI2 field written below, which is why this is the fix. */
    const u32 app_stack_size = 0x10000u;  /* _stack_addr - _stack_end */
    const u32 db_stack_size  = 0x2000u;   /* _db_stack_addr - _stack_addr */
    u32 static_end = s_guest_static_end ? s_guest_static_end : 0x808893B0u;
    u32 arena_lo = (static_end + app_stack_size + db_stack_size + 31u) & ~31u;
    /* TLS_ARENALO=<hex> overrides for A/B experiments only. */
    {
        const char* e = getenv("TLS_ARENALO");
        if (e) {
            arena_lo = (u32)strtoul(e, NULL, 0);
            printf("[Runner] MEM1 arena low overridden to 0x%08X (TLS_ARENALO)\n", arena_lo);
        }
    }

    // Standard Wii low memory configuration (OS hardware/arena pointers)
    mem_write32(cpu, 0x80000028, 0x04000000); // MEM1 size: 64 MB
    mem_write32(cpu, 0x8000002C, 0x00000002); // Console type: Wii
    mem_write32(cpu, 0x80000030, arena_lo);   // OSBootInfo ArenaLo
    mem_write32(cpu, 0x80000034, 0x83FE0000); // ArenaHi

    mem_write32(cpu, 0x800000E4, 0);          // __OSCurrentThread = NULL
    mem_write32(cpu, 0x800000E8, 0);          // __OSCurrentContext = NULL

    mem_write32(cpu, 0x800000F0, 0x04000000); // MEM2 size: 64 MB
    mem_write32(cpu, 0x800000F4, 0);          // Wii mode (no GameCube BI2)
    mem_write32(cpu, 0x800000F8, 243000000);  // Bus clock: 243 MHz (0x0E7BE200)
    mem_write32(cpu, 0x800000FC, 60750000);   // Time base frequency: 60.75 MHz (0x039EF880)

    // MEM2 Arena boundaries (OSBootInfo & OSBI2)
    mem_write32(cpu, 0x800030E4, 0x90002000); // MEM2 ArenaLo
    mem_write32(cpu, 0x800030E8, 0x93FE0000); // MEM2 ArenaHi

    // OS BI2 table
    mem_write32(cpu, 0x8000310C, arena_lo);   // BI2 MEM1 ArenaLo (OSInit consumes this)
    mem_write32(cpu, 0x80003110, 0x83FE0000); // BI2 MEM1 ArenaHi
    mem_write32(cpu, 0x80003124, 0x90002000); // BI2 MEM2 ArenaLo
    mem_write32(cpu, 0x80003128, 0x93FE0000); // BI2 MEM2 ArenaHi
    mem_write32(cpu, 0x80003130, 0x93FE0000); // BI2 IPC Buffer Lo
    mem_write32(cpu, 0x80003134, 0x94000000); // BI2 IPC Buffer Hi
    mem_write32(cpu, 0x80003138, 0x04000000); // BI2 Simulated Memory Size (64 MB)

    // Pre-initialize AX audio readiness flag in .sbss (0x8087FFA0)
    mem_write32(cpu, 0x8087FFA0, 1);

    // Pre-initialize NAND and FS library readiness flags
    mem_write32(cpu, 0x80880120, 2); // s_libState = 2 (NAND_LIB_INITIALIZED)
    mem_write32(cpu, 0x8087E8C0, 1); // __fsFd = 1 (ISFS initialized)
}

static inline bool tls_is_system_idle(CPUState* ctx) {
    /* "Idle" may only skip execution when the guest has no pending work. Testing
     * only PC + RunQueueBits is not enough: when the guest sits in the OS idle loop
     * (`while (!*(0x8087F840)) {}` at 0x805F50B0) with no thread in a run queue,
     * that test reports idle forever - so the runner never executes a block, the
     * guest never observes the reschedule word the host raises each vblank, and the
     * whole engine appears to hang at a healthy 60 FPS. Including the pending-work
     * word lets the guest exit its own idle loop and reschedule.
     * TLS_IDLE_IGNORE_PENDING=1 restores the old predicate for A/B. */
    static int s_use_pending = -1;
    if (s_use_pending < 0) s_use_pending = getenv("TLS_IDLE_IGNORE_PENDING") ? 0 : 1;
    if (!tls_is_idle_address(ctx->pc)) return false;
    if (mem_read32(ctx, 0x8087FC60) != 0) return false;
    if (s_use_pending && mem_read32(ctx, 0x8087F840) != 0) return false;
    return true;
}

/* Task-vtable watchpoint. The Chapter 1 handoff dies because the task scheduler
 * executes `lwz r12,12(r12); bctrl` (0x800D28B4) on task objects whose vtable
 * word is 0, so it reads guest address 0x0C and calls 0x01FFFFFC. These two
 * objects are the ones TaskManager still holds when that happens; report every
 * change to their vtable word together with the block that performed it, so the
 * writer - not its victim - is named.
 *
 * OFF BY DEFAULT, and it has to be: it reads TWO guest words every 8th dispatched block, i.e.
 * 40 000 guest reads per field frame, and the sampling profiler attributes **5.4 % of the field's
 * CPU** to `tls_run_blocks` for that loop alone (the hottest single address in the profile is
 * `lea s_addrs.10`, the watch's own array). `TLS_PERF_SPLIT` was right that the per-block chassis
 * is ≈ 0 ms - the sampler was looking at this watchpoint, not at the loop. It has already done its
 * job (the writer behind the handoff crash was named), so it is opt-in like every other
 * instrument: TLS_WATCH_TASK_VTABLES=1. */
static int host_watch_task_vtables_on(void) {
    static int s_on = -1;
    if (s_on < 0) {
        const char* e = getenv("TLS_WATCH_TASK_VTABLES");
        s_on = (e && *e && *e != '0') ? 1 : 0;
    }
    return s_on;
}

static void host_watch_task_vtables(CPUState* ctx, u32 block_pc) {
    static const u32 s_addrs[2] = {0x80ADC930u, 0x80B7C950u};
    static u32 s_prev[2] = {0xDEADBEEFu, 0xDEADBEEFu};
    static u32 s_reports = 0;
    for (int i = 0; i < 2; i++) {
        u32 vt = mem_read32(ctx, s_addrs[i]);
        if (s_prev[i] != 0xDEADBEEFu && vt != s_prev[i] && s_reports < 8) {
            s_reports++;
            printf("[Runner] Task vtable watch: 0x%08X 0x%08X -> 0x%08X by block 0x%08X "
                   "(frame %d, lr=0x%08X sp=0x%08X)\n",
                   s_addrs[i], s_prev[i], vt, block_pc, g_runner_current_frame,
                   ctx->lr, ctx->gpr[1]);
            fflush(stdout);
        }
        s_prev[i] = vt;
    }
}

/* Sampled dispatch addresses from the most recent interpreter slice. Used to name
 * the code responsible when a frame burns its entire block budget without
 * producing any geometry - the failure mode where the window keeps reporting a
 * healthy 60 FPS while nothing renders. Sampling one block in 1024 keeps the
 * hot path at a single predictable branch. */
static u32 s_slice_samples[64];
static u32 s_slice_sample_count;

static void host_report_runaway_slice(int frame, int frame_blocks, const char* why) {
    static u32 s_reports = 0;
    if (s_reports >= 3) return;
    s_reports++;
    printf("[Runner] Frame %d burned %d blocks without rendering (%s); sampled dispatches:\n",
           frame, frame_blocks, why);
    for (u32 i = 0; i < s_slice_sample_count; i++) {
        printf("           0x%08X\n", s_slice_samples[i]);
    }
    fflush(stdout);
}

/* __OSCurrentThread watchpoint. tls_wait_probe showed the guest sleeping inside
 * OSSleepThread on 0x807C6F60 with the queue argument correct but the wake never
 * arriving; the same probe read __OSCurrentThread (0x800000E4) as 0x80000001 and
 * later 0x90000004 - neither is a thread object. OSSleepThread loads that global
 * and writes the thread state through it, so once it is junk the sleep/reschedule
 * pair cannot work and the caller spins. Sample it every block while
 * TLS_WATCH_CURRENT_THREAD=1 and name the block that changed it. */
static u32 s_first_thread = 0; /* thread running at the first dispatch: the boot/main thread */
/* The env-read half of the watch's gate, factored out so the dispatch loop can hoist it to
 * slice entry instead of paying a call + a cached-env load per dispatched block (see
 * tls_run_blocks). The answer cannot change inside a slice: it is one getenv, cached. */
static int host_watch_current_thread_on(void) {
    static int s_enabled = -1;
    if (s_enabled < 0) s_enabled = getenv("TLS_WATCH_CURRENT_THREAD") ? 1 : 0;
    return s_enabled;
}

static void host_watch_os_current_thread(CPUState* ctx, u32 block_pc) {
    static u32 s_prev = 0;
    static int s_reports = 0;
    static int s_bad_reports = 0;
    static int s_have_prev = 0;
    /* The "thread running at the first dispatch" capture (s_first_thread) used to live here,
     * unconditionally, which is what forced a per-block call even when the watch was off. It
     * is now done by the dispatch loop itself, at the same point in the block (after the
     * dispatch, while s_first_thread is still unset), so the shutdown report it feeds is
     * unchanged. */
    if (!host_watch_current_thread_on()) return;
    u32 cur = mem_read32(ctx, 0x800000E4);
    if (!s_have_prev) { s_prev = cur; s_have_prev = 1; return; }
    if (cur == s_prev) return;
    u32 prev = s_prev;
    s_prev = cur;
    /* Anything that is not a 4-byte aligned address in the MEM1/MEM2 heaps is not
     * an OSThread. Those transitions are the ones that matter; ordinary thread
     * switches between two real thread objects are summarised by count only. */
    bool invalid = (cur != 0) && ((cur & 3u) != 0u || cur < 0x80000000u);
    if (invalid) {
        if (s_bad_reports++ >= 40) return;
    } else if (s_reports >= 6) {
        return;
    } else {
        s_reports++;
    }
    printf("[Runner] __OSCurrentThread 0x%08X -> 0x%08X%s by block pc=0x%08X lr=0x%08X sp=0x%08X (frame %d)\n",
           prev, cur, invalid ? " [INVALID]" : "", block_pc, ctx->lr, ctx->gpr[1], g_runner_current_frame);
    printf("         0x800000C0:");
    for (u32 a = 0x800000C0; a < 0x80000100; a += 4) printf(" %08X", mem_read32(ctx, a));
    printf("\n");
    u32 sp = ctx->gpr[1];
    for (int depth = 0; depth < 8; depth++) {
        if (sp < 0x80000000u || sp >= 0x80800000u || (sp & 3u)) break;
        u32 back = mem_read32(ctx, sp);
        u32 saved_lr = mem_read32(ctx, sp + 4);
        printf("         frame %d sp=0x%08X lr=0x%08X back=0x%08X\n", depth, sp, saved_lr, back);
        if (back <= sp) break;
        sp = back;
    }
    fflush(stdout);
}

/* Generic sampled memory watch. TLS_WATCH_ADDR=0xAAAAAAAA,0xBBBBBBBB (up to 4)
 * reports every change of those words together with the block that made it.
 * Sampling once per dispatched block catches stores of any width (byte, word,
 * memcpy), which a mem_write32 hook would miss. It follows a stalled manager's
 * pending-operation pointer and thread-queue heads without hardcoding addresses. */
/* File scope rather than function-local: the dispatch loop asks "is a watch armed" ONCE per
 * slice (host_watch_addrs_ready) and then calls the watch only when the answer is yes. The
 * old shape called this function on every dispatched block and let it discover that it was
 * unarmed - 321 000 call+prologue+load+ret pairs a frame for a watch almost never armed. */
static u32 s_addr[4];
static u32 s_prev[4];
static int s_n = 0;
static int s_reports = 0;
static int s_from = -1, s_to = -1;
static int s_init = -1;

static void host_watch_addrs_configure(void) {
    if (s_init >= 0) return;
    s_init = 1;
    {
        const char* env = getenv("TLS_WATCH_ADDR");
        if (env) {
            const char* p = env;
            while (*p && s_n < 4) {
                /* Base 16, not base 0: the documented form is a bare hex address
                 * (`TLS_WATCH_ADDR=92AEAEC0`), and strtoul(...,0) stops at the first hex
                 * letter - so the address silently became 92 (or 80536), the watch never
                 * matched and the run reported zero changes, which reads exactly like
                 * "nothing writes here" (handover 5c.46 AP-V5). */
                s_addr[s_n] = (u32)strtoul(p, (char**)&p, 16);
                s_prev[s_n] = 0xDEADBEEFu;
                s_n++;
                while (*p == ',' || *p == ' ') p++;
            }
        }
        /* TLS_WATCH_FROM=<frame> / TLS_WATCH_TO=<frame> bound the watch in GUEST frames.
         * Needed whenever the address is rewritten every frame: the 300-report cap then
         * spends itself on the first noisy frames and the window of interest never
         * reaches the log (handover 5c.46 AP-R - the hero bake's source is rewritten
         * every frame, so an ungated watch answered nothing). */
        { const char* f = getenv("TLS_WATCH_FROM"); s_from = f ? atoi(f) : -1; }
        { const char* t = getenv("TLS_WATCH_TO");   s_to   = t ? atoi(t) : -1; }
    }
}

static int host_watch_addrs_ready(void) {
    host_watch_addrs_configure();
    return s_n != 0;
}

static void host_watch_addrs(CPUState* ctx, u32 block_pc) {
    host_watch_addrs_configure();
    if (s_n == 0) return;
    if (s_from >= 0 && g_runner_current_frame < s_from) return;
    if (s_to >= 0 && g_runner_current_frame > s_to) return;
    for (int i = 0; i < s_n; i++) {
        u32 v = mem_read32(ctx, s_addr[i]);
        if (s_prev[i] == 0xDEADBEEFu) { s_prev[i] = v; continue; }
        if (v == s_prev[i]) continue;
        u32 old = s_prev[i];
        s_prev[i] = v;
        if (s_reports++ >= 300) continue;
        {
            /* Symbolised with config/symbols.txt (Track A's map, recomp/tls_sym.c), so a hit is
             * readable in the log: "by block pc=fn_802189EC+0x3C" instead of bare hex. */
            char sym[80];
            tls_sym_format(block_pc, sym, sizeof(sym));
            printf("[Runner] WATCH 0x%08X: 0x%08X -> 0x%08X by block pc=0x%08X (%s) lr=0x%08X "
                   "(frame %d) r3=0x%08X r4=0x%08X r5=0x%08X r6=0x%08X\n",
                   s_addr[i], old, v, block_pc, sym, ctx->lr, g_runner_current_frame,
                   ctx->gpr[3], ctx->gpr[4], ctx->gpr[5], ctx->gpr[6]);
        }
        fflush(stdout);
    }
}

/* PC histogram for a slice that burned its entire block budget while producing no
 * geometry. The per-frame PC sample names only where the guest happened to stop, so
 * it cannot tell "parked in an allocator" from "grinding through a loop"; counting
 * every 32nd dispatched block does. TLS_PC_HIST=1. */
#define TLS_PC_HIST_MAX 512
static u32 s_pch_pc[TLS_PC_HIST_MAX];
static u32 s_pch_cnt[TLS_PC_HIST_MAX];
static u32 s_pch_n;
static u32 s_pch_samples;

static int host_pc_hist_enabled(void) {
    static int s_on = -1;
    if (s_on < 0) s_on = getenv("TLS_PC_HIST") ? 1 : 0;
    return s_on;
}

static inline void host_pc_hist_sample(u32 pc) {
    if (!s_pch_n && s_pch_n >= TLS_PC_HIST_MAX) return;
    s_pch_samples++;
    for (u32 i = 0; i < s_pch_n; i++) {
        if (s_pch_pc[i] == pc) { s_pch_cnt[i]++; return; }
    }
    if (s_pch_n < TLS_PC_HIST_MAX) {
        s_pch_pc[s_pch_n] = pc;
        s_pch_cnt[s_pch_n] = 1;
        s_pch_n++;
    }
}

static void host_pc_hist_reset(void) {
    s_pch_n = 0;
    s_pch_samples = 0;
}

static void host_pc_hist_report(int frame, u32 frame_blocks) {
    printf("[Runner] Frame %d used %u blocks with no output; top dispatched PCs "
           "(%u samples):\n", frame, frame_blocks, s_pch_samples);
    for (int rank = 0; rank < 8; rank++) {
        u32 best = 0;
        for (u32 i = 1; i < s_pch_n; i++) if (s_pch_cnt[i] > s_pch_cnt[best]) best = i;
        if (!s_pch_n || !s_pch_cnt[best]) break;
        printf("          0x%08X  %6u samples (%5.1f%%)\n", s_pch_pc[best], s_pch_cnt[best],
               100.0 * (double)s_pch_cnt[best] / (double)(s_pch_samples ? s_pch_samples : 1));
        s_pch_cnt[best] = 0;
    }
    fflush(stdout);
}

/* PHASE 5 INSTRUMENT state - see the note in tls_run_blocks(). Zero unless TLS_PERF_SPLIT=1. */
unsigned long long tls_split_in_cycles = 0;
unsigned long long tls_split_blocks = 0;
static double s_tsc_per_s = 0.0;

/* The TSC runs at a constant rate but not at the core frequency, so it has to be calibrated
 * against QueryPerformanceCounter before its cycles mean anything in ms. Done once, for 50 ms,
 * and only when an instrument asks for it. */
static double tls_tsc_per_s(void) {
    if (s_tsc_per_s > 0.0) return s_tsc_per_s;
    LARGE_INTEGER f, a, b;
    if (!QueryPerformanceFrequency(&f) || f.QuadPart == 0) return 0.0;
    QueryPerformanceCounter(&a);
    unsigned long long t0 = __rdtsc();
    Sleep(50);
    QueryPerformanceCounter(&b);
    unsigned long long t1 = __rdtsc();
    double dt = (double)(b.QuadPart - a.QuadPart) / (double)f.QuadPart;
    if (dt <= 0.0) return 0.0;
    s_tsc_per_s = (double)(t1 - t0) / dt;
    return s_tsc_per_s;
}

/* Cost of one address -> function lookup, measured rather than inferred: `dolrecomp_find_original`
 * is pure (no side effects, no guest state), so a batch of calls in a loop prices it without
 * changing anything. Reported as ns per lookup on the 30-frame line. */
static double tls_split_lookup_ns(u32 pc) {
    double hz = tls_tsc_per_s();
    if (hz <= 0.0) return -1.0;
    volatile unsigned long long sink = 0;
    const int n = 4096;
    unsigned long long c0 = __rdtsc();
    for (int i = 0; i < n; i++)
        sink = (sink ^ (unsigned long long)(size_t)dolrecomp_find_original(pc + (u32)((i & 7) * 4)));
    unsigned long long c1 = __rdtsc();
    (void)sink;
    return (double)(c1 - c0) / (double)n * 1e9 / hz;
}

/* POOR-MAN'S SAMPLING PROFILER (TLS_PROFILE=1).
 *
 * The phase-5 split instrument (see tls_run_blocks) says the ENTIRE field guest CPU happens
 * inside the dispatched block, which retires "the chassis is the cost" as an explanation - but
 * it does not say what inside the block costs. Guessing from the emitted C is how this project
 * has been wrong before, so: a sampler thread suspends the CPU thread for ~4 us every 200 us,
 * reads its RIP, and stores it. The main thread arms the sampler only for the CPU phase of a
 * frame (TLS_PROFILE_FROM=<frame> < frame <= TLS_PROFILE_TO=<frame>), so the samples are guest
 * execution and not aurora's GPU wait.
 *
 * The RIPs are dumped raw (u64 samples + a header) and symbolized offline against `nm -n` of the
 * same exe, because that keeps the instrument free of any symbol machinery and lets a Python
 * script re-aggregate without another run (tools/profile_map.py).
 *
 * Numbers it CANNOT give: guest PC (it is host RIP), and anything inside the aurora DLL (a RIP in
 * another module is recorded as module_base 0 and reported as `<external>`), which is what
 * TLS_PRESENT_SPLIT is for. */
static volatile LONG s_prof_armed = 0;
static volatile LONG s_prof_quit = 0;
static unsigned long long* s_prof_buf = NULL;
static unsigned s_prof_cap = 0;
static volatile unsigned s_prof_n = 0;
static unsigned long long s_prof_module_base = 0;
static void* s_prof_thread_handle = NULL;

static DWORD WINAPI prof_sampler_thread(LPVOID arg) {
    (void)arg;
    HANDLE h = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION,
                          FALSE, (DWORD)(uintptr_t)arg);
    if (!h) return 0;
    LARGE_INTEGER freq, a, b;
    QueryPerformanceFrequency(&freq);
    CONTEXT c;
    while (!InterlockedCompareExchange(&s_prof_quit, 0, 0)) {
        if (InterlockedCompareExchange(&s_prof_armed, 1, 1)) {
            if (SuspendThread(h) != (DWORD)-1) {
                c.ContextFlags = CONTEXT_CONTROL;
                if (GetThreadContext(h, &c)) {
                    unsigned i = s_prof_n;
                    if (i < s_prof_cap) {
                        s_prof_buf[i] = (unsigned long long)c.Rip;
                        s_prof_n = i + 1u;
                    }
                }
                ResumeThread(h);
            }
        }
        /* 200 us busy-wait: Sleep(1) is 1-15 ms depending on the timer resolution, which would
         * sample ~20 times a frame instead of ~400. */
        QueryPerformanceCounter(&a);
        do { QueryPerformanceCounter(&b); }
        while ((b.QuadPart - a.QuadPart) * 1000000LL < freq.QuadPart * 200LL);
    }
    CloseHandle(h);
    return 0;
}

static int s_prof_from = -1, s_prof_to = -1;
static void prof_configure(void) {
    static int done = 0;
    if (done) return;
    done = 1;
    if (!getenv("TLS_PROFILE")) return;
    const char* f = getenv("TLS_PROFILE_FROM");
    const char* t = getenv("TLS_PROFILE_TO");
    s_prof_from = f ? atoi(f) : 0;
    s_prof_to = t ? atoi(t) : 0x7FFFFFFF;
    s_prof_cap = 262144u;
    s_prof_buf = (unsigned long long*)malloc((size_t)s_prof_cap * sizeof(unsigned long long));
    if (!s_prof_buf) { s_prof_cap = 0; return; }
    s_prof_module_base = (unsigned long long)(uintptr_t)GetModuleHandleA(NULL);
    /* The handle is opened inside the thread from the MAIN thread's id, passed by value: the CPU
     * thread is the one that calls prof_configure(), so GetCurrentThreadId() here is its id. */
    s_prof_thread_handle = CreateThread(NULL, 0, prof_sampler_thread,
                                        (LPVOID)(uintptr_t)GetCurrentThreadId(), 0, NULL);
    if (s_prof_thread_handle) SetThreadPriority(s_prof_thread_handle, THREAD_PRIORITY_ABOVE_NORMAL);
    fprintf(stderr, "[Profile] sampler armed for frames %d..%d, cap %u samples\n", s_prof_from, s_prof_to, s_prof_cap);
}

static void prof_finish(void) {
    if (!s_prof_thread_handle) return;
    InterlockedExchange(&s_prof_armed, 0);
    InterlockedExchange(&s_prof_quit, 1);
    WaitForSingleObject(s_prof_thread_handle, 2000);
    FILE* f = fopen("logs_ap/profile_rips.bin", "wb");
    if (f) {
        unsigned long long hdr[3] = { 0x544C5350524F4631ULL /* "TLSPROF1" */,
                                      s_prof_module_base, (unsigned long long)s_prof_n };
        fwrite(hdr, sizeof(hdr), 1, f);
        fwrite(s_prof_buf, sizeof(unsigned long long), s_prof_n, f);
        fclose(f);
        fprintf(stderr, "[Profile] wrote %u samples to logs_ap/profile_rips.bin\n", s_prof_n);
    }
}

static inline int tls_run_blocks(CPUState* ctx, u32 max_blocks) {
    u32 blocks = 0;
    s_slice_sample_count = 0;
    static int s_pch_enabled_cached = -1;
    if (s_pch_enabled_cached < 0) s_pch_enabled_cached = host_pc_hist_enabled();
    /* PHASE 5 INSTRUMENT (TLS_PERF_SPLIT=1): how much of the frame's guest CPU is the CHASSIS
     * (the per-block loop, the dispatcher lookup, the replacement gate, the watch hooks) and how
     * much is the lifted block body? Without this split, "the emitter is the lever" is an
     * assumption: direct-threaded exits can only remove chassis cost, and register caching only
     * block-body cost, so the two changes need different numbers to justify them.
     *
     * Only every 8th block is sampled (the two __rdtsc calls would otherwise add ~40 cycles to
     * every one of 321 000 blocks a frame, which is exactly the term being measured). The
     * instrument reports in-call cycles; the chassis figure is the frame's own CPU ms minus that,
     * so the sampling overhead lands in neither term twice. */
    static int s_split = -1;
    if (s_split < 0) s_split = getenv("TLS_PERF_SPLIT") ? 1 : 0;
    const unsigned s_split_mask = 7u;

    /* HOISTED INSTRUMENT GATES (phase 5, 2026-11-15). Four of the per-block questions - "is
     * the split instrument on", "is the current-thread watch armed", "is an address watch
     * armed", "is the task-vtable watch on" - were re-answered inside the loop on every
     * dispatched block, each as an out-of-line call with its own cached-env load and, for the
     * address watch, its own TLS_WATCH_ADDR parse check. Their answers are getenv properties:
     * they cannot change inside a slice. Hoisting them costs four loads and a branch per
     * SLICE, and removes two call/return pairs, two prologue loads and one static-array
     * address computation per BLOCK - 321 000 blocks a frame.
     *
     * The rest of the loop (the idle predicate's two guest reads, the PC-progress compare, the
     * budget compare) is NOT hoistable: those change as the block runs, and §5t's finding is
     * that the loop's cost is these CHECKS, not its exits.
     *
     * TLS_LOOP_NO_HOIST=1 restores the per-block calls on this same binary, so the pair that
     * prices this change never compares two builds. */
    static int s_no_hoist = -1;
    if (s_no_hoist < 0) s_no_hoist = getenv("TLS_LOOP_NO_HOIST") ? 1 : 0;
    const int old_watch_path = s_no_hoist != 0;
    const int w_thread = host_watch_current_thread_on();
    const int w_addrs = host_watch_addrs_ready();
    const int w_vtables = host_watch_task_vtables_on();
    while (max_blocks == 0u || blocks < max_blocks) {
        if (tls_is_system_idle(ctx)) {
            break;
        }
        u32 pc_before = ctx->pc;
        if (s_split && (blocks & s_split_mask) == 0u) {
            unsigned long long c0 = __rdtsc();
            int ok = dolrecomp_call(ctx, ctx->pc);
            unsigned long long c1 = __rdtsc();
            tls_split_in_cycles += (c1 - c0);
            tls_split_blocks += 1u;
            if (!ok) return 0;
        } else if (!dolrecomp_call(ctx, ctx->pc)) {
            return 0;
        }
        if (ctx->exception) return 0;
        blocks++;
#ifndef TLS_PERF_NOWATCH
        /* AP-EB hook census (handover §13 experiment 2): these two are pure
         * instrumentation, so with the gates hoisted the shipped loop pays one predictable
         * register test per block instead of two calls. `-DTLS_PERF_NOWATCH` still compiles
         * them out entirely, which is the shape a future session should measure against.
         *
         * s_first_thread (the thread running at the first dispatch, reported at shutdown) is
         * captured HERE now, unchanged in timing - after the dispatch, while still zero -
         * because the current-thread watch itself is no longer called when it is off. */
        if (__builtin_expect(s_first_thread == 0, 0)) s_first_thread = mem_read32(ctx, 0x800000E4);
        if (__builtin_expect(old_watch_path, 0)) {
            host_watch_os_current_thread(ctx, pc_before);
            host_watch_addrs(ctx, pc_before);
        } else {
            if (__builtin_expect(w_thread, 0)) host_watch_os_current_thread(ctx, pc_before);
            if (__builtin_expect(w_addrs, 0)) host_watch_addrs(ctx, pc_before);
        }
#endif

        if ((blocks & 1023u) == 0u && s_slice_sample_count < 64) {
            s_slice_samples[s_slice_sample_count++] = ctx->pc;
        }
        if ((blocks & 31u) == 0u && s_pch_enabled_cached) {
            host_pc_hist_sample(ctx->pc);
        }
#ifndef TLS_PERF_NOWATCH
        if (__builtin_expect(w_vtables, 0) && (blocks & 7u) == 0u) {
            host_watch_task_vtables(ctx, pc_before);
        }
#endif

        // A dispatch that leaves PC where it was cannot make progress. Inside
        // the DOL image that is legitimate (the guest's own spin loops, e.g. the
        // boot handshake at 0x800065EC and the OS idle loop, do exactly this and
        // are expected to run until the block budget ends the slice). Outside the
        // DOL image there is no block to return to at all, so the interpreter
        // would re-enter the same dead dispatch forever at ~zero cost: that is
        // the wedge that reported a healthy 60 FPS over a black screen
        // (PC pinning at the 0xFFFFFFFC host-callback sentinel). End the slice
        // and say so instead of hiding it.
        if (ctx->pc == pc_before && !(ctx->pc >= 0x80003000u && ctx->pc < 0x80730000u)) {
            static u32 s_reported_pcs[8];
            static u32 s_reported_count = 0;
            u32 i = 0;
            while (i < s_reported_count && s_reported_pcs[i] != pc_before) i++;
            if (i == s_reported_count && s_reported_count < 8) {
                s_reported_pcs[s_reported_count++] = pc_before;
                printf("[Runner] Dead dispatch: PC 0x%08X is outside guest code and did not advance "
                       "(lr=0x%08X sp=0x%08X cur_thread=0x%08X run_bits=0x%08X) - ending slice\n",
                       pc_before, ctx->lr, ctx->gpr[1],
                       mem_read32(ctx, 0x800000E4), mem_read32(ctx, 0x8087FC60));
                fflush(stdout);
            }
            return (int)blocks;
        }

        if (*(uint32_t*)(ctx->ram + 0x007785E4) != 0x304F0880) {
            printf("[CORRUPT DETECTED IN BLOCK] PC=0x%08X LR=0x%08X block=%u val=0x%08X\n",
                   ctx->pc, ctx->lr, blocks, mem_read32(ctx, 0x807785E4));
            printf("[CORRUPT] Memory around 0x807785C0 - 0x80778600:\n");
            for (u32 a = 0x807785C0; a < 0x80778600; a += 16) {
                printf("  0x%08X: %08X %08X %08X %08X\n",
                       a, mem_read32(ctx, a), mem_read32(ctx, a+4),
                       mem_read32(ctx, a+8), mem_read32(ctx, a+12));
            }
            fflush(stdout);
            static const u32 s_vtable_orig[16] = {
                0x00000000, 0x00000000, 0x807320D0, 0x807785B8,
                0x807320E8, 0x00000000, 0x80778608, 0x00000000,
                0x80084E78, 0x80084F30, 0x80084F58, 0x80084F6C,
                0x80084F7C, 0x80084FA8, 0x807785D0, 0x00000000
            };
            for (int i = 0; i < 16; i++) {
                mem_write32(ctx, 0x807785C0 + i * 4, s_vtable_orig[i]);
            }
        }
    }
    return (int)blocks;
}

static void host_wakeup_thread_queue(CPUState* cpu, u32 queue_addr) {
    u32 head = mem_read32(cpu, queue_addr);
    if (!head || head < 0x80000000 || head >= 0x82000000) {
        if (head != 0) {
            mem_write32(cpu, queue_addr, 0);
            mem_write32(cpu, queue_addr + 4, 0);
        }
        return;
    }

    // Safely unlink all waiting threads from this queue and move to RunQueue directly in guest memory
    u32 cur = head;
    while (cur >= 0x80000000 && cur < 0x82000000) {
        {
            static int s_wp = -1;
            if (s_wp < 0) s_wp = getenv("TLS_WAKE_PROBE") ? 1 : 0;
            if (s_wp) {
                printf("[WAKE] q=0x%08X thr=0x%08X state=%u susp=%d prio=%u bits_before=0x%08X\n",
                       queue_addr, cur, (unsigned)mem_read16(cpu, cur + 0x2C8),
                       (int)mem_read32(cpu, cur + 0x2CC), mem_read32(cpu, cur + 0x2D0),
                       mem_read32(cpu, 0x8087FC60));
                fflush(stdout);
            }
        }
        u32 next = mem_read32(cpu, cur + 0x2E0); // cur->link.next
        if (!next) {
            mem_write32(cpu, queue_addr + 4, 0); // queue->tail = NULL
        } else {
            mem_write32(cpu, next + 0x2E4, 0);   // next->link.prev = NULL
        }
        mem_write32(cpu, queue_addr, next);       // queue->head = next

        mem_write16(cpu, cur + 0x2C8, 1);        // thread->state = OS_THREAD_STATE_READY (1)
        s32 suspend = (s32)mem_read32(cpu, cur + 0x2CC);
        if (suspend <= 0) {
            // SetRun(thread)
            u32 prio = mem_read32(cpu, cur + 0x2D0);
            if (prio < 32) {
                u32 rq = 0x807CB970 + prio * 8;  // RunQueue[prio]
                mem_write32(cpu, cur + 0x2DC, rq); // thread->queue = rq
                u32 tail = mem_read32(cpu, rq + 4);
                if (!tail) {
                    mem_write32(cpu, rq, cur);    // rq->head = cur
                } else {
                    mem_write32(cpu, tail + 0x2E0, cur); // tail->link.next = cur
                }
                mem_write32(cpu, cur + 0x2E4, tail); // cur->link.prev = tail
                mem_write32(cpu, cur + 0x2E0, 0);    // cur->link.next = NULL
                mem_write32(cpu, rq + 4, cur);       // rq->tail = cur

                u32 bits = mem_read32(cpu, 0x8087FC60); // RunQueueBits
                bits |= (1u << (31 - prio));
                mem_write32(cpu, 0x8087FC60, bits);
                mem_write32(cpu, 0x8087FC5C, 1);        // RunQueueHint = TRUE

                /* OSWakeupThread also raises the "reschedule needed" word at
                 * 0x8087F840 (its own code ORs into it at 0x805F5E0C). The OS idle
                 * loop at 0x805F50B0 is literally `while (*(0x8087F840) == 0) {}`,
                 * so a wake delivered by hand _without_ this word leaves the guest
                 * spinning in the idle loop forever - which is the state the run dies
                 * in. Set it exactly like the guest would. TLS_WAKE_NO_RESCHED=1
                 * restores the incomplete behaviour for A/B. */
                static int s_resched = -1;
                if (s_resched < 0) s_resched = getenv("TLS_WAKE_NO_RESCHED") ? 0 : 1;
                if (s_resched) {
                    u32 need = mem_read32(cpu, 0x8087F840);
                    mem_write32(cpu, 0x8087F840, need | 1u);
                }
            }
        }
        cur = next;
    }
}

/* A host callback runs guest code inside the interrupted thread's register set
 * with TLS_HOST_CALLBACK_SENTINEL in LR. If that guest code lets the scheduler
 * run (OSSleepThread / __OSReschedule), the guest saves the *current* context
 * into the interrupted thread's OSThread, so the sentinel can end up as that
 * thread's saved return address; when the thread is resumed it "returns" to
 * 0xFFFFFFFC. No run has been observed doing this (TLS_HOSTCALLBACK_PROBE would
 * say so), and the stray-sentinel report that used to fire once per run turned
 * out to be a *symptom* of stack corruption, not of this path (see §5c.9 of the
 * handover). The leak is silent and unrecoverable when it does happen, so repair
 * it against the host's own saved interrupted state instead of leaving it to the
 * generic invalid-address safeguard. Inert in practice. */
static void host_repair_sentinel_in_thread(CPUState* cpu, u32 thread, const CPUState* interrupted) {
    if (!thread || thread < 0x80000000u || thread >= 0x94000000u) return;
    u32 lr = mem_read32(cpu, thread + 0x84);        /* OSContext.lr   */
    if (lr != TLS_HOST_CALLBACK_SENTINEL && lr != 0xFFFFFFFFu && lr != 0xFFFFFFFDu) return;
    mem_write32(cpu, thread + 0x84, interrupted->lr);   /* OSContext.lr   */
    mem_write32(cpu, thread + 0x198, interrupted->pc);  /* OSContext.srr0 */
    static int s_reports = 0;
    if (s_reports++ < 4) {
        printf("[Runner] Repaired host sentinel leaked into thread 0x%08X context "
               "(lr 0x%08X -> 0x%08X) - the callback ran scheduler code\n",
               thread, lr, interrupted->lr);
        fflush(stdout);
    }
}

/* Run one guest function as a host-invoked "interrupt" and restore the CPU
 * registers afterwards. Memory effects persist, which is what a scheduler call
 * needs: OSWakeupThread moves a thread from a wait queue to a run queue by
 * writing guest memory. The hand-rolled queue surgery this replaces raced the
 * guest mid-__OSReschedule (observed at frame 829: __OSCurrentThread was 0 while
 * the thread was still on the queue) and left the boot thread unwakeable. */
static bool host_call_guest(CPUState* cpu, u32 fn, u32 arg) {
    if (!fn) return false;
    CPUState saved = *cpu;
    u32 thread_before = mem_read32(cpu, 0x800000E4);
    cpu->gpr[3] = arg;
    cpu->gpr[4] = cpu->gpr[1];   /* OSContext*: handlers take (interrupt type, context) */
    cpu->lr = TLS_HOST_CALLBACK_SENTINEL;
    cpu->pc = fn;
    cpu->downcount = 10000;
    g_host_callback_depth++;
    tls_run_blocks(cpu, 4000);
    g_host_callback_depth--;
    u32 ended_at = cpu->pc;
    /* Naming the callback and whether it rescheduled turns "the sentinel leaked
     * somewhere" into a producer. TLS_HOSTCALLBACK_PROBE=1. */
    static int s_probe = -1;
    if (s_probe < 0) s_probe = getenv("TLS_HOSTCALLBACK_PROBE") ? 1 : 0;
    if (s_probe) {
        printf("[Runner] host callback 0x%08X frame=%d ended_at=0x%08X thread 0x%08X -> 0x%08X\n",
               fn, g_runner_current_frame, ended_at, thread_before, mem_read32(cpu, 0x800000E4));
        fflush(stdout);
    }
    host_repair_sentinel_in_thread(cpu, thread_before, &saved);
    saved.timebase = cpu->timebase;
    *cpu = saved;
    cpu->exception = 0;
    cpu->program_exception = 0;
    return ended_at == TLS_HOST_CALLBACK_SENTINEL || ended_at == 0;
}

static void host_insert_alarm(CPUState* cpu, u32 alarm, u32 handler) {
    u64 period = ((u64)mem_read32(cpu, alarm + 0x18) << 32) | mem_read32(cpu, alarm + 0x1C);
    u64 fire = 0;
    if (period > 0) {
        u64 cur_time = tls_guest_system_time(cpu);
        u64 start = ((u64)mem_read32(cpu, alarm + 0x20) << 32) | mem_read32(cpu, alarm + 0x24);
        fire = start;
        if (start < cur_time) {
            fire += ((cur_time - start) / period) * period + period;
        }
    }
    mem_write32(cpu, alarm + 0x00, handler);
    mem_write32(cpu, alarm + 0x08, (u32)(fire >> 32));
    mem_write32(cpu, alarm + 0x0C, (u32)(fire & 0xFFFFFFFF));

    u32 next = mem_read32(cpu, 0x8087FBE0); // AlarmQueue.head
    while (next != 0) {
        u64 next_fire = ((u64)mem_read32(cpu, next + 0x08) << 32) | mem_read32(cpu, next + 0x0C);
        if (next_fire > fire) {
            u32 prev = mem_read32(cpu, next + 0x10);
            mem_write32(cpu, alarm + 0x10, prev); // alarm->prev = next->prev
            mem_write32(cpu, next + 0x10, alarm); // next->prev = alarm
            mem_write32(cpu, alarm + 0x14, next); // alarm->next = next
            if (prev != 0) {
                mem_write32(cpu, prev + 0x14, alarm); // prev->next = alarm
            } else {
                mem_write32(cpu, 0x8087FBE0, alarm); // AlarmQueue.head = alarm
            }
            return;
        }
        next = mem_read32(cpu, next + 0x14);
    }
    // Append to tail
    u32 tail = mem_read32(cpu, 0x8087FBE4); // AlarmQueue.tail
    mem_write32(cpu, alarm + 0x14, 0); // alarm->next = NULL
    mem_write32(cpu, 0x8087FBE4, alarm); // AlarmQueue.tail = alarm
    mem_write32(cpu, alarm + 0x10, tail); // alarm->prev = tail
    if (tail != 0) {
        mem_write32(cpu, tail + 0x14, alarm); // tail->next = alarm
    } else {
        mem_write32(cpu, 0x8087FBE0, alarm); // AlarmQueue.head = alarm
        mem_write32(cpu, 0x8087FBE4, alarm); // AlarmQueue.tail = alarm
    }
}

// The runner does not model the decrementer interrupt, so OSAlarm expiry is
// emulated here: every frame, alarms whose fire time has passed are serviced.
// Periodic alarms (period > 0) are re-enqueued for their next interval.
static void host_service_alarms(CPUState* cpu) {
    if (!tls_is_idle_address(cpu->pc)) {
        return;
    }
    for (int i = 0; i < 16; i++) {
        u32 head = mem_read32(cpu, 0x8087FBE0);
        if (head == 0) {
            return;
        }
        u64 fire = ((u64)mem_read32(cpu, head + 0x08) << 32) | mem_read32(cpu, head + 0x0C);
        if (fire > tls_guest_system_time(cpu)) {
            return;
        }
        u32 next = mem_read32(cpu, head + 0x14); // alarm->next
        mem_write32(cpu, 0x8087FBE0, next);
        if (next != 0) {
            mem_write32(cpu, next + 0x10, 0); // next->prev = NULL
        } else {
            mem_write32(cpu, 0x8087FBE4, 0);
        }
        u32 handler = mem_read32(cpu, head + 0x00);
        if (handler == 0) {
            continue; // cancelled alarm
        }
        mem_write32(cpu, head + 0x00, 0); // alarm->handler = NULL
        mem_write32(cpu, head + 0x14, 0); // alarm->next = NULL

        u64 period = ((u64)mem_read32(cpu, head + 0x18) << 32) | mem_read32(cpu, head + 0x1C);
        if (period > 0) {
            host_insert_alarm(cpu, head, handler);
        }

        CPUState saved_state = *cpu;
        u32 initial_cur_thread = mem_read32(cpu, 0x800000E4);

        cpu->gpr[3] = head;        // OSAlarm* alarm
        cpu->gpr[4] = cpu->gpr[1]; // OSContext*
        cpu->lr = TLS_HOST_CALLBACK_SENTINEL; // host sentinel; see replacements.h
        cpu->pc = handler;
        cpu->downcount = 10000;
        g_host_callback_depth++;
        tls_run_blocks(cpu, 1000);
        g_host_callback_depth--;

        // A handler that runs scheduler code with the sentinel still in LR can
        // push that sentinel into a thread context, which later surfaces as a
        // jump to 0xFFFFFFFC in the middle of frame execution. Report it and
        // repair it (see host_repair_sentinel_in_thread) rather than letting it
        // hide in the frame loop.
        u32 final_cur_thread = mem_read32(cpu, 0x800000E4);
        if (final_cur_thread != initial_cur_thread) {
            static u32 s_alarm_switch_reports = 0;
            if (s_alarm_switch_reports < 4) {
                s_alarm_switch_reports++;
                printf("[Runner] Alarm handler 0x%08X ran scheduler code "
                       "(cur_thread 0x%08X -> 0x%08X, pc=0x%08X)\n",
                       handler, initial_cur_thread, final_cur_thread, cpu->pc);
                fflush(stdout);
            }
        }
        host_repair_sentinel_in_thread(cpu, initial_cur_thread, &saved_state);

        // In RVL-SDK, OSAlarm callbacks are interrupt handlers that run on the interrupt stack.
        // Once the alarm callback finishes, the CPU state must ALWAYS be restored to the interrupted state.
        saved_state.timebase = cpu->timebase; // preserve timebase advancement
        *cpu = saved_state;
        cpu->exception = 0;
        cpu->program_exception = 0;
    }
}

/* TLS_MEM_TRACE=<from>:<to> - ONE REGION HASH PER 64 KB CHUNK OF GUEST MEMORY, PER FRAME
 * (2026-11-22, dossier 5z 27ch).
 *
 * WHY. 5z 27cg localised a divergence to a single frame (f1 955) and showed it is a DATA difference
 * with identical control flow - the guest read a value that differed - but the architectural-state
 * hash cannot say WHERE in the guest's 24 MB that value lives, and `TLS_MEM_DUMP_BIN` is capped at
 * 4 ranges x 64 KB (256 KB/frame), three orders of magnitude short of MEM1. This line closes that
 * gap: one digest per 64 KB chunk, so the first frame and chunk that differ between two runs name a
 * single 64 KB window, which one ordinary `TLS_MEM_DUMP_BIN` range then dumps exactly.
 *
 * Cost is why it is frame-gated: MEM1 + MEM2 is ~88 MB, so the hashes cost a few ms per frame and the
 * text is ~24 KB per frame. A ten-frame window around an origin is the intended use
 * (`TLS_MEM_TRACE=1950:1960`), never a whole run. Off unless set, and in every launcher's scrub list. */
#define HOST_MEM_TRACE_CHUNK 65536u
static void host_mem_trace(CPUState* cpu, int frame) {
    static int s_init = 0, s_from = -1, s_to = -1;
    if (!s_init) {
        s_init = 1;
        const char* e = getenv("TLS_MEM_TRACE");
        if (e && *e) {
            const char* colon = strchr(e, ':');
            s_from = atoi(e);
            s_to = colon ? atoi(colon + 1) : s_from;
            if (s_from < 0) s_from = -1;
            if (s_to < s_from) s_to = s_from;
            printf("[MemTrace] armed frames %d..%d, %u-byte chunks of MEM1 and MEM2\n",
                   s_from, s_to, HOST_MEM_TRACE_CHUNK);
            fflush(stdout);
        }
    }
    if (s_from < 0 || frame < s_from || frame > s_to || !cpu->ram) return;

    u32 n1 = (cpu->ram_size + HOST_MEM_TRACE_CHUNK - 1) / HOST_MEM_TRACE_CHUNK;
    u32 n2 = (cpu->mem2 && cpu->mem2_size)
                 ? (cpu->mem2_size + HOST_MEM_TRACE_CHUNK - 1) / HOST_MEM_TRACE_CHUNK : 0;
    printf("[MEM] f=%d n1=%u n2=%u", frame, n1, n2);
    for (u32 i = 0; i < n1; i++) {
        u32 off = i * HOST_MEM_TRACE_CHUNK;
        u32 len = cpu->ram_size - off;
        if (len > HOST_MEM_TRACE_CHUNK) len = HOST_MEM_TRACE_CHUNK;
        printf(" %016llx", (unsigned long long)tls_hash_region(cpu->ram + off, len));
    }
    for (u32 i = 0; i < n2; i++) {
        u32 off = i * HOST_MEM_TRACE_CHUNK;
        u32 len = cpu->mem2_size - off;
        if (len > HOST_MEM_TRACE_CHUNK) len = HOST_MEM_TRACE_CHUNK;
        printf(" %016llx", (unsigned long long)tls_hash_region(cpu->mem2 + off, len));
    }
    printf("\n");
    fflush(stdout);
}

static void host_simulate_vblank(CPUState* cpu, int frame_num) {
    (void)frame_num;
    /* 0x807C6F60 is not free real estate. The guest treats it as an OSThreadQueue
     * (OSSleepThread(0x807C6F60) from the drain loop at 0x80071CFC) *and* keeps its
     * own two halfword counters at 0x807C6FB8 / 0x807C6FBA, which is what that loop
     * tests. The previous unconditional "read index := write index" silently
     * rewrote the guest's own counter once per frame, and the force-wakeup moved
     * waiters to the run queue behind __OSReschedule's back. Both are guesses about
     * what this word means; TLS_NO_FRAMEQUEUE_HACK=1 removes them so the effect can
     * be measured instead of assumed. */
    static int s_hack = -1;
    if (s_hack < 0) {
        s_hack = getenv("TLS_NO_FRAMEQUEUE_HACK") ? 0 : 1;
        printf("[Runner] VBlank frame-queue hack: %s\n", s_hack ? "enabled (legacy)" : "DISABLED (TLS_NO_FRAMEQUEUE_HACK)");
        fflush(stdout);
    }
    if (s_hack) {
        // 1. Advance graphics frame queue read index to match write index
        u16 write_idx = mem_read16(cpu, 0x807C6FB8);
        mem_write16(cpu, 0x807C6FBA, write_idx);
    }

    /* VBlank-side trace. The boot thread's last action before the engine goes
     * quiet is OSSleepThread(0x807C6F60) from the GX-fifo drain loop, and the only
     * thing that ever wakes it is the host. Print what the host sees at each
     * vblank - fifo counters, queue head, run bits, current thread - so the frame
     * where the wakeup stops being delivered becomes visible. TLS_VBLANK_PROBE=<n>. */
    {
        static int s_vb_from = -2;
        if (s_vb_from == -2) {
            const char* e = getenv("TLS_VBLANK_PROBE");
            s_vb_from = e ? atoi(e) : -1;
        }
        if (s_vb_from >= 0 && g_runner_current_frame >= s_vb_from) {
            u32 head = mem_read32(cpu, 0x807C6F60);
            printf("[VBLANK] frame=%d W=%u R=%u qhead=0x%08X runbits=0x%08X cur=0x%08X headstate=%u pc=0x%08X lr=0x%08X\n",
                   g_runner_current_frame,
                   (unsigned)mem_read16(cpu, 0x807C6FB8),
                   (unsigned)mem_read16(cpu, 0x807C6FBA),
                   head, mem_read32(cpu, 0x8087FC60), mem_read32(cpu, 0x800000E4),
                   (head >= 0x80000000u && head < 0x94000000u) ? (unsigned)mem_read16(cpu, head + 0x2C8) : 0,
                   cpu->pc, cpu->lr);
            fflush(stdout);
        }
    }

    // 2. Signal VBlank retrace flags at r13 (pre-retrace at -26599, post-retrace at -26598)
    mem_write8(cpu, 0x808852A0 - 26599, 1);
    mem_write8(cpu, 0x808852A0 - 26598, 1);


    // 3. Advance simulated timebase (~1/60 sec at 60MHz bus clock = 1,000,000 ticks)
    cpu->timebase += 1000000;

    /* Deliver a real retrace interrupt. The engine parks in the OS idle loop
     * waiting for one; poking memory cannot wake a spinning idle context, and that
     * is exactly the state the run dies in (PC 0x805F50B0, RunQueueBits 0). The OS
     * registered its handler for interrupt 24 at boot (0x80602ED0, seen via
     * __OSSetInterruptHandler), so call it at the vblank boundary and let the guest
     * wake whatever it is supposed to wake. TLS_VIRETRACE=<hex handler> enables it
     * so the effect stays measurable rather than assumed. */
    {
        static int s_virq_init = -1;
        static u32 s_virq = 0;
        if (s_virq_init < 0) {
            s_virq_init = 1;
            const char* e = getenv("TLS_VIRETRACE");
            if (e) {
                s_virq = (u32)strtoul(e, NULL, 0);
                printf("[Runner] VI retrace handler: 0x%08X\n", s_virq);
                fflush(stdout);
            }
        }
        if (s_virq) {
            host_call_guest(cpu, s_virq, 24u);
        }
    }

    // 4. Wake whoever waits on the graphics frame queue. Two ways:
    /* Raise the OS "reschedule needed" word, which is what a VI retrace interrupt
     * leaves behind. 0x8087F840 is written by the guest's own OSWakeupThread
     * (0x805F5E0C) and the OS idle loop at 0x805F50B0 is `while (!*(0x8087F840)) {}`,
     * so the host must raise it once per retrace or the idle context never gets a
     * chance to reschedule - which is exactly how the engine ends up parked at
     * 0x805F50B0 with RunQueueBits 0. Unlike calling the VI handler directly (which
     * corrupts the guest because the interrupt-entry context is missing), this is
     * only the flag the handler would set; the guest schedules itself.
     * TLS_RETRACE_FLAG=0 disables it for A/B. */
    {
        static int s_flag_init = -1;
        static int s_flag = 1;
        if (s_flag_init < 0) {
            s_flag_init = 1;
            const char* e = getenv("TLS_RETRACE_FLAG");
            if (e) s_flag = atoi(e) != 0;
            printf("[Runner] Retrace reschedule flag: %s\n", s_flag ? "raised each vblank" : "off");
            fflush(stdout);
        }
        if (s_flag) {
            u32 need = mem_read32(cpu, 0x8087F840);
            mem_write32(cpu, 0x8087F840, need | 1u);
        }
    }

    //    legacy - hand-edit the guest thread queue (races __OSReschedule),
    //    guest  - call the guest's own OSWakeupThread so its accounting is used.
    if (s_hack) {
        static int s_wake_mode = -1;
        if (s_wake_mode < 0) {
            const char* e = getenv("TLS_FRAMEQUEUE_WAKE");
            s_wake_mode = (e && e[0] == 'g') ? 1 : 0;
            printf("[Runner] Frame-queue wake mode: %s\n", s_wake_mode ? "guest OSWakeupThread" : "legacy host surgery");
            fflush(stdout);
        }
        if (s_wake_mode == 1) {
            u32 head = mem_read32(cpu, 0x807C6F60);
            if (head >= 0x80000000u && head < 0x94000000u) {
                host_call_guest(cpu, 0x805F5D60u, 0x807C6F60u);
            }
        } else {
            host_wakeup_thread_queue(cpu, 0x807C6F60);
        }
    }
}

/* TLS_MEM_DUMP=0xADDR,LEN[,FRAME] dumps raw guest bytes (hex + ASCII): at the end of the
 * run, or - with FRAME - once, as soon as that guest frame has been executed.
 *
 * The frame form exists because this game REUSES its texture arena: measured, 0x91EEEDE0
 * held the ASCII text "r_ch"/"a#ra" at frame 1734 and different bytes at 1793, so an
 * end-of-run dump of such an address says nothing about what a texture held when it was
 * sampled (handover 5c.45 D). Frame the dump or it is not evidence. */
static void host_dump_mem_spec(CPUState* cpu) {
    const char* spec = getenv("TLS_MEM_DUMP");
    if (!spec) return;
    unsigned addr = 0, len = 0;
    if (sscanf(spec, "%x,%u", &addr, &len) != 2 || len == 0 || len > 4096) return;
    const u8* base = (const u8*)resolve_guest_pointer(cpu, addr);
    if (!base) { printf("[MemDump] 0x%08X: unmapped\n", addr); fflush(stdout); return; }
    printf("[MemDump] 0x%08X len=%u frame=%d\n", addr, len, g_runner_current_frame);
    for (unsigned off = 0; off < len; off += 32) {
        unsigned n = (len - off < 32) ? (len - off) : 32;
        char hex[3 * 32 + 1];
        char asc[33];
        unsigned h = 0;
        for (unsigned i = 0; i < n; i++) {
            h += (unsigned)sprintf(hex + h, "%02X", base[off + i]);
            unsigned char c = base[off + i];
            asc[i] = (c >= 32 && c < 127) ? (char)c : '.';
        }
        asc[n] = 0;
        printf("  +%04X %-64s %s\n", off, hex, asc);
    }
    fflush(stdout);
}

/* Optional third field of TLS_MEM_DUMP: the guest frame to dump at, or -1. */
static int host_mem_dump_frame(void) {
    const char* spec = getenv("TLS_MEM_DUMP");
    if (!spec) return -1;
    const char* comma = strchr(spec, ',');
    if (!comma) return -1;
    comma = strchr(comma + 1, ',');
    return comma ? atoi(comma + 1) : -1;
}

/* TLS_MEM_DUMP_BIN=0xADDR,LEN[,F1:F2:F3][;0xADDR2,LEN2[,F...]] - the same frame gating as
 * TLS_MEM_DUMP, but the bytes go to build/recomp/memdump_f<frame>_<addr>.bin instead of hex to
 * stdout, the window may be up to 64 KB, and up to four ranges can be taken in ONE run.
 * Comparing an arena region against decoded art is a byte-level job (a 64x64 CMPR sheet is
 * 2 KB of packed blocks); the hex form both truncates at 4 KB and turns the comparison into
 * hand-transcription. Multiple ranges matter because the page's textures are scattered
 * (0x921FEAE0 crest mask, 0x922731E0 illustration, 0x90D19B80 plate) and one run per address
 * was the expensive way to learn that. Default off. */
#define HOST_MEM_DUMP_BIN_MAX_RANGES 4
#define HOST_MEM_DUMP_BIN_MAX_FRAMES 8
typedef struct {
    unsigned addr, len;
    int wanted[HOST_MEM_DUMP_BIN_MAX_FRAMES], n;
    int done[HOST_MEM_DUMP_BIN_MAX_FRAMES];
} HostMemDumpBinRange;
static void host_dump_mem_bin(CPUState* cpu, int frame) {
    static int s_init = 0;
    static HostMemDumpBinRange r[HOST_MEM_DUMP_BIN_MAX_RANGES];
    static int s_ranges = 0;
    if (!s_init) {
        s_init = 1;
        const char* spec = getenv("TLS_MEM_DUMP_BIN");
        if (!spec) return;
        char buf[512];
        snprintf(buf, sizeof(buf), "%s", spec);
        /* Split on ';' by hand: strtok's global state would be destroyed by the nested
         * frame-list tokenising below (which silently dropped ranges 2..4 on the first
         * attempt - the log showed only range 1 armed). */
        char* seg = buf;
        while (seg && *seg && s_ranges < HOST_MEM_DUMP_BIN_MAX_RANGES) {
            char* semi = strchr(seg, ';');
            if (semi) *semi = 0;
            unsigned addr = 0, len = 0;
            char frames[128] = {0};
            if (sscanf(seg, "%x,%x,%127s", &addr, &len, frames) >= 2 && len && len <= 65536) {
                HostMemDumpBinRange* e = &r[s_ranges++];
                e->addr = addr;
                e->len = len;
                char* tok = strtok(frames, ":");
                while (tok && e->n < HOST_MEM_DUMP_BIN_MAX_FRAMES) {
                    e->wanted[e->n++] = atoi(tok);
                    tok = strtok(NULL, ":");
                }
                printf("[MemDumpBin] armed 0x%08X len=%u frames=", e->addr, e->len);
                for (int i = 0; i < e->n; i++) printf("%s%d", i ? ":" : "", e->wanted[i]);
                printf("\n");
            } else {
                printf("[MemDumpBin] bad range '%s'\n", seg);
            }
            seg = semi ? semi + 1 : NULL;
        }
        fflush(stdout);
    }
    for (int k = 0; k < s_ranges; k++) {
        HostMemDumpBinRange* e = &r[k];
        for (int i = 0; i < e->n; i++) {
            if (e->done[i] || frame < e->wanted[i]) continue;
            e->done[i] = 1;
            const u8* base = (const u8*)resolve_guest_pointer(cpu, e->addr);
            if (!base) { printf("[MemDumpBin] 0x%08X: unmapped\n", e->addr); fflush(stdout); continue; }
            char path[160];
            snprintf(path, sizeof(path), "build/recomp/memdump_f%d_%08X_%X.bin", frame, e->addr, e->len);
            FILE* f = fopen(path, "wb");
            if (!f) { printf("[MemDumpBin] cannot write %s\n", path); fflush(stdout); continue; }
            fwrite(base, 1, e->len, f);
            fclose(f);
            printf("[MemDumpBin] wrote %s (%u bytes, frame %d)\n", path, e->len, frame);
            fflush(stdout);
        }
    }
}

/* ================================================================================================
 * LONG-RUN INSTRUMENTATION (handover 5c.46 AP-BR).
 *
 * The 3 520-frame aurora PUBLISH run dies mid-run (last probe copy #1 689) with NOTHING in the log:
 * the last line is the probe-copy arm message, so the death happens inside that same aurora frame
 * (end_frame, or the readback pump that follows it). A silent death cannot be attributed by reading
 * code, and both candidate causes - a growing allocation and a device/thread falling over - predict
 * the same log. So this block answers the two questions a reader cannot:
 *
 *   1. SetUnhandledExceptionFilter prints the FATAL exception's code, faulting address, owning
 *      module and the guest/publish/readback counters at the moment of death. `0xC000001D`
 *      (STATUS_ILLEGAL_INSTRUCTION) is what this project already knows as "a static std::thread was
 *      destroyed while running" (see the exit-hang note in main()), so the module matters: inside
 *      the DLL means aurora's own teardown/thread machinery, inside the runner means the host.
 *      It prints and then lets the process die - it never suppresses or "fixes" the crash.
 *
 *   2. `TLS_MEMWATCH=1` starts a sampler thread that prints committed private bytes and the working
 *      set every 2 s together with the frame and publish counters. A leak anywhere - the readback's
 *      Dawn buffers, the copy-texture ring, aurora's pipeline caches - shows up here as a straight
 *      line, and the slope names the per-frame cost. Off by default so gate logs stay clean.
 *
 * Both are inert unless they fire: no allocation, no timing change, and one branch per frame for the
 * frame counter.
 * ============================================================================================== */
#ifdef _WIN32
static volatile long g_instr_frame = 0;

/* PROCESS_MEMORY_COUNTERS_EX without <psapi.h> (and therefore without a psapi link dependency):
 * layout-compatible, filled by K32GetProcessMemoryInfo in kernel32, resolved at runtime. */
typedef struct {
    DWORD cb;
    DWORD PageFaultCount;
    SIZE_T PeakWorkingSetSize;
    SIZE_T WorkingSetSize;
    SIZE_T QuotaPeakPagedPoolUsage;
    SIZE_T QuotaPagedPoolUsage;
    SIZE_T QuotaPeakNonPagedPoolUsage;
    SIZE_T QuotaNonPagedPoolUsage;
    SIZE_T PagefileUsage;
    SIZE_T PeakPagefileUsage;
    SIZE_T PrivateUsage;
} TlsMemCountersEx;

typedef BOOL(WINAPI* TlsGetProcessMemoryInfoFn)(HANDLE, TlsMemCountersEx*, DWORD);

static TlsGetProcessMemoryInfoFn tls_get_mem_info(void) {
    static TlsGetProcessMemoryInfoFn fn;
    static int tried;
    if (!tried) {
        tried = 1;
        HMODULE k32 = GetModuleHandleA("kernel32.dll");
        if (k32) fn = (TlsGetProcessMemoryInfoFn)(void*)GetProcAddress(k32, "K32GetProcessMemoryInfo");
    }
    return fn;
}

static void tls_print_mem_line(const char* tag) {
    TlsMemCountersEx mc;
    memset(&mc, 0, sizeof(mc));
    mc.cb = sizeof(mc);
    TlsGetProcessMemoryInfoFn fn = tls_get_mem_info();
    unsigned long frames = 0, fails = 0;
    unsigned long long calls = 0, rbfail = 0, pumps = 0, caps = 0, rej = 0, fifo = 0;
    tls_aurora_publish_stats(&frames, &fails);
    tls_aurora_live_probe_stats(&calls, &rbfail, &pumps, &caps, &rej, &fifo);
    if (fn && fn(GetCurrentProcess(), &mc, sizeof(mc))) {
        printf("[Mem %s] frame=%ld publish=%lu pubfail=%lu | rb: calls=%llu fail=%llu pumps=%llu caps=%llu rej=%llu fifo=%.2fMB"
               " | private=%.1f MB ws=%.1f MB pagefile=%.1f MB\n",
               tag, g_instr_frame, frames, fails, calls, rbfail, pumps, caps, rej,
               (double)fifo / (1024.0 * 1024.0),
               (double)mc.PrivateUsage / (1024.0 * 1024.0), (double)mc.WorkingSetSize / (1024.0 * 1024.0),
               (double)mc.PagefileUsage / (1024.0 * 1024.0));
    } else {
        printf("[Mem %s] frame=%ld publish=%lu pubfail=%lu | rb: calls=%llu fail=%llu pumps=%llu caps=%llu rej=%llu fifo=%.2fMB"
               " | (memory query unavailable)\n",
               tag, g_instr_frame, frames, fails, calls, rbfail, pumps, caps, rej,
               (double)fifo / (1024.0 * 1024.0));
    }
    fflush(stdout);
}

static DWORD WINAPI tls_memwatch_thread(LPVOID unused) {
    (void)unused;
    for (;;) {
        Sleep(2000);
        tls_print_mem_line("watch");
    }
}

static LONG WINAPI tls_crash_filter(EXCEPTION_POINTERS* ep) {
    const DWORD code = ep->ExceptionRecord->ExceptionCode;
    const void* addr = ep->ExceptionRecord->ExceptionAddress;
    char module[MAX_PATH] = { 0 };
    unsigned long long offset = 0;
    HMODULE mod = NULL;
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCSTR)addr, &mod) && mod) {
        GetModuleFileNameA(mod, module, sizeof(module));
        offset = (unsigned long long)((const char*)addr - (const char*)mod);
    }
    printf("\n[Crash] FATAL exception 0x%08lX at %p (%s+0x%llX), thread %lu\n", (unsigned long)code, addr,
           module[0] ? module : "?", offset, (unsigned long)GetCurrentThreadId());
    if (code == EXCEPTION_ACCESS_VIOLATION && ep->ExceptionRecord->NumberParameters >= 2) {
        const ULONG_PTR what = ep->ExceptionRecord->ExceptionInformation[0];
        printf("[Crash]   access violation: %s of %p\n", what == 0 ? "read" : (what == 1 ? "write" : "execute"),
               (void*)ep->ExceptionRecord->ExceptionInformation[1]);
    }
    tls_print_mem_line("crash");
    printf("[Crash] last guest frame %ld, publishes and readback counters above\n", g_instr_frame);
    fflush(NULL);
    return EXCEPTION_CONTINUE_SEARCH; /* never swallow: the process dies exactly as it would have */
}
#endif

/* ============================================================================
 * TLS_SNAPSHOT_SAVE=<frame>:<path> / TLS_SNAPSHOT_LOAD=<path>  (2026-12-29, session 60)
 *
 * A guest checkpoint at a frame boundary: the CPUState (registers, PC/LR/CTR/CR/XER/FPS/FPSCR/MSR,
 * timebase, TLB/cache/exception words), the locked-cache plane, MEM1 and MEM2.  Used to skip the
 * deterministic 16k-35k-frame story prefix in future probes: save at f24400 once, then every
 * phase-14/15/16 experiment resumes at f24400 in a second instead of replaying the intro.
 *
 * WHAT IS SAVED: only guest-visible state.  The CPUState's host pointers (ram/mem2, the MMIO/
 * fallback/SPR/cache callbacks, external_user_data) are written as part of the struct but are
 * overwritten with the CURRENT process's pointers on load, so a snapshot is portable across runs
 * of the same build.  The header checks sizeof(CPUState), MEM1/MEM2 sizes and the locked-cache
 * size, so a build that changes CPUState invalidates old snapshots loudly instead of corrupting.
 *
 * WHAT IS NOT SAVED (and why that is acceptable for story/state probes, not for picture or
 * timing claims): the GX pipeline's host-side register shadow, the aurora/D3D render targets and
 * the audio player.  The guest's own GX state lives in guest memory/MMIO and IS saved, and the
 * guest story logic does not read host render state; the determinism check is the state hash +
 * the memory digests at a later frame, not the picture.  A snapshot taken while a host-side
 * asynchronous stream is in flight is not guaranteed; the default DVD path is synchronous.
 *
 * VERSION 2 (2026-12-29, session 61): the checkpoint also carries the HOST-SIDE state that the
 * guest depends on but that is not guest RAM (tls_host_state_save/load in replacements.c):
 * the synthetic host asset id table (path, size, id order) and the deferred DVD / IOS-IPC /
 * message-queue completion rings.  Version 1 resumed with an empty asset table; the guest keeps
 * the ids it cached at boot, so the first new pack read after the resume failed with
 * "[TLS DVD] read FAIL id=2" and phase 15's Event-414 material preload was skipped (the story
 * tore down 50 frames after phase 15).  Version 1 snapshots are rejected loudly by the header.
 *
 * TLS_SNAPSHOT_SAVE accepts one or more "<frame>:<path>" entries separated by ';', so a single
 * full run can save checkpoints at several frames (e.g. "24500:snap_a.bin;32160:snap_b.bin").
 *
 * The save happens at the TOP of the frame loop for <frame> (before gx_pipeline_begin_frame,
 * TLS_POKE and host_simulate_vblank), i.e. the state left by frame <frame>-1; a load resumes the
 * loop at <frame>.  TLS_SNAPSHOT_SAVE/LOAD are gate-scrubbed (they fabricate/skip guest state):
 * a measurement or gate run must never inherit one.
 * ========================================================================== */
#define TLS_SNAP_MAGIC   0x544C5353u /* "TLSS" */
#define TLS_SNAP_VERSION 2u
typedef struct TlsSnapHeader {
    u32 magic;
    u32 version;
    u32 frame;
    u32 cpu_size;
    u32 ram_size;
    u32 mem2_size;
    u32 locked_size;
    u32 host_size;      /* bytes of host-side state after MEM2 (version 2) */
} TlsSnapHeader;

#define TLS_SNAP_MAX_SAVES 8
static int g_tls_snap_save_count = 0;
static int g_tls_snap_save_frame[TLS_SNAP_MAX_SAVES];
static char g_tls_snap_save_path[TLS_SNAP_MAX_SAVES][512];

static int tls_snapshot_save(CPUState* cpu, int frame, const char* path) {
    FILE* f = fopen(path, "wb");
    if (!f) {
        fprintf(stderr, "[Snapshot] cannot open '%s' for write\n", path);
        return 0;
    }
    size_t host_size = tls_host_state_size();
    if (host_size == 0 || host_size > 0x00FFFFFFu) {
        fprintf(stderr, "[Snapshot] host state size %u out of range\n", (u32)host_size);
        fclose(f);
        return 0;
    }
    void* host_blob = malloc(host_size);
    if (!host_blob || !tls_host_state_save(host_blob, host_size)) {
        fprintf(stderr, "[Snapshot] cannot serialize host state (%u bytes)\n", (u32)host_size);
        free(host_blob);
        fclose(f);
        return 0;
    }
    TlsSnapHeader h;
    memset(&h, 0, sizeof h);
    h.magic = TLS_SNAP_MAGIC;
    h.version = TLS_SNAP_VERSION;
    h.frame = (u32)frame;
    h.cpu_size = (u32)sizeof(CPUState);
    h.ram_size = (u32)cpu->ram_size;
    h.mem2_size = (u32)cpu->mem2_size;
    h.locked_size = (u32)sizeof(g_locked_cache);
    h.host_size = (u32)host_size;
    int ok = (fwrite(&h, sizeof h, 1, f) == 1);
    if (ok) ok = (fwrite(cpu, sizeof *cpu, 1, f) == 1);
    if (ok) ok = (fwrite(g_locked_cache, 1, sizeof g_locked_cache, f) == sizeof g_locked_cache);
    if (ok) ok = (fwrite(cpu->ram, 1, cpu->ram_size, f) == cpu->ram_size);
    if (ok && cpu->mem2 && cpu->mem2_size) ok = (fwrite(cpu->mem2, 1, cpu->mem2_size, f) == cpu->mem2_size);
    if (ok) ok = (fwrite(host_blob, 1, host_size, f) == host_size);
    free(host_blob);
    if (fclose(f) != 0) ok = 0;
    printf("[Snapshot] %s '%s': frame=%d cpu=%u locked=%u MEM1=%u MEM2=%u host=%u total=%u bytes (pc=0x%08X tb=%llu)\n",
           ok ? "saved" : "SAVE FAILED", path, frame, (u32)sizeof(CPUState), (u32)sizeof(g_locked_cache),
           (u32)cpu->ram_size, (u32)cpu->mem2_size, (u32)host_size,
           (u32)(sizeof h + sizeof(CPUState) + sizeof(g_locked_cache) + cpu->ram_size + cpu->mem2_size + host_size),
           cpu->pc, (unsigned long long)cpu->timebase);
    fflush(stdout);
    return ok;
}

static int tls_snapshot_load(CPUState* cpu, int* out_frame, const char* path) {
    FILE* f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "[Snapshot] cannot open '%s' for read\n", path);
        return 0;
    }
    TlsSnapHeader h;
    if (fread(&h, sizeof h, 1, f) != 1) {
        fprintf(stderr, "[Snapshot] '%s': short read (header)\n", path);
        fclose(f);
        return 0;
    }
    if (h.magic != TLS_SNAP_MAGIC || h.version != TLS_SNAP_VERSION) {
        fprintf(stderr, "[Snapshot] '%s': bad magic/version (%08X/%u, expected %08X/%u)\n",
                path, h.magic, h.version, TLS_SNAP_MAGIC, TLS_SNAP_VERSION);
        fclose(f);
        return 0;
    }
    if (h.cpu_size != (u32)sizeof(CPUState) || h.ram_size != cpu->ram_size ||
        h.mem2_size != cpu->mem2_size || h.locked_size != (u32)sizeof(g_locked_cache)) {
        fprintf(stderr, "[Snapshot] '%s': size mismatch (cpu %u/%u, MEM1 %u/%u, MEM2 %u/%u, locked %u/%u) - stale snapshot for this build?\n",
                path, h.cpu_size, (u32)sizeof(CPUState), h.ram_size, (u32)cpu->ram_size,
                h.mem2_size, (u32)cpu->mem2_size, h.locked_size, (u32)sizeof(g_locked_cache));
        fclose(f);
        return 0;
    }
    long want = (long)sizeof(TlsSnapHeader) + (long)sizeof(CPUState) + (long)sizeof(g_locked_cache) +
                (long)cpu->ram_size + (long)cpu->mem2_size + (long)h.host_size;
    if (h.host_size == 0 || h.host_size > 0x00FFFFFFu) {
        fprintf(stderr, "[Snapshot] '%s': host-size %u out of range\n", path, h.host_size);
        fclose(f);
        return 0;
    }
    if (fseek(f, 0, SEEK_END) != 0 || ftell(f) != want) {
        fprintf(stderr, "[Snapshot] '%s': file is not the expected %ld bytes\n", path, want);
        fclose(f);
        return 0;
    }
    if (fseek(f, (long)sizeof(TlsSnapHeader), SEEK_SET) != 0) { fclose(f); return 0; }
    CPUState tmp;
    if (fread(&tmp, sizeof tmp, 1, f) != 1) {
        fprintf(stderr, "[Snapshot] '%s': short read (CPUState)\n", path);
        fclose(f);
        return 0;
    }
    /* The saved CPUState carries the SAVING process's host pointers; keep THIS process's. */
    tmp.ram = cpu->ram;
    tmp.ram_size = cpu->ram_size;
    tmp.mem2 = cpu->mem2;
    tmp.mem2_size = cpu->mem2_size;
    tmp.external_read = cpu->external_read;
    tmp.external_write = cpu->external_write;
    tmp.external_read32 = cpu->external_read32;
    tmp.external_write32 = cpu->external_write32;
    tmp.instruction_fallback = cpu->instruction_fallback;
    tmp.host_call = cpu->host_call;
    tmp.external_user_data = cpu->external_user_data;
    tmp.external_pointer = cpu->external_pointer;
    tmp.spr_read = cpu->spr_read;
    tmp.spr_write = cpu->spr_write;
    tmp.cache_control = cpu->cache_control;
    if (fread(g_locked_cache, 1, sizeof g_locked_cache, f) != sizeof g_locked_cache ||
        fread(cpu->ram, 1, cpu->ram_size, f) != cpu->ram_size ||
        (cpu->mem2 && cpu->mem2_size && fread(cpu->mem2, 1, cpu->mem2_size, f) != cpu->mem2_size)) {
        fprintf(stderr, "[Snapshot] '%s': short read (state/memory)\n", path);
        fclose(f);
        return 0;
    }
    /* VERSION 2: host-side state (host asset id table + deferred completion rings). */
    void* host_blob = malloc(h.host_size);
    if (!host_blob || fread(host_blob, 1, h.host_size, f) != h.host_size) {
        fprintf(stderr, "[Snapshot] '%s': short read (host state)\n", path);
        free(host_blob);
        fclose(f);
        return 0;
    }
    fclose(f);
    if (!tls_host_state_load(host_blob, h.host_size)) {
        fprintf(stderr, "[Snapshot] '%s': host state rejected (stale or corrupt?)\n", path);
        free(host_blob);
        return 0;
    }
    free(host_blob);
    *cpu = tmp;
    *out_frame = (int)h.frame;
    return 1;
}

int main(int argc, char** argv) {
#ifdef _WIN32
    timeBeginPeriod(1);
    SetUnhandledExceptionFilter(tls_crash_filter);
    if (getenv("TLS_MEMWATCH")) {
        HANDLE th = CreateThread(NULL, 0, tls_memwatch_thread, NULL, 0, NULL);
        if (th) CloseHandle(th);
    }
#endif
    const char* dol_path = "orig/main.dol";
    u32 max_blocks = 300000;
    int max_frames = 10;
    bool frames_specified = false;
    bool enable_window = true;
    bool start_minimized = false;
    int win_width = 1280;
    int win_height = 720;
    int target_fps = 60; // Default 60 FPS (0 = uncapped)
    GfxBackendType backend_type = GFX_BACKEND_AUTO;
    bool vsync = true;
    bool enable_audio = true;
    const char* bgm_path = "orig/DATA/files/sound/stream/BGM_SYST001_TITLE.brstm";
    float audio_volume = 1.0f;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            printf("Project The Maybe(Not) Last Story (TrueEnding) Native PC Runner\n");
            printf("Usage: %s [options]\n\n", argv[0]);
            printf("Options:\n");
            printf("  --dol <path>      Path to input DOL file (default: orig/main.dol)\n");
            printf("  --blocks <N>      Max blocks per slice (default: 500000)\n");
            printf("  --frames <N>      Simulated frames to run (0=unlimited, default: 0 in windowed, 10 in headless)\n");
            printf("  --window, -w      Enable interactive display window (default)\n");
            printf("  --minimized       Start the display window minimised, without taking focus\n");
            printf("  --headless        Run in headless console mode without display window\n");
            printf("  --width <pixels>  Display window width (default: 1280)\n");
            printf("  --height <pixels> Display window height (default: 720)\n");
            printf("  --fps <N>         Target frame rate cap (30, 60, 120, 0=uncapped, default: 60)\n");
            printf("  --gfx <backend>   Graphics backend: auto, d3d12, d3d11, gdi (default: auto)\n");
            printf("  --vsync <0|1>     Enable (1) or disable (0) vertical sync (default: 1)\n");
            printf("  --novsync         Disable vertical sync\n");
            printf("  --no-audio        Disable native audio playback\n");
            printf("  --bgm <path>      BRSTM music track to stream (default: title theme)\n");
            printf("  --vol <0.0-1.0>   Master audio volume (default: 1.0)\n");
            printf("  --help, -h        Show this help message\n\n");
            printf("Interactive Controls:\n");
            printf("  Alt + Enter       Toggle Fullscreen / Windowed\n");
            printf("  F12               Save Backbuffer Screenshot (build/recomp/d3d11_screenshot.ppm)\n");
            printf("  Space / Enter / Z / Left Click: A Button\n");
            printf("  Escape / Backspace / X / Right Click: B Button\n");
            printf("  WASD / Arrow Keys: Analog Stick / D-Pad\n");
            printf("  1 / Tab: + Button | 2: - Button | Shift: ZL | Ctrl: ZR\n");
            printf("  Escape / Close: Exit runner\n");
            return 0;
        } else if (strcmp(argv[i], "--dol") == 0 && i + 1 < argc) {
            dol_path = argv[++i];
        } else if (strcmp(argv[i], "--blocks") == 0 && i + 1 < argc) {
            max_blocks = (u32)atoi(argv[++i]);
        } else if ((strcmp(argv[i], "--frames") == 0 || strcmp(argv[i], "-f") == 0) && i + 1 < argc) {
            max_frames = atoi(argv[++i]);
            frames_specified = true;
        } else if (strcmp(argv[i], "--headless") == 0) {
            enable_window = false;
        } else if (strcmp(argv[i], "--window") == 0 || strcmp(argv[i], "-w") == 0) {
            enable_window = true;
        } else if (strcmp(argv[i], "--minimized") == 0) {
            start_minimized = true;
            enable_window = true;
        } else if (strcmp(argv[i], "--width") == 0 && i + 1 < argc) {
            win_width = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--height") == 0 && i + 1 < argc) {
            win_height = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--fps") == 0 && i + 1 < argc) {
            target_fps = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--gfx") == 0 && i + 1 < argc) {
            i++;
            if (strcmp(argv[i], "d3d12") == 0) backend_type = GFX_BACKEND_D3D12;
            else if (strcmp(argv[i], "d3d11") == 0) backend_type = GFX_BACKEND_D3D11;
            else if (strcmp(argv[i], "gdi") == 0) backend_type = GFX_BACKEND_GDI;
        } else if (strcmp(argv[i], "--vsync") == 0 && i + 1 < argc) {
            vsync = atoi(argv[++i]) != 0;
        } else if (strcmp(argv[i], "--novsync") == 0) {
            vsync = false;
        } else if (strcmp(argv[i], "--no-audio") == 0) {
            enable_audio = false;
        } else if (strcmp(argv[i], "--bgm") == 0 && i + 1 < argc) {
            bgm_path = argv[++i];
        } else if (strcmp(argv[i], "--vol") == 0 && i + 1 < argc) {
            audio_volume = (float)atof(argv[++i]);
        } else if (strcmp(argv[i], "--stage") == 0 && i + 1 < argc) {
            extern char g_tls_stage_override[32];
            strncpy(g_tls_stage_override, argv[++i], 31);
            printf("[Runner] Stage override active: %s\n", g_tls_stage_override);
        } else if (strcmp(argv[i], "--title") == 0 || strcmp(argv[i], "-t") == 0) {
            g_auto_start_game = false;
            printf("[Runner] Title screen enabled.\n");
        } else if (strcmp(argv[i], "--game") == 0 || strcmp(argv[i], "--cave") == 0 || strcmp(argv[i], "-g") == 0) {
            g_auto_start_game = true;
            printf("[Runner] Direct campaign launch enabled (Chapter 1 Gurgan Cave).\n");
        }
    }

    g_interactive_mode = enable_window && !frames_specified;

    if (g_interactive_mode) {
        max_frames = 0; // Continuous interactive execution
    }

    if (enable_window) {
        if (!frames_specified) {
            FILE* log_fp = freopen("interactive_debug.log", "a", stdout);
            if (log_fp) {
                setvbuf(stdout, NULL, _IOLBF, 8192);
                printf("\n--- New Interactive Session Started ---\n");
                printf("[Runner] Persistent interactive logging initialized: interactive_debug.log\n");
                fflush(stdout);
            }
        }
    }

#ifdef _WIN32
    CreateDirectoryA("SaveData", NULL);
    CreateDirectoryA("savedata", NULL);
#endif

    /* Do NOT fabricate a zero-filled save file here. `ios_open_savedata()` in
     * replacements.c creates the file only when the guest asks to create one and
     * answers "no such file" otherwise, precisely because the save-data check tells
     * "no save data yet" from "the data is corrupt" by what the NAND layer returns.
     * Pre-creating a zeroed save file (which this used to do, at the wrong size
     * 1 348 992 - a number the fabricated NANDGetStatus stub had invented) meant
     * every first boot took the corrupt path: the title screen shows
     *   "The save data cannot be used because the data is corrupted. Recreate save data?"
     * over the MENU and never offers NEW GAME - measured at present 1448 on the
     * 600/900/1200-A input plan, where the reference shows the MENU plate
     * (handover 5c.23). TLS_SAVE_PRECREATE=1 restores the old behaviour for A/B.
     *
     * The size is not a guess any more: the title's own save check (fn_800A472C ->
     * NANDGetLength -> ISFS get-file-stats) compares the file length against
     * fn_803B854C's answer, which is the constant 0x00159580 = 1 414 528 bytes when
     * no save image is loaded (handover 5c.24). */
    {
        static int s_precreate = -1;
        if (s_precreate < 0) s_precreate = getenv("TLS_SAVE_PRECREATE") ? 1 : 0;
        FILE* sf = fopen("savedata/savedata.dat", "rb");
        long sf_size = 0;
        if (sf) {
            fseek(sf, 0, SEEK_END);
            sf_size = ftell(sf);
            fclose(sf);
        }
        if (s_precreate && sf_size != 0x159580) {
            sf = fopen("savedata/savedata.dat", "wb");
            if (sf) {
                static const uint8_t zero_block[4096] = {0};
                for (uint32_t i = 0; i < 0x159580 / 4096; i++) {
                    fwrite(zero_block, 1, 4096, sf);
                }
                if (0x159580 % 4096 > 0) {
                    fwrite(zero_block, 1, 0x159580 % 4096, sf);
                }
                fclose(sf);
                printf("[Runner] Initialized empty savedata/savedata.dat (%u bytes)\n", 0x159580);
            }
        } else if (!s_precreate) {
            printf("[Runner] save data: %s (%ld bytes), not fabricating one\n",
                   sf_size ? "present" : "absent", sf_size);
        }
    }

    printf("=================================================================\n");
    printf("  Project The Maybe(Not) Last Story (TrueEnding) Native PC Runner\n");
    printf("  Recompiled Architecture: PowerPC 750CL (Gekko) -> x86_64\n");
    printf("  Controls: Enter/Space/Z/LeftClick: A | Esc/Backspace/X: B\n");
    printf("            WASD/Arrow Keys: Movement | 1/Tab: + | 2: - | V: Button 2\n");
    printf("            F12: Screenshot\n");
    printf("=================================================================\n\n");

    CPUState cpu;
    if (!cpu_init(&cpu)) {
        fprintf(stderr, "Fatal: failed to initialize CPUState\n");
        return 1;
    }

    if (!cpu_alloc_mem2(&cpu, WII_MEM2_SIZE)) {
        fprintf(stderr, "Fatal: failed to allocate 64MB MEM2\n");
        cpu_free(&cpu);
        return 1;
    }

    printf("[Runner] Initialized CPUState (MEM1: %u MB, MEM2: %u MB)\n",
           cpu.ram_size / (1024 * 1024), cpu.mem2_size / (1024 * 1024));

    if (!load_dol_into_cpu(&cpu, dol_path)) {
        fprintf(stderr, "Fatal: failed to load DOL binary\n");
        cpu_free(&cpu);
        return 1;
    }

    init_wii_low_memory(&cpu);

    // Initialize initial PowerPC state
    cpu.instruction_fallback = handle_instruction_fallback;
    cpu.external_read = mmio_external_read;
    cpu.external_write = mmio_external_write;
    cpu.gpr[1] = 0x80700000; // Initial stack pointer
    cpu.msr = 0x00002000;    // FP enabled

    // Initialize GX hardware graphics pipeline decoder
    host_set_active_cpu(&cpu);
    gx_pipeline_init();
    gx_pipeline_set_pointer_resolver(host_resolve_gx_guest_addr);
    /* 5c.47 AP-AX: aurora dereferences guest addresses directly, so the same planes the resolver
     * translates are registered for one absolute mapping (TLS_AURORA only). */
    tls_aurora_set_guest_ram(cpu.ram, (uint32_t)cpu.ram_size, cpu.mem2, (uint32_t)cpu.mem2_size);
    tls_debug_init();

#ifdef _WIN32
    if (enable_window) {
        init_display_window(win_width, win_height, backend_type, vsync, target_fps, start_minimized);
    }
#endif

    if (enable_audio) {
        if (audio_player_init(48000, 2)) {
            audio_player_set_volume(audio_volume);
            if (bgm_path && strlen(bgm_path) > 0) {
                audio_player_play_brstm(bgm_path, true);
            }
        }
    }

    printf("[Runner] Starting execution from entry point 0x%08X (limit: %u blocks/slice, frames: %d, target FPS: %d%s)...\n",
           cpu.pc, max_blocks, max_frames, target_fps, target_fps <= 0 ? " [uncapped]" : "");
    prof_configure();

    int result = 0;
    int frame = 0;
    /* TLS_SNAPSHOT_LOAD=<path>: resume a guest checkpoint saved by TLS_SNAPSHOT_SAVE at a frame
     * boundary.  See the note above the snapshot helpers: the guest state (refs + timebase +
     * locked cache + MEM1/MEM2) is restored; the host's GX/aurora/audio state is not, so a
     * resumed run is valid for guest-logic/story measurements and NOT for picture or timing
     * claims.  Gate-scrubbed: never inherit it into a measurement. */
    {
        const char* snap_load = getenv("TLS_SNAPSHOT_LOAD");
        if (snap_load && *snap_load) {
            int sf = 0;
            if (!tls_snapshot_load(&cpu, &sf, snap_load)) {
                fprintf(stderr, "Fatal: TLS_SNAPSHOT_LOAD failed for '%s'\n", snap_load);
                cpu_free(&cpu);
                return 1;
            }
            frame = sf;
            printf("[Snapshot] loaded '%s': resume at frame %d (pc=0x%08X tb=%llu)\n",
                   snap_load, frame, cpu.pc, (unsigned long long)cpu.timebase);
            fflush(stdout);
        }
    }
    /* TLS_SNAPSHOT_SAVE=<frame>:<path>[;<frame>:<path>...]: save the guest checkpoint at the top
     * of each listed frame (state left by <frame>-1).  Up to TLS_SNAP_MAX_SAVES entries. */
    {
        const char* snap_save = getenv("TLS_SNAPSHOT_SAVE");
        if (snap_save && *snap_save) {
            char list[4096];
            snprintf(list, sizeof list, "%s", snap_save);
            char* item = list;
            while (item && *item && g_tls_snap_save_count < TLS_SNAP_MAX_SAVES) {
                char* semi = strchr(item, ';');
                if (semi) *semi = '\0';
                const char* colon = strchr(item, ':');
                if (colon && colon != item && colon[1]) {
                    int i = g_tls_snap_save_count;
                    g_tls_snap_save_frame[i] = atoi(item);
                    snprintf(g_tls_snap_save_path[i], sizeof g_tls_snap_save_path[i], "%s", colon + 1);
                    printf("[Snapshot] will save frame %d to '%s'\n", g_tls_snap_save_frame[i], g_tls_snap_save_path[i]);
                    g_tls_snap_save_count++;
                } else {
                    fprintf(stderr, "[Snapshot] TLS_SNAPSHOT_SAVE needs <frame>:<path> (got '%s')\n", item);
                }
                item = semi ? semi + 1 : NULL;
            }
            if (g_tls_snap_save_count == 0) {
                fprintf(stderr, "[Snapshot] TLS_SNAPSHOT_SAVE has no valid entry in '%s'\n", snap_save);
            }
            fflush(stdout);
        }
    }
#ifdef _WIN32
    /* THREAD-CYCLE CLOCK (phase 2): the `CPU:` column above is a QPC wall interval around the
     * guest's block loop, so it counts time the OS took the thread away. Measured on this host
     * (2026-11-14): the SAME binary, same scene, read 46.85 / 61.77 / 75.51 ms of field CPU in
     * three runs minutes apart, purely as other desktop software woke up - a 60 % spread that is
     * enough to hide or invent a phase-5 optimisation. QueryThreadCycleTime counts the cycles THIS
     * THREAD actually ran, so preemption does not land in the number. Cycles are converted with a
     * one-off calibration (a 20 ms QPC spin), and the result is printed as `TCPU:` on the
     * per-30-frame line and summed per run. Inert on a host that does not support it. */
    double s_cyc_per_s = 0.0;
    static void* s_qct_p = NULL;
    {
        HMODULE k32 = GetModuleHandleA("kernel32.dll");
        typedef BOOL (WINAPI *qct_fn)(HANDLE, PULONG64);
        qct_fn qct = k32 ? (qct_fn)(void*)GetProcAddress(k32, "QueryThreadCycleTime") : NULL;
        s_qct_p = (void*)qct;
        if (qct) {
            LARGE_INTEGER cq0, cq1, cf;
            ULONG64 cy0 = 0, cy1 = 0;
            QueryPerformanceFrequency(&cf);
            QueryPerformanceCounter(&cq0);
            qct(GetCurrentThread(), &cy0);
            do { QueryPerformanceCounter(&cq1); }
            while ((double)(cq1.QuadPart - cq0.QuadPart) * 1000.0 / (double)cf.QuadPart < 20.0);
            qct(GetCurrentThread(), &cy1);
            if (cq1.QuadPart > cq0.QuadPart && cy1 > cy0) {
                s_cyc_per_s = (double)(cy1 - cy0) * (double)cf.QuadPart /
                              (double)(cq1.QuadPart - cq0.QuadPart);
            }
        }
        if (s_cyc_per_s > 0.0) {
            printf("[Runner] thread-cycle clock calibrated: %.3f GHz (TCPU is preemption-free guest CPU time)\n",
                   s_cyc_per_s / 1e9);
            fflush(stdout);
        }
    }
#endif
    for (; max_frames == 0 || frame < max_frames; frame++) {
#ifdef _WIN32
        g_instr_frame = frame;
#endif
        /* TLS_SNAPSHOT_SAVE: at the top of each listed frame, before this frame's GX begin,
         * pokes and VBlank.  Each entry saves once. */
        for (int si = 0; si < g_tls_snap_save_count; si++) {
            if (g_tls_snap_save_frame[si] >= 0 && frame == g_tls_snap_save_frame[si]) {
                if (!tls_snapshot_save(&cpu, frame, g_tls_snap_save_path[si])) {
                    fprintf(stderr, "[Snapshot] save failed at frame %d ('%s')\n", frame, g_tls_snap_save_path[si]);
                }
                g_tls_snap_save_frame[si] = -1;
            }
        }
        gx_pipeline_begin_frame();
#ifdef _WIN32
        LARGE_INTEGER qpc_freq, t_start, t_end;
        if (enable_window) {
            QueryPerformanceFrequency(&qpc_freq);
            QueryPerformanceCounter(&t_start);
        }
#endif
        /* TLS_FORCE_FIELD_STATE=<state>[:<fromframe>]: write <state> into the Chapter-1 field
         * task's state word (+0x5538) every frame from <fromframe>. DIAGNOSTIC ONLY - it
         * fabricates guest state, so it must never be on for a measurement run. It exists to
         * answer one question cheaply (5c.46 AP-AG): is this task object's state machine the
         * thing holding the game back? The state word is measured to be written exactly once
         * (zeroed at the Game hand-over) and never again, and state 0's handler contains no
         * store to it, so if forcing a later state animates the game the missing piece is the
         * 0 -> N trigger; if it changes nothing, the object is not the live field task and the
         * whole attribution (dossier 5c.26) needs revisiting. */
        {
            static int s_ffs_state = -2, s_ffs_from = 0;
            extern u32 g_field_task_obj;
            if (s_ffs_state == -2) {
                s_ffs_state = 0;
                const char* e = getenv("TLS_FORCE_FIELD_STATE");
                if (e) {
                    int st = -1, from = 0;
                    if (sscanf(e, "%d:%d", &st, &from) >= 1 && st > 0) {
                        s_ffs_state = st;
                        s_ffs_from = from;
                        printf("[ForceFieldState] will write state %d to the field task from frame %d\n",
                               st, from);
                        fflush(stdout);
                    }
                }
            }
            if (s_ffs_state > 0 && g_field_task_obj && frame == s_ffs_from) {
                u32 a = g_field_task_obj + 0x5538;
                mem_write32(&cpu, a, (u32)s_ffs_state);
                printf("[ForceFieldState] frame %d: task 0x%08X state -> %d (single nudge)\n",
                       frame, g_field_task_obj, s_ffs_state);
                fflush(stdout);
            }
        }

        /* TLS_POKE=<hexaddr>:<hexvalue>:<fromframe>[-<toframe>][; ...] - DIAGNOSTIC ONLY
         * (2026-11-19, sixteenth session).  Writes one 32-bit word into guest memory at a chosen
         * frame, or every frame of a window.  It FABRICATES guest state, so a run made with it is
         * CAUSAL EVIDENCE and never a measurement: the picture, the timing and the guest's own
         * progression are not the game's.  It exists for the one question that costs 600 units of
         * walking to ask the honest way (dossier 5z 27az): the field's sequence script waits for
         * `gmk::FragileObject` 1015's state word (+0x54) to reach 4, and nothing scripted breaks it
         * - so does the field move at all once that word reads 4?  Default off; invariant.ps1 and
         * shot_arm.ps1 scrub it, so a gate run can never inherit one. */
        {
            static int s_poke_init = 0, s_poke_n = 0, s_poke_bad = 0;
            static struct { u32 addr; u32 value; int from, to; } s_poke[4];
            if (!s_poke_init) {
                s_poke_init = 1;
                const char* e = getenv("TLS_POKE");
                if (e) {
                    char buf[512];
                    snprintf(buf, sizeof(buf), "%s", e);
                    char* seg = buf;
                    while (seg && *seg && s_poke_n < 4) {
                        char* semi = strchr(seg, ';');
                        if (semi) *semi = 0;
                        unsigned addr = 0, value = 0;
                        int from = -1, to = -1;
                        int got = sscanf(seg, "%x:%x:%d-%d", &addr, &value, &from, &to);
                        if (got >= 3 && addr && from >= 0) {
                            s_poke[s_poke_n].addr = (u32)addr;
                            s_poke[s_poke_n].value = (u32)value;
                            s_poke[s_poke_n].from = from;
                            s_poke[s_poke_n].to = (got >= 4 && to >= from) ? to : from;
                            printf("[Poke] armed: 0x%08X <- 0x%08X, frames %d..%d\n", addr, value,
                                   s_poke[s_poke_n].from, s_poke[s_poke_n].to);
                            s_poke_n++;
                        } else {
                            printf("[Poke] WARNING: '%s' is not addr:value:from[-to] - ignored\n", seg);
                            s_poke_bad = 1;
                        }
                        seg = semi ? semi + 1 : NULL;
                    }
                    fflush(stdout);
                }
            }
            for (int i = 0; i < s_poke_n; i++) {
                if (frame < s_poke[i].from || frame > s_poke[i].to) continue;
                mem_write32(&cpu, s_poke[i].addr, s_poke[i].value);
                /* one line at the window's start, then every 500 frames so a long window does not
                 * bury the log and a single nudge is still proved to have happened */
                if (frame == s_poke[i].from || (frame - s_poke[i].from) % 500 == 0) {
                    printf("[Poke] frame %d: 0x%08X <- 0x%08X\n", frame, s_poke[i].addr,
                           s_poke[i].value);
                    fflush(stdout);
                }
            }
            (void)s_poke_bad;
        }

        // 1. Advance VBlank and timebase at start of frame, then service expired alarms
        g_runner_current_frame = frame;
        /* THE TIME-BASE BREAKDOWN (2026-11-22, dossier 5z 27cf): open the frame's window BEFORE any
         * guest step, because host_simulate_vblank() below is the first thing that moves the
         * timebase. The frame's total increment is
         *     1 000 000  (vblank, fixed)
         *   + 62 500 * tb_drain_steps   (variable: the drain loop breaks early when the guest is
         *                                 idle and no callback ran)
         *   + 200 * OSGetTime/__OSGetSystemTime calls + 100 * OSGetTick calls   (variable: guest
         *                                 control flow; counted in replacements.c)
         * so `d=` on the [TB] row is a per-frame fingerprint of the guest's own work, and the first
         * frame at which two runs of one command disagree on it is the frame the divergence starts. */
        tls_tb_frame_reset();
        const u64 tb_frame_begin = cpu.timebase;
        const u64 st_frame_begin = tls_state_hash(&cpu);
        int tb_drain_steps = 0;
        /* TLS_GX_CAPTURE: open the frame's FIFO window NOW, i.e. before any guest step can
         * write to the write-gather pipe. Closed from gx_pipeline_end_frame() (present). */
        tls_gxcap_frame_begin((uint32_t)frame);
        host_simulate_vblank(&cpu, frame);
        host_service_alarms(&cpu);
        LARGE_INTEGER t1, t2, t4;
        QueryPerformanceCounter(&t1);
        ULONG64 tcpu_c0 = 0, tcpu_c1 = 0;
        if (s_qct_p) ((BOOL (WINAPI *)(HANDLE, PULONG64))s_qct_p)(GetCurrentThread(), &tcpu_c0);

        /* Frame-gated dump: once, at the requested frame, while the guest state that
         * wrote those bytes is still current. */
        {
            static int s_dump_at = -2, s_done = 0;
            if (s_dump_at == -2) s_dump_at = host_mem_dump_frame();
            if (!s_done && s_dump_at >= 0 && frame >= s_dump_at) {
                s_done = 1;
                host_dump_mem_spec(&cpu);
            }
        }
        /* TLS_MEM_DUMP_BIN: the binary/wider-window form of the same dump, armed per frame. */
        host_dump_mem_bin(&cpu, frame);

        /* TLS_GX_CAPTURE RAM plane. The replay dereferences the guest's own addresses (texture
         * objects, vertex arrays, display lists), so it needs MEM1 and MEM2 at their guest
         * addresses. Taken at the START OF THE FRAME AFTER the last recorded one - that is the
         * RAM as it stood when the recorded frame's draws ran, including every array element
         * the guest filled during that frame (a dump at its start would miss them). */
        if (tls_gxcap_ram_wanted((uint32_t)frame)) {
            tls_gxcap_ram(0x80000000u, cpu.ram, cpu.ram_size);
            if (cpu.mem2 && cpu.mem2_size) tls_gxcap_ram(0x90000000u, cpu.mem2, cpu.mem2_size);
            tls_gxcap_ram_done((uint32_t)frame);
        }

        /* TLS_STORE_WATCH=lo,hi: record instruction-granularity stores into that range and
         * print them at end of frame (handover 5c.45 H). */
        {
            extern int tls_store_watch_on;
            static int s_armed = -1;
            if (s_armed < 0) {
                s_armed = 0;
                const char* spec = getenv("TLS_STORE_WATCH");
                if (spec) {
                    unsigned lo = 0, hi = 0;
                    if (sscanf(spec, "%x,%x", &lo, &hi) == 2 && hi > lo) {
                        tls_store_watch_init(lo, hi);
                        s_armed = 1;
                        printf("[StoreWatch] armed 0x%08X..0x%08X\n", lo, hi);
                        fflush(stdout);
                    }
                }
            }
            (void)s_armed;
        }

        /* TLS_STORE_WATCH_FRAME=<n>: clear the store-watch ring here, so it captures the
         * writers at the frame that matters instead of the earliest ones in the run. */
        {
            static int sf = -2;
            extern int tls_store_ring_n;
            if (sf == -2) {
                const char* e = getenv("TLS_STORE_WATCH_FRAME");
                sf = e ? atoi(e) : -1;
            }
            if (sf >= 0 && frame == sf) tls_store_ring_n = 0;
        }

        /* TLS_READ_WATCH=lo,hi: the read-side twin of the store watch, armed once here and
         * printed at end of frame. Its purpose is 5c.47 P2's last open leg: the host-side
         * audit is done (the five staging addresses appear only in comments), but a GUEST
         * routine that reads an EFB-copy destination as raw memory is a migration blocker
         * under aurora, whose copies live as GPU-side shadow textures and never touch
         * guest RAM. TLS_READ_WATCH=90000000,90700000 covers the whole staging arena. */
        {
            extern int tls_read_watch_on;
            static int s_armed_read = -1;
            if (s_armed_read < 0) {
                s_armed_read = 0;
                const char* spec = getenv("TLS_READ_WATCH");
                if (spec) {
                    unsigned lo = 0, hi = 0;
                    if (sscanf(spec, "%x,%x", &lo, &hi) == 2 && hi > lo) {
                        tls_read_watch_init(lo, hi);
                        s_armed_read = 1;
                        printf("[ReadWatch] armed 0x%08X..0x%08X\n", lo, hi);
                        fflush(stdout);
                    }
                }
            }
            (void)s_armed_read;
        }

        /* TLS_READ_WATCH_FRAME=<n>: clear the read-watch ring at that guest frame, so it
         * captures the readers of the window that matters instead of the boot-time ones.
         * (The store watch needed the same lever for the same reason - 5c.45 L/M.) */
        {
            static int rf = -2;
            extern u32 tls_read_ring_n;
            if (rf == -2) {
                const char* e = getenv("TLS_READ_WATCH_FRAME");
                rf = e ? atoi(e) : -1;
            }
            if (rf >= 0 && frame == rf) tls_read_ring_n = 0;
        }

        // 2. Poll host input and update controller structures
        tls_input_new_frame();
        tls_service_controller_input(&cpu);

        /* THE IN-RUN INTERLEAVED A/B FOR THE *CPU* COLUMN (2026-11-16, 5z 23).
         *
         * The renderer has had `TLS_AURORA_AB_TOGGLE` since 5z 16 and it is the only reason any
         * renderer number exists on this host (which fails `host_quiet` for whole sessions). The
         * CPU column had no equivalent, so every guest-side change had to be priced with two runs
         * on a loaded host - i.e. it could not be priced at all.
         *
         * WHAT IT MAY BE USED FOR, and the boundary is the renderer's: switches whose two arms are
         * PICTURE-IDENTICAL ON THEIR OWN (diagnostics, layout, inert instruments). A switch that
         * changes the guest's picture cannot be alternated in-run - the guest's EFB copies read the
         * rendered frame - and neither can a guest-state change.
         *
         * `TLS_CPU_AB_TOGGLE=<n>` and `TLS_CPU_AB_ARM1=<bits>` (default 1) alternate arm 0 (the
         * shipped setting, every diagnostic on) and arm ARM1 every n frames, and the per-frame row
         * prints `| CpuAB: arm A`. A row is ONE frame's timing and an arm is held for n consecutive
         * frames, so no row is a mix.
         *
         * WHY `TLS_CPU_AB_INVERT` EXISTS. Alternating inside one run was not enough: the paired
         * adjacent rows are 30 frames apart and the scene moves ~6 ms of CPU in that gap, which
         * hides a 1 ms switch (measured - 50 pairs of the recent-call ring gave |mean|/se = 1.0).
         * So the other half of the protocol is a SECOND run with the polarity flipped
         * (`TLS_CPU_AB_INVERT=1`): then a given guest frame is arm 0 in one run and ARM1 in the
         * other, the scene at that frame is the same one, and `tools/cpu_ab.ps1 -CompareLog` takes
         * the frame-matched difference. That is the paired test; the same-run alternation is what
         * makes it robust to a run-long drift.
         * Inert unless set: `g_cpu_ab_arm` stays -1 and every check is `>= 0`. */
        {
            static int s_ab_n = -2, s_ab_arm1 = 1, s_ab_invert = 0;
            if (s_ab_n == -2) {
                const char* e = getenv("TLS_CPU_AB_TOGGLE");
                const char* a = getenv("TLS_CPU_AB_ARM1");
                s_ab_n = e ? atoi(e) : -1;
                if (a) { int v = atoi(a); if (v > 0) s_ab_arm1 = v; }
                s_ab_invert = getenv("TLS_CPU_AB_INVERT") ? 1 : 0;
            }
            if (s_ab_n > 0) {
                int sel = (int)((frame / (u32)s_ab_n) % 2u);
                if (s_ab_invert) sel ^= 1;
                g_cpu_ab_arm = sel ? s_ab_arm1 : 0;
            } else {
                g_cpu_ab_arm = -1;
            }
        }

        // 3. Run CPU blocks for the active thread(s)
        int frame_blocks = 0;
        int ran = 0;
        tls_split_in_cycles = 0;
        tls_split_blocks = 0;
        if (s_prof_buf && frame >= s_prof_from && frame <= s_prof_to)
            InterlockedExchange(&s_prof_armed, 1);
        /* PHASE 4 INSTRUMENT: `TLS_BLOCKS_FROM=<frame>:<blocks>` raises (or lowers) the per-frame
         * block budget from a given guest frame onward, and does nothing before it.
         *
         * WHY IT MUST BE FRAME-GATED. Raising the cap for the whole run is the trap AP-BV recorded:
         * `--blocks 2000000` makes FRAME 0 consume 2 021 000 blocks and the run never reaches frame
         * 1 (40 minutes inside CXUncompressLZ). The boot genuinely wants more than 6x the default
         * cap; the field is a different question, and it can only be asked after boot.
         *
         * The question it answers is phase 4's: 321 000 blocks/frame is the CAP (300 000 +
         * 5 000 + 4 x 4 000 of drains), not the demand. If a raised budget still reports the cap,
         * the guest wants at least that much; if it reports less, the guest yielded and the number
         * it yielded at IS the demand. `idl=` on the frame line says which happened. */
        u32 frame_cap = max_blocks;
        {
            static int s_bf_from = -2;
            static u32 s_bf_cap = 0;
            if (s_bf_from == -2) {
                const char* e = getenv("TLS_BLOCKS_FROM");
                s_bf_from = -1;
                if (e && *e) {
                    const char* colon = strchr(e, ':');
                    s_bf_from = atoi(e);
                    s_bf_cap = colon ? (u32)strtoul(colon + 1, NULL, 0) : 0;
                }
            }
            if (s_bf_cap && s_bf_from >= 0 && frame >= s_bf_from) frame_cap = s_bf_cap;
        }
        if (!tls_is_system_idle(&cpu)) {
            cpu.downcount = 50000;
            ran = tls_run_blocks(&cpu, frame_cap);
            frame_blocks += ran;
            result = ran;
            if (cpu.exception != 0) {
                char sym[80];
                tls_sym_format(cpu.pc, sym, sizeof(sym));
                printf("\n[Runner] CPU Exception 0x%08X at PC 0x%08X (%s)\n", cpu.exception, cpu.pc, sym);
                break;
            }
        }
        // 4. If thread is still doing work, run it until idle
        int drain_iters = 0;
        while (!tls_is_system_idle(&cpu) && drain_iters < 1) {
            cpu.downcount = 10000;
            ran = tls_run_blocks(&cpu, 5000);
            frame_blocks += ran;
            if (cpu.exception != 0) break;
            drain_iters++;
        }

        // 5. Drain any deferred DVD/IPC completion callbacks and sub-frame alarms
        for (int step = 0; step < 4; step++) {
            bool cb_work = false;
            while (tls_dvd_service_callback(&cpu) || tls_ipc_service_callback(&cpu)) {
                cpu.downcount = 10000;
                ran = tls_run_blocks(&cpu, 4000);
                frame_blocks += ran;
                cb_work = true;
                if (cpu.exception != 0) break;
            }
            if (cpu.exception != 0) break;

            cpu.timebase += 62500;
            tb_drain_steps++;
            host_service_alarms(&cpu);
            bool pc_busy = !tls_is_system_idle(&cpu);
            if (pc_busy || cb_work) {
                cpu.downcount = 10000;
                ran = tls_run_blocks(&cpu, 4000);
                frame_blocks += ran;
            } else {
                break; // Idle and no callbacks pending - frame execution complete!
            }
        }
        QueryPerformanceCounter(&t2);
        if (s_prof_buf) InterlockedExchange(&s_prof_armed, 0);
        if (s_qct_p) ((BOOL (WINAPI *)(HANDLE, PULONG64))s_qct_p)(GetCurrentThread(), &tcpu_c1);

        if (host_pc_hist_enabled() && frame_blocks >= 300000) {
            static int s_hist_reports = 0;
            static int s_hist_from = -1;
            if (s_hist_from < 0) {
                const char* f = getenv("TLS_PC_HIST_FROM");
                s_hist_from = f ? atoi(f) : 0;
            }
            if (frame >= s_hist_from && s_hist_reports < 3) {
                s_hist_reports++;
                host_pc_hist_report(frame, (u32)frame_blocks);
            }
        }
        host_pc_hist_reset();

        if (enable_audio) {
            audio_player_update();
        }

        uint32_t dbg_vtx = 0;
        gx_pipeline_get_vertices(&dbg_vtx);
        uint32_t dbg_batches = 0;
        gx_pipeline_get_draw_batches(&dbg_batches);

        // A frame that consumes its whole block budget is normal during boot
        // (decompression, DVD streaming): the blocks do real work and cost
        // 5-40 ms. What is never normal is burning the whole budget in ~1 ms -
        // hundreds of millions of blocks per second can only mean the dispatcher
        // is cycling through addresses that execute no guest logic. That is the
        // wedge that reported a healthy 60 FPS over a black screen, so name the
        // addresses responsible instead of presenting it as a frame rate.
        if (enable_window && qpc_freq.QuadPart > 0 && frame_blocks >= 150000) {
            double cpu_ms = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
            if (cpu_ms > 0.0001 && (double)frame_blocks / cpu_ms > 120000.0) {
                host_report_runaway_slice(frame, frame_blocks, "blocks far too cheap to be guest code");
            }
        }

        tls_debug_frame(&cpu, frame, dbg_vtx, dbg_batches);

        /* THE [TB] ROW (2026-11-22, dossier 5z 27cf). Opt-in, one line per guest frame, so a
         * determinism diff has exact-frame resolution instead of the 60-frame grid that the [Nav]
         * and [TLS Frame] rows share. `d` must equal the identity in the comment at the top of the
         * frame (1 000 000 + 62 500*steps + 200*gt + 100*gk); a mismatch means something else moved
         * the timebase and is itself a finding. Inert (one cached getenv) unless TLS_TB_TRACE is set,
         * and that variable is in every launcher's scrub list so a gate run can never inherit it. */
        {
            static int s_tb_trace = -1;
            if (s_tb_trace < 0) s_tb_trace = getenv("TLS_TB_TRACE") ? 1 : 0;
            if (s_tb_trace) {
                unsigned gt = 0, gk = 0;
                tls_tb_frame_read(&gt, &gk);
                const u64 tb_end = cpu.timebase;
                printf("[TB] f=%d tb=%llu d=%llu steps=%d gt=%u gk=%u blocks=%d pc=0x%08X lr=0x%08X st=%016llx en=%016llx\n",
                       frame, (unsigned long long)tb_end, (unsigned long long)(tb_end - tb_frame_begin),
                       tb_drain_steps, gt, gk, frame_blocks, cpu.pc, cpu.lr,
                       (unsigned long long)st_frame_begin, (unsigned long long)tls_state_hash(&cpu));
                fflush(stdout);
            }
        }
        /* TLS_MEM_TRACE: the same frame boundary as `en=`, so a chunk digest and the state hash
         * describe the same instant. */
        host_mem_trace(&cpu, frame);

#ifdef _WIN32
        if (enable_window) {
            extern uint32_t g_last_vi_framebuffer;
            u32 active_fb = g_last_vi_framebuffer;
            if (!active_fb || !resolve_guest_pointer(&cpu, active_fb)) {
                active_fb = 0x900997E0; // Safe default VI framebuffer
            }
            const u8* fb_bytes = (const u8*)resolve_guest_pointer(&cpu, active_fb);
            if (!update_display_window(fb_bytes)) {
                printf("[Runner] Window closed by user at frame %d.\n", frame);
                break;
            }
        }
        QueryPerformanceCounter(&t4);

        if (enable_window && target_fps > 0) {
            // High-precision frame pacing locked to target_fps
            QueryPerformanceCounter(&t_end);
            double elapsed_ms = (double)(t_end.QuadPart - t_start.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
            double frame_budget_ms = 1000.0 / (double)target_fps;
            if (elapsed_ms < frame_budget_ms) {
                DWORD sleep_ms = (DWORD)(frame_budget_ms - elapsed_ms);
                if (sleep_ms > 1) Sleep(sleep_ms - 1);
                do {
                    QueryPerformanceCounter(&t_end);
                    elapsed_ms = (double)(t_end.QuadPart - t_start.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
                } while (elapsed_ms < frame_budget_ms);
            }
        } else {
            QueryPerformanceCounter(&t_end);
        }

        if (frame % 30 == 0 && qpc_freq.QuadPart > 0) {
            double ms_vb  = (double)(t1.QuadPart - t_start.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
            double ms_cpu = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
            double ms_gfx = (double)(t4.QuadPart - t2.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
            double ms_tot = (double)(t_end.QuadPart - t_start.QuadPart) * 1000.0 / (double)qpc_freq.QuadPart;
            /* TCPU: the same window measured in the thread's own cycles (see the calibration
             * above). Printed only when the calibration succeeded, so an old-format parser and a
             * host without QueryThreadCycleTime both still read the line. */
            char tcpu[48] = "";
            if (s_cyc_per_s > 0.0 && tcpu_c1 > tcpu_c0) {
                double ms_tcpu = (double)(tcpu_c1 - tcpu_c0) * 1000.0 / s_cyc_per_s;
                snprintf(tcpu, sizeof(tcpu), " TCPU: %.2fms", ms_tcpu);
            }
            /* TLS_PERF_SPLIT: the frame's CPU window divided into the part spent inside the
             * dispatched block (lookup + body) and the part spent in the chassis around it. */
            char split[112] = "";
            {
                static int s_split_print = -1;
                if (s_split_print < 0) s_split_print = getenv("TLS_PERF_SPLIT") ? 1 : 0;
                double hz = s_split_print ? tls_tsc_per_s() : 0.0;
                if (hz > 0.0 && tls_split_blocks > 0) {
                    /* 8 blocks are dispatched per sampled block, so scale the sampled cycles. */
                    double ms_in = (double)tls_split_in_cycles * 8.0 * 1000.0 / hz;
                    double ms_look = tls_split_lookup_ns(cpu.pc);
                    snprintf(split, sizeof(split), " | Split: in-call %.2fms chassis %.2fms lookup %.1fns/%llu",
                             ms_in, ms_cpu - ms_in, ms_look, tls_split_blocks);
                }
            }
            /* THE WORKLOAD OF THESE 30 FRAMES (2026-11-16, third session, dossier §5z 11). The 500-
             * publish anchor is a run-identity statement; this is a WINDOW statement, on the same row
             * as the timings, so a field mean can never again be quoted beside a workload taken from
             * a different part of the run. Absent when aurora did not publish (the layer fallback). */
            char work[80] = "";
            {
                unsigned long wd = 0, wc = 0, wp = 0;
                if (tls_aurora_workload_take(&wd, &wc, &wp)) {
                    snprintf(work, sizeof(work), " | AuroraWork: %lu draw(s), %lu copy(s)/frame (%lu publ.)",
                             wd, wc, wp);
                }
            }
            /* The in-run CPU A/B's arm for THIS row (5z 23). A row is one frame's timing, and the
             * arm is constant for TLS_CPU_AB_TOGGLE consecutive frames, so this label identifies
             * the setting the row actually measured. Absent when the toggle is off. */
            char abarm[32] = "";
            if (g_cpu_ab_arm >= 0) snprintf(abarm, sizeof(abarm), " | CpuAB: arm %d", g_cpu_ab_arm);
            printf("[Runner] Frame %d (%d blks) | VBlank: %.2fms, CPU: %.2fms, Gfx/Present: %.2fms | Total: %.2fms (%.1f FPS)%s idl=%d%s%s%s\n",
                   frame, frame_blocks, ms_vb, ms_cpu, ms_gfx, ms_tot, ms_tot > 0.0 ? 1000.0 / ms_tot : 0.0, tcpu,
                   tls_is_system_idle(&cpu) ? 1 : 0, split, work, abarm);
            fflush(stdout);
        }

        if (!enable_window && (frame % 60 == 0 || frame < 5)) {
            printf("[Runner] Headless Frame %d / %d (%d blks)\n", frame, max_frames, frame_blocks);
            fflush(stdout);
        }
#endif
    }
    printf("\n[Runner] Completed %d of %d requested frames (CPU Exception: 0x%08X)\n",
           frame, max_frames, cpu.exception);

    if (enable_audio) {
        audio_player_shutdown();
    }

    printf("\n[Runner] Execution paused after run_blocks (result = %d)\n", result);
    prof_finish();
    void* p_tex = resolve_guest_pointer(&cpu, 0x90742780);
    if (p_tex) {
        const u8* b = (const u8*)p_tex;
        printf("\n[Texture 0x90742780 Header (first 64 bytes)]:\n  ");
        for (int i = 0; i < 64; i++) {
            printf("%02X ", b[i]);
            if ((i + 1) % 16 == 0) printf("\n  ");
        }
        printf("\n[Texture 0x907427C0 Data (first 64 bytes)]:\n  ");
        for (int i = 0; i < 64; i++) {
            printf("%02X ", b[64 + i]);
            if ((i + 1) % 16 == 0) printf("\n  ");
        }
        printf("\n");
    } else {
        printf("\n[Texture 0x90742780]: resolve_guest_pointer returned NULL!\n");
    }
    tls_dump_recent_calls();
    if (s_first_thread) {
        u32 bt = s_first_thread;
        printf("\n[Runner] Boot thread 0x%08X at shutdown: state=%u susp=%d prio=%u queue=0x%08X (current=0x%08X, runbits=0x%08X)\n",
               bt, (unsigned)mem_read16(&cpu, bt + 0x2C8), (int)mem_read32(&cpu, bt + 0x2CC),
               mem_read32(&cpu, bt + 0x2D0), mem_read32(&cpu, bt + 0x2DC),
               mem_read32(&cpu, 0x800000E4), mem_read32(&cpu, 0x8087FC60));
        /* stackBase (+0x304) / stackEnd (+0x308) name the memory the OS handed this
         * thread. The heap must never allocate inside that window; the frame-830
         * failure is an allocation that lands there, so print the window. */
        printf("         stackBase=0x%08X stackEnd=0x%08X (SP=0x%08X, in-window=%s)\n",
               mem_read32(&cpu, bt + 0x304), mem_read32(&cpu, bt + 0x308), cpu.gpr[1],
               (cpu.gpr[1] >= mem_read32(&cpu, bt + 0x308) &&
                cpu.gpr[1] <= mem_read32(&cpu, bt + 0x304)) ? "yes" : "no");
    }
    tls_dump_sleep_queues(&cpu);
    tls_dump_watched_object(&cpu);
    tls_dump_wake_queues(&cpu);
    tls_dump_taps();
    tls_dump_sleep_tail();
    printf("         Final PC: 0x805F50B0? Actual PC: 0x%08X, LR: 0x%08X, SP: 0x%08X\n", cpu.pc, cpu.lr, cpu.gpr[1]);
    printf("         Exception: 0x%08X, ProgramExc: 0x%08X\n", cpu.exception, cpu.program_exception);
    printf("         SRR0 (Faulting CIA): 0x%08X, SRR1: 0x%08X\n", cpu.srr0, cpu.srr1);
    printf("         Downcount: %lld\n", (long long)cpu.downcount);

    u32 cur_sp = cpu.gpr[1];
    printf("\n[Runner] PowerPC Call Stack Backtrace (Active SP):\n");
    for (int depth = 0; depth < 10 && cur_sp != 0; depth++) {
        u32 caller_sp = mem_read32(&cpu, cur_sp);
        u32 caller_lr = mem_read32(&cpu, cur_sp + 4);
        printf("         Frame %d: SP=0x%08X, LR=0x%08X\n", depth, cur_sp, caller_lr);
        if (caller_sp <= cur_sp || caller_sp >= 0x81000000) break;
        cur_sp = caller_sp;
    }

    printf("\n[Runner] Stack Code Pointers between 0x80897C00 and 0x80898800:\n");
    for (u32 a = 0x80897C00; a < 0x80898800; a += 4) {
        u32 val = mem_read32(&cpu, a);
        if (val >= 0x80003000 && val < 0x80700000 && (val & 3) == 0) {
            printf("         0x%08X: 0x%08X\n", a, val);
        }
    }

    printf("\n[Runner] Active PowerPC Threads:\n");
    u32 thread_addr = mem_read32(&cpu, 0x800000DC); // __OSActiveThreadQueue.head
    int t_idx = 0;
    while (thread_addr != 0 && t_idx < 16) {
        u16 state = mem_read16(&cpu, thread_addr + 0x2C8);
        u32 prio = mem_read32(&cpu, thread_addr + 0x2D0);
        u32 pc = mem_read32(&cpu, thread_addr + 0x198); // context.srr0
        u32 t_lr = mem_read32(&cpu, thread_addr + 0x84); // context.lr
        u32 sp = mem_read32(&cpu, thread_addr + 0x004); // context.gpr[1]
        u32 wait_queue = mem_read32(&cpu, thread_addr + 0x2DC);
        printf("         Thread %d: Addr=0x%08X State=%u Prio=%u Queue=0x%08X PC=0x%08X LR=0x%08X SP=0x%08X\n",
               t_idx++, thread_addr, state, prio, wait_queue, pc, t_lr, sp);
        u32 tsp = sp;
        for (int d = 0; d < 8 && tsp != 0; d++) {
            u32 nxt = mem_read32(&cpu, tsp);
            u32 frame_lr = mem_read32(&cpu, tsp + 4);
            printf("           T%d Frame %d: SP=0x%08X LR=0x%08X\n", t_idx - 1, d, tsp, frame_lr);
            if (nxt <= tsp || nxt >= 0x81000000) break;
            tsp = nxt;
        }
        thread_addr = mem_read32(&cpu, thread_addr + 0x2FC); // linkActive.next
    }

    u32 cur_thread = mem_read32(&cpu, 0x800000E4);
    u32 run_bits = mem_read32(&cpu, 0x8087FC60);
    printf("         CurrentThread: 0x%08X, RunQueueBits: 0x%08X\n", cur_thread, run_bits);

    printf("\n[Runner] Active Alarms (AlarmQueue at 0x8087FBE0):\n");
    u32 alarm_addr = mem_read32(&cpu, 0x8087FBE0); // AlarmQueue.head
    u32 alarm_tail = mem_read32(&cpu, 0x8087FBE4); // AlarmQueue.tail
    printf("         Queue Head: 0x%08X, Tail: 0x%08X\n", alarm_addr, alarm_tail);
    int a_idx = 0;
    while (alarm_addr != 0 && a_idx < 16) {
        u32 handler = mem_read32(&cpu, alarm_addr + 0x00);
        u32 tag = mem_read32(&cpu, alarm_addr + 0x04);
        u32 fire_hi = mem_read32(&cpu, alarm_addr + 0x08);
        u32 fire_lo = mem_read32(&cpu, alarm_addr + 0x0C);
        u32 prev = mem_read32(&cpu, alarm_addr + 0x10);
        u32 next = mem_read32(&cpu, alarm_addr + 0x14);
        u32 period_hi = mem_read32(&cpu, alarm_addr + 0x18);
        u32 period_lo = mem_read32(&cpu, alarm_addr + 0x1C);
        u32 start_hi = mem_read32(&cpu, alarm_addr + 0x20);
        u32 start_lo = mem_read32(&cpu, alarm_addr + 0x24);
        printf("         Alarm %d: Addr=0x%08X Handler=0x%08X Tag=%u Fire=0x%08X%08X Period=0x%08X%08X Next=0x%08X\n",
               a_idx++, alarm_addr, handler, tag, fire_hi, fire_lo, period_hi, period_lo, next);
        alarm_addr = next;
    }

    printf("\n[Runner] Graphics Frame Queue (0x807C6F60 - 0x807C6FC0):\n");
    for (u32 a = 0x807C6F60; a <= 0x807C6FC0; a += 16) {
        printf("         0x%08X: %08X %08X %08X %08X\n",
               a, mem_read32(&cpu, a), mem_read32(&cpu, a + 4),
               mem_read32(&cpu, a + 8), mem_read32(&cpu, a + 12));
    }

    u8 r13_26599 = mem_read8(&cpu, 0x808852A0 - 26599);
    u8 r13_26598 = mem_read8(&cpu, 0x808852A0 - 26598);
    printf("         Flags at r13: -26599 = %u, -26598 = %u\n", r13_26599, r13_26598);

    printf("\n[Runner] GameLoadTask Object 0x80ADC930 Dump:\n");
    for (int i = 0; i < 64; i += 4) {
        printf("   +0x%02X: 0x%08X\n", i, mem_read32(&cpu, 0x80ADC930 + i));
    }

    printf("\n[Runner] Scene Task Object 0x80B7C950 Dump:\n");
    for (int i = 0; i < 64; i += 4) {
        printf("   +0x%02X: 0x%08X\n", i, mem_read32(&cpu, 0x80B7C950 + i));
    }

    // Framebuffer capture
    u32 fb0_addr = mem_read32(&cpu, 0x807C6F70);
    u32 fb1_addr = mem_read32(&cpu, 0x807C6F80);
    if (fb0_addr) {
        u8* fb = (u8*)resolve_guest_pointer(&cpu, fb0_addr);
        if (fb) {
            FILE* f = fopen("build/recomp/framebuffer_0.ppm", "wb");
            if (f) {
                fprintf(f, "P6\n640 480\n255\n");
                /* The guest fills this buffer through GXCopyDisp, and the EFB copy path
                 * (handover 5c.11) writes it as a 4x4-tiled RGBA8 texture - not the
                 * YUV422 the runner used to assume. TLS_FB_RGBA8=1 decodes the tiled
                 * layout so the copy can actually be looked at. */
                if (getenv("TLS_FB_RGB565")) {
                    for (int y = 0; y < 480; y++) {
                        for (int x = 0; x < 640; x++) {
                            const u8* p = fb + ((size_t)y * 640 + x) * 2;
                            u16 v = (u16)(p[0] | (p[1] << 8));
                            fputc(((v >> 11) & 0x1F) * 255 / 31, f);
                            fputc(((v >> 5) & 0x3F) * 255 / 63, f);
                            fputc((v & 0x1F) * 255 / 31, f);
                        }
                    }
                    fclose(f);
                    printf("[Runner] Dumped Framebuffer 0 (0x%08X) as RGB565 to build/recomp/framebuffer_0.ppm\n", fb0_addr);
                    goto fb0_done;
                }
                if (getenv("TLS_FB_RGBA8")) {
                    for (int y = 0; y < 480; y++) {
                        for (int x = 0; x < 640; x++) {
                            int tile = (y / 4) * 160 + (x / 4);
                            int within = (y % 4) * 4 + (x % 4);
                            const u8* t = fb + (size_t)tile * 64;
                            fputc(t[within * 2 + 1], f);      /* R */
                            fputc(t[32 + within * 2 + 0], f); /* G */
                            fputc(t[32 + within * 2 + 1], f); /* B */
                        }
                    }
                    fclose(f);
                    printf("[Runner] Dumped Framebuffer 0 (0x%08X) as tiled RGBA8 to "
                           "build/recomp/framebuffer_0.ppm\n", fb0_addr);
                    goto fb0_done;
                }
                for (int y = 0; y < 480; y++) {
                    for (int x = 0; x < 640; x += 2) {
                        int off = (y * 640 + x) * 2;
                        u8 y0 = fb[off + 0], u = fb[off + 1], y1 = fb[off + 2], v = fb[off + 3];
                        int c0 = (int)y0 - 16, c1 = (int)y1 - 16, d = (int)u - 128, e = (int)v - 128;
                        int r0 = (298 * c0 + 409 * e + 128) >> 8;
                        int g0 = (298 * c0 - 100 * d - 208 * e + 128) >> 8;
                        int b0 = (298 * c0 + 516 * d + 128) >> 8;
                        int r1 = (298 * c1 + 409 * e + 128) >> 8;
                        int g1 = (298 * c1 - 100 * d - 208 * e + 128) >> 8;
                        int b1 = (298 * c1 + 516 * d + 128) >> 8;
                        fputc(r0 < 0 ? 0 : (r0 > 255 ? 255 : r0), f);
                        fputc(g0 < 0 ? 0 : (g0 > 255 ? 255 : g0), f);
                        fputc(b0 < 0 ? 0 : (b0 > 255 ? 255 : b0), f);
                        fputc(r1 < 0 ? 0 : (r1 > 255 ? 255 : r1), f);
                        fputc(g1 < 0 ? 0 : (g1 > 255 ? 255 : g1), f);
                        fputc(b1 < 0 ? 0 : (b1 > 255 ? 255 : b1), f);
                    }
                }
                fclose(f);
                printf("[Runner] Dumped Framebuffer 0 (0x%08X) to build/recomp/framebuffer_0.ppm\n", fb0_addr);
            }
        }
    fb0_done:;
    }
    if (fb1_addr) {
        u8* fb = (u8*)resolve_guest_pointer(&cpu, fb1_addr);
        if (fb) {
            FILE* f = fopen("build/recomp/framebuffer_1.ppm", "wb");
            if (f) {
                fprintf(f, "P6\n640 480\n255\n");
                for (int y = 0; y < 480; y++) {
                    for (int x = 0; x < 640; x += 2) {
                        int off = (y * 640 + x) * 2;
                        u8 y0 = fb[off + 0], u = fb[off + 1], y1 = fb[off + 2], v = fb[off + 3];
                        int c0 = (int)y0 - 16, c1 = (int)y1 - 16, d = (int)u - 128, e = (int)v - 128;
                        int r0 = (298 * c0 + 409 * e + 128) >> 8;
                        int g0 = (298 * c0 - 100 * d - 208 * e + 128) >> 8;
                        int b0 = (298 * c0 + 516 * d + 128) >> 8;
                        int r1 = (298 * c1 + 409 * e + 128) >> 8;
                        int g1 = (298 * c1 - 100 * d - 208 * e + 128) >> 8;
                        int b1 = (298 * c1 + 516 * d + 128) >> 8;
                        fputc(r0 < 0 ? 0 : (r0 > 255 ? 255 : r0), f);
                        fputc(g0 < 0 ? 0 : (g0 > 255 ? 255 : g0), f);
                        fputc(b0 < 0 ? 0 : (b0 > 255 ? 255 : b0), f);
                        fputc(r1 < 0 ? 0 : (r1 > 255 ? 255 : r1), f);
                        fputc(g1 < 0 ? 0 : (g1 > 255 ? 255 : g1), f);
                        fputc(b1 < 0 ? 0 : (b1 > 255 ? 255 : b1), f);
                    }
                }
                fclose(f);
                printf("[Runner] Dumped Framebuffer 1 (0x%08X) to build/recomp/framebuffer_1.ppm\n", fb1_addr);
            }
        }
    }

    /* Dump an arbitrary guest texture, decoded with the 4x4-tiled RGBA8 layout the
     * GX sampler uses, so a wrong-coloured batch can be traced to the bytes it
     * samples instead of guessed at from the draw call.
     * TLS_TEX_PPM="0xADDR,W,H" (repeatable up to 4 specs, ';' separated). */
    {
        const char* spec = getenv("TLS_TEX_PPM");
        if (spec) {
            const char* p = spec;
            for (int n = 0; n < 4 && p && *p; n++) {
                unsigned addr = 0, w = 0, h = 0;
                if (sscanf(p, "%x,%u,%u", &addr, &w, &h) != 3) break;
                const char* semi = strchr(p, ';');
                p = semi ? semi + 1 : NULL;
                const u8* base = (const u8*)resolve_guest_pointer(&cpu, addr);
                if (!base || !w || !h || w > 2048 || h > 2048) {
                    printf("[TexPpm] 0x%08X %ux%u: unmapped or bad size\n", addr, w, h);
                    continue;
                }
                char path[96];
                snprintf(path, sizeof(path), "build/recomp/tex_%08X_%ux%u.ppm", addr, w, h);
                FILE* tf = fopen(path, "wb");
                if (!tf) continue;
                fprintf(tf, "P6\n%u %u\n255\n", w, h);
                u32 tiles_x = (w + 3) / 4;
                for (u32 y = 0; y < h; y++) {
                    for (u32 x = 0; x < w; x++) {
                        u32 tile = (y / 4) * tiles_x + (x / 4);
                        u32 within = (y % 4) * 4 + (x % 4);
                        const u8* t = base + (size_t)tile * 64;
                        fputc(t[within * 2 + 1], tf);
                        fputc(t[32 + within * 2 + 0], tf);
                        fputc(t[32 + within * 2 + 1], tf);
                    }
                }
                fclose(tf);
                printf("[TexPpm] 0x%08X %ux%u -> %s\n", addr, w, h, path);
            }
        }
    }

    /* Report the instruction-granularity store watch at END OF RUN. This used to sit inside
     * the frame-gated dump block in the loop, so it printed only when a TLS_MEM_DUMP frame was
     * set - and every "the watch recorded nothing" reading before 5c.45 K was taken from a
     * report that never ran. */
    {
        extern int tls_store_ring_n;
        extern unsigned long tls_store_note_calls;
        extern int tls_store_watch_on;
        extern int tls_note_flags;
        extern u32 tls_store_ring_cia[64], tls_store_ring_ea[64], tls_store_ring_val[64];
        extern u32 tls_store_ring_frame[64];
        /* 2026-11-16: the COUNTER is part of the opt-in instrument now (cpu.h), so a run without
         * TLS_STORE_NOTE=1 must say so rather than print a zero that reads as "no stores". The
         * instrument exists for the asset fingerprint (`tools/asset_preflight.ps1`, which sets it)
         * and for `tools/flag_ab.ps1`'s pricing arms; the shipped path does not pay for it. */
        if (tls_note_flags & 1 /* TLS_NOTE_COUNT */)
            printf("[StoreWatch] hook calls=%lu armed=%d in-range=%d\n",
                   tls_store_note_calls, tls_store_watch_on, tls_store_ring_n);
        else
            printf("[StoreWatch] hook calls=counter off (TLS_STORE_NOTE=1) armed=%d in-range=%d\n",
                   tls_store_watch_on, tls_store_ring_n);
        for (int i = 0; i < tls_store_ring_n && i < 64; i++) {
            char sym[80];
            tls_sym_format(tls_store_ring_cia[i], sym, sizeof(sym));
            printf("  [StoreWatch] frame=%u cia=0x%08X (%s) ea=0x%08X value=0x%08X\n",
                   tls_store_ring_frame[i], tls_store_ring_cia[i], sym,
                   tls_store_ring_ea[i], tls_store_ring_val[i]);
        }
        fflush(stdout);
    }

    /* Report the instruction-granularity READ watch at END OF RUN: 64 distinct reader
     * instructions, deduplicated by PC, with the first address each one touched and the
     * frame it happened on. Zero lines here is a RESULT, not a missing measurement - it
     * means no lifted or interpreted guest code read the watched range at all, which for
     * the staging arena is exactly the answer 5c.47 P2 needs (aurora's shadow-copy model is
     * then safe for every reader the host does not already know about). */
    {
        extern int tls_read_watch_on;
        extern unsigned long tls_read_note_calls;
        extern u32 tls_read_ring_pc[64], tls_read_ring_ea[64], tls_read_ring_frame[64];
        extern u32 tls_read_ring_n;
        printf("[ReadWatch] hook calls=%lu armed=%d distinct readers=%u\n",
               tls_read_note_calls, tls_read_watch_on, tls_read_ring_n);
        for (u32 i = 0; i < tls_read_ring_n && i < 64; i++) {
            char sym[80];
            tls_sym_format(tls_read_ring_pc[i], sym, sizeof(sym));
            printf("  [ReadWatch] frame=%u reader_pc=0x%08X (%s) first_ea=0x%08X\n",
                   tls_read_ring_frame[i], tls_read_ring_pc[i], sym, tls_read_ring_ea[i]);
        }
        fflush(stdout);
    }

    host_dump_mem_spec(&cpu);

    tls_gxcap_shutdown();
    /* Capture the arm state BEFORE shutdown (tls_aurora_shutdown_host clears it): the exit rule
     * below is only needed on a run that actually loaded the DLL. */
    {
        extern int tls_aurora_live_on;
        int aurora_armed = tls_aurora_live_on;

        tls_debug_dump_full(&cpu, frame, "Runner Execution Completed");

        /* The dirty-page resync's verification instrument (phase 2, merged from track-b): before the
         * CPU state is released, flush the tail and compare the shadow (fed ONLY by the marked
         * pages) against the runner's planes. It prints the pages a bypassing writer changed,
         * by address, or "clean". Harmless when the aurora path never armed - and it is the only
         * thing standing between a missed mark and a silent stale texture the gate cannot see. */
        tls_aurora_dirty_report();

#ifdef _WIN32
        if (enable_window) {
            gfx_backend_shutdown();
        }
        timeEndPeriod(1);
#endif

        cpu_free(&cpu);

        /* THE AURORA EXIT HANG, closed host-side (5c.46 AP-AY §10) - and located by measurement,
         * not guessed. The first attempt put ExitProcess() AFTER tls_aurora_shutdown_host() and it
         * changed nothing: the log shows the end-of-run reports ([StoreWatch], [ReadWatch]), then
         * "Buffer mapping Aborted" / "Device lost: Device was destroyed", and then the process
         * stayed alive. So the hang is INSIDE aurora_shutdown() - Dawn tearing the device down with
         * work still in flight - and never returns; everything after it is unreachable.
         *
         * There is nothing left to wait for at this point: the buffers are flushed, both dumps are
         * written, the backend is shut down and the CPU state is released. So the aurora path ends
         * the process here, before the DLL's own teardown, which is the same thing the two-session
         * Stop-Process workaround did - except deterministic and without losing the log. The DLL is
         * released with the process, so the file lock that blocked the next rebuild goes with it.
         *
         * Default path unaffected: no DLL, so a normal `return 0` and the exit code
         * tools/invariant.ps1 reads. */
        if (aurora_armed) {
            /* ExitProcess is NOT enough, measured: it runs DllMain(PROCESS_DETACH) for every loaded
             * module, so aurora's static pipeline-cache writer std::thread is destroyed during detach
             * and the process dies with 0xC000001D (STATUS_ILLEGAL_INSTRUCTION) instead of exiting 0
             * - the same SIGILL AP-AY recorded, only deferred to the exit path. TerminateProcess skips
             * DLL detach and atexit entirely, which is exactly what "the run is over, tear nothing
             * down" means; stdio is flushed above so no log line is lost. */
            printf("[Runner] aurora armed: terminating before the DLL teardown (the exit hang)\n");
            fflush(NULL);
            TerminateProcess(GetCurrentProcess(), 0);
        }
        printf("[Runner] no aurora device; normal exit\n");
        fflush(stdout);
        tls_aurora_shutdown_host();
    }
    return 0;
}
