#include "replacements.h"
#include "gx_pipeline.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static CPUState* s_current_active_cpu = NULL;
/* Chapter-1 field task object, captured from the first dispatch of its update
 * (0x80368280). See TLS_FORCE_FIELD_STATE in host_runner.c. */
u32 g_field_task_obj = 0;
u32 g_tls_rbtree_1354_cnt = 0;
u32 g_tls_rbtree_195c_cnt = 0;
u32 g_tls_rbtree_19e0_cnt = 0;
u32 g_tls_rbtree_b04_cnt = 0;
u32 g_tls_rbtree_b88_cnt = 0;

void host_set_active_cpu(CPUState* cpu) {
    s_current_active_cpu = cpu;
}

/* TLS_TEXPROBE_FROM=<frame>: suppress the texture probes before this frame, so the report
 * cap is spent on the window of interest instead of on the first 60 passes of the boot. */
static int tls_texprobe_from(void) {
    static int v = -2;
    if (v == -2) {
        const char* e = getenv("TLS_TEXPROBE_FROM");
        v = e ? atoi(e) : 0;
    }
    return v;
}

int tls_replacements_anchor(void) { return 0; }
const void* host_resolve_gx_guest_addr(uint32_t addr) {
    if (!s_current_active_cpu) return NULL;
    void* p = resolve_guest_pointer(s_current_active_cpu, addr);
    if (!p) {
        if (addr < 0x04000000) {
            // Physical MEM1 address (0x00000000 - 0x03FFFFFF)
            p = resolve_guest_pointer(s_current_active_cpu, 0x80000000 | addr);
        } else if (addr >= 0x10000000 && addr < 0x18000000) {
            // Physical MEM2 address (0x10000000 - 0x13FFFFFF)
            p = resolve_guest_pointer(s_current_active_cpu, 0x90000000 | (addr & 0x03FFFFFF));
        } else if ((addr & 0xFE000000) == 0x82000000) {
            p = resolve_guest_pointer(s_current_active_cpu, 0x90000000 | (addr & 0x03FFFFFF));
        }
    }
    return p;
}
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#else
static short GetAsyncKeyState(int vKey) {
    (void)vKey;
    return 0;
}
#define VK_LEFT 0
#define VK_RIGHT 1
#define VK_UP 2
#define VK_DOWN 3
#define VK_RETURN 4
#define VK_SPACE 5
#endif

void* resolve_guest_pointer(CPUState* ctx, u32 addr) {
    if (addr >= GC_RAM_BASE && addr < GC_RAM_BASE + ctx->ram_size) {
        return ctx->ram + (addr - GC_RAM_BASE);
    }
    if (addr >= GC_RAM_UNCACHED && addr < GC_RAM_UNCACHED + ctx->ram_size) {
        return ctx->ram + (addr - GC_RAM_UNCACHED);
    }
    if (ctx->mem2 && ctx->mem2_size) {
        if (addr >= WII_MEM2_BASE && addr < WII_MEM2_BASE + ctx->mem2_size) {
            return ctx->mem2 + (addr - WII_MEM2_BASE);
        }
        if (addr >= WII_MEM2_UNCACHED && addr < WII_MEM2_UNCACHED + ctx->mem2_size) {
            return ctx->mem2 + (addr - WII_MEM2_UNCACHED);
        }
    }
    if (addr >= 0xE0000000 && addr < 0xE0010000) {
        return g_locked_cache + (addr - 0xE0000000);
    }
    return NULL;
}

/* ---------------------------------------------------------------------------------------------
 * THE TUTORIAL PAGE'S CONTENT LAYOUT (5c.46 AP-L).
 *
 * Measured chain:
 *   - fn_803D022C (the camp/tutorial UI manager's setup, called from 0x803660C8 with
 *     r3 = *(0x8087F490)) creates a LayoutTask from '/data/d2anime/ui_hp_heal.d2a' at frame 1656,
 *     stores it at manager+0x3EC, activates it (fn_800D246C) and immediately clears bits 1 and 0
 *     of [layout+0xFC] - i.e. it hides it (0x74xxxxxx -> 0x34xxxxxx).
 *   - Its init virtual runs at 1696 (task-execute, lr=0x800D28C0) and builds its container
 *     (fn_801FFA04) - 4 panes, `cnt48=4`; fn_803D164C then hides it again at 2020.
 *   - Nothing ever sets bit 30 (0x40000000) of [node+0xFC] again. fn_801F4514 gates the whole
 *     subtree on that bit, so the node's four panes are dropped on every later frame even though
 *     the draw traversal still visits it (it has a [PageTree] line at the page frame).
 *   - TLS_FORCE_LAYOUT_BIT=1 sets exactly that bit and the reference page appears: illustration,
 *     "Movement and Camera", both body lines, i.e. the page's whole content is that subtree
 *     (docs/evidence/host_page_full_5c46ad.png).
 *   - The manager's +0x3EC is still read every second frame during the page by fn_803D2A6C
 *     ([HudUpd] f=3501 mgr=0x81161760 node0x3ec=0x81359B80 fc=0x2C000000 cnt=4), so the node is
 *     live and reachable - the page start just never shows it.
 *
 * So the page's own verbs get the show/hide the reference must be doing:
 *   - fn_805BB658 (the page start) builds a layout per page-table row; when it builds MODE 1 the
 *     page's content becomes due, and the content node's draw bit is set there;
 *   - fn_805BA16C's per-mode hide pass (`.L_805BA2D4`, which deactivates each mode layout and
 *     clears [layout+0xFC] bit 3) is the same page's "hide everything" step, so the content bit is
 *     cleared there again.
 * Both hooks touch ONE bit of ONE layout, they look the layout up through the manager the game
 * itself stores it in, and they verify the object is still a LayoutTask (vptr 0x80782C08) before
 * writing, because 0x80000000-range layout addresses are recycled.
 * ------------------------------------------------------------------------------------------- */
#define TLS_LAYOUT_VPTR 0x80782C08u
#define TLS_UI_MANAGER_GLOBAL 0x8087F490u
#define TLS_UI_MANAGER_CONTENT 0x3ECu
#define TLS_LAYOUT_FC_DRAW 0x40000000u

static u32 tls_page_content_node(CPUState* ctx) {
    u32 mgr = mem_read32(ctx, TLS_UI_MANAGER_GLOBAL);
    if (!mgr) return 0;
    u32 node = mem_read32(ctx, mgr + TLS_UI_MANAGER_CONTENT);
    if (node < 0x80000000u || node >= 0x81800000u || (node & 3u)) return 0;
    if (!resolve_guest_pointer(ctx, node)) return 0;
    if (mem_read32(ctx, node) != TLS_LAYOUT_VPTR) return 0;   /* recycled address: not a layout */
    if (!mem_read32(ctx, node + 0x48)) return 0;              /* container not built yet */
    return node;
}

/* Returns 1 when the bit actually changed. */
static int tls_page_content_set(CPUState* ctx, int show, const char* why) {
    u32 node = tls_page_content_node(ctx);
    if (!node) return 0;
    u32 fc = mem_read32(ctx, node + 0xFC);
    int on = (fc & TLS_LAYOUT_FC_DRAW) != 0;
    if (on == (show ? 1 : 0)) return 0;
    mem_write32(ctx, node + 0xFC, show ? (fc | TLS_LAYOUT_FC_DRAW)
                                       : (fc & ~TLS_LAYOUT_FC_DRAW));
    {
        static int s_rep = 0;
        extern int g_runner_current_frame;
        if (s_rep < 24) {
            s_rep++;
            printf("[PageContentShow] f=%d %s node=0x%08X 0x%08X -> 0x%08X (%s)\n",
                   g_runner_current_frame, show ? "SHOW" : "HIDE", node, fc,
                   show ? (fc | TLS_LAYOUT_FC_DRAW) : (fc & ~TLS_LAYOUT_FC_DRAW), why);
            fflush(stdout);
        }
    }
    return 1;
}

void handle_instruction_fallback(CPUState* cpu, u32 raw, u32 cia) {
    u32 primary = (raw >> 26) & 0x3F;
    u32 xo = (raw >> 1) & 0x3FF;
    if (primary == 31) {
        switch (xo) {
            case 86:   // dcbf
            case 54:   // dcbst
            case 470:  // dcbi
            case 982:  // icbi
            case 1014: // dcbz_l
                cpu->pc = cia + 4;
                return;
            default:
                break;
        }
    }
    // Safely advance past harmless instructions
    cpu->pc = cia + 4;
}

static u32 s_mmio_regs[0x2000]; // Hash storage for common MMIO offsets
static u32 s_cp_read_ptr = 0;
static u32 s_cp_bp_addr = 0;
static u8  s_cp_bp_reached = 0;
static u16 s_pe_draw_token = 0;

static inline u32 mmio_hash(u32 ea) {
    return (ea >> 2) & 0x1FFF;
}

u64 mmio_external_read(CPUState* cpu, u32 ea, u8 size) {
    (void)cpu;
    // Physical memory below 0x04000000 that fell through resolve_addr
    if (ea < 0x04000000) {
        if (cpu && cpu->ram && ea + size <= cpu->ram_size) {
            u64 val = 0;
            for (u8 i = 0; i < size; i++) {
                val = (val << 8) | cpu->ram[ea + i];
            }
            return val;
        }
        return 0;
    }
    // Locked L1 Data Cache Scratchpad (0xE0000000 - 0xE000FFFF)
    if (ea >= 0xE0000000 && ea < 0xE0010000) {
        u32 offset = ea - 0xE0000000;
        if (offset + size <= sizeof(g_locked_cache)) {
            u64 val = 0;
            for (u8 i = 0; i < size; i++) {
                val = (val << 8) | g_locked_cache[offset + i];
            }
            return val;
        }
        return 0;
    }
    // Hollywood Version / ID register
    if (ea == 0xCD006024 || ea == 0xCC006024) {
        return 0x00000021; // Hollywood revision 2.1
    }
    // Memory controller / bus clock
    if (ea == 0xCC004000 || ea == 0xCD004000) {
        return 0x00000001;
    }
    // DSP Mailbox registers (0xCC005000 / 0xCD005000)
    if (ea == 0xCC005000 || ea == 0xCD005000) {
        return 0; // Bit 15/16 clear: CPU mailbox empty (consumed by DSP)
    }
    if (ea == 0xCC005004 || ea == 0xCD005004) {
        // If called by __OSStopAudioSystem (0x805ED070 - 0x805ED140), return 0 to exit loop!
        if (cpu && cpu->pc >= 0x805ED070 && cpu->pc <= 0x805ED140) {
            return 0;
        }
        return 0x8000; // Bit 15 set: DSP has mail / ready for DSP task runner
    }
    if (ea == 0xCC005006 || ea == 0xCD005006) {
        return 0; // Low 16 bits of DSP mail
    }
    // DSP control status
    if (ea == 0xCC00500A || ea == 0xCD00500A) {
        return 0;
    }
    // Video Interface
    if (ea == 0xCC00206C || ea == 0xCD00206C) {
        return 0;
    }
    // IPC status (Starlet acknowledgment ready)
    if (ea == 0xCD006434 || ea == 0xCC006434) {
        return 0x00000002;
    }
    // Audio Interface Sample Counter
    if (ea == 0xCD006C08 || ea == 0xCC006C08) {
        static u32 s_ai_samples = 0;
        return (s_ai_samples += 32);
    }

    // CP (Command Processor / GP FIFO) registers (0xCC000000 / 0xCD000000)
    if ((ea & 0xFFFFFE00) == 0xCC000000 || (ea & 0xFFFFFE00) == 0xCD000000) {
        u32 reg = ea & 0x7F;
        // 0x00: CP Status Register (SR)
        // Bit 1: Read idle (1), Bit 2: Command idle (1), Bit 3: Breakpoint reached
        if (reg == 0x00) {
            u16 sr = 0x0006;
            if (s_cp_bp_reached) sr |= (1 << 3);
            return sr;
        }
        // 0x28 / 0x2A: Read Pointer (CB_RP)
        if (reg == 0x28) return (s_cp_read_ptr >> 16) & 0xFFFF;
        if (reg == 0x2A) return s_cp_read_ptr & 0xFFFF;
        // 0x30 / 0x32: FIFO distance / count (0 = caught up / idle)
        if (reg == 0x30 || reg == 0x32) return 0;
    }

    // PE (Pixel Engine) registers: 0xCC001000 / 0xCD001000
    if ((ea & 0xFFFFFE00) == 0xCC001000 || (ea & 0xFFFFFE00) == 0xCD001000) {
        u32 reg = ea & 0x7F;
        // 0x04: PE Token (GXReadDrawSync)
        if (reg == 0x04) {
            return s_pe_draw_token;
        }
    }

    // EXI (External Interface) registers (0xCD006800 / 0xCC006800)
    if ((ea & 0xFFFFFE00) == 0xCD006800 || (ea & 0xFFFFFE00) == 0xCC006800) {
        u32 reg = ea & 0x3F;
        // EXI0CR (0x0C), EXI1CR (0x20), EXI2CR (0x34): bit 0 (TSTART) clears immediately when transfer completes
        if (reg == 0x0C || reg == 0x20 || reg == 0x34) {
            return s_mmio_regs[mmio_hash(ea)] & ~1u;
        }
        // EXI0DATA (0x10), EXI1DATA (0x24), EXI2DATA (0x38): default to 0xFFFFFFFF if not written
        if (reg == 0x10 || reg == 0x24 || reg == 0x38) {
            u32 val = s_mmio_regs[mmio_hash(ea)];
            return val ? val : 0xFFFFFFFFu;
        }
    }

    // SI (Serial Interface) registers (0xCC006400 / 0xCD006400)
    if ((ea & 0xFFFFFE00) == 0xCD006400 || (ea & 0xFFFFFE00) == 0xCC006400) {
        u32 reg = ea & 0xFF;
        // SICR / SISR / COMCSR: return 0 (no transfer pending, no error)
        if (reg == 0x34 || reg == 0x38) {
            return 0;
        }
    }

    // DSP (Digital Signal Processor) registers (0xCC005000 / 0xCD005000)
    if ((ea & 0xFFFFFE00) == 0xCD005000 || (ea & 0xFFFFFE00) == 0xCC005000) {
        u32 reg = ea & 0xFF;
        // 0x04: DSP Mailbox High, 0x06: DSP Mailbox Low
        // __OSStopAudioSystem loops while ((r3<<16 | r0) & ~1) != 0, so returning 0 exits immediately!
        if (reg == 0x04 || reg == 0x06) {
            return 0;
        }
        // DSP Control/Status register (0x0A): bit 0 (DSPINIT) clears immediately when initialized
        if (reg == 0x0A) {
            u16 val = (u16)s_mmio_regs[mmio_hash(ea)];
            return val & ~0x0601u; // clear DSPINIT (bit 0), DSPHALT, etc.
        }
    }

    return s_mmio_regs[mmio_hash(ea)];
}

void mmio_external_write(CPUState* cpu, u32 ea, u64 value, u8 size) {
    s_current_active_cpu = cpu;

    // Physical memory below 0x04000000 that fell through resolve_addr
    if (ea < 0x04000000) {
        if (cpu && cpu->ram && ea + size <= cpu->ram_size) {
            for (u8 i = 0; i < size; i++) {
                cpu->ram[ea + i] = (u8)(value >> ((size - 1 - i) * 8));
            }
            /* A direct store into the MEM1 buffer, so tls_store_note() never saw it: mark the page
             * by hand or the aurora mirror keeps the old bytes (phase 2, dirty-page resync). */
            tls_dirty_mark_range(0x80000000u + ea, size);
        }
        return;
    }

    // Locked L1 Data Cache Scratchpad (0xE0000000 - 0xE000FFFF)
    if (ea >= 0xE0000000 && ea < 0xE0010000) {
        u32 offset = ea - 0xE0000000;
        if (offset + size <= sizeof(g_locked_cache)) {
            for (u8 i = 0; i < size; i++) {
                g_locked_cache[offset + i] = (u8)(value >> ((size - 1 - i) * 8));
            }
        }
        return;
    }

    // Graphics Command FIFO / WGPIPE (0xCC008000 - 0xCC00803F / 0xCD008000 - 0xCD00803F)
    if ((ea & ~0x3Fu) == 0xCC008000u || (ea & ~0x3Fu) == 0xCD008000u) {
        gx_pipeline_set_debug_pc(cpu->pc, cpu->lr);
        if (size == 1 && ((value & 0xF8) == 0x80 || (value & 0xF8) == 0x90 || (value & 0xF8) == 0x98 || (value & 0xF8) == 0xA0)) {
            static uint32_t s_gx_begin_count = 0;
            if (++s_gx_begin_count <= 15) {
                printf("[GXBegin #%u] cmd=0x%02X PC=0x%08X LR=0x%08X\n", s_gx_begin_count, (unsigned)value, cpu->pc, cpu->lr);
                fflush(stdout);
            }
        }
        if (size == 1) {
            gx_pipeline_feed_byte((uint8_t)value);
        } else if (size == 2) {
            uint8_t b[2];
            b[0] = (uint8_t)(value >> 8);
            b[1] = (uint8_t)(value & 0xFF);
            gx_pipeline_feed_bytes(b, 2);
        } else if (size == 4) {
            uint8_t b[4];
            b[0] = (uint8_t)(value >> 24);
            b[1] = (uint8_t)(value >> 16);
            b[2] = (uint8_t)(value >> 8);
            b[3] = (uint8_t)(value & 0xFF);
            gx_pipeline_feed_bytes(b, 4);
        } else if (size == 8) {
            uint8_t b[8];
            for (int i = 0; i < 8; i++) {
                b[i] = (uint8_t)(value >> (56 - i * 8));
            }
            gx_pipeline_feed_bytes(b, 8);
        }
        return;
    }

    // PI FIFO Write Pointer: align to 32-byte units (wiikit commit ae77320)
    if (ea == 0xCC00000C || ea == 0xCD00000C) {
        value &= ~0x1FULL;
        s_cp_read_ptr = (u32)value; // Read pointer catches up with write pointer
    }

    // CP Breakpoint and Control registers
    if ((ea & 0xFFFFFE00) == 0xCC000000 || (ea & 0xFFFFFE00) == 0xCD000000) {
        u32 reg = ea & 0x7F;
        if (reg == 0x3C) {
            s_cp_bp_addr = (s_cp_bp_addr & 0x0000FFFF) | ((u32)value << 16);
            s_cp_bp_reached = 1;
        } else if (reg == 0x3E) {
            s_cp_bp_addr = (s_cp_bp_addr & 0xFFFF0000) | ((u32)value & 0xFFFF);
            s_cp_bp_reached = 1;
        } else if (reg == 0x02) {
            if (!(value & 0x02)) {
                s_cp_bp_reached = 0; // Clear BP
            }
        }
    }

    // PE Token register (0xCC001004 / 0xCD001004)
    if (ea == 0xCC001004 || ea == 0xCD001004) {
        s_pe_draw_token = (u16)value;
    }

    // PE ZMODE and CMODE0 registers (0xCC001000 / 0xCD001000 and 0xCC001002 / 0xCD001002)
    if (ea == 0xCC001000 || ea == 0xCD001000) {
        if (size == 4) {
            uint16_t zmode = (uint16_t)(value >> 16);
            uint16_t cmode0 = (uint16_t)(value & 0xFFFF);
            bool z_test = (zmode & 1) != 0;
            uint8_t z_func = (uint8_t)((zmode >> 1) & 7);
            bool z_write = ((zmode >> 4) & 1) != 0;
            gx_pipeline_set_z_mode(z_test, z_func, z_write);

            bool bl_enable = (cmode0 & 1) != 0;
            uint8_t bl_dst = (uint8_t)((cmode0 >> 5) & 7);
            uint8_t bl_src = (uint8_t)((cmode0 >> 8) & 7);
            bool bl_sub = ((cmode0 >> 11) & 1) != 0;
            gx_pipeline_set_blend_mode(bl_enable, bl_src, bl_dst, bl_sub);
        } else if (size == 2) {
            uint16_t zmode = (uint16_t)value;
            bool z_test = (zmode & 1) != 0;
            uint8_t z_func = (uint8_t)((zmode >> 1) & 7);
            bool z_write = ((zmode >> 4) & 1) != 0;
            gx_pipeline_set_z_mode(z_test, z_func, z_write);
        }
    } else if (ea == 0xCC001002 || ea == 0xCD001002) {
        uint16_t cmode0 = (uint16_t)value;
        bool bl_enable = (cmode0 & 1) != 0;
        uint8_t bl_dst = (uint8_t)((cmode0 >> 5) & 7);
        uint8_t bl_src = (uint8_t)((cmode0 >> 8) & 7);
        bool bl_sub = ((cmode0 >> 11) & 1) != 0;
        gx_pipeline_set_blend_mode(bl_enable, bl_src, bl_dst, bl_sub);
    }

    // EXI Control Registers: immediately clear TSTART (bit 0) upon write completion
    if ((ea & 0xFFFFFE00) == 0xCD006800 || (ea & 0xFFFFFE00) == 0xCC006800) {
        u32 reg = ea & 0x3F;
        if (reg == 0x0C || reg == 0x20 || reg == 0x34) {
            value &= ~1ULL;
        }
    }
    // DSP Mailbox writes: immediately set AXReady flag (0x8087FFA0) so AXInit proceeds
    if ((ea & 0xFFFFFFF0) == 0xCC005000 || (ea & 0xFFFFFFF0) == 0xCD005000) {
        u32* ax_ready = (u32*)resolve_guest_pointer(cpu, 0x8087FFA0);
        if (ax_ready) *ax_ready = 1;
    }
    s_mmio_regs[mmio_hash(ea)] = (u32)value;
}

static u64 guest_time_now(CPUState* ctx) {
    return ctx->timebase;
}

/* THE TIME-BASE BREAKDOWN (2026-11-22, dossier 5z 27cf). See recomp/replacements.h for why the
 * per-frame timebase increment is a fingerprint of the guest's own work, and why `tb` alone cannot
 * say which term moved. `os_time` counts OSGetTime AND __OSGetSystemTime (both +200 per call);
 * `os_tick` counts OSGetTick (+100). The frame's third term - the +62 500 per drain step - is
 * counted by the runner, which owns that loop. */
static unsigned s_tb_os_time_calls;
static unsigned s_tb_os_tick_calls;

void tls_tb_frame_reset(void) {
    s_tb_os_time_calls = 0;
    s_tb_os_tick_calls = 0;
}

void tls_tb_frame_read(unsigned* gettime_calls, unsigned* gettick_calls) {
    if (gettime_calls) *gettime_calls = s_tb_os_time_calls;
    if (gettick_calls) *gettick_calls = s_tb_os_tick_calls;
}

/* THE DETERMINISM FINGERPRINT (2026-11-22, dossier 5z 27cg).
 *
 * WHY. `pc`/`lr` at a frame boundary are 2 registers out of ~100, so two runs can differ in the
 * guest's actual state for many frames while `pc` happens to coincide - which is exactly what a
 * block-budget cut producing identical counts would look like. This hashes the guest's whole
 * ARCHITECTURAL state so "the first frame whose state differs" is answerable directly.
 *
 * `timebase` is deliberately EXCLUDED. It is a pure function of the guest's own OSGetTime traffic
 * (5z 27cf), it changes 2 frames AFTER the cut point, and including it would bury the earlier,
 * causal difference under a downstream symptom.
 *
 * Host state is excluded too, by construction: the hash walks an explicit field list, so heap
 * pointers, callback pointers, `downcount` and the 4 KiB locked-cache arrays cannot make two runs of
 * one command look different when their guest state is identical. */
static u64 tls_fnv1a_u64(u64 h, u64 v) {
    for (int i = 0; i < 8; i++) {
        h ^= (u64)((v >> (8 * i)) & 0xFFu);
        h *= 0x00000100000001B3ULL;
    }
    return h;
}

u64 tls_state_hash(const CPUState* cpu) {
    u64 h = 0xCBF29CE484222325ULL;
    for (int i = 0; i < 32; i++) h = tls_fnv1a_u64(h, cpu->gpr[i]);
    for (int i = 0; i < 32; i++) { u64 b; memcpy(&b, &cpu->fpr[i], 8); h = tls_fnv1a_u64(h, b); }
    for (int i = 0; i < 32; i++) { u64 b; memcpy(&b, &cpu->ps1[i], 8); h = tls_fnv1a_u64(h, b); }
    h = tls_fnv1a_u64(h, cpu->pc);
    h = tls_fnv1a_u64(h, cpu->lr);
    h = tls_fnv1a_u64(h, cpu->ctr);
    h = tls_fnv1a_u64(h, cpu->cr);
    h = tls_fnv1a_u64(h, cpu->xer);
    h = tls_fnv1a_u64(h, cpu->fpscr);
    h = tls_fnv1a_u64(h, cpu->msr);
    h = tls_fnv1a_u64(h, cpu->srr0);
    h = tls_fnv1a_u64(h, cpu->srr1);
    h = tls_fnv1a_u64(h, cpu->dar);
    h = tls_fnv1a_u64(h, cpu->dsisr);
    h = tls_fnv1a_u64(h, cpu->ear);
    h = tls_fnv1a_u64(h, cpu->hid2);
    for (int i = 0; i < 16; i++) h = tls_fnv1a_u64(h, cpu->sr[i]);
    for (int i = 0; i < 8; i++) h = tls_fnv1a_u64(h, cpu->gqr[i]);
    h = tls_fnv1a_u64(h, cpu->exception);
    h = tls_fnv1a_u64(h, cpu->program_exception);
    return h;
}

/* A REGION HASH FOR GUEST MEMORY (2026-11-22, dossier 5z 27ch).
 *
 * `tls_state_hash` covers the registers, which is enough to say THAT two runs parted but not WHERE
 * the guest's data parted. This hashes a byte range so the runner can print one digest per 64 KB
 * chunk of MEM1/MEM2 per frame and localise a data divergence to a single chunk.
 *
 * Deliberately NOT the byte-at-a-time FNV above: MEM1 is 24 MB (and MEM2 larger), so a per-byte loop
 * would cost ~17 ms per frame and halve the frame rate. This walks 8 bytes at a time with a
 * multiply-xor and a final avalanche, which is ~4 ms for 24 MB - affordable for an instrument run and
 * more than strong enough to answer "did these bytes change".
 *
 * Alignment: `cpu.ram` / `cpu.mem2` are malloc'd, and callers hash at 64 KB offsets, so the u64
 * loads are aligned on every host this runs on. */
u64 tls_hash_region(const void* p, u32 n) {
    const u8* b = (const u8*)p;
    u64 h = 0xCBF29CE484222325ULL;
    u32 words = n >> 3;
    const u64* q = (const u64*)p;
    for (u32 i = 0; i < words; i++) {
        h = (h ^ q[i]) * 0x00000100000001B3ULL;
        h ^= h >> 29;
    }
    for (u32 i = words << 3; i < n; i++) h = (h ^ b[i]) * 0x00000100000001B3ULL;
    h ^= h >> 33;
    h *= 0xFF51AFD7ED558CCDULL;
    h ^= h >> 33;
    return h;
}

/* --- Enhanced Controller Input Subsystem (XInput + Win32 Keyboard + KPAD) --- */
#define WPAD_BUTTON_LEFT          0x0001
#define WPAD_BUTTON_RIGHT         0x0002
#define WPAD_BUTTON_DOWN          0x0004
#define WPAD_BUTTON_UP            0x0008
#define WPAD_BUTTON_PLUS          0x0010
#define WPAD_BUTTON_2             0x0100
#define WPAD_BUTTON_1             0x0200
#define WPAD_BUTTON_B             0x0400
#define WPAD_BUTTON_A             0x0800
#define WPAD_BUTTON_MINUS         0x1000
#define WPAD_BUTTON_HOME          0x8000

#define WPAD_CL_BUTTON_UP         0x0001
#define WPAD_CL_BUTTON_LEFT       0x0002
#define WPAD_CL_BUTTON_ZR         0x0004
#define WPAD_CL_BUTTON_X          0x0008
#define WPAD_CL_BUTTON_A          0x0010
#define WPAD_CL_BUTTON_Y          0x0020
#define WPAD_CL_BUTTON_B          0x0040
#define WPAD_CL_BUTTON_ZL         0x0080
#define WPAD_CL_BUTTON_FULL_R     0x0200
#define WPAD_CL_BUTTON_PLUS       0x0400
#define WPAD_CL_BUTTON_HOME       0x0800
#define WPAD_CL_BUTTON_MINUS      0x1000
#define WPAD_CL_BUTTON_FULL_L     0x2000
#define WPAD_CL_BUTTON_DOWN       0x4000
#define WPAD_CL_BUTTON_RIGHT      0x8000

typedef struct HostControllerState {
    u32 core_hold;
    u32 core_trig;
    u32 core_release;
    u32 cl_hold;
    u32 cl_trig;
    u32 cl_release;
    f32 stick_l_x;
    f32 stick_l_y;
    f32 stick_r_x;
    f32 stick_r_y;
    f32 trigger_l;
    f32 trigger_r;
    f32 ir_x;
    f32 ir_y;
} HostControllerState;

static HostControllerState s_ctrl_state = {0};
static u32 s_last_core_hold = 0;
static u32 s_last_cl_hold = 0;
static u32 s_latched_core_trig = 0;
static u32 s_latched_cl_trig = 0;
static u32 s_latched_core_release = 0;
static u32 s_latched_cl_release = 0;
static u8 s_controller_button_bits = 0;
static u32 s_controller_poll_count = 0;

/* ---------------------------------------------------------------------------
 * Deterministic host input script.
 *
 * The runner used to advance the title with two synthetic triggers: `sim_press`
 * (0x800A555C action 4 returned "pressed" on call counts 10/50/130/190) and a
 * hardcoded headless press schedule (frames 250..265, 460..475, 800..815). Both
 * fabricated the *answer* instead of the *input*, so the engine's own action
 * evaluator (0x800DEEDC) never ran and the menu state machine walked modes
 * 1->25 without ever handing the sequence over - and no run could reach gameplay.
 *
 * This drives the real input path instead: frame-indexed button windows are ORed
 * into the same host controller state the keyboard fills, so KPADRead/PadManager
 * and the engine's edge bookkeeping see ordinary button presses.
 *
 *   TLS_INPUT_SCRIPT="640-652:A,900-912:DOWN,1000-1012:A"
 *
 * Frames are inclusive, buttons are separated by '+' (e.g. 700-710:A+DOWN).
 * ------------------------------------------------------------------------- */
/* 2026-11-16 (dossier 5z 27r): this was 32 and the parse loop STOPPED at it, silently. Every
 * late-field script since 27m is longer than that - the descent alone needs 38 - so the tail of
 * every one of them never reached the pad: `p8_dive.log` loaded only through `27600-28000:LUP`
 * and its `DIVE` press at 28 000 was never applied, which is why the character stood still for
 * 6 400 frames and why "a blocked rock passage" looked real. The cap is now 128 AND the loop
 * walks the whole spec, reporting anything it cannot store, so truncation cannot be silent again. */
#define TLS_INPUT_SCRIPT_MAX 128
typedef struct {
    int start;
    int end;
    u32 core;
    u32 cl;
    /* 2026-11-16 (dossier 5z 23): STICK WINDOWS. The field is driven by the nunchuk's ANALOG
     * STICK, and this script could only OR button masks - so a scripted run could accept menus
     * (buttons) and could not walk. Measured: 1 000 frames of `UP` held changed the capture not at
     * all (`E3EBCAC0` either way), while the pad structure the guest reads does carry sticks, at
     * status+0x44..+0x50 and +0x6C..+0x78. `LUP`/`LDOWN`/`LLEFT`/`LRIGHT` and the `R...` camera
     * twin now set the stick for the same frame windows, and they OVERRIDE the host poll on those
     * frames - a scripted run must not depend on a pad being attached. */
    u32 stick;
} TlsScriptedPress;

static TlsScriptedPress s_script[TLS_INPUT_SCRIPT_MAX];
static int s_script_count = -1;

static bool tls_name_eq(const char* name, size_t len, const char* want) {
    size_t n = strlen(want);
    if (len != n) return false;
    for (size_t i = 0; i < len; i++) {
        char a = name[i], b = want[i];
        if (a >= 'a' && a <= 'z') a = (char)(a - 'a' + 'A');
        if (b >= 'a' && b <= 'z') b = (char)(b - 'a' + 'A');
        if (a != b) return false;
    }
    return true;
}

/* Bit per stick direction: 0 LUP, 1 LDOWN, 2 LLEFT, 3 LRIGHT, 4 RUP, 5 RDOWN, 6 RLEFT, 7 RRIGHT.
 * Declared after tls_name_eq because it uses it. */
static int tls_button_stick_index(const char* name, size_t len) {
    if (tls_name_eq(name, len, "LUP"))    return 0;
    if (tls_name_eq(name, len, "LDOWN"))  return 1;
    if (tls_name_eq(name, len, "LLEFT"))  return 2;
    if (tls_name_eq(name, len, "LRIGHT")) return 3;
    if (tls_name_eq(name, len, "RUP"))    return 4;
    if (tls_name_eq(name, len, "RDOWN"))  return 5;
    if (tls_name_eq(name, len, "RLEFT"))  return 6;
    if (tls_name_eq(name, len, "RRIGHT")) return 7;
    return -1;
}

static u32 tls_button_core_mask(const char* name, size_t len) {
#define BTN_MATCH(s) tls_name_eq(name, len, s)
    if (BTN_MATCH("A"))     return WPAD_BUTTON_A;
    if (BTN_MATCH("B"))     return WPAD_BUTTON_B;
    if (BTN_MATCH("1"))     return WPAD_BUTTON_1;
    if (BTN_MATCH("2"))     return WPAD_BUTTON_2;
    if (BTN_MATCH("UP"))    return WPAD_BUTTON_UP;
    if (BTN_MATCH("DOWN"))  return WPAD_BUTTON_DOWN;
    if (BTN_MATCH("LEFT"))  return WPAD_BUTTON_LEFT;
    if (BTN_MATCH("RIGHT")) return WPAD_BUTTON_RIGHT;
    if (BTN_MATCH("PLUS") || BTN_MATCH("START")) return WPAD_BUTTON_PLUS;
    if (BTN_MATCH("MINUS")) return WPAD_BUTTON_MINUS;
#undef BTN_MATCH
    return 0;
}

static u32 tls_button_cl_mask(const char* name, size_t len) {
#define BTN_MATCH(s) tls_name_eq(name, len, s)
    if (BTN_MATCH("A"))     return WPAD_CL_BUTTON_A;
    if (BTN_MATCH("B"))     return WPAD_CL_BUTTON_B;
    if (BTN_MATCH("X"))     return WPAD_CL_BUTTON_X;
    if (BTN_MATCH("Y"))     return WPAD_CL_BUTTON_Y;
    if (BTN_MATCH("UP"))    return WPAD_CL_BUTTON_UP;
    if (BTN_MATCH("DOWN"))  return WPAD_CL_BUTTON_DOWN;
    if (BTN_MATCH("LEFT"))  return WPAD_CL_BUTTON_LEFT;
    if (BTN_MATCH("RIGHT")) return WPAD_CL_BUTTON_RIGHT;
    if (BTN_MATCH("PLUS") || BTN_MATCH("START")) return WPAD_CL_BUTTON_PLUS;
    if (BTN_MATCH("MINUS")) return WPAD_CL_BUTTON_MINUS;
    if (BTN_MATCH("ZL") || BTN_MATCH("L")) return WPAD_CL_BUTTON_ZL;
    if (BTN_MATCH("ZR") || BTN_MATCH("R")) return WPAD_CL_BUTTON_ZR;
    /* 2026-12-29 (session 63 goal round 2): the console oracle's FULL_L/FULL_R (Classic
     * analog-trigger digital bits) also start the lock-on; the script parser had no names
     * for them, so scripts could only reach them through a raw 0xHEX mask. */
    if (BTN_MATCH("FULL_L")) return WPAD_CL_BUTTON_FULL_L;
    if (BTN_MATCH("FULL_R")) return WPAD_CL_BUTTON_FULL_R;
#undef BTN_MATCH
    return 0;
}

/* Parse TLS_INPUT_SCRIPT once. Returns the number of presses loaded. */
static int tls_input_script_load(void) {
    if (s_script_count >= 0) return s_script_count;
    s_script_count = 0;
    const char* spec = getenv("TLS_INPUT_SCRIPT");
    if (!spec || !*spec) return 0;

    printf("[Input] deterministic script: %s\n", spec);
    fflush(stdout);

    /* Split items and buttons by hand: this used to call strtok() for the item list
     * and strtok() again for the '+' button list, and the inner call reset the outer
     * iteration state, so only the *first* entry of a multi-entry script was ever
     * recorded. A second press therefore never reached the pad, which is what made
     * the title's fade gate look "first-press-only" (handover 5c.10). */
    const char* cursor = spec;
    /* Walk the WHOLE spec (2026-11-16, 5z 27r). The loop used to stop at the cap, so a long
     * script lost its tail with no diagnostic at all - see the TLS_INPUT_SCRIPT_MAX note. */
    int dropped = 0;
    while (*cursor) {
        while (*cursor == ' ') cursor++;
        const char* item_end = strchr(cursor, ',');
        if (!item_end) item_end = cursor + strlen(cursor);
        char item[96];
        size_t item_len = (size_t)(item_end - cursor);
        if (item_len >= sizeof(item)) item_len = sizeof(item) - 1;
        memcpy(item, cursor, item_len);
        item[item_len] = '\0';
        cursor = *item_end ? item_end + 1 : item_end;

        char* colon = strchr(item, ':');
        if (!colon) continue;
        *colon = '\0';
        char* range = item;
        char* buttons = colon + 1;
        char* dash = strchr(range, '-');
        int start = atoi(range);
        int end = dash ? atoi(dash + 1) : start;
        if (end < start) { int tmp = start; start = end; end = tmp; }
        if (start < 0) continue;

        u32 core = 0, cl = 0, stick = 0;
        /* "0xHEX" presses a literal raw mask on both devices. Single-bit masks are
         * how the engine's action ids are decoded without guessing which button
         * produced which action. */
        if (buttons[0] == '0' && (buttons[1] == 'x' || buttons[1] == 'X')) {
            u32 raw = (u32)strtoul(buttons, NULL, 0);
            core = raw;
            cl = raw;
        } else {
            for (char* btn = buttons; btn && *btn; ) {
                char* plus = strchr(btn, '+');
                size_t len = plus ? (size_t)(plus - btn) : strlen(btn);
                char name[32];
                if (len >= sizeof(name)) len = sizeof(name) - 1;
                memcpy(name, btn, len);
                name[len] = '\0';
                while (len && name[len - 1] == ' ') name[--len] = '\0';
                int si = tls_button_stick_index(name, len);
                if (si >= 0) {
                    stick |= (1u << si);
                } else {
                    core |= tls_button_core_mask(name, len);
                    cl |= tls_button_cl_mask(name, len);
                }
                btn = plus ? plus + 1 : NULL;
            }
        }
        if (!core && !cl && !stick) {
            printf("[Input] script entry '%s' has no known button or stick direction\n", buttons);
            continue;
        }
        if (s_script_count >= TLS_INPUT_SCRIPT_MAX) { dropped++; continue; }
        s_script[s_script_count].start = start;
        s_script[s_script_count].end = end;
        s_script[s_script_count].core = core;
        s_script[s_script_count].cl = cl;
        s_script[s_script_count].stick = stick;
        s_script_count++;
        /* 'A' on the Classic Controller maps to A|Y in this runner's keyboard table
         * (the game's own bindings expect the Y alias), so mirror it for scripts. */
        if (cl & WPAD_CL_BUTTON_A) s_script[s_script_count - 1].cl |= WPAD_CL_BUTTON_Y;
    }
    if (dropped) {
        printf("[Input] WARNING: %d script entr%s dropped - TLS_INPUT_SCRIPT_MAX is %d. "
               "A run with this warning did NOT apply its tail.\n",
               dropped, dropped == 1 ? "y was" : "ies were", TLS_INPUT_SCRIPT_MAX);
    }
    for (int i = 0; i < s_script_count; i++) {
        printf("[Input]   frames %d-%d -> core=0x%08X cl=0x%08X\n",
               s_script[i].start, s_script[i].end, s_script[i].core, s_script[i].cl);
    }
    fflush(stdout);
    return s_script_count;
}

static void tls_input_script_apply(int frame, u32* core, u32* cl) {
    if (tls_input_script_load() == 0) return;
    for (int i = 0; i < s_script_count; i++) {
        if (frame >= s_script[i].start && frame <= s_script[i].end) {
            *core |= s_script[i].core;
            *cl |= s_script[i].cl;
        }
    }
}

/* The stick half of the script (dossier 5z 23). Returns 1 when any window covers this frame, in
 * which case the four values REPLACE whatever the host poll produced - otherwise a run on a machine
 * with a pad attached would be driven by the pad instead of by the script, which is the opposite of
 * deterministic. Sign convention: +y is LUP/RUP, +x is LRIGHT/RRIGHT. */
static int tls_input_script_stick(int frame, f32* lx, f32* ly, f32* rx, f32* ry) {
    if (tls_input_script_load() == 0) return 0;
    u32 bits = 0;
    for (int i = 0; i < s_script_count; i++) {
        if (frame >= s_script[i].start && frame <= s_script[i].end) bits |= s_script[i].stick;
    }
    if (!bits) return 0;
    *lx = ((bits & (1u << 3)) ? 1.0f : 0.0f) - ((bits & (1u << 2)) ? 1.0f : 0.0f);
    *ly = ((bits & (1u << 0)) ? 1.0f : 0.0f) - ((bits & (1u << 1)) ? 1.0f : 0.0f);
    *rx = ((bits & (1u << 7)) ? 1.0f : 0.0f) - ((bits & (1u << 6)) ? 1.0f : 0.0f);
    *ry = ((bits & (1u << 4)) ? 1.0f : 0.0f) - ((bits & (1u << 5)) ? 1.0f : 0.0f);
    return 1;
}

/* TLS_INPUT_TRIGGER - scripted Classic Controller analog triggers (instrument; inert when
 * unset). Format: "L:<from>-<to>:<value>;R:<from>-<to>:<value>" (frames inclusive, value is
 * the float written to the pad status, e.g. 1.0). The input script itself sets only the
 * digital core/cl masks and the four sticks; trigger_l/r otherwise come only from the host
 * XInput pad. Applied after the host poll, right next to the script's stick override. */
static void tls_input_trigger_apply(int frame, f32* tl, f32* tr) {
    const char* env = getenv("TLS_INPUT_TRIGGER");
    if (!env || !*env) return;
    const char* p = env;
    while (p && *p) {
        while (*p == ';' || *p == ' ') p++;
        if (!*p) break;
        int which = (*p == 'R' || *p == 'r') ? 1 : 0;
        if (*p == 'L' || *p == 'l' || *p == 'R' || *p == 'r') p++;
        if (*p == ':') p++;
        int from = atoi(p);
        const char* dash = strchr(p, '-');
        if (!dash) break;
        int to = atoi(dash + 1);
        const char* colon = strchr(dash, ':');
        if (!colon) break;
        f32 val = (f32)atof(colon + 1);
        if (frame >= from && frame <= to) {
            if (which) *tr = val; else *tl = val;
        }
        p = strchr(colon, ';');
        if (!p) break;
    }
}

/* ---------------------------------------------------------------------------
 * TLS_NAV - a closed-loop NAVIGATION AUTOPILOT (2026-11-19, seventeenth session, dossier 5z 27bc).
 *
 * WHY IT EXISTS: phase 6's honest test is "walk to (574.7, 60.0, -619.1) and hit the barrier
 * once", and six sessions of OPEN-LOOP legs could not get there.  Each leg is one ~10-minute run,
 * the input script is fixed at start-up, and the result is read afterwards from 8-16 memory
 * samples - so a steering decision costs a run and the feedback arrives too late to use.  A
 * controller that reads the player's position every frame and writes only the STICK is the same
 * kind of instrument `TLS_INPUT_SCRIPT` already is: it fabricates no guest state, it presses the
 * pad, and the engine decodes it through its ordinary input path.  What changes is the latency:
 * 16 ms instead of 10 minutes.
 *
 * WHAT IT READS (both established by measurement, not guessed):
 *   player position  quest manager 2624's target at +0xC4/+0xD4/+0xE4 (27at: the camera trails
 *                    this point by ~20 units and the offset flips when the camera crosses it)
 *   camera forward   -row2 of the view matrix at *(0x8087EFB4)+0x15C (27aq)
 *
 * THE CONTROL LAW: the field's own tutorial card says the left stick moves and ZL resets the
 * camera behind the character, and `p8_ctl1` (5z 27bc) measured the split directly: the RIGHT
 * stick moved the player 0.0 units in 200 frames while the view matrix turned -57.7 degrees, and
 * the LEFT stick both turned him (~271 degrees in 300 frames) and moved him.  So the left stick is
 * the character's and the right stick is the camera's.  The controller therefore holds LUP and
 * applies the LEFT stick's lateral axis as CURVATURE - "run while turning toward the bearing".
 * That law is deliberately model-agnostic: camera-relative "run to the right" and
 * character-relative "turn right while running" curve the track identically, so it works whether
 * the left stick is interpreted in camera space or in character space (the open question 27bb.5).
 *
 * IT DOES NOT TRUST ITS OWN SIGN.  Which lateral stick direction increases the bearing is
 * measured, not assumed: the sign starts positive and flips once if 90 frames of a commanded turn
 * did not reduce |error|.  That one-bit learner is the difference between a controller that works
 * and a 10-minute run spent discovering a sign error - and `p8_ctl1`'s own yaw series (170 -> 158
 * -> 28 -> -101 under LRIGHT) is not yet a clean measurement of it.
 *
 * WALLS: if the position moves less than 3 units over 90 commanded-forward frames it backs out
 * with LDOWN for 50 frames and then turns 45 frames (27bb.5 measured LDOWN moving 90 units in 210
 * frames where LUP could not move at all), then resumes.
 *
 * OUTPUT: one `[Nav]` line every 60 frames - frame, position, distance, bearing error, camera yaw,
 * stick, mode - so a run reads like any other instrument, at 500 lines for 30 000 frames.
 *
 * USAGE: TLS_NAV="<x>,<z>[,<from_frame>[,<tol_units>]]" - default from 14 000, tol 40.  Inert
 * (one getenv, once) when unset, and it engages only at/after its start frame, so the test prefix
 * before it is untouched.  Not in invariant.ps1's or shot_arm.ps1's scrub list on purpose: unlike
 * TLS_POKE it writes nothing to guest memory, so a run made with it is ordinary input evidence.
 *
 * TLS_NAV_PROGRESS=1 selects the PROGRESS ARM (2026-11-19, eighteenth session): the lateral side is
 * chosen by whether the last 60 frames reduced the distance to the target, instead of by the sign of
 * the bearing error.  Default off - 27be's law is the default until the arm beats it on a run.
 *
 * TLS_NAV_WAYPOINTS="x,z[;x,z[;...]]" (2026-11-19, nineteenth session, 5z 27bj) makes the target a
 * LIST instead of one point: each waypoint is one leg of the same progress/escape controller, the
 * target advances when the player is inside that waypoint's radius (an optional third field,
 * default max(tol,25)), a leg that cannot be reached is abandoned after `TLS_NAV_WP_TIMEOUT` frames
 * (default 9 000, 0 = never) with a logged TIMED OUT line, and only the LAST waypoint stops the
 * character and fires the arrival attack.  Why: four driven runs end at 619 / 534 / 323 / 605 units,
 * so the law's path is history-dependent and the route has to be seeded (27av's reachable set),
 * not re-aimed.
 *
 * THE JAM SWEEP (2026-11-19, 5z 27bk) is the answer to what the waypoint runs measured: `p8_drive9`
 * stands on EXACTLY (136.2,-564.5) for 240/480/840/1 200-frame stretches while the pad is written,
 * and the same at three other points. A position that does not change is a jam, so 180 frames with
 * under 0.5 units of displacement switches to a SPIRAL (forward + a 45-frame turn, then 75 frames
 * straight, eight cycles, then the other direction) until displacement returns; it is logged as
 * `JAM` / `sweep FREED him` / `sweep GAVE UP`. Cheap and input-only.
 *
 * THE HEADING LEG (`TLS_NAV_HDG=1` + a FOURTH field on the waypoint, 2026-11-25, twenty-eighth
 * session; dossier 27cm 6h names the need). Every controller in this file chooses a SIDE and holds it,
 * or turns by `ceil(|err|/rate)` toward a POINT - neither can say "leave here on bearing H and walk
 * straight", and that is the sentence the SE passage needs. The measurement: `t3` walked shoulder ->
 * SE at `hd` 144.8-155.7 to `(214.4,-585.6)`, while every attempt to TARGET a point in that window
 * arrives with the wrong heading and stalls 22-30 units short - the arm reaches `(186.4,-531.3)`,
 * within 1.2 units of `t3`'s own turn point `(187.6,-531.2)`, and cannot turn there. So the leg can
 * now carry its approach bearing: `x,z,r,bearing_deg`. With a bearing AND `TLS_NAV_HDG=1` the leg
 * runs a two-phase open-loop manoeuvre instead of the distance law:
 *   PHASE 1 (TURN):  sy = 0, lateral held for `ceil(|wrap(b - hd)| / rate)` frames, clamped to
 *                    [8,180]. The IN-PLACE rate is the one the corridor law measured (2.2 deg/frame,
 *                    38/31/45/69-frame turns), NOT the walking rate - 27cm 7(i).
 *   PHASE 2 (DASH):  sy = 1, no lateral, for `TLS_NAV_HDG_DASH` frames (default 240 ~ 96 units) or
 *                    until the normal arrival check advances the leg.
 *   Then the recorded law resumes with its progress arm re-seeded, so a dash that misses costs one
 *   240-frame gesture and the leg still has its own timeout.
 * AND VARIANT 1 WAS MEASURED THE SAME NIGHT, WHICH IS WHY `TLS_NAV_HDG=2` EXISTS: at the shoulder
 * (f17 099, `hd` 63.9, asked 150.0) the in-place turn achieved **8.4 deg in 40 frames** - 0.2
 * deg/frame, not 2.2 - and the 240-frame straight dash that followed moved **0.7 units**: the
 * character was wedged there, and a turn that cannot walk cannot rotate him at that spot. So variant 2
 * turns WHILE WALKING (sy = 1), which is the mode this law already measures - 27cl's rows show one
 * 60-frame lateral window turning him 118 deg - and closes the turn on `hd` every 12 frames, inside a
 * 25-deg tolerance, with a 180-frame budget. The check needs `hd` to be fresh (<= 30 frames) because a
 * 24-frame estimate cannot be tested per frame and a stale one would stop the turn on silence.
 * WHICH WAY TO TURN is the recorded law's measured polarity (`sx = -1` increases the heading; a
 * 31-frame turn took `err -66.8 -> +6.7`), NOT `s_nav_sign` - in the progress arm that variable is the
 * SIDE memory, not a calibration, and using it here would have made the turn direction history-
 * dependent. Jam detection, the stall->back-out machine and the 60-frame distance decision are all
 * suppressed while a phase runs: a turn in place is exactly the displacement signature they read as a
 * jam, and letting them fire would turn this primitive back into the machine it replaces.
 * DEFAULT OFF and INERT: with `TLS_NAV_HDG` unset a 4-field rail is the recorded rail (the field is
 * parsed and printed, nothing else), so the A/B is one env var on one binary over one rail string.
 * ------------------------------------------------------------------------- */
/* THE PRINT-ONLY CADENCE (2026-11-25, 5z 27cn 27). The 60-frame cadence is what hid the corridor fork
 * (identical at f22 040, 12 units apart at f22 100) and it cannot resolve the 240-frame stall window
 * either, so the interval is now a RUNTIME value: `TLS_NAV_LOG_EVERY=<n>` (1..60) lowers it for an
 * instrument run, and the line below prints the cadence the run is actually using, so the log names its
 * own instrument. Unset (or out of range) is the recorded 60. PRINT-ONLY: the value is read at the two
 * logging conditions and nowhere else - no branch, no stick and no memory depends on it - and it is in
 * `tools/shot_arm.ps1`'s and `tools/invariant.ps1`'s scrub lists, so neither a shot nor a gate can
 * inherit one; `-ArmEnv TLS_NAV_LOG_EVERY=1` is how an instrument run arms it. */
#define TLS_NAV_MAX_LOG 60
static int s_nav_log_every = 0;
static int nav_log_every(void)
{
    if (s_nav_log_every == 0) {
        const char* e = getenv("TLS_NAV_LOG_EVERY");
        int v = e ? atoi(e) : 0;
        s_nav_log_every = (v >= 1 && v <= TLS_NAV_MAX_LOG) ? v : TLS_NAV_MAX_LOG;
        if (e) {
            printf("[Nav] log cadence: every %d frame(s) (TLS_NAV_LOG_EVERY=%s)\n",
                   s_nav_log_every, e);
            fflush(stdout);
        }
    }
    return s_nav_log_every;
}
static int   s_nav_state = -1;        /* -1 unparsed, 0 off, 1 driving, 2 arrived */
static f32   s_nav_tx, s_nav_tz, s_nav_tol = 40.0f;
static f32   s_nav_deadband = 12.0f;  /* deg; raised from 7 after p8_drive1 oscillated */
static int   s_nav_from = 14000;
static int   s_nav_sign = 1;          /* which way RRIGHT moves the yaw; learned, see above */
static int   s_nav_learned = 0;
static int   s_nav_turn_dir = 0, s_nav_turn_frames = 0;
static f32   s_nav_turn_err0 = 0.0f;
static int   s_nav_mode = 0;          /* 0 forward, 1 backup, 2 forced turn, 3 arrived */
static int   s_nav_mode_frames = 0;
static f32   s_nav_ref_x = 0.0f, s_nav_ref_z = 0.0f;
static int   s_nav_ref_frames = 0;
static int   s_nav_log_frame = 0;
static int   s_nav_last_frame = -1;
static int   s_nav_arrived_reported = 0;
/* OBSERVE MODE (TLS_NAV's fifth field = 1): compute and LOG the trajectory but write nothing to the
 * pad, so a `TLS_INPUT_SCRIPT` of alternating stick windows owns the stick and the question "does
 * the game act on it?" can be answered by correlating displacement with the windows. Added
 * 2026-11-19 (5z 27bc) because the walk runs showed the character standing still with the autopilot
 * holding the stick, and the next measurement had to separate "the game ignores input" from "the
 * controller is not reaching the pad". */
static int   s_nav_observe = 0;
/* THE MOVEMENT HEADING, MEASURED FROM DISPLACEMENT (2026-11-19, 5z 27bd). `p8_drive2` showed the
 * camera's yaw is NOT the direction the character travels: at guest 14 620 the view matrix read a
 * heading of 136 deg with |bearing error| 1.2 deg, and the character then moved at 220 deg - 84 deg
 * off - so a controller closed on the camera chases a signal that does not describe the motion. This
 * closes the loop on where he ACTUALLY went over the last ~24 frames instead, which is also the only
 * signal that survives a camera that lags or swings. */
static f32   s_nav_hist_x = 0.0f, s_nav_hist_z = 0.0f;
static int   s_nav_hist_frame = -1000;
static f32   s_nav_heading = 0.0f;
static int   s_nav_have_heading = 0;
static int   s_nav_escape_dir = 1;   /* alternates each escape so a pocket is explored, not re-entered */
static f32   s_nav_lat = 0.0f;       /* the held lateral stick decision (see the 20-frame hold) */
/* PROGRESS-BASED STEERING (2026-11-19, eighteenth session, opt-in TLS_NAV_PROGRESS=1).
 * p8_drive5 walked 358 units net in its first 5 000 driven frames and then wandered: `hd=` (the
 * 24-frame displacement heading) swings between +170 and -8 deg while the lateral stick is held, so
 * the side the controller picks is decided by a noisy heading and it circles. Distance to the target
 * is the one signal that cannot be reversed by a lagging estimate, so this arm picks the SIDE by
 * whether the last 60 frames REDUCED the distance, and keeps the heading only for "turn or not".
 * Default off: the measured law of 27be stays the default until this arm beats it. */
static int   s_nav_progress = -1;    /* -1 unparsed, 0 off, 1 progress steering */
static f32   s_nav_dprev = 0.0f;     /* distance at the last progress decision */
static int   s_nav_stagnant = 0;     /* consecutive 60-frame windows with no progress */
/* THE ERR-AWARE FLIP (2026-11-24, twenty-sixth session; 27ck 3 names it, 27cl measures it).
 * The progress arm flips `s_nav_sign` on ANY 60-frame distance regression (`dd < -0.5`). But a turn
 * is WALKED, so the character curves along an ARC, and the first 60 frames of a CORRECT turn always
 * INCREASE the distance - the geometric cost of the arc. The test therefore cannot tell "wrong side"
 * from "mid-arc", and at the shoulder (27cj 4) it fires every window: 20 NE<->SW reversals at ~50
 * units with |err| pinned near 90 deg, i.e. no arc is ever allowed to complete, and NE/SW are both
 * ~perpendicular to the 146-deg bearing, so neither side reduces the distance and the alternation is
 * stable. `TLS_NAV_FLIP=1` holds the side while that side is CLOSING |err| (by more than
 * `TLS_NAV_FLIP_ERR` deg over the same window) and flips on the old rule otherwise - so a wrong side
 * (|err| growing) still reverses at once, and a wall still reaches the stagnation -> mode-2 escape,
 * which reseeds the decision. DEFAULT OFF: the recorded law (x_1) stays the control arm, and the A/B
 * is one env var on ONE binary - which is the only kind of comparison 27bj allows.
 *
 * VARIANT 2 (`TLS_NAV_FLIP=2`) adds `TLS_NAV_FLIP_MOVE` units of DISPLACEMENT to the hold condition,
 * and it exists because variant 1 was MEASURED and it did not work: on the recorded rail every one of
 * its holds fired while the character was JAMMED (0.0 units in 180 frames, the sweep's own log line),
 * where |err| closes because the 24-frame heading estimate drifts and the camera follows, not because
 * the side is turning him. A hold that suppresses the flip while he is against a wall is a hold that
 * keeps him against the wall. So v2 asks the window to show real movement as well.
 *
 * VARIANT 5 (`TLS_NAV_FLIP=5`) is a different kind of change and it is the one 27cl's samples named:
 * a **TURN BUDGET** inside the window the arm already has. The side is still the recorded law's
 * distance test (no hold, no guard, no per-frame stop), but when a decision arms a lateral it also
 * sizes how long that lateral may be held - `ceil(|err| / s_nav_walk_rate)` frames, i.e. the frames
 * the measured walking turn rate needs to null the error it is looking at - and then releases it and
 * walks STRAIGHT for the rest of the 60-frame window. Why the arm needs it, from `flipy_err2`'s own
 * rows: at f19 040 `|err|` was 106 deg, one window turned him 118 deg to `err -22.2` (a GOOD turn),
 * and the NEXT window kept the same latched side and turned him another ~60 deg to `err -61.1`. The
 * overshoot is not the side being wrong or a signal being noisy - it is that a window-sized latch
 * cannot be shortened to the error it is trying to null. The budget is that shorten. */
static int   s_nav_flip = -1;        /* -1 unparsed, 0 legacy, 1 hold, 2 +guard, 3 +stop, 4 stop only, 5 turn budget */
static f32   s_nav_flip_err = 2.0f;  /* deg of |err| closure that justifies holding the side */
static f32   s_nav_flip_move = 8.0f; /* units of DISPLACEMENT the hold also requires (variant 2) */
static f32   s_nav_eprev = 0.0f;     /* |err| at the last progress decision (0 = not seeded) */
static f32   s_nav_px = 0.0f, s_nav_pz = 0.0f;  /* position at the last progress decision */
static int   s_nav_pseeded = 0;
static f32   s_nav_err0p = 0.0f;     /* signed err when the latched side was set (variant 3) */
static int   s_nav_v3_stops = 0;     /* latched laterals released by the per-frame stop */
/* VARIANT 5's budget: frames of latched lateral left in the current window, and the measured rate the
 * budget is divided by. -1 = no lateral armed (or already released this window). */
static int   s_nav_tb_left = -1;
static f32   s_nav_walk_rate = 1.0f; /* deg/frame a WALKING turn achieves (not the 2.2 in-place rate) */
static int   s_nav_tb_releases = 0;
static int   s_nav_flip_holds = 0;   /* decisions where the flip was suppressed (logged) */
/* WAYPOINTS (2026-11-19, nineteenth session, dossier 5z 27bj). The four driven runs end at
 * 619 / 534 / 323 / 605 units from the barrier: the law reaches the right REGION and then the
 * history-dependent law takes it somewhere else, so a single bearing to the goal cannot express the
 * route. `TLS_NAV_WAYPOINTS="x,z[;x,z[;...]]"` walks a LIST: the target is the current waypoint, the
 * leg controller is the unchanged progress/escape machine, and the target advances when the player
 * is within the waypoint's radius (an optional third field, default max(tol, 25)). The LAST
 * waypoint is the only one that can stop the character and fire the arrival attack, so intermediate
 * points are pass-throughs and never trigger an `A`.
 *
 * WHY A TIMEOUT. A waypoint that the terrain will not let him reach would otherwise burn the whole
 * 20-minute run, and the measured reachable set (27av) is a RING of points 100-400 units away: the
 * route is whatever corridor opens, not a straight line. `TLS_NAV_WP_TIMEOUT` (frames per leg,
 * default 9 000, 0 = never) advances the target anyway and says so in the log, so one run still
 * covers the whole route and the next seeding uses what it measured. This is INPUT only: no guest
 * memory is written, and with both variables unset the block is one `getenv`. */
#define TLS_NAV_MAX_WP 16
static int   s_nav_wp_count = 0;      /* 0 = single-target mode, the law of 27be */
static f32   s_nav_wp_x[TLS_NAV_MAX_WP], s_nav_wp_z[TLS_NAV_MAX_WP];
static f32   s_nav_wp_r[TLS_NAV_MAX_WP];   /* 0 = use the default radius */
static int   s_nav_wp_index = 0;      /* the leg being walked */
static int   s_nav_wp_from = 0;       /* frame this leg started (0 = not started) */
static int   s_nav_wp_timeout = 9000;
static int   s_nav_wp_advances = 0;   /* waypoints passed, reached or timed out */
/* THE HEADING LEG's own state (see the block comment above). `s_nav_wp_b[i]` is the approach bearing
 * in degrees, 0 = none; the machine runs only for a leg that has one AND `TLS_NAV_HDG` is armed. */
static f32   s_nav_wp_b[TLS_NAV_MAX_WP];
static int   s_nav_wp_bhas[TLS_NAV_MAX_WP];  /* 1 = this leg carries an approach bearing */
static int   s_nav_hdg_on = -1;       /* -1 unparsed, 0 off (the recorded leg), 1 armed */
static f32   s_nav_hdg_rate = 2.2f;   /* deg/frame, the measured IN-PLACE turn rate (27cm 7(i)) */
static int   s_nav_hdg_dash = 240;    /* frames of straight walk after the turn (~96 units) */
static int   s_nav_hdg_leg = -1;      /* the leg the machine is armed on (-1 = none yet) */
static int   s_nav_hdg_phase = 0;     /* 0 law, 1 turning, 2 dashing */
static int   s_nav_hdg_active = 0;    /* 1 while a phase owns the stick */
static int   s_nav_hdg_left = 0;      /* frames left in the current phase */
static int   s_nav_hdg_budget = 0;    /* the TURN phase's total frame budget */
static int   s_nav_hdg_used = 0;      /* frames the TURN phase has spent */
static f32   s_nav_hdg_tol = 25.0f;   /* deg; variant 2 stops turning inside this */
static f32   s_nav_hdg_fwd = 1.0f;    /* forward component WHILE TURNING (variant 2; 0.4 = tight arc) */
static int   s_nav_hdg_back = 0;      /* frames of BACK-OUT before the turn (0 = off; 27bk's cure) */
static int   s_nav_hdg_turn_max = 180;/* variant 2's budget (a walked turn at ~2 deg/frame) */
static int   s_nav_hdg_dir = -1;      /* lateral sign for the turn (+1 decreases hd, -1 increases) */
static f32   s_nav_hdg_sx = 0.0f, s_nav_hdg_sy = 0.0f;
static f32   s_nav_hdg_eb0 = 0.0f;    /* the bearing error the turn was sized from */
static f32   s_nav_hdg_hd0 = 0.0f;    /* the heading the turn was sized from */
/* VARIANT 4's TURN/MEASURE cycle (`TLS_NAV_HDG=4`): a walked turn cannot judge itself on `hd` while
 * it turns - `hd` is a 24-frame displacement estimate and it steps (27cn 5-6). So the turn runs as
 * BURSTS separated by a 30-frame straight SETTLE, and each measurement either accepts the bearing
 * (|err| <= tol), sizes the next burst from what is left, or FLIPS the lateral because the error
 * GREW. Bounded: 5 measurements, then the dash goes anyway and the log says so. */
static int   s_nav_hdg_iter = 0;      /* measurements taken this leg */
static f32   s_nav_hdg_ebprev = 0.0f; /* the |err| the last burst was sized from */
static float s_nav_hdg_settle_n = 30.0f; /* frames of straight walk before measuring */
static int   s_nav_hdg_turns = 0, s_nav_hdg_dashes = 0;
static f32   s_nav_hdg_bcur = 0.0f;   /* the bearing the armed gesture closes on (leg field or AT) */
/* THE PLACE TRIGGER (`TLS_NAV_HDG_AT="x,z,r,bearing"`, 27cn 15). A leg's 4th field can only arm when
 * that leg BECOMES current, and the pass this primitive wants is inside a leg whose target is
 * elsewhere: the arm crosses `(186.4,-531.3)` at `hd` 142.8 on f16 100, 1.2 units from `t3`'s turn
 * point, while leg 1 still drives to `(160,-545)` - and no radius on that target selects the pass
 * (27cn 10). So the trigger is a DISC: entering it runs the same gesture for a bearing of its own and
 * does NOT touch the waypoint index, so the leg machine keeps its target and the law resumes after the
 * dash. ONE SHOT: the first entry fires, later passes are inert, and an unfired trigger is visible as
 * the absence of its log line. Default OFF, and it requires `TLS_NAV_HDG` (the shape) as well. */
static int   s_nav_hdg_at_on = 0;
static f32   s_nav_hdg_ax = 0.0f, s_nav_hdg_az = 0.0f, s_nav_hdg_ar = 0.0f, s_nav_hdg_ab = 0.0f;
static int   s_nav_hdg_at_fired = 0;
/* THE DASH'S LATERAL (`TLS_NAV_HDG_DASHLAT`, 27cn 15). The straight dash moved 0.7 units where the
 * law's own `lx=-1, sy=1` moved 47 in 201 frames at the same point (27cn 4): at this wall the dash's
 * actuator is LATERAL, not forward. 0 = straight (the recorded shape), -1 / +1 = hold that side. */
static f32   s_nav_hdg_dashlat = 0.0f;
/* THE PULSED DASH (`TLS_NAV_HDG_PULSE` / `_PWAIT`, 27cn 16). A HELD lateral is a curve, not a heading
 * (`at2`, 27cn 15: 17.2 units in 55 frames but hd 142.2 -> -126.9, ~0.5 deg/frame). So the dash can
 * instead PULSE it: `PULSE` frames of lateral, `PWAIT` frames straight, MEASURE `hd`, choose the next
 * burst's side from the error's sign, and flip it when the error GREW. `hd` is valid here because the
 * measurement happens on a straight settle rather than during the turn - which is exactly what
 * TURN/MEASURE could not do at a wall. `PULSE` 0 = off (the held/straight dash above). */
static int   s_nav_hdg_pulse = 0;     /* lateral frames per burst */
static int   s_nav_hdg_pwait = 30;    /* straight frames between bursts */
static int   s_nav_hdg_pn = 0;        /* frame index inside the dash (mod the cycle) */
static int   s_nav_hdg_pmeas = 0;     /* measurements taken this dash */
static int   s_nav_hdg_pw = 0;        /* SILENT windows this dash (see the stale branch) */
static f32   s_nav_hdg_peb = 0.0f;    /* the error the last burst was chosen from */
/* WALK WITHOUT TURNING (`TLS_NAV_HDG_NOTURN`, 27cn 16). Default OFF so every earlier arm stays
 * reproducible; `=1` makes a gesture whose error is ALREADY inside the tolerance skip the turn and
 * dash straight - the case the place trigger creates (it fires while he moves along the bearing) and
 * the one the walked turn's 24-frame floor destroys (at1/at3: 24 frames of turn put him on the anchor
 * and the dash then moves 0.0). */
static int   s_nav_hdg_noturn = 0;
/* THE HEADING LEG AT THE HOLD'S RELEASE (`TLS_NAV_HDG_AT_RELEASE=<deg>`, 2026-11-27, 5z 27cn 38; default
 * OFF like the rest). §27cn 37 measured the release frame to be a STAGING POINT and not a route: the rail
 * puts the passage leg live, the character is 43.3 u out with `d(leg)` aimed at it and 140 hold frames in
 * hand - and the recorded law cannot use it, because its lateral swings the yaw 36 deg while the DISPLACEMENT
 * stays on the channel's axis (hd 53.1 / -126.9) and the passage is 105 deg off it. So instead of handing the
 * stick back to that law, the release ARMS THE HEADING LEG at a bearing of its own: the arm §27cn 28 measured
 * to DELIVER a bearing by walking (63.8 -> 156.2 in 96 frames), aimed here 43.3 u from the passage instead of
 * at the anchor where its dash could not move him. `TLS_NAV_HDG` still selects the shape; with it unset this
 * variable arms the walked turn (2), and the turn is sized from the `hd` the flip has just produced. */
static int   s_nav_hdg_atr = 0;       /* TLS_NAV_HDG_AT_RELEASE: bearing deg; 0 = the plain hand-back */
/* WALK OUT OF THE RELEASE (`TLS_NAV_WALL_FLIP_RELEASE_STRAIGHT=<n>`, 2026-11-27, 5z 27cn 39; default OFF).
 * §27cn 32 measured what forward does at a release ("`sy=1` walks along the character's FACING, which the
 * throw never changed") and wrote off the straight run - but that release's facing pointed at the wall. THIS
 * release is 460 frames into a held lateral that ROTATES him: yaw 1.5 -> 149.5 and the affine heading 164.1
 * at f16 705, against the passage's own bearing 152.7 from that point. So the hold's product may be a
 * ROTATION, and the release should spend it by walking instead of turning: n frames of `sy=1, sx=0`, written
 * on every poll through the SAME mechanism as `TLS_NAV_POSTFREE_STRAIGHT` (the one measured shape for a
 * straight carry), armed at the release rather than at the sweep's free. */
static int   s_nav_flip_str = 0;      /* TLS_NAV_WALL_FLIP_RELEASE_STRAIGHT: frames of straight after the release */
/* THE JAM AND THE SPIRAL SWEEP (2026-11-19, nineteenth session, dossier 5z 27bk). `p8_drive9`
 * spends 7 000 of its 40 000 driven frames at EXACTLY (136.2, -564.5) - the position is identical
 * for 240, 480, 840 and 1 200-frame stretches while the pad is written and the mode machine cycles
 * 0/1/2 - and it does the same at (189.9,-528.6), (171.1,-482.9) and (65.5,-555.1). drive6's
 * 22 000-frame "freeze" at (249.2,-633.9) is the same thing at its worst. So the failure is not
 * that the law picks the wrong side: it is that at these points the stick produces NO displacement,
 * the escape backs out along the same line, and the controller re-enters the identical state.
 *
 * A jam is therefore detected directly - no displacement (> 0.5 units) over 180 frames - and
 * answered with a SPIRAL: hold forward and turn one way for 45 frames, run straight for 75, repeat.
 * That sweeps the character through every heading while he keeps moving, which is a search the
 * bang-bang lateral decision cannot express (it can only revisit two headings). The sweep exits the
 * moment displacement returns (> 8 units over 60 frames) or after 1 200 frames, when the ordinary
 * law gets the leg back; after eight cycles the turn direction reverses so both spirals are tried.
 * Input only, like the rest of TLS_NAV. */
static f32   s_nav_jam_x = 0.0f, s_nav_jam_z = 0.0f;
static int   s_nav_jam_frame = -1000;
static int   s_nav_sweep_on = 0, s_nav_sweep_frames = 0, s_nav_sweep_dir = 1, s_nav_sweep_cycles = 0;
static f32   s_nav_sweep_ref_x = 0.0f, s_nav_sweep_ref_z = 0.0f;
static int   s_nav_sweep_ref_frame = 0;
static int   s_nav_jams = 0, s_nav_sweeps = 0;
/* TUNING, WITHOUT A REBUILD (2026-11-19, 5z 27bk). A navigation run is 25-30 minutes and a rebuild
 * plus a gate is another two, so the three numbers that decide the spiral's shape are env-tunable and
 * read once: `TLS_NAV_SWEEP=0` disables the sweep entirely (the CONTROL arm for a route run - a
 * hypothesis about a jam is worth an A/B on the same rail), `TLS_NAV_JAM_FRAMES` (default 180) is the
 * no-displacement window that declares a jam - the measured stalls are 240-1 200 frames, so 180 is
 * below every one of them - and `TLS_NAV_SWEEP_TURN` / `TLS_NAV_SWEEP_STRAIGHT` (defaults 45 / 75,
 * i.e. a 120-frame cycle) are the frame counts. At the measured ~1 deg/frame of held lateral stick a
 * 45-frame turn is ~45 degrees, so one cycle aims 45 degrees off the previous one. */
static int   s_nav_sweep_enable = 1, s_nav_jam_frames = 180;
static int   s_nav_sweep_turn = 45, s_nav_sweep_straight = 75;
/* THE BACKWARD PHASE (2026-11-20, from `p8_drive10`'s own two give-ups). The spiral as first built
 * only ever pushed FORWARD: `sweep FREED him` worked at (119.9,-326.6) - 26.4 units in 60 frames,
 * after 180 - but at (136.2,-564.5) it GAVE UP twice (1 200 frames each, both turn directions, zero
 * displacement), because at a cul-de-sac every heading the character can turn INTO is still a wall
 * and he can never step back. A cycle therefore ends with `s_nav_sweep_back` frames of sy = -1
 * (backing away) when that is non-zero, so the search includes "out of here" and not only "further
 * in". MEASURED (`p8_drive11`, same rail, 55 000 frames): with back 60 the sweep escaped **13 of 13** jams - including three at `(136.2,-564.5)`, where the forward-only spiral had GAVE UP four times - so 60 is now the DEFAULT and `TLS_NAV_SWEEP_BACK=0` is the v1 A/B arm. */
static int   s_nav_sweep_back = 60;   /* the validated default: 13/13 escapes in p8_drive11 */
/* THE CAMERA-RELATIVE LAW (2026-11-20, the next lever after 27bm). Every failure since 27bc is a
 * steering law that curves the character: the left stick both TURNS him and moves him, so a
 * bang-bang lateral input has a turning radius and cannot hold a 25-unit neck across a 60-unit leg.
 * The RIGHT stick is the camera and nothing else (`p8_ctl1`: RRIGHT turned the view -57.7 degrees
 * while the player moved 0.0 units in 200 frames), and the field's own tutorial says "Press ZL to
 * reset the camera to a position behind the player character" - i.e. the game itself expects the
 * player to point the camera and then walk. So `TLS_NAV_CAMERA=1` steers by ROTATING THE CAMERA to
 * the target's bearing and holding LUP with NO lateral input at all: if the left stick is
 * camera-relative (the open question 27bb.5) this holds a heading exactly, and if it is
 * character-relative the run shows that too, because the character's displacement heading is logged
 * beside the camera's every 60 frames. */
static int   s_nav_camera = -1;      /* -1 unparsed, 0 off, 1 camera-relative */
static int   s_nav_cam_sign = 1, s_nav_cam_learned = 0, s_nav_cam_frames = 0;
static f32   s_nav_cam_err0 = 0.0f;
/* ---------------------------------------------------------------------------
 * THE CORRIDOR LAW (2026-11-20, twentieth session, dossier 5z 27bp) - the first law that can HOLD a
 * heading: it COMMITS to a turn instead of re-deciding the lateral every 20 frames.
 *
 * WHY. The left stick is CHARACTER-RELATIVE (27bn), so a held lateral input TURNS him while he runs
 * (~1 deg/frame at a ~30-unit radius), and a bang-bang lateral decision re-aimed every 20 frames
 * therefore cannot hold a line across the 60-150 units between two rail points: `p8_drive11` walked
 * 13 450 units of path to move 327.7 net (2 % net) while escaping all 13 jams.
 *
 * THE LAW. Three phases, one decision per phase:
 *   TURN    hold the lateral at the learned polarity for ceil(|err| / rate) frames with NO forward
 *           input (a rotation, not an arc). Two independent stop rules: the frame budget, and the
 *           MEASURED heading delta (`hd` moved far enough) - so a rate prior that is too slow stops
 *           early and a rate that is too fast is cut by the measurement.
 *   SETTLE  26 frames of LUP with no lateral, because `hd` is a 24-frame displacement estimate and
 *           its lag would otherwise be read as a fresh error and start a second turn.
 *   STRAIGHT LUP, no lateral, until |err| stays past the deadband for 4 frames.
 * `rate` starts at TLS_NAV_RATE (default 0.9 deg/frame - the measured 0.91 of 27aw) and is
 * re-calibrated from every completed turn (hd at the turn's start vs hd after the settle), so a host
 * that turns him faster or slower still lands its turns. A turn that moved the heading the WRONG way
 * flips the learned stick polarity and re-runs itself; two consecutive turns that move the heading
 * less than 1 degree disable the law for the rest of the run, loudly, because that is the one failure
 * mode that would burn a 20-minute walk.
 *
 * THE SIGNAL IS `hd`, AND THE OBVIOUS ALTERNATIVE WAS MEASURED AND REJECTED. Quest 2624's manager
 * also carries a 3x4 affine at +0xB8 with a clean Y rotation in it (row 0 = (cos,0,sin), row 1 =
 * (0,1,0), row 2 = (-sin,0,cos), translation at +0xC4/+0xD4/+0xE4), and its heading atan2(-sin,cos)
 * LOOKS like a per-frame facing - it responds to the stick smoothly at 0.4-1.3 deg/frame. It is not
 * the character's heading: over `p8_drive12`'s 29 samples with >= 8 units of displacement per 60
 * frames it sits **73.5 deg** from the measured displacement (median 76.2, only 5 of 29 within 30),
 * against `hd`'s **7.8** (median 3.4, 27 of 29 within 30). The four row candidates are all worse
 * (fc+90 106.3, fc+180 106.5, fc-90 73.7), so it is not a row-convention error either: the manager's
 * rotation is the marker/bone transform 27an found, not the walker's heading. The read stays in the
 * code as the INSTRUMENT that measured that (a 4-way row vote that never locks is the tell), and
 * `fc`/`fv` are logged, but the law closes on `hd`.
 *
 * WHAT IT DOES NOT CHANGE: the jam sweep still overrides everything (13/13 escapes, 27bm), the
 * back-out and the alternating escape are the leg law's, the waypoint machine and the arrival attack
 * are untouched. Input only, so a run made with it is ordinary input evidence; inert with TLS_NAV
 * unset, and `TLS_NAV_CORRIDOR=0` restores the 27be/27bg law exactly.
 * ------------------------------------------------------------------------- */
static int   s_nav_corridor = -1;        /* -1 unparsed, 0 the old law, 1 the corridor law */
static f32   s_nav_rate = 2.2f;          /* deg/frame of held lateral while TURNING (sy=0) - measured */
static int   s_nav_rate_n = 0;           /* completed turns that fed the calibration */
static f32   s_nav_cor_db = 10.0f;       /* the deadband, in degrees of heading error */
static f32   s_nav_face = 0.0f;          /* the manager affine's heading (instrument only) */
static int   s_nav_face_ok = 0;          /* the matrix passed its shape test */
static int   s_nav_face_votes[4] = {0, 0, 0, 0};
static int   s_nav_face_vtotal = 0;
static int   s_nav_face_seen = 0;        /* first-read line printed */
static f32   s_nav_slow_x = 0.0f, s_nav_slow_z = 0.0f;
static f32   s_nav_slow_face = 0.0f;     /* the matrix heading when the sample window opened */
static int   s_nav_slow_frame = -1000;
static int   s_nav_cor_turn = 0;         /* frames left in the turn */
static int   s_nav_cor_frames = 0;       /* frames the turn was GIVEN (calibration denominator) */
static int   s_nav_cor_used = 0;         /* frames the turn actually held the lateral */
static int   s_nav_cor_dir = 0;          /* +1 = the heading must increase */
/* POLARITY PRIOR (5z 27bp): sx = -1 for a heading that must INCREASE. That is the polarity 27be's
 * learner converged on in every driven run (its `err > 0 -> sx = -sign` with sign = +1), so it is the
 * prior here; the turn's own error-space test flips it if a run measures otherwise. */
static int   s_nav_cor_sign = -1;        /* +1: sx > 0 increases the heading */
static f32   s_nav_cor_px0 = 0.0f, s_nav_cor_pz0 = 0.0f;   /* the position at the turn's start */
static int   s_nav_cor_hold = 0;         /* consecutive straight frames with |err| > deadband */
static f32   s_nav_cor_hd0 = 0.0f;       /* the heading at the turn's start */
static f32   s_nav_cor_err0 = 0.0f;
static int   s_nav_cor_turns = 0, s_nav_cor_flips = 0, s_nav_cor_bad = 0, s_nav_cor_dead = 0;
static int   s_nav_cor_ext = 0;         /* settle extensions while hd is stale (bounded at 2) */
static int   s_nav_heading_frame = -1000;   /* the frame hd was last updated (freshness) */
/* THE PROGRESS GUARD (5z 27bq). The bearing law cannot tell "on course" from "walking into a wall":
 * `p8_drive18` f15 600-16 800 walks at 0.05 u/frame for 1 200 frames with |err| under 10, because a
 * wall stops the translation and never changes the bearing. The guard watches the distance to the
 * CURRENT waypoint over 150-frame windows and, when it has not fallen by 10 units, backs the
 * character away for 45 frames (27bb's measured escape) before the law resumes. */
static f32   s_nav_cor_dref = 0.0f;      /* distance to the target at the last progress check */
static int   s_nav_cor_dframe = -1000;   /* frame of that check */
static int   s_nav_cor_block = 0;        /* frames left of the back-out */
static int   s_nav_cor_pend = 0;         /* a turn result is waiting for a fresh hd */
static int   s_nav_cor_pendf = 0;        /* the frame the wait started */
/* THE ESCAPE SKIRT (5z 27bq). A jam sweep frees the character and the BEARING then points straight
 * back into the pocket it was just taken out of - `p8_drive22` ends in `(136.2,-564.5)` with 106
 * jam/sweep lines, each escape followed by a walk back in. So for 240 frames after a `sweep FREED
 * him` the law steers 70 deg OFF the bearing, alternating side, and only then resumes: the corridor
 * is committed to, not pointed at, which is the same lesson at the route level. */
static int   s_nav_cor_skirt = 0;        /* frames left of the post-escape skirt */
static int   s_nav_cor_skirt_dir = 1;    /* which side to skirt on (alternates) */
static f32   s_nav_cor_skirt_deg = 70.0f;
/* THE BAD-POINT MEMORY (2026-11-21, twenty-second session, 5z 27bt). The pocket is a PLACE, and the
 * last two sessions' measurements say the same thing twice: the sweep takes him out of it and the
 * bearing points straight back in (`p8_drive24`: 33 visits to `(136.2,-564.5)`), and the cycle
 * breaker's waypoint ADVANCE re-aims the bearing from INSIDE the jam without moving him (arm 2 of
 * `nav_cyc2c`: two advances, then two legs timing out at the same `(-8.3,-526.4)`, 20 200 frames
 * motionless). A bearing cannot express "do not walk through there again", so the law gets a memory:
 * every CYCLE the ring detects records the place (8 slots, a 20 000-frame horizon), and the heading
 * the corridor law closes on becomes the bearing to the target PLUS A REPULSION from any remembered
 * place within 40 units - a potential field on the same `want` the law already adds its skirt to, so
 * it steers AROUND the pocket instead of at it. Off by default (`TLS_NAV_AVOID=1` arms it): the A/B
 * is one env var on one binary, and with it unset the law is 27bp's exactly. */
#define TLS_NAV_BAD_MAX 8
static f32   s_nav_bad_x[TLS_NAV_BAD_MAX], s_nav_bad_z[TLS_NAV_BAD_MAX];
static int   s_nav_bad_f[TLS_NAV_BAD_MAX];
static int   s_nav_bad_n = 0, s_nav_bad_i = 0;
static int   s_nav_avoid = 0;            /* TLS_NAV_AVOID: 0 off (the A/B arm), 1 on */
static f32   s_nav_avoid_r = 40.0f;      /* the repulsion's radius, units */
static f32   s_nav_avoid_k = 1.5f;       /* its weight at the centre */
static f32   s_nav_avoid_last = 0.0f;    /* the offset last logged, for the transition log */
static int   s_nav_avoid_logf = -10000;
/* THE WALL HOLD (2026-11-25, 5z 27cn 28). The per-frame trace (§27cn 27) measured why the wall at
 * (171.1,-482.9) never becomes a jam: the law's held lateral turns the character IN PLACE at ~0.6
 * deg/frame, and at yaw ~81-82 the forward push becomes TANGENTIAL and the game walks him off the wall
 * in 87-132 frames - short of the 180-frame JAM window. This arm zeroes the lateral while he is inside
 * 4 units of that coordinate, so the yaw stops approaching the tangent and the freeze can outlast a
 * window; the ordinary law owns the stick again the moment he leaves the radius. It never touches a
 * sweep (the sweep is the recorded pin-holder) and never overrides the heading leg. OFF by default, so
 * with the variable unset the law is the recorded one. */
static int   s_nav_wall_hold = 0;        /* TLS_NAV_WALL_HOLD: 0 off, 1 = zero the lateral at the wall */
/* THE POST-ESCAPE RETARGET (2026-11-26, 5z 27cn 29; opt-in `TLS_NAV_POSTFREE=<n>`, default OFF). The
 * wall hold proved the wall is jam-able on demand, and then proved the escape is a LOOP: three
 * JAM/FREED cycles at (171.1,-482.9), each throw ~45 u south-west, each followed by the law walking him
 * back to the same coordinate. The one run that took the SE passage after the same 46.7 u throw (leg9e)
 * had its LEG on the passage point (186,-585) at the moment it was thrown, while this arm's leg was
 * still (160,-545) - behind the barrier. So this arm re-aims the LAW, for n frames only, at the passage
 * point after an escape whose jam was AT the wall. It writes no memory and moves no character: it only
 * changes which way the same law steers while the window is open, and the leg's own target is kept, so
 * the rail resumes by itself when the window closes. 0 is the recorded law and the control arm. */
static int   s_nav_postfree = 0;         /* TLS_NAV_POSTFREE: frames to retarget after a WALL escape */
static int   s_nav_postfree_adv = 0;     /* TLS_NAV_POSTFREE_ADV: 1 = ADVANCE the rail to the passage leg */
static f32   s_nav_pf_x = 186.0f, s_nav_pf_z = -585.0f;   /* TLS_NAV_POSTFREE_TO (default: rail leg 4) */
static int   s_nav_pf_left = 0;          /* frames of retarget left in the open window */
static int   s_nav_pf_n = 0;             /* wall escapes the arm has fired on */
static f32   s_nav_pf_min_d = 1.0e9f;    /* closest approach to the passage point this window */
/* THE WALL FLIP (2026-11-26, 5z 27cn 30; opt-in `TLS_NAV_WALL_FLIP=1`, default OFF). 5z 27cn 29 measured
 * why neither the leg nor the target can change a post-escape path: `s_nav_sign` is a persistent bit, the
 * progress arm re-applies it every frame, and it is re-decided only on an ABSOLUTE 60-frame boundary - where
 * the FREED block's `dprev = 0` skips the flip test, so the throw commits the SAME side that walked him into
 * the wall for another 60 frames. This arm moves the lever from the target to the commitment: at a WALL
 * escape the sign is negated and the lateral set to it at once, so the 60 frames after the throw are walked
 * on the other side. The `dprev = 0` the FREED block already writes then holds it for one window (the
 * boundary cannot flip it back), and the following window judges it on distance like any other. */
static int   s_nav_wall_flip = 0;        /* TLS_NAV_WALL_FLIP: 0 off, 1 one shot, 2 every free, 3 one shot + HOLD */
static int   s_nav_wall_flips = 0;       /* WALL escapes the flip has fired on */
/* THE HELD SIDE (2026-11-26, 5z 27cn 34; `TLS_NAV_WALL_FLIP=3`, default OFF like the rest). §27cn 33 left
 * the one fact both open-loop policies share: the flip is a FIRST-WINDOW lever and the SECOND window decides,
 * because the law's ABSOLUTE 60-frame boundary is free to negate the bit again (`=2`) or to run the recorded
 * side (`=1`). Grade 3 therefore flips ONCE and then HOLDS the stick on the flipped side for n frames
 * (`TLS_NAV_WALL_FLIP_HOLD`, default 600 = ten windows), so no re-decision can undo it. The side is the bit's
 * value AT the flip, not `s_nav_sign` live, because the law is allowed to negate the latter during the hold;
 * and the lateral is written on EVERY poll (`first` gates the COUNT only), because the pad is written ~2.15
 * times per guest frame and a `first`-gated override is undone by the next poll (5z 27bc). */
static int   s_nav_flip_hold = 600;      /* TLS_NAV_WALL_FLIP_HOLD: frames to hold the flipped side */
static int   s_nav_flip_left = 0;        /* frames of the hold left */
static int   s_nav_flip_side = 0;        /* the side the hold is on (+1 / -1) */
static int   s_nav_flip_next = 0;        /* next frame at which to log the hold's progress */
/* THE HOLD'S RELEASE (2026-11-26, 5z 27cn 35-37; `TLS_NAV_WALL_FLIP_RELEASE=<deg>`, default OFF).
 * §27cn 34's own pair says where the arm fails and it is not at the wall: 460 frames into the hold the rail
 * advances leg 4/9 onto the PASSAGE `(186,-585)` (f16 705), `err` re-opens from +9.9 to **-80.4**, and the
 * hold keeps writing the side it chose for the OLD bearing **-1** - the away side for this one - so the next
 * 400 frames walk him to the pocket `(136.2,-564.5)`. Releasing the hold alone would change nothing, and that
 * is the part worth stating: `s_nav_sign` is the err->lateral POLARITY, the flip negated it at the escape, and
 * the law's lateral for `err<0` is `+s_nav_sign`, i.e. still `-1`. So this arm is release AND restore: end the
 * hold on the first frame `|err|` re-opens past the threshold AFTER A DWELL (30 consecutive frames inside the
 * deadband, latched - a crossing is not a dwell, §27cn 36), put back the polarity the flip overwrote, and
 * hand the stick to the RECORDED law. The dwell latch is load-bearing: the measured dwell ends with a GRADUAL
 * re-open (11.9 -> 12.2 -> 30.6 -> -80.4 over 300 frames), so a counter that resets on leaving the deadband
 * is always 0 at the frame the threshold is passed (§27cn 37). */
static int   s_nav_flip_release = 0;     /* TLS_NAV_WALL_FLIP_RELEASE: deg; 0 = run the full hold */
static int   s_nav_flip_closed = 0;      /* consecutive frames |err| has been inside the deadband */
static int   s_nav_flip_dwelt = 0;       /* the bearing has DWELT inside the deadband (latched) */
static int   s_nav_sign_pre_flip = 0;    /* the polarity the flip overwrote (restored at the release) */
/* IGNORE THE WALL (5z 27cn 30, second shape): n frames of STRAIGHT stick after a WALL escape, so the
 * throw is walked out instead of being curved back in. Overrides the law's lateral and nothing else. */
static int   s_nav_pf_straight = 0;      /* TLS_NAV_POSTFREE_STRAIGHT: frames of straight run after a WALL escape */
static int   s_nav_pf_str_left = 0;      /* frames of the straight run left */
static int   s_nav_pf_str_armed = 0;     /* the count the run was armed with (the log printed 0 for 150) */

/* THE CYCLE BREAKER (5z 27br). `p8_drive24` - the same rail with 52 000 frames instead of 40 000 -
 * visits `(136.2,-564.5)` THIRTY-THREE times, `(83,-497)` thirty times and `(17,-471)` eleven times,
 * 14 207 units of path for 535.8 net: the law ORBITS, it is not short of time. So the positions are
 * sampled into an 8-slot ring every 300 frames, and a position within 25 units of one older than
 * 1 500 frames is a CYCLE: the first one arms a long 110-deg skirt, and a second one on the same leg
 * ADVANCES the waypoint (the point is not reachable from here this way). */
#define TLS_NAV_CYC_MAX 8
static f32   s_nav_cyc_x[TLS_NAV_CYC_MAX], s_nav_cyc_z[TLS_NAV_CYC_MAX];
static int   s_nav_cyc_f[TLS_NAV_CYC_MAX];
static int   s_nav_cyc_n = 0, s_nav_cyc_i = 0;
static int   s_nav_cyc_report = -10000;
static int   s_nav_cyc_count = 0;
static int   s_nav_wp_force = 0;         /* the cycle breaker asks the waypoint machine to advance */
/* `TLS_NAV_CYCLE=0` disables the cycle breaker AND the escape skirt, so the next session can A/B it on
 * ONE binary - which is the only valid comparison: `p8_drive25` (v7) differs from `p8_drive22` at
 * f14 000 already (position -36.6,-40.6 against -35.9,-40.2 and facing 122.5 against 153.6), because
 * a build's code layout moves the wall-clock boot and the field's intro lands elsewhere. Cross-build
 * walk comparisons are not evidence; same-binary A/Bs are (`p8_drive22` vs `p8_drive23` matched
 * exactly to f30 275). */
/* `TLS_NAV_CYCLE`: 0 = off (no cycle breaker, no skirt), 1 = SKIRT ONLY (the default - the bounded,
 * measured arm), 2 = skirt + WAYPOINT ADVANCE. The advance is opt-in because `p8_drive25` (the only
 * run with it) consumed SIX legs in 16 000 frames, each `CYCLE 2` advancing the target, and the run
 * collapsed to 155.9 units net. That run is also the worked example of the cross-build trap: it
 * differs from `p8_drive22` at f14 000 already, so it is not a clean A/B - the advance must be A/B'd
 * on ONE binary (=1 against =2) before it can be a default. */
static int   s_nav_cycle = -1;           /* -1 unparsed, 0 off, 1 skirt only, 2 skirt + advance */
static f32   s_nav_face_err = 0.0f;      /* matrix heading minus bearing, for the log only */
static int   s_nav_sweep_cfg = -1;   /* -1 unparsed, 0 parsed */
/* Buttons the autopilot asks for, set at the END of one frame and ORed in at the START of the
 * next: the trigger computation runs before the stick block, and an A press has to be an EDGE for
 * the engine's action evaluator to see it. One guest frame of latency is irrelevant here. */
static u32   s_nav_btn_core = 0;
static u32   s_nav_btn_cl = 0;

static f32 nav_f32(CPUState* ctx, u32 addr) {
    u32 raw = mem_read32(ctx, addr);
    f32 v;
    memcpy(&v, &raw, 4);
    return v;
}

static f32 nav_wrap_deg(f32 a) {
    while (a > 180.0f) a -= 360.0f;
    while (a <= -180.0f) a += 360.0f;
    return a;
}

/* THE CHARACTER'S OWN FACING (2026-11-20, 5z 27bo), from quest 2624's 3x4 affine at +0xB8 - see
 * the block at the corridor statics for the layout and the measurement that established it.
 * Returns 0 when the matrix is not a unit Y rotation, so a recycled or half-built object can never
 * steer the character. */
static int nav_facing(CPUState* ctx, u32 mgr, f32* out) {
    f32 c  = nav_f32(ctx, mgr + 0xB8);   /* row 0 .x = cos */
    f32 s  = nav_f32(ctx, mgr + 0xC0);   /* row 0 .z = sin */
    f32 y  = nav_f32(ctx, mgr + 0xCC);   /* row 1 .y must be 1 */
    f32 cz = nav_f32(ctx, mgr + 0xE0);   /* row 2 .z must equal row 0 .x */
    f32 sx = nav_f32(ctx, mgr + 0xD8);   /* row 2 .x must equal -row 0 .z */
    f32 n = c * c + s * s;
    if (!(n > 0.9f && n < 1.1f)) return 0;
    if (!(y > 0.9f && y < 1.1f)) return 0;
    if (fabsf(cz - c) > 0.08f || fabsf(sx + s) > 0.08f) return 0;
    *out = atan2f(-s, c) * 57.2957795f;
    return 1;
}

/* Parse `TLS_NAV_WAYPOINTS` - "x,z[;x,z[;x,z,r[,bearing] ...]]" - into the leg list. Semicolon
 * separates waypoints, a comma separates x from z, an optional third field is that waypoint's
 * arrival radius (0 / absent = max(tol, 25)) and an optional FOURTH field is its approach bearing in
 * degrees (absent = the recorded leg; see THE HEADING LEG above). Junk stops the parse at the last
 * good entry and is REPORTED: a silently truncated route is the class of defect that produced two
 * sessions of wrong readings (the 32-entry input-script cap, 5z 27r), so an unparsable tail is loud. */
static f32 nav_wp_radius(int i) {
    if (i < 0 || i >= s_nav_wp_count) return s_nav_tol;
    if (s_nav_wp_r[i] > 0.0f) return s_nav_wp_r[i];
    return (s_nav_tol > 25.0f) ? s_nav_tol : 25.0f;
}

static void tls_nav_parse_waypoints(void) {
    s_nav_wp_count = 0;
    const char* e = getenv("TLS_NAV_WAYPOINTS");
    if (!e || !*e) return;
    const char* p = e;
    int stopped = 0;
    while (*p && s_nav_wp_count < TLS_NAV_MAX_WP) {
        char* end = NULL;
        f32 x = strtof(p, &end);
        if (end == p) { stopped = 1; break; }
        p = end;
        if (*p != ',') { stopped = 1; break; }
        f32 z = strtof(p + 1, &end);
        if (end == p + 1) { stopped = 1; break; }
        p = end;
        f32 r = 0.0f;
        if (*p == ',') {
            f32 v = strtof(p + 1, &end);
            if (end == p + 1) { stopped = 1; break; }   /* "x,z," with no number is a typo */
            r = v;
            p = end;
        }
        /* THE APPROACH BEARING (4th field, THE HEADING LEG above). A separate presence flag, not a
         * sentinel: 0 deg is a legal bearing (due north) and `0` must not mean "absent". */
        f32 b = 0.0f;
        int bhas = 0;
        if (*p == ',') {
            f32 v = strtof(p + 1, &end);
            if (end == p + 1) { stopped = 1; break; }   /* "x,z,r," with no number is a typo */
            b = v;
            bhas = 1;
            p = end;
        }
        s_nav_wp_x[s_nav_wp_count] = x;
        s_nav_wp_z[s_nav_wp_count] = z;
        s_nav_wp_r[s_nav_wp_count] = r;
        s_nav_wp_b[s_nav_wp_count] = b;
        s_nav_wp_bhas[s_nav_wp_count] = bhas;
        s_nav_wp_count++;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0') break;
        if (*p == ';') { p++; continue; }
        stopped = 1;
        break;
    }
    if (s_nav_wp_count >= TLS_NAV_MAX_WP && *p && *p != ';')
        stopped = 1;
    printf("[Nav] waypoints: %d leg(s)", s_nav_wp_count);
    for (int i = 0; i < s_nav_wp_count; i++) {
        printf(" %d:(%.1f,%.1f) r%.0f", i, s_nav_wp_x[i], s_nav_wp_z[i], nav_wp_radius(i));
        if (s_nav_wp_bhas[i]) printf(" b%.0f", s_nav_wp_b[i]);
    }
    printf(" timeout %d frame(s)%s\n", s_nav_wp_timeout,
           stopped ? " - STOPPED at an unparsable entry, the list above is what will be driven" : "");
    fflush(stdout);
}

static void tls_nav_parse(void) {
    s_nav_state = 0;
    const char* e = getenv("TLS_NAV");
    if (!e || !*e) return;
    f32 x = 0.0f, z = 0.0f, tol = 40.0f;
    int from = 14000, mode = 0;
    int n = sscanf(e, "%f,%f,%d,%f,%d", &x, &z, &from, &tol, &mode);
    if (n < 2) {
        printf("[Nav] bad TLS_NAV '%s' - want \"x,z[,from[,tol[,mode]]]\"\n", e);
        fflush(stdout);
        return;
    }
    s_nav_tx = x; s_nav_tz = z; s_nav_from = from; s_nav_tol = tol;
    s_nav_observe = (mode == 1);
    s_nav_state = 1;
    printf("[Nav] armed target=(%.1f,%.1f) from frame %d tol %.0f - %s\n", x, z, from, tol,
           s_nav_observe ? "OBSERVE ONLY (logs the trajectory, writes no stick)"
                         : "left-stick curvature controller, sign learned");
    fflush(stdout);
    {
        const char* to = getenv("TLS_NAV_WP_TIMEOUT");
        if (to && *to) {
            int v = atoi(to);
            if (v >= 0) s_nav_wp_timeout = v;
        }
        /* The jam sweep's three numbers (5z 27bk), read once, printed with the route so a run's log
         * says which search it was. */
        if (s_nav_sweep_cfg < 0) {
            s_nav_sweep_cfg = 0;
            const char* e2;
            if ((e2 = getenv("TLS_NAV_SWEEP")) && *e2) s_nav_sweep_enable = atoi(e2) != 0;
            if ((e2 = getenv("TLS_NAV_JAM_FRAMES")) && *e2 && atoi(e2) >= 60) s_nav_jam_frames = atoi(e2);
            if ((e2 = getenv("TLS_NAV_SWEEP_TURN")) && *e2 && atoi(e2) >= 0) s_nav_sweep_turn = atoi(e2);
            if ((e2 = getenv("TLS_NAV_SWEEP_STRAIGHT")) && *e2 && atoi(e2) >= 0) s_nav_sweep_straight = atoi(e2);
            if ((e2 = getenv("TLS_NAV_SWEEP_BACK")) && *e2 && atoi(e2) >= 0) s_nav_sweep_back = atoi(e2);
            if ((e2 = getenv("TLS_NAV_CAMERA")) && *e2) s_nav_camera = atoi(e2) != 0;
            /* 2026-11-21: this line used to read `s_nav_cycle = atoi(e2) != 0`, which COLLAPSED
             * `=2` to 1 - so the advance branch (`s_nav_cycle >= 2`) was unreachable, and an
             * `-ArmEnv 'TLS_NAV_CYCLE=2'` run would have been the same arm as the default with a
             * log line that said "skirt only". An arm that cannot be selected makes the A/B it
             * exists for measure nothing, so the value is kept, clamped, and reported. */
            if ((e2 = getenv("TLS_NAV_CYCLE")) && *e2) {
                int v = atoi(e2);
                s_nav_cycle = (v <= 0) ? 0 : (v >= 2 ? 2 : 1);
            }
            /* The bad-point memory (5z 27bt): off by default, so the law is 27bp's when unset. */
            if ((e2 = getenv("TLS_NAV_AVOID")) && *e2) s_nav_avoid = atoi(e2) != 0;
            /* THE WALL HOLD (5z 27cn 28): off by default; the recorded law is unchanged when unset. */
            if ((e2 = getenv("TLS_NAV_WALL_HOLD")) && *e2) s_nav_wall_hold = atoi(e2) != 0;
            /* THE POST-ESCAPE RETARGET (5z 27cn 29): off by default, so the run that reproduces
             * nav_wallhold needs no variable at all. The value is kept (not collapsed to a boolean)
             * because the window length IS the arm, and it is reported with the route so a log says
             * which window it carried. */
            s_nav_postfree = 0;
            if ((e2 = getenv("TLS_NAV_POSTFREE")) && *e2) {
                int v = atoi(e2);
                s_nav_postfree = (v <= 0) ? 0 : (v >= 6000 ? 6000 : v);
            }
            /* The two shapes are separate variables so the A/B is one flag each: the WINDOW re-aims the
             * law at the passage point for n frames, the ADVANCE moves the rail itself onto the passage
             * leg (which is the state leg9e was in when its identical throw reached the corridor). */
            s_nav_postfree_adv = 0;
            if ((e2 = getenv("TLS_NAV_POSTFREE_ADV")) && *e2) s_nav_postfree_adv = atoi(e2) != 0;
            if (s_nav_postfree > 0 || s_nav_postfree_adv) {
                if ((e2 = getenv("TLS_NAV_POSTFREE_TO")) && *e2) {
                    f32 ax2 = 0.0f, az2 = 0.0f;
                    if (sscanf(e2, "%f,%f", &ax2, &az2) == 2) {
                        s_nav_pf_x = ax2; s_nav_pf_z = az2;
                    } else {
                        printf("[Nav] post-escape: TLS_NAV_POSTFREE_TO unreadable ('%s') - using "
                               "(%.1f,%.1f)\n", e2, s_nav_pf_x, s_nav_pf_z);
                    }
                }
                printf("[Nav] post-escape: after a WALL escape, aim at (%.1f,%.1f) - %s\n",
                       s_nav_pf_x, s_nav_pf_z,
                       s_nav_postfree_adv ? "ADVANCE the rail onto that leg"
                                          : "WINDOW only, the leg's target is kept");
                if (s_nav_postfree > 0)
                    printf("[Nav] post-escape window: %d frame(s) (TLS_NAV_POSTFREE)\n", s_nav_postfree);
                fflush(stdout);
            }
            /* THE WALL FLIP (5z 27cn 30): off by default - the recorded law is unchanged when unset -
             * and reported with the route so a log says which arm it carried. */
            s_nav_wall_flip = 0;
            if ((e2 = getenv("TLS_NAV_WALL_FLIP")) && *e2) {
                int v = atoi(e2);
                s_nav_wall_flip = (v <= 0) ? 0 : (v >= 3 ? 3 : (v >= 2 ? 2 : 1));
            }
            s_nav_flip_hold = 600;
            if ((e2 = getenv("TLS_NAV_WALL_FLIP_HOLD")) && *e2) {
                int v = atoi(e2);
                s_nav_flip_hold = (v <= 0) ? 0 : (v >= 6000 ? 6000 : v);
            }
            s_nav_flip_release = 0;
            if ((e2 = getenv("TLS_NAV_WALL_FLIP_RELEASE")) && *e2) {
                int v = atoi(e2);
                s_nav_flip_release = (v <= 0) ? 0 : (v >= 180 ? 180 : v);
            }
            s_nav_flip_str = 0;
            if ((e2 = getenv("TLS_NAV_WALL_FLIP_RELEASE_STRAIGHT")) && *e2) {
                int v = atoi(e2);
                s_nav_flip_str = (v <= 0) ? 0 : (v >= 3000 ? 3000 : v);
            }
            if (s_nav_flip_str > 0 && s_nav_flip_release > 0)
                printf("[Nav] wall flip hold RELEASE: and then STRAIGHT for %d frame(s) - the hold's "
                       "rotation is spent by walking, not by turning (TLS_NAV_WALL_FLIP_RELEASE_STRAIGHT)\n",
                       s_nav_flip_str);
            if (s_nav_wall_flip) {
                printf("[Nav] wall flip: at a WALL escape the latched side is NEGATED and held for one "
                       "60-frame window - %s (TLS_NAV_WALL_FLIP=%d)\n",
                       s_nav_wall_flip >= 3 ? "ONE SHOT + HOLD (first escape, then the side is held)"
                        : (s_nav_wall_flip >= 2 ? "EVERY free" : "ONE SHOT (first escape only)"),
                       s_nav_wall_flip);
                if (s_nav_wall_flip >= 3)
                    printf("[Nav] wall flip hold: the flipped side is written on every poll for %d "
                           "frame(s), so the 60-frame re-decision cannot undo it (TLS_NAV_WALL_FLIP_HOLD)\n",
                           s_nav_flip_hold);
                if (s_nav_wall_flip >= 3 && s_nav_flip_hold > 0 && s_nav_flip_release > 0)
                    printf("[Nav] wall flip hold RELEASE: the hold also ends on the first frame |err| "
                           "re-opens past %d deg after a 30-frame DWELL inside the deadband, and the "
                           "polarity the flip overwrote is restored (TLS_NAV_WALL_FLIP_RELEASE) - the "
                           "recorded law resumes\n", s_nav_flip_release);
                fflush(stdout);
            }
            s_nav_pf_straight = 0;
            if ((e2 = getenv("TLS_NAV_POSTFREE_STRAIGHT")) && *e2) {
                int v = atoi(e2);
                s_nav_pf_straight = (v <= 0) ? 0 : (v >= 3000 ? 3000 : v);
            }
            if (s_nav_pf_straight > 0) {
                printf("[Nav] ignore the wall: after a WALL escape, walk STRAIGHT for %d frame(s) "
                       "(TLS_NAV_POSTFREE_STRAIGHT)\n", s_nav_pf_straight);
                fflush(stdout);
            }
            if ((e2 = getenv("TLS_NAV_AVOID_R")) && *e2) {
                f32 v = (f32)atof(e2);
                if (v >= 15.0f && v <= 120.0f) s_nav_avoid_r = v;
            }
            if ((e2 = getenv("TLS_NAV_AVOID_K")) && *e2) {
                f32 v = (f32)atof(e2);
                if (v >= 0.0f && v <= 6.0f) s_nav_avoid_k = v;
            }
            /* THE ERR-AWARE FLIP (27cl): 0 is the recorded law and therefore the control arm, so the
             * run that reproduces x_1 needs no variable at all. 1 and 2 are the two variants that
             * were measured; both are kept selectable so a later ablation does not need a rebuild. */
            s_nav_flip = 0;
            if ((e2 = getenv("TLS_NAV_FLIP")) && *e2) {
                int v = atoi(e2);
                s_nav_flip = (v <= 0) ? 0 : (v >= 5 ? 5 : v);
            }
            if ((e2 = getenv("TLS_NAV_FLIP_ERR")) && *e2) {
                f32 v = (f32)atof(e2);
                if (v >= 0.0f && v <= 45.0f) s_nav_flip_err = v;
            }
            if ((e2 = getenv("TLS_NAV_FLIP_MOVE")) && *e2) {
                f32 v = (f32)atof(e2);
                if (v >= 0.0f && v <= 200.0f) s_nav_flip_move = v;
            }
            if ((e2 = getenv("TLS_NAV_WALK_RATE")) && *e2) {
                f32 v = (f32)atof(e2);
                if (v >= 0.2f && v <= 6.0f) s_nav_walk_rate = v;
            }
            /* THE HEADING LEG (27cn): OFF is the control arm, and the rail string is the same one the
             * control drives - so `TLS_NAV_HDG` is the only variable in that A/B. The VALUE is kept
             * (1 = in-place turn, 2 = walked turn), not collapsed to a boolean: the TLS_NAV_CYCLE
             * lesson (5z 27bt) is that an arm which cannot be selected makes its A/B measure nothing. */
            s_nav_hdg_on = 0;
            if ((e2 = getenv("TLS_NAV_HDG")) && *e2) {
                int v = atoi(e2);
                s_nav_hdg_on = (v <= 0) ? 0 : (v >= 4 ? 4 : (v >= 2 ? 2 : 1));
            }
            if ((e2 = getenv("TLS_NAV_HDG_RATE")) && *e2) {
                f32 v = (f32)atof(e2);
                if (v >= 0.3f && v <= 6.0f) s_nav_hdg_rate = v;
            }
            if ((e2 = getenv("TLS_NAV_HDG_DASH")) && *e2) {
                int v = atoi(e2);
                if (v >= 30 && v <= 1200) s_nav_hdg_dash = v;
            }
            if ((e2 = getenv("TLS_NAV_HDG_TOL")) && *e2) {
                f32 v = (f32)atof(e2);
                if (v >= 3.0f && v <= 60.0f) s_nav_hdg_tol = v;
            }
            if ((e2 = getenv("TLS_NAV_HDG_TURN")) && *e2) {
                int v = atoi(e2);
                if (v >= 12 && v <= 240) s_nav_hdg_turn_max = v;
            }
            /* HOW MUCH FORWARD THE TURN CARRIES (2026-11-25, 27cn 5-6): a walked turn is an ARC, so
             * the distance it covers is what decides where the dash starts from. 1.0 = the measured
             * mode (~1 deg/frame, ~0.5 u/frame); lower tightens the arc at the same lateral. */
            if ((e2 = getenv("TLS_NAV_HDG_FWD")) && *e2) {
                f32 v = (f32)atof(e2);
                if (v >= 0.0f && v <= 1.0f) s_nav_hdg_fwd = v;
            }
            if ((e2 = getenv("TLS_NAV_HDG_BACK")) && *e2) {
                int v = atoi(e2);
                if (v >= 0 && v <= 240) s_nav_hdg_back = v;
            }
            if ((e2 = getenv("TLS_NAV_HDG_AT")) && *e2) {
                f32 ax = 0.0f, az = 0.0f, ar = 0.0f, ab = 0.0f;
                if (sscanf(e2, "%f,%f,%f,%f", &ax, &az, &ar, &ab) == 4 && ar > 0.0f && ar <= 400.0f) {
                    s_nav_hdg_ax = ax; s_nav_hdg_az = az;
                    s_nav_hdg_ar = ar; s_nav_hdg_ab = ab;
                    s_nav_hdg_at_on = 1;
                } else {
                    printf("[Nav] heading trigger: TLS_NAV_HDG_AT unreadable ('%s') - the leg's field only\n",
                           e2);
                }
            }
            if ((e2 = getenv("TLS_NAV_HDG_DASHLAT")) && *e2) {
                f32 v = (f32)atof(e2);
                if (v >= -1.0f && v <= 1.0f) s_nav_hdg_dashlat = v;
            }
            if ((e2 = getenv("TLS_NAV_HDG_PULSE")) && *e2) {
                int v = atoi(e2);
                if (v >= 0 && v <= 120) s_nav_hdg_pulse = v;
            }
            if ((e2 = getenv("TLS_NAV_HDG_PWAIT")) && *e2) {
                int v = atoi(e2);
                if (v >= 0 && v <= 120) s_nav_hdg_pwait = v;
            }
            if ((e2 = getenv("TLS_NAV_HDG_NOTURN")) && *e2) {
                s_nav_hdg_noturn = (atoi(e2) != 0);
            }
            if (s_nav_hdg_on >= 4)
                printf("[Nav] heading legs: ARMED (TURN/MEASURE) - a leg with a 4th field turns in "
                       "BURSTS of ceil(|err|/%.2f) frames, settles %.0f frames straight to measure hd, "
                       "flips the lateral if the error grew, accepts inside %.0f deg (5 measurements max), "
                       "then walks straight %d frames\n", s_nav_walk_rate, s_nav_hdg_settle_n,
                       s_nav_hdg_tol, s_nav_hdg_dash);
            else if (s_nav_hdg_on >= 2)
                printf("[Nav] heading legs: ARMED (WALKED turn) - a leg with a 4th field turns WHILE "
                       "WALKING toward that bearing (closed on hd every 12 frames, tol %.0f deg, budget "
                       "%d, forward %.2f) then walks straight %d frames\n", s_nav_hdg_tol,
                       s_nav_hdg_turn_max, s_nav_hdg_fwd, s_nav_hdg_dash);
            else if (s_nav_hdg_on)
                printf("[Nav] heading legs: ARMED - a leg with a 4th field turns IN PLACE to that bearing "
                       "(%.2f deg/frame) then walks straight %d frames\n", s_nav_hdg_rate, s_nav_hdg_dash);
            else
                printf("[Nav] heading legs: OFF (a 4th field is parsed and printed, the recorded leg is driven)\n");
            if (s_nav_hdg_at_on)
                printf("[Nav] heading trigger: PLACE - a disc at (%.1f,%.1f) r%.1f fires bearing %.1f deg "
                       "once and does NOT retarget the leg (TLS_NAV_HDG_AT)\n", s_nav_hdg_ax,
                       s_nav_hdg_az, s_nav_hdg_ar, s_nav_hdg_ab);
            /* THE HEADING LEG AT THE HOLD'S RELEASE (2026-11-27, 5z 27cn 38). Parsed HERE, after the shape,
             * because it DEFAULTS the shape: with `TLS_NAV_HDG` unset the release gesture is the measured
             * walked turn (`=2`), and the whole arm is one variable. */
            s_nav_hdg_atr = 0;
            if ((e2 = getenv("TLS_NAV_HDG_AT_RELEASE")) && *e2) {
                int v = atoi(e2);
                if (v > 0 && v <= 360) s_nav_hdg_atr = v;
            }
            if (s_nav_hdg_atr > 0) {
                if (s_nav_hdg_on == 0) s_nav_hdg_on = 2;
                printf("[Nav] heading leg AT RELEASE: at the hold's release the stick goes to a HEADING LEG "
                       "on bearing %d deg (shape %d) instead of the recorded law's lateral "
                       "(TLS_NAV_HDG_AT_RELEASE)\n", s_nav_hdg_atr, s_nav_hdg_on);
            }
            if (s_nav_hdg_dashlat != 0.0f)
                printf("[Nav] heading dash: lateral %.2f held while walking (the default dash is straight)\n",
                       s_nav_hdg_dashlat);
            if (s_nav_hdg_pulse > 0)
                printf("[Nav] heading dash: PULSED - %d frame(s) of lateral, %d frame(s) straight, then "
                       "measure hd and choose the side (flip if the error grew)\n",
                       s_nav_hdg_pulse, s_nav_hdg_pwait);
            printf("[Nav] progress-flip: %s\n",
                   s_nav_flip == 0 ? "LEGACY (flip on any 60-frame loss - the recorded law, control arm)"
                   : s_nav_flip == 1 ? "ERR-AWARE (hold the side while it closes |err|)"
                   : s_nav_flip == 2 ? "ERR-AWARE + DISPLACED (hold only if he also MOVED)"
                   : s_nav_flip == 3 ? "ERR-AWARE + DISPLACED + PER-FRAME STOP (v3)"
                   : s_nav_flip == 4 ? "PER-FRAME STOP ONLY (v4 - the exact ablation of v3's nesting)"
                                     : "TURN BUDGET (v5 - the recorded flip rule + a sized turn)");
            if (s_nav_flip >= 1 && s_nav_flip <= 3)
                printf("[Nav] progress-flip needs |err| to fall by more than %.1f deg%s\n",
                       s_nav_flip_err,
                       s_nav_flip >= 2 ? " AND at least the guard's displacement" : "");
            if (s_nav_flip == 2 || s_nav_flip == 3)
                printf("[Nav] progress-flip hold guard: >= %.1f units moved in the window\n", s_nav_flip_move);
            if (s_nav_flip == 3 || s_nav_flip == 4)
                printf("[Nav] progress-flip stop: the latched lateral is released the frame the bearing "
                       "is crossed (|err| inside %.0f deg counts as crossed)\n", s_nav_deadband);
            if (s_nav_flip == 5)
                printf("[Nav] turn budget: ceil(|err| / %.2f deg/frame) frames of lateral, then straight "
                       "for the rest of the window (TLS_NAV_WALK_RATE tunes the rate)\n", s_nav_walk_rate);
            if (s_nav_sweep_turn + s_nav_sweep_straight < 60) { s_nav_sweep_turn = 45; s_nav_sweep_straight = 75; }
            /* THE CORRIDOR LAW (5z 27bo): ON by default, because the 20-frame curvature decision it
             * replaces is the measured cause of drive11's 13 450-unit path (2 % net). `=0` is the
             * A/B arm that restores 27be/27bg exactly, so the comparison is one env var on one
             * binary. The rate and the deadband are the two numbers a run reads off its own TURN
             * lines, so they are env-tunable next to the sweep's. */
            s_nav_corridor = 1;
            if ((e2 = getenv("TLS_NAV_CORRIDOR")) && *e2) s_nav_corridor = atoi(e2) != 0;
            if ((e2 = getenv("TLS_NAV_RATE")) && *e2) {
                f32 v = (f32)atof(e2);
                if (v > 0.05f && v < 6.0f) s_nav_rate = v;
            }
            if ((e2 = getenv("TLS_NAV_DEADBAND")) && *e2) {
                f32 v = (f32)atof(e2);
                if (v >= 0.5f && v <= 90.0f) { s_nav_cor_db = v; s_nav_deadband = v; }
            }
            if (s_nav_cycle < 0) s_nav_cycle = 1;
            printf("[Nav] cycle breaker: %s\n", s_nav_cycle == 0 ? "OFF (A/B arm)" :
                   (s_nav_cycle == 1 ? "ON, skirt only (8-slot ring / 300 frames; 110 deg for 300 frames)"
                                     : "ON, skirt + WAYPOINT ADVANCE (opt-in arm)"));
            printf("[Nav] avoid memory: %s (%.0f-unit radius, weight %.1f, 8 slots / 20000 frames)\n",
                   s_nav_avoid ? "ON - steers AROUND a place that has trapped him"
                               : "OFF (the A/B arm)", s_nav_avoid_r, s_nav_avoid_k);
            printf("[Nav] corridor law: %s (rate prior %.2f deg/frame, deadband %.0f deg)%s\n",
                   s_nav_corridor ? "ON" : "OFF (27be/27bg)",
                   s_nav_rate, s_nav_cor_db,
                   s_nav_corridor ? " - turn/settle/straight on hd, the measured displacement heading" : "");
            fflush(stdout);
            printf("[Nav] sweep: %s jam %d frame(s), turn %d + straight %d + back %d (cycle %d)\n",
                   s_nav_sweep_enable ? "ON" : "OFF", s_nav_jam_frames, s_nav_sweep_turn,
                   s_nav_sweep_straight, s_nav_sweep_back,
                   s_nav_sweep_turn + s_nav_sweep_straight + s_nav_sweep_back);
            fflush(stdout);
        }
    }
    tls_nav_parse_waypoints();
}

/* ARM A BEARING GESTURE (27cn 15). Both triggers - a leg's 4th field and the `TLS_NAV_HDG_AT` disc -
 * come through here, so the sizing rule, the back-out and the log are one copy: the A/B this session
 * runs is "does the pass carry him", not "which copy of the sizing code". */
static void nav_hdg_arm(int frame, f32 px, f32 pz, f32 tx, f32 tz, f32 bearing, f32 hd_now,
                        int legno, int total) {
    const f32 eb = nav_wrap_deg(bearing - hd_now);
    const f32 rate = (s_nav_hdg_rate > 0.2f) ? s_nav_hdg_rate : 2.2f;
    int n;
    (void)px; (void)pz;
    s_nav_hdg_bcur = bearing;
    s_nav_hdg_pn = 0; s_nav_hdg_pmeas = 0; s_nav_hdg_pw = 0; s_nav_hdg_peb = 0.0f;
    if (s_nav_hdg_on >= 4) {
        /* variant 4 sizes each burst from the WALKING rate (measured ~1 deg/frame, 27cm 1) */
        const f32 wr = (s_nav_walk_rate > 0.2f) ? s_nav_walk_rate : 1.0f;
        n = (int)ceilf(fabsf(eb) / wr);
        s_nav_hdg_iter = 0;
        s_nav_hdg_ebprev = eb;
    } else {
        n = (s_nav_hdg_on >= 2) ? s_nav_hdg_turn_max : (int)ceilf(fabsf(eb) / rate);
    }
    if (n < 8) n = 8;         /* hd needs ~24 frames to report a turn at all */
    if (n > 240) n = 240;
    /* ALREADY ON THE BEARING: WALK, DO NOT TURN (`TLS_NAV_HDG_NOTURN`, default ON for the walked
     * shape, =0 restores the turn-always arm). This is the case the place trigger was built for: it
     * fires while he is MOVING along the bearing (f16 059: hd 150.5 against 145, i.e. err -5.5), and
     * the walked turn's first closed-loop check cannot happen before 24 frames - which is exactly the
     * 24 frames that walk him onto `(189.9,-528.6)`, after which the dash moves 0.0 (`at1`/`at3`).
     * A gesture whose error is already inside the tolerance therefore goes straight to the dash. */
    if (s_nav_hdg_noturn && s_nav_hdg_on >= 2 && s_nav_hdg_on < 4 && fabsf(eb) <= s_nav_hdg_tol) {
        s_nav_hdg_phase = 2;
        s_nav_hdg_active = 1;
        s_nav_hdg_left = s_nav_hdg_dash;
        s_nav_hdg_budget = s_nav_hdg_dash;
        printf("[Nav] f%d HEADING leg %d/%d (%.1f,%.1f) bearing %.1f: hd %.1f, err %.1f already "
               "inside %.0f - NO TURN, dashing straight %d frames\n", frame, legno, total, tx, tz,
               bearing, hd_now, eb, s_nav_hdg_tol, s_nav_hdg_dash);
        fflush(stdout);
        return;
    }
    /* BACK OUT FIRST, then turn (`TLS_NAV_HDG_BACK`, default 0 = off). MOTIVATED BY THE ANCHOR: every
     * walked gesture from the south-west ends at `(189.9,-528.6)` — the arc carries him INTO the wall
     * corner (27cn 10-12) — and the jam sweep's BACK phase is the one mechanism measured to free him at
     * exactly that coordinate (27bk: `p8_drive11` escaped 13 of 13 jams with it). The turn is re-sized
     * after the back-out, from the heading he actually has then. */
    if (s_nav_hdg_back > 0) {
        s_nav_hdg_phase = 5;
        s_nav_hdg_active = 1;
        s_nav_hdg_left = s_nav_hdg_back;
        s_nav_hdg_budget = s_nav_hdg_back;
        printf("[Nav] f%d HEADING leg %d/%d: backing out %d frame(s) before the turn to %.1f "
               "(hd %.1f)\n", frame, legno, total, s_nav_hdg_back, bearing, hd_now);
        fflush(stdout);
    } else {
        s_nav_hdg_phase = 1;
        s_nav_hdg_active = 1;
        s_nav_hdg_budget = n;
        s_nav_hdg_left = n;
        /* sx = -1 INCREASES the heading (the recorded law's measured polarity, not the progress arm's
         * side memory; `flip_legacy_a`/`b` and this session's own rows agree). */
        s_nav_hdg_dir = (eb > 0.0f) ? -1 : 1;
        s_nav_hdg_eb0 = eb;
        s_nav_hdg_hd0 = hd_now;
        printf("[Nav] f%d HEADING leg %d/%d (%.1f,%.1f) bearing %.1f: hd %.1f, err %.1f "
               "-> %s %d frame(s) dir %d, then dash %d\n",
               frame, legno, total, tx, tz, bearing, hd_now, eb,
               s_nav_hdg_on >= 2 ? "WALKED turn" : "in-place turn", n, s_nav_hdg_dir,
               s_nav_hdg_dash);
        fflush(stdout);
    }
}

/* Returns 1 when it drove the stick this frame. */
static int tls_nav_apply(CPUState* ctx, int frame, f32* lx, f32* ly, f32* rx, f32* ry) {
    if (s_nav_state < 0) tls_nav_parse();
    if (s_nav_state == 0) return 0;
    if (frame < s_nav_from) return 0;
    /* ALWAYS write the stick, even on the second / third controller poll of one guest frame.
     * `tls_service_controller_input` runs more than once per frame (measured: KPADRead counter
     * 31 320 at guest 14 540, i.e. ~2.15 calls per frame), and EVERY call rewrites the stick from
     * the host poll before `fill_kpad_status` pushes it to the guest - so returning early on the
     * duplicate call, as this function first did, let the poll wipe the autopilot's value again.
     * That is what `p8_auto2` recorded as a 10 740-frame "cutscene freeze" from guest 14 540: the
     * script's own window ended at 14 500, and from then on the poll's zeros won every frame.
     * The STATE MACHINE still advances once per frame (`first`), only the writes are idempotent. */
    const int first = (frame != s_nav_last_frame);
    if (first) {
        s_nav_last_frame = frame;
        s_nav_btn_core = 0;
        s_nav_btn_cl = 0;
    }

    /* QUEST 2624'S MANAGER IS A STATIC OBJECT, NOT A POINTER TO ONE (fixed after p8_auto1 read
     * (0,0,0) for 4 500 frames): `nav_loop.py` opens its memdump window at 0x816BC000 and reads the
     * target at offset 0x4C0, i.e. 0x816BC4C0 IS the manager - so dereferencing it once more reads
     * whatever word sits at the manager's vptr and then float garbage at +0xC4. The first autopilot
     * run therefore steered a character it could not see; the camera readout was never affected
     * because 0x8087EFB4 is a real pointer (27aq).
     *
     * BUT THAT MANAGER IS THE QUEST'S TARGET, NOT NECESSARILY THE PLAYER (session 51, ev125): at
     * f16000 the 2624 manager still read (6.66,0,-262.28), the player's START, while the object the
     * game's own trigger test reads (`*(0x8087F8A0)+0x48`, a.k.a. 0x8159E420) was at
     * (186.49,13.0,34.9). The fixed 20-entry prefix HAD walked the character; the autopilot was
     * blind and printed "NO PROGRESS" for 3 000 frames. Read the live player object via the game's
     * own manager pointer instead. The 2624 manager is kept only for the diagnostic `fc` affine. */
    const u32 mgr = 0x816BC4C0u;                     /* quest 2624 manager, diagnostic affine only */
    u32 f8a0 = mem_read32(ctx, 0x8087F8A0u);
    u32 player = f8a0 ? mem_read32(ctx, f8a0 + 0x48u) : 0;
    u32 cam = mem_read32(ctx, 0x8087EFB4u);
    if (!player || !cam) return 0;
    if (!resolve_guest_pointer(ctx, player + 0x61C) || !resolve_guest_pointer(ctx, cam + 0x15C + 0x28))
        return 0;
    f32 px = nav_f32(ctx, player + 0x614), py = nav_f32(ctx, player + 0x618), pz = nav_f32(ctx, player + 0x61C);
    f32 fx = -nav_f32(ctx, cam + 0x15C + 0x20), fz = -nav_f32(ctx, cam + 0x15C + 0x28);
    /* A view matrix row is unit length; anything else is a half-built camera or a recycled heap
     * address, and steering on it would drive the character with garbage. */
    f32 fn = fx * fx + fz * fz;
    if (!(fn > 0.25f && fn < 2.5f) || !(px > -1.0e5f && px < 1.0e5f) ||
        !(pz > -1.0e5f && pz < 1.0e5f))
        return 0;

    /* THE LEG'S TARGET (2026-11-19, 5z 27bj): the single goal, or the current waypoint. The list is
     * walked by ADVANCING here, before the bearing is computed, so `want`/`err`/`dist` all describe
     * the leg the character is on. The advance is a pure decision on his own position - no guest
     * write - and it resets exactly the state the leg controller owns (the stall reference, the
     * progress arm's previous distance, the mode machine and the held lateral value), so a new leg
     * starts from a clean slate instead of inheriting the previous leg's escape. */
    if (s_nav_wp_count > 0) {
        if (s_nav_wp_index >= s_nav_wp_count) s_nav_wp_index = s_nav_wp_count - 1;
        if (s_nav_wp_from == 0) s_nav_wp_from = frame;
        s_nav_tx = s_nav_wp_x[s_nav_wp_index];
        s_nav_tz = s_nav_wp_z[s_nav_wp_index];
    }
    f32 dx = s_nav_tx - px, dz = s_nav_tz - pz;
    f32 dist = sqrtf(dx * dx + dz * dz);

    if (s_nav_wp_count > 0 && first) {
        const int last = (s_nav_wp_index >= s_nav_wp_count - 1);
        const f32 radius = last ? s_nav_tol : nav_wp_radius(s_nav_wp_index);
        int advance = 0, timed_out = 0;
        if (dist <= radius) {
            if (!last) advance = 1;
        } else if (!last && s_nav_wp_timeout > 0 &&
                   frame - s_nav_wp_from >= s_nav_wp_timeout) {
            advance = 1;
            timed_out = 1;
        }
        if (!advance && s_nav_wp_force && !last) {
            advance = 1;
            timed_out = 2;   /* CYCLE: reported as its own reason below */
        }
        if (advance) {
            const int done = s_nav_wp_index;
            printf("[Nav] f%d WAYPOINT %d/%d %s at (%.1f,%.1f) d=%.1f (r=%.0f, leg %d frames)",
                   frame, done + 1, s_nav_wp_count,
                   timed_out == 2 ? "CYCLE" : (timed_out ? "TIMED OUT" : "reached"),
                   px, pz, dist, radius, frame - s_nav_wp_from);
            s_nav_wp_index = done + 1;
            s_nav_wp_advances++;
            s_nav_wp_force = 0;
            s_nav_cyc_count = 0;
            s_nav_wp_from = frame;
            s_nav_tx = s_nav_wp_x[s_nav_wp_index];
            s_nav_tz = s_nav_wp_z[s_nav_wp_index];
            printf(" -> next (%.1f,%.1f) r%.0f\n", s_nav_tx, s_nav_tz,
                   nav_wp_radius(s_nav_wp_index));
            fflush(stdout);
            s_nav_mode = 0; s_nav_mode_frames = 0;
            s_nav_dprev = 0.0f; s_nav_stagnant = 0;
            s_nav_ref_x = px; s_nav_ref_z = pz; s_nav_ref_frames = 0;
            s_nav_lat = 0.0f;
            /* A new leg is a new search: forget the previous leg's jam and cancel its sweep, and
             * drop any corridor turn that was half-finished for the old bearing (5z 27bo). */
            s_nav_sweep_on = 0;
            s_nav_cor_turn = 0; s_nav_cor_hold = 0; s_nav_cor_ext = 0;
            s_nav_cor_pend = 0; s_nav_cor_block = 0;
            s_nav_cor_dref = dist; s_nav_cor_dframe = frame;
            /* A heading leg's phase machine re-arms on the leg it belongs to (27cn): -1 forces the
             * "new leg" branch above to size a fresh turn from the new bearing. */
            s_nav_hdg_leg = -1; s_nav_hdg_phase = 0; s_nav_hdg_active = 0;
            s_nav_hdg_left = 0; s_nav_hdg_sx = 0.0f; s_nav_hdg_sy = 0.0f;
            s_nav_jam_x = px; s_nav_jam_z = pz; s_nav_jam_frame = frame;
            dx = s_nav_tx - px; dz = s_nav_tz - pz;
            dist = sqrtf(dx * dx + dz * dz);
        }
    }

    /* THE POST-ESCAPE RETARGET, applied to the STEERING TARGET ONLY (2026-11-26, 5z 27cn 29). It sits
     * after the waypoint block on purpose: the rail's own advance test (`dist <= radius`, the leg
     * TIMEOUT) must keep reading the LEG's distance, or a retargeted window could advance or expire a
     * leg it never walked. `s_nav_tx/tz` stay the leg's target (so `wp=`/`t=` in the trace and the
     * heading leg's `nav_hdg_arm` are unchanged); only `dx/dz/dist` - which feed `want`, `err` and the
     * progress arm - point at the passage for the length of the window. */
    const int pf_active = (s_nav_pf_left > 0);
    if (pf_active) {
        s_nav_pf_left--;
        dx = s_nav_pf_x - px; dz = s_nav_pf_z - pz;
        dist = sqrtf(dx * dx + dz * dz);
        if (dist < s_nav_pf_min_d) s_nav_pf_min_d = dist;
        if (s_nav_pf_left == 0) {
            const f32 ldx = s_nav_tx - px, ldz = s_nav_tz - pz;
            printf("[Nav] f%d POSTFREE done at (%.1f,%.1f) after %d frame(s): closest %.1f to "
                   "(%.1f,%.1f); leg %d/%d (%.1f,%.1f) resumes, d(leg)=%.1f\n", frame, px, pz,
                   s_nav_postfree, s_nav_pf_min_d, s_nav_pf_x, s_nav_pf_z,
                   s_nav_wp_index + 1, s_nav_wp_count, s_nav_tx, s_nav_tz,
                   sqrtf(ldx * ldx + ldz * ldz));
            fflush(stdout);
            /* The window moved him without the law deciding anything, so the progress arm's
             * bookkeeping is stale: re-seed it rather than compare across the retarget. */
            s_nav_dprev = 0.0f; s_nav_stagnant = 0; s_nav_pseeded = 0;
        }
    }

    f32 have = atan2f(fx, fz) * 57.2957795f;
    f32 want = atan2f(dx, dz) * 57.2957795f;
    /* the heading the controller actually closes on: the OBSERVED movement, once there is any */
    if (frame - s_nav_hist_frame >= 24) {
        f32 ddx = px - s_nav_hist_x, ddz = pz - s_nav_hist_z;
        f32 dl = sqrtf(ddx * ddx + ddz * ddz);
        if (dl > 4.0f) {
            s_nav_heading = atan2f(ddx, ddz) * 57.2957795f;
            s_nav_have_heading = 1;
            s_nav_heading_frame = frame;
        }
        s_nav_hist_x = px; s_nav_hist_z = pz; s_nav_hist_frame = frame;
    }
    f32 err = nav_wrap_deg(want - (s_nav_have_heading ? s_nav_heading : have));

    /* ---- THE HEADING LEG'S PHASE MACHINE (TLS_NAV_HDG, THE HEADING LEG above) -------------------
     * `TLS_NAV_HDG=1`: the TURN is IN PLACE (sy=0) and open loop on the measured in-place rate.
     * `TLS_NAV_HDG=2`: the TURN is WALKED (sy=1) and closed on `hd` every 12 frames, because variant 1
     * was measured on 2026-11-25 and the in-place turn does not turn: at the shoulder (f17 099) the
     * arm asked 86.1 deg and got 8.4 in 40 frames (0.2 deg/frame, not the corridor law's 2.2), and its
     * 240-frame straight dash then moved 0.7 units - the character was wedged, and a turn that cannot
     * walk cannot rotate him there. The walking turn is the one this law already measures: 27cl's
     * samples show one 60-frame lateral window turning him 118 deg. The check is at 12-frame cadence
     * and only on a fresh `hd` (<= 30 frames old): a 24-frame estimate cannot be tested per frame
     * (27cl 6), and a stale one would stop the turn on the estimator's silence.
     * DASH is straight, no lateral. All phases advance on `first` only; the stick values are static so
     * the frame's duplicate polls get them too. */
    if (s_nav_wp_count > 0 && first && s_nav_hdg_on != 0) {
        const int wi = s_nav_wp_index;
        /* THE PLACE TRIGGER FIRST (27cn 15): it fires on a DISC, so it is tested before the leg-change
         * branch can re-arm anything, and it does not require the leg to carry a 4th field. It runs the
         * same gesture through nav_hdg_arm and leaves s_nav_wp_index alone - the leg keeps its target,
         * which is the whole point: the pass that matters is inside a leg aimed somewhere else. A leg
         * advance still cancels a gesture in flight (the branch below); the log shows both lines when
         * that happens, which is how this arm is read. */
        if (s_nav_hdg_at_on && !s_nav_hdg_at_fired && !s_nav_hdg_active) {
            const f32 dax = px - s_nav_hdg_ax, daz = pz - s_nav_hdg_az;
            const f32 dad = sqrtf(dax * dax + daz * daz);
            if (dad <= s_nav_hdg_ar) {
                const f32 hd_now = s_nav_have_heading ? s_nav_heading : have;
                s_nav_hdg_at_fired = 1;
                printf("[Nav] f%d HEADING AT trigger at (%.1f,%.1f) d=%.1f of (%.1f,%.1f) r%.1f: "
                       "bearing %.1f, hd %.1f, err %.1f\n", frame, px, pz, dad, s_nav_hdg_ax,
                       s_nav_hdg_az, s_nav_hdg_ar, s_nav_hdg_ab, hd_now,
                       nav_wrap_deg(s_nav_hdg_ab - hd_now));
                fflush(stdout);
                nav_hdg_arm(frame, px, pz, s_nav_hdg_ax, s_nav_hdg_az, s_nav_hdg_ab, hd_now, wi + 1,
                            s_nav_wp_count);
            }
        }
        if (s_nav_hdg_leg != wi) {
            s_nav_hdg_leg = wi;
            s_nav_hdg_phase = 0;
            s_nav_hdg_active = 0;
            s_nav_hdg_left = 0;
            s_nav_hdg_used = 0;
            s_nav_hdg_sx = 0.0f; s_nav_hdg_sy = 0.0f;
            if (wi >= 0 && wi < s_nav_wp_count && s_nav_wp_bhas[wi]) {
                const f32 hd_now = s_nav_have_heading ? s_nav_heading : have;
                nav_hdg_arm(frame, px, pz, s_nav_wp_x[wi], s_nav_wp_z[wi], s_nav_wp_b[wi], hd_now,
                            wi + 1, s_nav_wp_count);
            }
        }
        if (s_nav_hdg_active) {
            if (s_nav_hdg_phase == 5) {
                /* BACK OUT, straight, before any lateral: the anchor's cure (see the arm block). */
                s_nav_hdg_sx = 0.0f;
                s_nav_hdg_sy = -1.0f;
                if (--s_nav_hdg_left <= 0) {
                    const f32 hd_now = s_nav_have_heading ? s_nav_heading : have;
                    const f32 eb = nav_wrap_deg(s_nav_hdg_bcur - hd_now);
                    const f32 wr = (s_nav_walk_rate > 0.2f) ? s_nav_walk_rate : 1.0f;
                    int n2;
                    if (s_nav_hdg_on >= 4)
                        n2 = (int)ceilf(fabsf(eb) / wr);
                    else if (s_nav_hdg_on >= 2)
                        n2 = s_nav_hdg_turn_max;
                    else
                        n2 = (int)ceilf(fabsf(eb) / ((s_nav_hdg_rate > 0.2f) ? s_nav_hdg_rate : 2.2f));
                    if (n2 < 8) n2 = 8;
                    if (n2 > 240) n2 = 240;
                    s_nav_hdg_dir = (eb > 0.0f) ? -1 : 1;
                    s_nav_hdg_eb0 = eb;
                    s_nav_hdg_ebprev = eb;
                    s_nav_hdg_hd0 = hd_now;
                    s_nav_hdg_iter = 0;
                    s_nav_hdg_used = 0;
                    s_nav_hdg_budget = n2;
                    s_nav_hdg_left = n2;
                    s_nav_hdg_phase = 1;
                    printf("[Nav] f%d HEADING back-out done at (%.1f,%.1f): hd %.1f, err %.1f -> "
                           "turn %d frame(s) dir %d\n", frame, px, pz, hd_now, eb, n2, s_nav_hdg_dir);
                    fflush(stdout);
                }
            } else if (s_nav_hdg_phase == 1) {
                const f32 b = s_nav_hdg_bcur;
                s_nav_hdg_sx = (f32)s_nav_hdg_dir;
                s_nav_hdg_sy = (s_nav_hdg_on >= 2) ? s_nav_hdg_fwd : 0.0f;
                s_nav_hdg_used++;
                s_nav_hdg_left--;
                int stop = (s_nav_hdg_on >= 4) ? ((s_nav_hdg_left <= 0) ? 1 : 0)
                                               : ((s_nav_hdg_used >= s_nav_hdg_budget) ? 1 : 0);
                if (s_nav_hdg_on >= 2 && s_nav_hdg_on < 4 && !stop && s_nav_hdg_used >= 24 &&
                    (s_nav_hdg_used % 12) == 0 && (frame - s_nav_heading_frame) <= 30) {
                    const f32 hd_now = s_nav_have_heading ? s_nav_heading : have;
                    const f32 eb = nav_wrap_deg(b - hd_now);
                    /* Arrived on the bearing, or crossed it NEAR the bearing - and the "near" is a
                     * MEASURED correction (2026-11-25, `rt_t3d`): a bare sign test fired at |eb| =
                     * 96.9 deg and stopped the turn 97 deg short of the commanded 150, because `hd`
                     * is a 24-frame displacement estimate that steps. A crossing only means the turn
                     * found the bearing when it happens inside the tolerance's neighbourhood. */
                    if (fabsf(eb) <= s_nav_hdg_tol || (eb * s_nav_hdg_eb0 < 0.0f && fabsf(eb) <= 45.0f))
                        stop = 1;
                    if ((s_nav_hdg_turns == 0 && s_nav_hdg_used <= 96) || (s_nav_hdg_used % 48) == 0)
                        printf("[Nav] f%d HEADING check %d: hd %.1f, err %.1f (tol %.0f)%s\n",
                               frame, s_nav_hdg_used, hd_now, eb, s_nav_hdg_tol,
                               stop ? " - stop" : "");
                }
                if (stop) {
                    if (s_nav_hdg_on >= 4) {
                        /* VARIANT 4: the burst is over - walk straight and MEASURE, do not dash yet. */
                        s_nav_hdg_phase = 3;
                        s_nav_hdg_left = (int)s_nav_hdg_settle_n;
                        printf("[Nav] f%d HEADING burst at (%.1f,%.1f) ended after %d frame(s) - "
                               "settling %d to measure hd\n", frame, px, pz, s_nav_hdg_used,
                               (int)s_nav_hdg_settle_n);
                        fflush(stdout);
                    } else {
                    s_nav_hdg_turns++;
                    s_nav_hdg_phase = 2;
                    s_nav_hdg_left = s_nav_hdg_dash;
                    printf("[Nav] f%d HEADING turn %d done at (%.1f,%.1f) d=%.1f: hd %.1f (was %.1f, "
                           "asked %.1f), err now %.1f, %d frame(s) -> dashing %d frames straight\n",
                           frame, s_nav_hdg_turns, px, pz, dist,
                           s_nav_have_heading ? s_nav_heading : have, s_nav_hdg_hd0, b,
                           nav_wrap_deg(b - (s_nav_have_heading ? s_nav_heading : have)),
                           s_nav_hdg_used, s_nav_hdg_dash);
                    fflush(stdout);
                    }
                }
            } else if (s_nav_hdg_phase == 3) {
                /* VARIANT 4's MEASURE: straight, no lateral, so `hd` reports the heading the turn
                 * actually left him on. This is the corridor law's settle, applied to ONE leg. */
                s_nav_hdg_sx = 0.0f;
                s_nav_hdg_sy = s_nav_hdg_fwd;
                if (--s_nav_hdg_left <= 0) {
                    const f32 hd_now = s_nav_have_heading ? s_nav_heading : have;
                    const f32 eb = nav_wrap_deg(s_nav_hdg_bcur - hd_now);
                    s_nav_hdg_iter++;
                    printf("[Nav] f%d HEADING measure %d at (%.1f,%.1f): hd %.1f, err %.1f (tol %.0f)\n",
                           frame, s_nav_hdg_iter, px, pz, hd_now, eb, s_nav_hdg_tol);
                    if (fabsf(eb) <= s_nav_hdg_tol || s_nav_hdg_iter >= 5 ||
                        (frame - s_nav_heading_frame) > 40) {
                        s_nav_hdg_turns++;
                        s_nav_hdg_phase = 2;
                        s_nav_hdg_left = s_nav_hdg_dash;
                        printf("[Nav] f%d HEADING turn %d settled on hd %.1f (asked %.1f) after %d "
                               "measure(s) -> dashing %d frames straight\n", frame, s_nav_hdg_turns,
                               hd_now, s_nav_hdg_bcur, s_nav_hdg_iter, s_nav_hdg_dash);
                        fflush(stdout);
                    } else {
                        const f32 wr = (s_nav_walk_rate > 0.2f) ? s_nav_walk_rate : 1.0f;
                        int nb = (int)ceilf(fabsf(eb) / wr);
                        if (nb < 12) nb = 12;
                        if (nb > 120) nb = 120;
                        if (fabsf(eb) > fabsf(s_nav_hdg_ebprev) + 5.0f) {
                            s_nav_hdg_dir = -s_nav_hdg_dir;
                            printf("[Nav] f%d HEADING error GREW %.1f -> %.1f: the lateral was the "
                                   "wrong way, flipping to %d\n", frame, s_nav_hdg_ebprev, eb,
                                   s_nav_hdg_dir);
                        }
                        s_nav_hdg_ebprev = eb;
                        s_nav_hdg_left = nb;
                        s_nav_hdg_phase = 1;
                        printf("[Nav] f%d HEADING burst 2+: %d frame(s) of lateral for err %.1f\n",
                               frame, nb, eb);
                        fflush(stdout);
                    }
                }
            } else if (s_nav_hdg_phase == 2) {
                /* THE DASH: straight by default; `TLS_NAV_HDG_DASHLAT` holds a side while it walks,
                 * because the law's own lateral is what actually moves him at this wall (27cn 4).
                 * `TLS_NAV_HDG_PULSE` turns that held side into a closed-loop burst (27cn 16). */
                if (s_nav_hdg_pulse > 0) {
                    const int cyc = s_nav_hdg_pulse + s_nav_hdg_pwait;
                    const int pos = s_nav_hdg_pn % (cyc > 0 ? cyc : 1);
                    s_nav_hdg_sy = 1.0f;
                    if (pos == 0) {
                        /* MEASURE, then pick this burst's side. The settle that just ended was
                         * straight, so `hd` is a clean displacement estimate - the thing the turn
                         * could not get at a wall. */
                        if (s_nav_have_heading && (frame - s_nav_heading_frame) <= 30) {
                            const f32 hd_now = s_nav_heading;
                            const f32 err2 = nav_wrap_deg(s_nav_hdg_bcur - hd_now);
                            s_nav_hdg_pmeas++;
                            if (s_nav_hdg_pmeas > 1 && fabsf(err2) > fabsf(s_nav_hdg_peb) + 5.0f) {
                                /* A ZERO CANNOT BE FLIPPED. `at6` (2026-11-25, 30th session) read
                                 * "flipping the lateral to 0": one silent window had zeroed `dir`,
                                 * and `-0` is `0`, so the flip held the lateral off for the rest of
                                 * the dash. Flip only what exists; otherwise choose from the error. */
                                s_nav_hdg_dir = (s_nav_hdg_dir != 0) ? -s_nav_hdg_dir
                                                                   : ((err2 > 0.0f) ? -1 : 1);
                                printf("[Nav] f%d HEADING pulse %d: err GREW %.1f -> %.1f, flipping the "
                                       "lateral to %d\n", frame, s_nav_hdg_pmeas, s_nav_hdg_peb,
                                       err2, s_nav_hdg_dir);
                            } else {
                                s_nav_hdg_dir = (err2 > 0.0f) ? -1 : 1;
                            }
                            s_nav_hdg_peb = err2;
                            printf("[Nav] f%d HEADING pulse %d at (%.1f,%.1f): hd %.1f, err %.1f -> "
                                   "%d frame(s) lateral %d\n", frame, s_nav_hdg_pmeas, px, pz, hd_now,
                                   err2, s_nav_hdg_pulse, s_nav_hdg_dir);
                            fflush(stdout);
                        } else {
                            /* SILENCE - AND ZEROING THE LATERAL IS WHAT MADE IT PERMANENT. 27cn 17
                             * said "a closed loop on hd dies where the character stops", and ruled
                             * "do not steer on it": correct about the cause, wrong about the cure.
                             * At the anchor a zero lateral produces no displacement, so the NEXT
                             * window is silent too and `dir` never leaves 0 - `at6` spent 263 of its
                             * 480 dash frames that way, and `at3`'s entire failure is this latch.
                             * A dash exists to keep him MOVING (that is what refreshes `hd`), so the
                             * open-loop continuation is the rule: hold the last side the loop actually
                             * measured. The silence is COUNTED AND PRINTED, not obeyed. */
                            s_nav_hdg_pw++;
                            if (s_nav_hdg_pw == 1)
                                printf("[Nav] f%d HEADING pulse %d: hd STALE (%d frames old) - holding "
                                       "lateral %d, not zeroing it\n", frame, s_nav_hdg_pmeas,
                                       frame - s_nav_heading_frame, s_nav_hdg_dir);
                        }
                    }
                    s_nav_hdg_sx = (pos < s_nav_hdg_pulse) ? (f32)s_nav_hdg_dir : 0.0f;
                    s_nav_hdg_pn++;
                    if (--s_nav_hdg_left <= 0) {
                        s_nav_hdg_dashes++;
                        s_nav_hdg_phase = 0;
                        s_nav_hdg_active = 0;
                        printf("[Nav] f%d HEADING pulsed dash %d done at (%.1f,%.1f) d=%.1f after %d "
                               "measure(s), %d silent window(s) - the recorded leg resumes\n", frame,
                               s_nav_hdg_dashes, px, pz, dist, s_nav_hdg_pmeas, s_nav_hdg_pw);
                        fflush(stdout);
                        s_nav_dprev = 0.0f; s_nav_stagnant = 0; s_nav_pseeded = 0;
                    }
                } else {
                s_nav_hdg_sx = s_nav_hdg_dashlat;
                s_nav_hdg_sy = 1.0f;
                if (--s_nav_hdg_left <= 0) {
                    s_nav_hdg_dashes++;
                    s_nav_hdg_phase = 0;
                    s_nav_hdg_active = 0;
                    printf("[Nav] f%d HEADING dash %d done at (%.1f,%.1f) d=%.1f - the recorded leg "
                           "resumes\n", frame, s_nav_hdg_dashes, px, pz, dist);
                    fflush(stdout);
                    /* The dash moved him without the law deciding anything, so the progress arm's
                     * bookkeeping is stale: re-seed it rather than compare across the gesture. */
                    s_nav_dprev = 0.0f; s_nav_stagnant = 0; s_nav_pseeded = 0;
                }
                }
            }
        }
    }

    /* ---- THE MANAGER AFFINE'S ROW VOTE (2026-11-20, 5z 27bp) - INSTRUMENT ONLY -----------------
     * Quest 2624's manager carries a clean Y rotation at +0xB8 (see nav_facing), and the obvious
     * hypothesis was that it is the character's facing - a per-frame heading instead of `hd`'s
     * 24-frame estimate. THE MEASUREMENT REJECTS IT: every 40 frames with more than 12 units of
     * displacement (and a stable matrix heading, so a turn inside the window cannot confuse the
     * comparison) the displacement heading votes for one of the four 90-degree row candidates. In
     * `p8_drive12` the votes never agreed (3/1/0/4 after seven samples) and the direct comparison is
     * unambiguous: the matrix sits 73.5 deg from the measured displacement (median 76.2, 5/29 within
     * 30) against `hd`'s 7.8 (median 3.4, 27/29). So this stays as the instrument that measured that
     * - it prints the sample and, once five samples exist with no winner, the verdict - and the law
     * closes on `hd`. Keeping it costs two guest reads a frame and it is the evidence, not an
     * assumption, if a future session wonders whether a per-frame facing exists in this object. */
    s_nav_face_ok = nav_facing(ctx, mgr, &s_nav_face);
    if (s_nav_face_ok)
        s_nav_face_err = nav_wrap_deg(want - s_nav_face);
    if (first && s_nav_face_ok && s_nav_corridor == 1) {
        if (!s_nav_face_seen) {
            printf("[Nav] f%d manager affine heading %.1f deg readable (rows unit, row1 (0,1,0)) - voting which row, if any, is the character's heading\n",
                   frame, s_nav_face);
            fflush(stdout);
            s_nav_face_seen = 1;
        }
        if (frame - s_nav_slow_frame >= 40) {
            f32 ddx = px - s_nav_slow_x, ddz = pz - s_nav_slow_z;
            f32 dl = sqrtf(ddx * ddx + ddz * ddz);
            if (dl > 12.0f && fabsf(nav_wrap_deg(s_nav_face - s_nav_slow_face)) < 15.0f) {
                const f32 dh = atan2f(ddx, ddz) * 57.2957795f;
                int best = 0, bestv = -1, second = 0;
                for (int k = 0; k < 4; k++) {
                    if (fabsf(nav_wrap_deg(dh - (s_nav_face + (f32)(90 * k)))) < 55.0f)
                        s_nav_face_votes[k]++;
                }
                s_nav_face_vtotal++;
                for (int k = 0; k < 4; k++) {
                    if (s_nav_face_votes[k] > bestv) { second = bestv; bestv = s_nav_face_votes[k]; best = k; }
                    else if (s_nav_face_votes[k] > second) second = s_nav_face_votes[k];
                }
                printf("[Nav] f%d affine sample %d: face %.1f disp %.1f (%.1f units, off %.1f) votes %d/%d/%d/%d\n",
                       frame, s_nav_face_vtotal, s_nav_face, dh, dl, nav_wrap_deg(dh - s_nav_face),
                       s_nav_face_votes[0], s_nav_face_votes[1], s_nav_face_votes[2], s_nav_face_votes[3]);
                fflush(stdout);
                if (s_nav_face_vtotal == 5 && !(bestv >= 4 && bestv >= second + 2)) {
                    printf("[Nav] f%d VERDICT: the manager affine is NOT the character's heading (no row candidate wins); "
                           "the corridor law closes on hd, which is what the displacement says\n", frame);
                    fflush(stdout);
                }
            }
            s_nav_slow_x = px; s_nav_slow_z = pz; s_nav_slow_frame = frame;
            s_nav_slow_face = s_nav_face;
        }
    }

    if (s_nav_observe) {
        /* OBSERVE ONLY: the trajectory is logged, the pad is left to the script. */
        if (first && frame - s_nav_log_frame >= nav_log_every()) {
            s_nav_log_frame = frame;
            printf("[Nav] f%d p=(%.1f,%.1f,%.1f) d=%.1f err=%.1f yaw=%.1f observe\n",
                   frame, px, py, pz, dist, err, have);
            fflush(stdout);
        }
        return 0;
    }

    /* ARRIVAL BELONGS TO THE LAST LEG, NOT TO ANY LEG (2026-11-21, 5z 27bt). This branch used to fire
     * on `dist <= s_nav_tol` alone, while each leg advances at ITS OWN radius - so a waypoint whose
     * radius is SMALLER than tol (14) fired the arrival on approach and stopped the walk: `nav_route2`
     * printed `ARRIVED frame 18286 ... dist 13.5` at the THIRD of nine points, an r=10 crossing
     * inserted from drive6's measured walk. The contract (5z 27bj) is that only the last waypoint
     * stops the character and presses A; the waypoint block above owns every intermediate advance. */
    const int nav_last_leg = (s_nav_wp_count == 0 || s_nav_wp_index >= s_nav_wp_count - 1);
    if (nav_last_leg && !pf_active && dist <= s_nav_tol) {
        *lx = 0.0f; *ly = 0.0f; *rx = 0.0f; *ry = 0.0f;
        /* THE HIT. The walk's whole purpose is "one attack where the walk ended" (5z 27ba: the
         * barrier's durability is 30, its threshold 30, so one hit of >= 30 breaks it), and the
         * arrival frame is not predictable 20 minutes ahead - so the autopilot presses A itself,
         * eight frames in every forty. Still only a button: the same pad the player presses. */
        if ((frame % 40) < 8) {
            s_nav_btn_core = WPAD_BUTTON_A;
            s_nav_btn_cl = WPAD_CL_BUTTON_A | WPAD_CL_BUTTON_Y;
        }
        if (!s_nav_arrived_reported) {
            s_nav_arrived_reported = 1;
            s_nav_state = 2;
            printf("[Nav] ARRIVED frame %d p=(%.1f,%.1f,%.1f) dist %.1f\n", frame, px, py, pz, dist);
            fflush(stdout);
        }
        return 1;
    }

    /* JAM DETECTION AND THE SPIRAL SWEEP (5z 27bk), advanced once per frame. A jam is a POSITION
     * that does not change while the pad is written - measured, not inferred: drive9 sits on
     * (136.2,-564.5) for 1 200-frame stretches. It is checked on the same 180-frame window whether
     * or not a sweep is running, because the escape's own back-out can leave him on the same spot. */
    if (first && s_nav_sweep_enable && !s_nav_hdg_active) {
        if (frame - s_nav_jam_frame >= s_nav_jam_frames) {
            f32 jm = sqrtf((px - s_nav_jam_x) * (px - s_nav_jam_x) +
                           (pz - s_nav_jam_z) * (pz - s_nav_jam_z));
            if (!s_nav_sweep_on && jm < 0.5f) {
                s_nav_sweep_on = 1;
                s_nav_sweep_frames = 0;
                s_nav_sweep_cycles = 0;
                s_nav_sweep_ref_x = px; s_nav_sweep_ref_z = pz;
                s_nav_sweep_ref_frame = frame;
                s_nav_jams++;
                printf("[Nav] f%d JAM at (%.1f,%.1f) - %.1f units in 180 frames; spiralling (dir %d)\n",
                       frame, px, pz, jm, s_nav_sweep_dir);
                fflush(stdout);
                s_nav_dprev = 0.0f;
                s_nav_stagnant = 0;
            }
            s_nav_jam_x = px; s_nav_jam_z = pz; s_nav_jam_frame = frame;
        }
        if (s_nav_sweep_on) {
            s_nav_sweep_frames++;
            /* Eight cycles (960 frames) of the same spiral is a half-turn sweep; reversing then
             * covers the headings the first direction could not reach. */
            const int period = s_nav_sweep_turn + s_nav_sweep_straight + s_nav_sweep_back;
            if (period > 0 && (s_nav_sweep_frames % period) == 0 &&
                ++s_nav_sweep_cycles >= 8) {
                s_nav_sweep_cycles = 0;
                s_nav_sweep_dir = -s_nav_sweep_dir;
            }
            /* The sweep's own reference, so the jam window above cannot move it: it exits when the
             * character has covered > 8 units in 60 frames (he is moving again) or after 1 200
             * frames (the spiral did not find a heading, so the ordinary law gets the leg back). */
            f32 sm = sqrtf((px - s_nav_sweep_ref_x) * (px - s_nav_sweep_ref_x) +
                           (pz - s_nav_sweep_ref_z) * (pz - s_nav_sweep_ref_z));
            if (frame - s_nav_sweep_ref_frame >= 60) {
                if (sm > 8.0f) {
                    printf("[Nav] f%d sweep FREED him: %.1f units in 60 frames at (%.1f,%.1f)\n",
                           frame, sm, px, pz);
                    fflush(stdout);
                    s_nav_sweep_on = 0;
                    /* 5z 27bq: do not walk straight back into the pocket that was just escaped. */
                    if (s_nav_cycle != 0) {
                        s_nav_cor_skirt = 240;
                        s_nav_cor_skirt_dir = -s_nav_cor_skirt_dir;
                    }
                    s_nav_sweeps++;
                    s_nav_jam_x = px; s_nav_jam_z = pz; s_nav_jam_frame = frame;
                    s_nav_dprev = 0.0f; s_nav_stagnant = 0;
                    s_nav_mode = 0; s_nav_mode_frames = 0;
                    s_nav_ref_x = px; s_nav_ref_z = pz; s_nav_ref_frames = 0;
                    /* THE POST-ESCAPE RETARGET ARMS HERE (5z 27cn 29). The test is on the SWEEP'S OWN
                     * 60-frame reference, which for a pinned wall is the pinned position itself (it is
                     * refreshed only while the sweep has not moved 8 u), so "<= 10 u of the wall" means
                     * "this throw came off the wall" and not "he happens to be near it afterwards". A
                     * free from any other jam is left to the recorded law. */
                    if (s_nav_postfree > 0 || s_nav_postfree_adv) {
                        const f32 wdx = s_nav_sweep_ref_x - 171.1f, wdz = s_nav_sweep_ref_z + 482.9f;
                        if (wdx * wdx + wdz * wdz <= 100.0f) {
                            const f32 pdx = s_nav_pf_x - px, pdz = s_nav_pf_z - pz;
                            const f32 pd = sqrtf(pdx * pdx + pdz * pdz);
                            int advanced = -1;
                            /* ADVANCE FIRST, because it is the state leg9e was in: its throw was
                             * identical (46.7 u south-west) and it walked the SE passage, and the one
                             * state that differed was the LEG - 4/9 (186,-585), the passage point, while
                             * this arm is still on 2/9 (160,-545), behind the barrier. The leg the rail
                             * advances to is the one nearest the arm's point (data, not an index), and
                             * only a leg AHEAD of the current one can be chosen: an arm that could walk
                             * the rail backwards would be a different experiment. */
                            if (s_nav_postfree_adv && s_nav_wp_count > 0) {
                                int best = -1;
                                f32 bd = 1.0e9f;
                                for (int k = s_nav_wp_index; k < s_nav_wp_count; k++) {
                                    const f32 ddx = s_nav_wp_x[k] - s_nav_pf_x;
                                    const f32 ddz = s_nav_wp_z[k] - s_nav_pf_z;
                                    const f32 dd = sqrtf(ddx * ddx + ddz * ddz);
                                    if (dd < bd) { bd = dd; best = k; }
                                }
                                if (best > s_nav_wp_index && bd <= 20.0f) advanced = best;
                            }
                            s_nav_pf_n++;
                            printf("[Nav] f%d POSTFREE %d: WALL escape from (%.1f,%.1f) at (%.1f,%.1f) - "
                                   "leg %d/%d (%.1f,%.1f) d=%.1f err=%.1f hd=%.1f, passage "
                                   "(%.1f,%.1f) d=%.1f %s\n", frame, s_nav_pf_n,
                                   s_nav_sweep_ref_x, s_nav_sweep_ref_z, px, pz,
                                   s_nav_wp_index + 1, s_nav_wp_count, s_nav_tx, s_nav_tz,
                                   dist, err, s_nav_have_heading ? s_nav_heading : have,
                                   s_nav_pf_x, s_nav_pf_z, pd,
                                   s_nav_postfree_adv ? "(ADVANCE armed)" : "(window armed)");
                            if (advanced >= 0) {
                                /* The same reset the leg-advance block above performs, for the same
                                 * reason: a new leg must not inherit the old leg's escape, jam, sweep,
                                 * corridor phase or progress bookkeeping. */
                                const int from = s_nav_wp_index;
                                s_nav_wp_index = advanced;
                                s_nav_wp_advances++;
                                s_nav_wp_force = 0;
                                s_nav_cyc_count = 0;
                                s_nav_wp_from = frame;
                                s_nav_tx = s_nav_wp_x[s_nav_wp_index];
                                s_nav_tz = s_nav_wp_z[s_nav_wp_index];
                                dx = s_nav_tx - px; dz = s_nav_tz - pz;
                                dist = sqrtf(dx * dx + dz * dz);
                                const f32 pd2 = sqrtf((s_nav_tx - s_nav_pf_x) * (s_nav_tx - s_nav_pf_x) +
                                                      (s_nav_tz - s_nav_pf_z) * (s_nav_tz - s_nav_pf_z));
                                printf("[Nav] f%d POSTFREE advance: leg %d/%d -> %d/%d (%.1f,%.1f) "
                                       "r%.0f, %.1f from the passage point - the rail resumes there\n",
                                       frame, from + 1, s_nav_wp_count, s_nav_wp_index + 1,
                                       s_nav_wp_count, s_nav_tx, s_nav_tz,
                                       nav_wp_radius(s_nav_wp_index), pd2);
                                s_nav_mode = 0; s_nav_mode_frames = 0;
                                s_nav_dprev = 0.0f; s_nav_stagnant = 0;
                                s_nav_ref_x = px; s_nav_ref_z = pz; s_nav_ref_frames = 0;
                                s_nav_lat = 0.0f;
                                s_nav_sweep_on = 0;
                                s_nav_cor_turn = 0; s_nav_cor_hold = 0; s_nav_cor_ext = 0;
                                s_nav_cor_pend = 0; s_nav_cor_block = 0;
                                s_nav_cor_dref = dist; s_nav_cor_dframe = frame;
                                s_nav_hdg_leg = -1; s_nav_hdg_phase = 0; s_nav_hdg_active = 0;
                                s_nav_hdg_left = 0; s_nav_hdg_sx = 0.0f; s_nav_hdg_sy = 0.0f;
                                s_nav_jam_x = px; s_nav_jam_z = pz; s_nav_jam_frame = frame;
                                s_nav_pf_left = 0;   /* the leg IS the passage; no window is needed */
                            } else if (s_nav_postfree > 0) {
                                s_nav_pf_left = s_nav_postfree;
                                s_nav_pf_min_d = 1.0e9f;
                                printf("[Nav] f%d POSTFREE window: aim at (%.1f,%.1f) d=%.1f for %d "
                                       "frame(s); leg %d/%d keeps (%.1f,%.1f)\n", frame,
                                       s_nav_pf_x, s_nav_pf_z, pd, s_nav_postfree,
                                       s_nav_wp_index + 1, s_nav_wp_count, s_nav_tx, s_nav_tz);
                            }
                            fflush(stdout);
                        }
                    }
                    /* THE WALL FLIP ARMS HERE (5z 27cn 30), after the retarget so it owns the lateral
                     * even when the rail was just advanced. `err` is the error the law was steering on
                     * at the release, and negating the sign is the whole decision: the side that walked
                     * him into the wall is barred for the 60 frames that follow. */
                    if (s_nav_wall_flip) {
                        const f32 fdx = s_nav_sweep_ref_x - 171.1f, fdz = s_nav_sweep_ref_z + 482.9f;
                        /* ONE SHOT BY DEFAULT (2026-11-26, 5z 27cn 33). §27cn 31 measured the flip as a
                         * local positive on the FIRST throw and a self-defeat after that: it negates the
                         * side at every free, so the third window is the away side again and the wall
                         * loop re-forms. `=2` keeps that measured every-free behaviour as its own arm. */
                        if (fdx * fdx + fdz * fdz <= 100.0f && (s_nav_wall_flip == 2 || s_nav_wall_flips == 0)) {
                            s_nav_sign_pre_flip = s_nav_sign;
                            s_nav_sign = -s_nav_sign;
                            s_nav_lat = (fabsf(err) > s_nav_deadband) ? (f32)s_nav_sign : 0.0f;
                            s_nav_wall_flips++;
                            printf("[Nav] f%d WALLFLIP %d (%s): at (%.1f,%.1f) err %.1f - sign -> %d, "
                                   "lateral %+.0f (the side that walked him in is barred for the window)\n",
                                   frame, s_nav_wall_flips,
                                   s_nav_wall_flip >= 3 ? "one shot + hold"
                                    : (s_nav_wall_flip >= 2 ? "every free" : "one shot"),
                                   px, pz, err, s_nav_sign, s_nav_lat);
                            /* THE HELD SIDE (2026-11-26, 5z 27cn 34). Flip once, then lock the stick to
                             * the flipped side for n frames: §27cn 33 measured that the first window is
                             * won by the flip and the second is lost to the 60-frame re-decision, so
                             * this grade removes the re-decision instead of changing its rule. */
                            if (s_nav_wall_flip >= 3 && s_nav_flip_hold > 0) {
                                s_nav_flip_side = s_nav_sign;
                                s_nav_flip_left = s_nav_flip_hold;
                                s_nav_flip_next = frame + 60;
                                s_nav_flip_closed = 0;
                                s_nav_flip_dwelt = 0;
                                printf("[Nav] f%d WALLHOLD armed: side %+d written on every poll for %d "
                                       "frame(s) from (%.1f,%.1f) - no 60-frame decision can negate it\n",
                                       frame, s_nav_flip_side, s_nav_flip_left, px, pz);
                            }
                            fflush(stdout);
                        }
                    }
                    /* IGNORE THE WALL ARMS HERE (5z 27cn 30, second shape): the straight run starts on
                     * the free frame itself, so the throw is not curved back in at all. */
                    if (s_nav_pf_straight > 0) {
                        const f32 sdx = s_nav_sweep_ref_x - 171.1f, sdz = s_nav_sweep_ref_z + 482.9f;
                        if (sdx * sdx + sdz * sdz <= 100.0f) {
                            s_nav_pf_str_left = s_nav_pf_straight;
                            s_nav_pf_str_armed = s_nav_pf_straight;
                            printf("[Nav] f%d POSTFREE straight %d frame(s) from (%.1f,%.1f) - the law's "
                                   "lateral is off until it ends\n", frame, s_nav_pf_straight, px, pz);
                            fflush(stdout);
                        }
                    }
                } else {
                    s_nav_sweep_ref_x = px; s_nav_sweep_ref_z = pz;
                    s_nav_sweep_ref_frame = frame;
                }
            }
            if (s_nav_sweep_on && s_nav_sweep_frames >= 1200) {
                printf("[Nav] f%d sweep GAVE UP after %d frames at (%.1f,%.1f) - back to the leg law\n",
                       frame, s_nav_sweep_frames, px, pz);
                fflush(stdout);
                s_nav_sweep_on = 0;
                s_nav_sweeps++;
                s_nav_jam_x = px; s_nav_jam_z = pz; s_nav_jam_frame = frame;
            }
        }
    }

    /* stuck / mode machine, advanced once per frame */
    if (first) s_nav_mode_frames++;
    if (s_nav_mode == 0 && first && !s_nav_hdg_active) {
        s_nav_ref_frames++;
        /* PROGRESS-BASED, NOT BEARING-GATED (rewritten after p8_drive3, 5z 27bd). The first version
         * only called it stuck when |err| < 30, so a character grinding a wall with a large bearing
         * error never backed out and the controller just reversed the stick every 60 frames. What
         * matters is that he is not GOING anywhere: 6 units over 240 frames is a stall whatever the
         * bearing says. */
        if (s_nav_ref_frames >= 240) {
            f32 moved = sqrtf((px - s_nav_ref_x) * (px - s_nav_ref_x) +
                              (pz - s_nav_ref_z) * (pz - s_nav_ref_z));
            if (moved < 6.0f) {
                s_nav_mode = 1;
                s_nav_mode_frames = 0;
                printf("[Nav] f%d STUCK at (%.1f,%.1f) - moved %.1f in 240 - backing out\n",
                       frame, px, pz, moved);
                fflush(stdout);
            }
            s_nav_ref_x = px; s_nav_ref_z = pz; s_nav_ref_frames = 0;
        }
    }

    f32 sx = 0.0f, sy = 0.0f, srx = 0.0f, sry = 0.0f;
    if (s_nav_mode == 1) {
        sy = -1.0f;                                  /* LDOWN: back away from the wall */
        if (first && s_nav_mode_frames >= 90) { s_nav_mode = 2; s_nav_mode_frames = 0; }
    } else if (s_nav_mode == 2) {
        /* A FIXED-DIRECTION TURN, ALTERNATING BETWEEN ESCAPES. Turning "toward the target" after a
         * stall is what kept p8_drive3 in the same pocket: the target bearing did not change, so the
         * escape re-created the state it escaped from. Alternating the side explores instead. */
        srx = 0.0f;
        sx = (f32)s_nav_escape_dir;
        sy = 0.0f;
        if (first && s_nav_mode_frames >= 110) {
            s_nav_mode = 0;
            s_nav_mode_frames = 0;
            s_nav_escape_dir = -s_nav_escape_dir;
            s_nav_dprev = 0.0f;   /* re-seed the progress arm: the escape changed the distance */
        }
    } else if (s_nav_corridor == 1 && !s_nav_cor_dead && !s_nav_sweep_on) {
        /* THE CORRIDOR LAW, v5 (5z 27bp-27bq): TURN, MEASURE, STRAIGHT, plus a PROGRESS GUARD.
         *
         * WHY EACH PIECE (every one of them is a measurement, not a design taste):
         *  - TURN is pure open loop on the measured IN-PLACE rate (~2.2 deg/frame; 38 frames -> 76.2,
         *    31 -> 73.9, 45 -> 118.5, 69 -> 174.2). v3's lagged early stop overshot by ~26 deg because
         *    hd is a 24-frame estimate, so the budget IS the control now.
         *  - MEASURE is not a fixed wait: the turn's result is judged on the FIRST hd window that starts
         *    after the turn ended (0-24 frames, deadline 45), which is 15-20 frames cheaper per turn than
         *    v4's fixed 30 (+12+12 extensions) at 201 turns per run.
         *  - STRAIGHT holds LUP with no lateral until |err| clears the deadband by 4 deg for 4 frames.
         *  - the PROGRESS GUARD is the one thing the old progress arm did better: a wall stops the
         *    translation without changing the bearing, and `p8_drive18` spends 1 200 frames at 0.05
         *    u/frame with |err| < 10 because of it. If the distance to the current waypoint has not
         *    fallen by 10 units in 150 frames, back away for 45 frames (27bb: LDOWN is what frees him)
         *    and resume.
         * The polarity prior is `sx = -1` for a heading that must increase (measured: a 31-frame turn
         * took err -66.8 -> +6.7), and a flip needs a >= 40 deg error, a >= 30 deg wrong-way delta and
         * >= 10 units of displacement - a wall deflects the PATH without deflecting the stick. */
        if (first && s_nav_cor_skirt > 0) s_nav_cor_skirt--;
        if ((s_nav_cycle != 0 || s_nav_avoid) && first && frame % 300 == 0) {
            int cyc = 0;
            for (int k = 0; k < s_nav_cyc_n; k++) {
                if (frame - s_nav_cyc_f[k] < 1500) continue;
                if (sqrtf((px - s_nav_cyc_x[k]) * (px - s_nav_cyc_x[k]) +
                          (pz - s_nav_cyc_z[k]) * (pz - s_nav_cyc_z[k])) < 25.0f) { cyc = 1; break; }
            }
            s_nav_cyc_x[s_nav_cyc_i] = px; s_nav_cyc_z[s_nav_cyc_i] = pz; s_nav_cyc_f[s_nav_cyc_i] = frame;
            s_nav_cyc_i = (s_nav_cyc_i + 1) % TLS_NAV_CYC_MAX;
            if (s_nav_cyc_n < TLS_NAV_CYC_MAX) s_nav_cyc_n++;
            /* THE MEMORY (5z 27bt): a cycle is a PLACE, and it is remembered whether or not the
             * breaker's own actions are armed - `TLS_NAV_AVOID=1` is the arm that steers around it,
             * `TLS_NAV_CYCLE` decides what the breaker does about it. */
            if (cyc && s_nav_avoid) {
                int found = -1;
                for (int b = 0; b < s_nav_bad_n; b++) {
                    const f32 bx = px - s_nav_bad_x[b], bz = pz - s_nav_bad_z[b];
                    if (bx * bx + bz * bz < 625.0f) { found = b; break; }
                }
                if (found < 0) {
                    found = s_nav_bad_i;
                    s_nav_bad_x[found] = px; s_nav_bad_z[found] = pz;
                    s_nav_bad_i = (s_nav_bad_i + 1) % TLS_NAV_BAD_MAX;
                    if (s_nav_bad_n < TLS_NAV_BAD_MAX) s_nav_bad_n++;
                    printf("[Nav] f%d REMEMBER: (%.1f,%.1f) has trapped him - %d place(s) known\n",
                           frame, px, pz, s_nav_bad_n);
                    fflush(stdout);
                }
                s_nav_bad_f[found] = frame;
            }
            if (cyc && s_nav_cycle != 0 && frame - s_nav_cyc_report > 600) {
                s_nav_cyc_report = frame;
                s_nav_cyc_count++;
                /* 2026-11-21: this line used to say "advancing the waypoint" whenever the count was
                 * >= 2, WHETHER OR NOT the arm could advance - so a skirt-only run (the default)
                 * printed an advance it never made and the CYCLE line stopped being the tell it
                 * exists to be. Print what the branch below will actually do. */
                const int will_advance = (s_nav_cycle >= 2 && s_nav_cyc_count >= 2 && s_nav_wp_count > 0 &&
                                          s_nav_wp_index < s_nav_wp_count - 1);
                /* Three separate reasons a CYCLE does NOT advance, and they must read differently:
                 * the skirt-only arm (this arm never advances), the first cycle of the advance arm
                 * (by design the first cycle only skirts), and the advance arm's last leg (there is
                 * nothing to advance to). Collapsing the first two into "last leg" was the first
                 * version of this fix and it read as "the route is exhausted" on leg 1. */
                const char* what =
                    will_advance ? "advancing the waypoint, this point is not reachable this way"
                    : (s_nav_cycle < 2) ? "110 deg skirt for 300 frames (skirt-only arm)"
                    : (s_nav_cyc_count < 2) ? "first cycle: 110 deg skirt for 300 frames"
                    : "last leg: 110 deg skirt for 300 frames (nothing to advance to)";
                printf("[Nav] f%d CYCLE %d: back at (%.1f,%.1f) - %s\n", frame, s_nav_cyc_count, px, pz, what);
                fflush(stdout);
                if (will_advance) {
                    s_nav_wp_force = 1;
                } else {
                    s_nav_cor_skirt = 300;
                    s_nav_cor_skirt_dir = -s_nav_cor_skirt_dir;
                    s_nav_cor_skirt_deg = 110.0f;
                }
            }
        }
        /* THE BAD-POINT MEMORY'S HEADING (5z 27bt): the bearing to the target, repelled by every
         * remembered place within `r`. The offset is computed as an ANGLE from `want`, so it is added
         * in the same convention the law already adds its skirt to - and with TLS_NAV_AVOID unset the
         * block is skipped and the law is 27bp's exactly (the A/B arm). */
        f32 avoid = 0.0f;
        if (s_nav_avoid && s_nav_bad_n > 0 && dist > 1.0f) {
            f32 ax = dx / dist, az = dz / dist;
            for (int b = 0; b < s_nav_bad_n; b++) {
                if (frame - s_nav_bad_f[b] > 20000) continue;
                const f32 rx = px - s_nav_bad_x[b], rz = pz - s_nav_bad_z[b];
                const f32 d2 = rx * rx + rz * rz;
                if (d2 > s_nav_avoid_r * s_nav_avoid_r) continue;
                const f32 d = sqrtf(d2);
                /* A FIXED-magnitude field, not a 1/d one. The first version divided by (d + 0.5),
                 * which is negligible exactly where the detour has to happen: at d = 25 of R = 40 it
                 * contributed 0.02 against the bearing's 1.0, so `nav_av1` moved the path but not the
                 * route (same legs, same closest approach). Now the push is K*(1 - d/R) units against
                 * a unit bearing - ~48 deg at d = 20 - and it decays smoothly to zero at R. */
                const f32 w = (1.0f - d / s_nav_avoid_r) * s_nav_avoid_k;
                const f32 inv = 1.0f / (d > 0.5f ? d : 0.5f);
                ax += w * rx * inv; az += w * rz * inv;
            }
            const f32 alen = sqrtf(ax * ax + az * az);
            if (alen > 0.05f) {
                avoid = nav_wrap_deg(atan2f(ax, az) * 57.2957795f - want);
                if (fabsf(avoid) > 90.0f) avoid = (avoid > 0.0f) ? 90.0f : -90.0f;
            }
            if (fabsf(avoid) >= 5.0f && (fabsf(s_nav_avoid_last) < 5.0f || frame - s_nav_avoid_logf >= 900)) {
                printf("[Nav] f%d AVOID: %.0f deg off the bearing to (%.1f,%.1f) - %d place(s) known\n",
                       frame, avoid, s_nav_tx, s_nav_tz, s_nav_bad_n);
                fflush(stdout);
                s_nav_avoid_logf = frame;
            }
            s_nav_avoid_last = avoid;
        }
        const f32 want_eff = want + (f32)(s_nav_cor_skirt > 0 ? s_nav_cor_skirt_dir : 0) * s_nav_cor_skirt_deg + avoid;
        const f32 e = nav_wrap_deg(want_eff - (s_nav_have_heading ? s_nav_heading : have));
        const int fresh = s_nav_have_heading && (frame - s_nav_heading_frame) <= 30;
        if (s_nav_cor_dframe < 0) { s_nav_cor_dref = dist; s_nav_cor_dframe = frame; }
        if (first && frame - s_nav_cor_dframe >= 150) {
            const f32 gain = s_nav_cor_dref - dist;
            if (gain < 10.0f && !s_nav_cor_block && s_nav_cor_turn == 0 && s_nav_cor_pend == 0) {
                s_nav_cor_block = 45;
                printf("[Nav] f%d NO PROGRESS: %.1f units in 150 (d=%.1f, |err| %.1f) - backing away %d frames\n",
                       frame, gain, dist, fabsf(e), s_nav_cor_block);
                fflush(stdout);
            }
            s_nav_cor_dref = dist;
            s_nav_cor_dframe = frame;
        }
        if (first && s_nav_cor_block > 0) s_nav_cor_block--;
        if (first && s_nav_cor_turn > 0) {
            s_nav_cor_used++;
            if (--s_nav_cor_turn == 0) { s_nav_cor_pend = 1; s_nav_cor_pendf = frame; }
        }
        if (s_nav_cor_pend && s_nav_cor_turn == 0 && first) {
            if (s_nav_heading_frame > s_nav_cor_pendf) {
                const f32 hd_now = s_nav_have_heading ? s_nav_heading : have;
                const f32 delta = nav_wrap_deg(hd_now - s_nav_cor_hd0);
                const f32 moved = sqrtf((px - s_nav_cor_px0) * (px - s_nav_cor_px0) +
                                        (pz - s_nav_cor_pz0) * (pz - s_nav_cor_pz0));
                const int huge = fabsf(delta) > 2.5f * (f32)s_nav_cor_used + 15.0f;
                s_nav_cor_pend = 0;
                s_nav_cor_ext = 0;
                if (fabsf(delta) < 2.0f && moved < 4.0f) {
                    printf("[Nav] f%d TURN: no motion (%.1f units, hd %.1f) - this is a jam, the sweep handles it\n",
                           frame, moved, delta);
                } else if (huge) {
                    printf("[Nav] f%d TURN measurement unusable: hd moved %.1f deg in %d frames - the scene, not this turn\n",
                           frame, delta, s_nav_cor_used);
                } else if (fabsf(delta) < 3.0f && moved >= 10.0f) {
                    if (++s_nav_cor_bad >= 3) {
                        s_nav_cor_dead = 1;
                        printf("[Nav] f%d TURN moved the heading %.1f deg on THREE turns while he travelled - "
                               "the stick does not turn him; corridor law DISABLED, the leg law steers\n",
                               frame, delta);
                    } else {
                        printf("[Nav] f%d TURN moved the heading %.1f deg in %d frames (%.1f units) - retrying\n",
                               frame, delta, s_nav_cor_used, moved);
                    }
                } else if (delta * (f32)s_nav_cor_dir < -15.0f && fabsf(s_nav_cor_err0) >= 40.0f &&
                           moved >= 10.0f && s_nav_cor_flips < 1) {
                    s_nav_cor_sign = -s_nav_cor_sign;
                    s_nav_cor_flips++;
                    s_nav_cor_hold = 4;   /* re-issue the turn immediately, with the new sign */
                    printf("[Nav] f%d TURN went %.1f deg the WRONG way for a %.1f deg error (%.1f units): stick polarity -> %d\n",
                           frame, delta, s_nav_cor_err0, moved, s_nav_cor_sign);
                } else {
                    s_nav_cor_bad = 0;
                    if (fabsf(delta) >= 15.0f && delta * (f32)s_nav_cor_dir > 0.0f) {
                        const f32 rm = fabsf(delta) / (f32)(s_nav_cor_used > 0 ? s_nav_cor_used : 1);
                        if (rm > 0.15f && rm < 4.0f) {
                            s_nav_rate = 0.7f * s_nav_rate + 0.3f * rm;
                            s_nav_rate_n++;
                        }
                    }
                    printf("[Nav] f%d TURN ok: %d/%d frames, hd %.1f -> %.1f (%.1f deg, %.2f deg/frame), err %.1f -> %.1f (rate %.2f)\n",
                           frame, s_nav_cor_used, s_nav_cor_frames, s_nav_cor_hd0, hd_now, delta,
                           fabsf(delta) / (f32)(s_nav_cor_used > 0 ? s_nav_cor_used : 1),
                           s_nav_cor_err0, e, s_nav_rate);
                }
                fflush(stdout);
            } else if (frame - s_nav_cor_pendf > 45) {
                s_nav_cor_pend = 0;
                printf("[Nav] f%d TURN judgement dropped: hd did not update in %d frames\n",
                       frame, frame - s_nav_cor_pendf);
                fflush(stdout);
            }
        }
        if (s_nav_cor_turn == 0 && s_nav_cor_pend == 0 && s_nav_cor_block == 0) {
            if (fresh && fabsf(e) > s_nav_cor_db + 4.0f) {
                if (++s_nav_cor_hold >= 4) {
                    s_nav_cor_dir = (e > 0.0f) ? 1 : -1;
                    s_nav_cor_err0 = e;
                    s_nav_cor_hd0 = s_nav_heading;
                    s_nav_cor_px0 = px; s_nav_cor_pz0 = pz;
                    s_nav_cor_frames = (int)ceilf(fabsf(e) / (s_nav_rate > 0.2f ? s_nav_rate : 2.2f));
                    if (s_nav_cor_frames < 4) s_nav_cor_frames = 4;
                    if (s_nav_cor_frames > 240) s_nav_cor_frames = 240;
                    s_nav_cor_turn = s_nav_cor_frames;
                    s_nav_cor_used = 0;
                    s_nav_cor_hold = 0;
                    s_nav_cor_ext = 0;
                    if (++s_nav_cor_turns <= 30 || (s_nav_cor_turns % 25) == 0) {
                        printf("[Nav] f%d TURN %d frame(s) for err %.1f at (%.1f,%.1f) hd %.1f - rate %.2f, dir %d, sign %d\n",
                               frame, s_nav_cor_frames, e, px, pz, s_nav_cor_hd0, s_nav_rate,
                               s_nav_cor_dir, s_nav_cor_sign);
                        fflush(stdout);
                    }
                }
            } else {
                s_nav_cor_hold = 0;
            }
        }
        if (s_nav_cor_block > 0) {
            sy = -1.0f;                      /* LDOWN: back away from whatever stopped him */
            sx = 0.0f;
        } else if (s_nav_cor_turn > 0) {
            sy = 0.0f;
            sx = (f32)(s_nav_cor_dir * s_nav_cor_sign);
        } else {
            sy = 1.0f;                       /* straight, including MEASURE */
            sx = 0.0f;
        }
    } else {
        /* LEFT-stick curvature, not the camera (re-written after p8_ctl1 measured it, 5z 27bc).
         * Holding LRIGHT from a run turned the character through ~271 degrees in 300 frames while
         * the camera followed him, and that observation is independent of WHICH frame the stick is
         * read in: camera-relative "run to the right" and character-relative "turn right while
         * running" curve the track the same way, so a curvature controller works under either model
         * - which is exactly what is still unknown. The RIGHT stick left the player still in 200
         * measured frames, so it is the camera's and this controller does not fight it. */
        sy = 1.0f;
        if (s_nav_progress < 0) s_nav_progress = getenv("TLS_NAV_PROGRESS") ? 1 : 0;
        if (s_nav_progress) {
            /* PROGRESS ARM (TLS_NAV_PROGRESS=1): the SIDE is chosen by whether the distance fell.
             * Every 60 frames: a loss (> 0.5 units farther) flips the side; three flat windows in a
             * row (no gain, no loss) is a wall, and the wall escape is the existing mode-2 turn. The
             * heading still decides WHETHER to turn, so a straight run to the target keeps sx = 0. */
            if (first && (frame % 60) == 0 && !s_nav_hdg_active) {
                int forced = 0;
                const f32 ae = fabsf(err);
                const f32 moved = s_nav_pseeded
                                      ? sqrtf((px - s_nav_px) * (px - s_nav_px) +
                                              (pz - s_nav_pz) * (pz - s_nav_pz))
                                      : 0.0f;
                if (s_nav_dprev > 0.0f) {
                    f32 dd = s_nav_dprev - dist;      /* > 0: closer than 60 frames ago */
                    if (dd < -0.5f) {
                        /* THE ONE FLIP RULE (27cl). See s_nav_flip's comment: a regression in the
                         * first 60 frames of a turn is the arc's own cost, so it is evidence the
                         * side is wrong only when the side is NOT closing |err|. VARIANT 2 adds the
                         * displacement guard, because the measured v1 holds all fired while he was
                         * JAMMED - 0.0 units in 180 frames - where |err| closes from the heading
                         * estimate drifting, not from the side working. */
                        const int mid_arc = s_nav_flip >= 1 && s_nav_flip <= 3 &&
                                            (ae > s_nav_deadband) &&
                                            (s_nav_eprev > 0.0f) &&
                                            (s_nav_eprev - ae > s_nav_flip_err) &&
                                            (s_nav_flip < 2 || moved >= s_nav_flip_move);
                        if (mid_arc) {
                            if (s_nav_flip_holds < 12 || (s_nav_flip_holds % 10) == 0) {
                                printf("[Nav] f%d flip HELD (#%d): dist %.1f -> %.1f regressed, "
                                       "|err| %.1f -> %.1f closing, moved %.1f - the arc is not a wrong side\n",
                                       frame, s_nav_flip_holds + 1, s_nav_dprev, dist, s_nav_eprev, ae,
                                       moved);
                                fflush(stdout);
                            }
                            s_nav_flip_holds++;
                        } else {
                            s_nav_sign = -s_nav_sign;
                        }
                        s_nav_stagnant = 0;
                    } else if (dd <= 0.5f) {
                        if (++s_nav_stagnant >= 3) {
                            s_nav_mode = 2;
                            s_nav_mode_frames = 0;
                            s_nav_stagnant = 0;
                            s_nav_dprev = 0.0f;
                            s_nav_eprev = 0.0f;   /* the escape changes both signals: re-seed */
                            forced = 1;
                        }
                    } else {
                        s_nav_stagnant = 0;
                    }
                }
                if (forced) {
                    s_nav_lat = 0.0f;
                    s_nav_tb_left = -1;
                } else {
                    s_nav_dprev = dist;
                    s_nav_lat = (fabsf(err) > s_nav_deadband) ? (f32)s_nav_sign : 0.0f;
                    s_nav_err0p = err;   /* the bearing when this side was latched (variant 3) */
                    /* VARIANT 5 sizes the lateral to the error it is nulling. Only the FRAMES are new;
                     * which side it turns is still the recorded law's distance decision. */
                    s_nav_tb_left = -1;
                    if (s_nav_flip >= 5 && s_nav_lat != 0.0f) {
                        const f32 rate = (s_nav_walk_rate > 0.2f) ? s_nav_walk_rate : 1.0f;
                        int b = (int)ceilf(ae / rate);
                        if (b < 2) b = 2;
                        if (b > 60) b = 60;
                        s_nav_tb_left = b;
                    }
                }
                s_nav_eprev = forced ? 0.0f : ae;
                s_nav_px = px; s_nav_pz = pz; s_nav_pseeded = 1;
            }
            /* VARIANT 3's PER-FRAME STOP (27cl). The side stays the distance test's decision, but the
             * latched lateral is released on the FRAME the bearing is crossed instead of at the next
             * 60-frame decision. Why it is needed, measured: `flipy_err2` turns from `err +106` to
             * `err -106` inside two windows (f19 040 -> f19 220) and from `err +20.5` to `-61.1` in
             * one (f19 640 -> f19 700), because the in-place rate is ~2.2 deg/frame - so a 60-frame
             * latch sweeps ~130 deg against a 12-deg deadband and CANNOT stop on the bearing. The
             * overshoot is not the side being wrong; it is the latch being three times coarser than
             * the thing it is trying to null. */
            if ((s_nav_flip == 3 || s_nav_flip == 4) && s_nav_lat != 0.0f) {
                const int crossed = (s_nav_err0p > 0.0f) ? (err < 0.0f) : (err > 0.0f);
                if (crossed || fabsf(err) <= s_nav_deadband) {
                    if (s_nav_v3_stops < 12 || (s_nav_v3_stops % 25) == 0) {
                        printf("[Nav] f%d lateral RELEASED (#%d): err %.1f -> %.1f - the bearing is crossed\n",
                               frame, s_nav_v3_stops + 1, s_nav_err0p, err);
                        fflush(stdout);
                    }
                    s_nav_v3_stops++;
                    s_nav_lat = 0.0f;
                }
            }
            /* VARIANT 5's TURN BUDGET (27cl's samples named it). The lateral is held for the frames the
             * measured rate needs to null the |err| it was armed on, then released and the character
             * WALKS STRAIGHT for the rest of the window. Nothing about the side changes; only how long
             * it is applied, which is the thing a 60-frame latch cannot express. */
            if (s_nav_flip >= 5 && s_nav_lat != 0.0f) {
                if (s_nav_tb_left > 0) {
                    s_nav_tb_left--;
                } else if (s_nav_tb_left == 0) {
                    s_nav_tb_left = -1;
                    s_nav_lat = 0.0f;
                    if (s_nav_tb_releases < 12 || (s_nav_tb_releases % 25) == 0) {
                        printf("[Nav] f%d budget SPENT (#%d): lateral off, err %.1f - walking straight\n",
                               frame, s_nav_tb_releases + 1, err);
                        fflush(stdout);
                    }
                    s_nav_tb_releases++;
                }
            }
            sx = s_nav_lat;
        } else {
        /* The lateral decision is HELD for 20 frames: at 60 Hz a bang-bang stick on a noisy heading
         * estimate reverses every sample and the character vibrates instead of turning (p8_drive3). */
        if (first && (frame % 20) == 0) {
            s_nav_lat = (fabsf(err) > s_nav_deadband)
                            ? (f32)(err > 0.0f ? -s_nav_sign : s_nav_sign) : 0.0f;
        }
        sx = s_nav_lat;
        /* the one-bit learner: 90 frames of a commanded lateral turn must reduce |err|; if it did
         * not, the stick's yaw sign is the other way round and the controller flips it once. */
        if (sx != 0.0f) {
            if (s_nav_turn_dir == 0) { s_nav_turn_dir = (int)sx; s_nav_turn_frames = 0;
                                       s_nav_turn_err0 = fabsf(err); }
            if (first) s_nav_turn_frames++;
            if (first && !s_nav_learned && s_nav_turn_frames == 90) {
                s_nav_learned = 1;
                if (fabsf(err) > s_nav_turn_err0 - 1.0f) {
                    s_nav_sign = -s_nav_sign;
                    printf("[Nav] f%d turn did not reduce |err| (%.1f -> %.1f): flipping sign to %d\n",
                           frame, s_nav_turn_err0, fabsf(err), s_nav_sign);
                    fflush(stdout);
                }
            }
        } else {
            s_nav_turn_dir = 0; s_nav_turn_frames = 0;
        }
        }
    }

    /* THE CAMERA-RELATIVE LAW (5z 27bm): rotate the CAMERA to the target's bearing with the right
     * stick and hold LUP with no lateral input, so the heading is set by a control the law does not
     * have to curve the character with. `have` is the camera's own forward from the view matrix, so
     * `err` is exactly the camera's bearing error; the deadband is shared with the leg law. */
    if (s_nav_camera == 1) {
        sx = 0.0f;
        s_nav_lat = 0.0f;
        if (s_nav_mode == 1) {
            /* the same back-out the leg law uses, and it does not need the camera */
            sy = -1.0f; srx = 0.0f;
            s_nav_cam_frames = 0;
        } else if (s_nav_mode == 2) {
            /* the escape is a CAMERA rotation here, so the character keeps walking while the view
             * sweeps - the whole point of this law is that the character is never asked to turn. */
            sy = 0.0f; srx = (f32)(s_nav_escape_dir * s_nav_cam_sign);
            s_nav_cam_frames = 0;
        } else {
            const f32 cerr = nav_wrap_deg(want - have);
            sy = 1.0f;
            srx = (fabsf(cerr) > s_nav_deadband)
                      ? (f32)((cerr > 0.0f ? -1.0f : 1.0f) * s_nav_cam_sign) : 0.0f;
            /* the same one-bit learner the lateral law has: 90 frames of camera rotation must reduce
             * |cerr|, or the right stick's polarity is the other way round. */
            if (srx != 0.0f) {
                if (s_nav_cam_frames == 0) s_nav_cam_err0 = fabsf(cerr);
                if (first) s_nav_cam_frames++;
                if (first && !s_nav_cam_learned && s_nav_cam_frames == 90) {
                    s_nav_cam_learned = 1;
                    if (fabsf(cerr) > s_nav_cam_err0 - 1.0f) {
                        s_nav_cam_sign = -s_nav_cam_sign;
                        printf("[Nav] f%d camera turn did not reduce |err| (%.1f -> %.1f): sign %d\n",
                               frame, s_nav_cam_err0, fabsf(cerr), s_nav_cam_sign);
                        fflush(stdout);
                    }
                }
            } else {
                s_nav_cam_frames = 0;
            }
        }
    }

    /* THE SPIRAL SWEEP OVERRIDES THE LEG LAW while it runs (5z 27bk): forward plus a 45-frame turn,
     * then 75 frames straight, repeated. Every cycle ends at a new heading, which is the one thing
     * the bang-bang lateral decision cannot do. */
    if (s_nav_sweep_on) {
        const int period = s_nav_sweep_turn + s_nav_sweep_straight + s_nav_sweep_back;
        const int ph = (period > 0) ? (s_nav_sweep_frames % period) : 0;
        /* forward+turn, then forward straight, then - if the back phase is armed - BACK out. The
         * back phase is what a cul-de-sac needs (see the s_nav_sweep_back comment). */
        if (s_nav_sweep_back > 0 && ph >= s_nav_sweep_turn + s_nav_sweep_straight) {
            sy = -1.0f;
            sx = 0.0f;
        } else {
            sy = 1.0f;
            sx = (ph < s_nav_sweep_turn) ? (f32)s_nav_sweep_dir : 0.0f;
        }
        s_nav_mode = 0;
        s_nav_mode_frames = 0;
        /* The sweep owns the stick: any corridor turn in flight is void (5z 27bo). */
        s_nav_cor_turn = 0;
        s_nav_cor_hold = 0;
        s_nav_cor_block = 0;
    }

    /* THE HEADING LEG OWNS THE STICK while a phase runs (27cn, THE HEADING LEG above). Placed LAST
     * so neither the leg law, the corridor law, the camera arm nor the sweep can overwrite the
     * gesture: those still run (they are where the leg falls back to), their output is discarded. */
    if (s_nav_hdg_active) {
        sx = s_nav_hdg_sx;
        sy = s_nav_hdg_sy;
        srx = 0.0f;
        s_nav_lat = 0.0f;
    }

    /* THE WALL HOLD (2026-11-25, 5z 27cn 28; opt-in `TLS_NAV_WALL_HOLD=1`, default OFF). The per-frame
     * trace measured why the wall at (171.1,-482.9) never becomes a jam: the law's held lateral turns
     * the character in place at ~0.6 deg/frame, and at yaw ~81-82 the push becomes tangential and the
     * game walks him off the wall in 87-132 frames - short of the 180-frame JAM window. Removing the
     * lateral inside 4 units of that coordinate stops the yaw approaching the tangent, so the freeze can
     * outlast a window (the JAM then fires and the sweep - leg9e's pin-holder - takes over). It never
     * runs during a sweep and never overrides the heading leg. */
    if (s_nav_wall_hold && !s_nav_sweep_on && !s_nav_hdg_active) {
        f32 whx = px - 171.1f, whz = pz + 482.9f;
        if (whx * whx + whz * whz <= 16.0f) sx = 0.0f;
    }

    /* THE HELD SIDE (2026-11-26, 5z 27cn 34; part of `TLS_NAV_WALL_FLIP=3`). While the hold runs, the law's
     * lateral is replaced by the side the flip chose - on every poll, because the pad is written ~2.15 times
     * per guest frame and a `first`-gated override is undone by the next one (5z 27bc, the same trap §27cn 32
     * documented). `err` still decides WHETHER a lateral is wanted: with the bearing inside the deadband the
     * law would be walking straight and the hold does not invent a turn. A sweep or the heading leg owns the
     * pad while it runs, and the hold waits for it without spending frames, so the count is frames of actual
     * control. This block sits after the wall hold on purpose: the flip that starts a hold came off the wall,
     * and the wall hold's `sx = 0` would otherwise cancel it on the frames he is still near the coordinate. */
    if (s_nav_flip_left > 0 && !s_nav_sweep_on && !s_nav_hdg_active) {
        /* THE HOLD'S RELEASE (5z 27cn 35-37). See the arm's comment at the statics: the hold's side was chosen
         * for the bearing at the throw, so it is only meaningful while that bearing is the one the law would
         * still be steering on. When `|err|` re-opens after a DWELL inside the deadband, the held side is the
         * away side for the target the rail now has - at the measured landing it is leg 4/9, the passage. The
         * dwell LATCHES (§27cn 36-37: a crossing is not a dwell, and the dwell's own re-open is gradual), the
         * polarity the flip overwrote is put back, the law's 20-frame lateral latch is refreshed so "the
         * recorded law resumes" is true on this frame and not 19 frames later, and the bookkeeping restarts so
         * the law's distance test does not judge the hold's motion. */
        int released = 0;
        if (first) {
            if (fabsf(err) <= s_nav_deadband) {
                if (s_nav_flip_closed < 1000000) s_nav_flip_closed++;
                if (s_nav_flip_closed >= 30) s_nav_flip_dwelt = 1;
            } else {
                s_nav_flip_closed = 0;
            }
            if (s_nav_flip_release > 0 && s_nav_flip_dwelt &&
                fabsf(err) > (f32)s_nav_flip_release) released = 1;
        }
        if (released) {
            const f32 rdx = s_nav_tx - px, rdz = s_nav_tz - pz;
            s_nav_sign = s_nav_sign_pre_flip;
            s_nav_lat = (fabsf(err) > s_nav_deadband)
                            ? (f32)(err > 0.0f ? -s_nav_sign : s_nav_sign) : 0.0f;
            sx = s_nav_lat;
            printf("[Nav] f%d WALLHOLD RELEASE at (%.1f,%.1f): |err| %.1f re-opened past %d after a "
                   "dwell inside the deadband, %d frame(s) of the hold unspent - polarity restored to %+d, "
                   "lateral %+.0f, the recorded law resumes, d(leg)=%.1f\n", frame, px, pz, fabsf(err),
                   s_nav_flip_release, s_nav_flip_left, s_nav_sign, sx, sqrtf(rdx * rdx + rdz * rdz));
            /* THE HEADING LEG AT THE RELEASE (5z 27cn 38). The polarity is restored in BOTH cases, so this
             * arm differs from §27cn 37 by exactly one thing: who gets the stick on this frame. The heading
             * leg's own machine (which runs earlier in the frame, so it takes over on the NEXT one) cancels a
             * gesture whenever the leg it is armed on changes - and the leg just changed on this very frame,
             * because the advance is what produced the re-open - so `s_nav_hdg_leg` is set to the NEW index
             * here, or the arm would be cancelled before its first poll. */
            if (s_nav_hdg_atr > 0) {
                const f32 hdr = s_nav_have_heading ? s_nav_heading : 0.0f;
                s_nav_hdg_leg = s_nav_wp_index;
                nav_hdg_arm(frame, px, pz, s_nav_tx, s_nav_tz, (f32)s_nav_hdg_atr, hdr,
                            s_nav_wp_index + 1, s_nav_wp_count);
            }
            /* WALK OUT OF THE RELEASE (5z 27cn 39): the same `s_nav_pf_str_left` mechanism the straight arm
             * uses, armed here instead of at the sweep's free, so the hold's rotation is spent by walking. It
             * is set AFTER the heading arm on purpose - the two are alternatives and the caller picks one. */
            if (s_nav_flip_str > 0) {
                s_nav_pf_str_left = s_nav_flip_str;
                s_nav_pf_str_armed = s_nav_flip_str;
                printf("[Nav] f%d WALLHOLD RELEASE straight %d frame(s) from (%.1f,%.1f) - facing %.1f, "
                       "the passage %.1f away at bearing %.1f\n", frame, s_nav_flip_str, px, pz,
                       s_nav_have_heading ? s_nav_heading : 0.0f, sqrtf(rdx * rdx + rdz * rdz),
                       atan2f(s_nav_tx - px, s_nav_tz - pz) * 57.2957795f);
            }
            fflush(stdout);
            s_nav_flip_left = 0;
            s_nav_dprev = 0.0f; s_nav_stagnant = 0; s_nav_pseeded = 0;
        } else {
            sx = (fabsf(err) > s_nav_deadband) ? (f32)s_nav_flip_side : 0.0f;
            if (first) {
                if (--s_nav_flip_left == 0) {
                    const f32 hdx = s_nav_tx - px, hdz = s_nav_tz - pz;
                    printf("[Nav] f%d WALLHOLD done after %d frame(s) at (%.1f,%.1f): the flipped side %+d "
                           "was held, d(leg)=%.1f - the law resumes\n", frame, s_nav_flip_hold, px, pz,
                           s_nav_flip_side, sqrtf(hdx * hdx + hdz * hdz));
                    fflush(stdout);
                    s_nav_dprev = 0.0f; s_nav_stagnant = 0; s_nav_pseeded = 0;
                } else if (frame >= s_nav_flip_next) {
                    s_nav_flip_next = frame + 60;
                    printf("[Nav] f%d WALLHOLD %d left, side %+d at (%.1f,%.1f) err %.1f d(leg)=%.1f\n",
                           frame, s_nav_flip_left, s_nav_flip_side, px, pz, err, dist);
                    fflush(stdout);
                }
            }
        }
    }

    /* IGNORE THE WALL (2026-11-26, 5z 27cn 30; opt-in `TLS_NAV_POSTFREE_STRAIGHT=<n>`, default OFF). The
     * other half of the block's own candidate: after a WALL escape hold the stick STRAIGHT (no lateral at
     * all) for n frames, so the throw is spent walking out of the wall's neighbourhood instead of being
     * curved back into it. It overrides the law's lateral - that is the arm - and writes nothing else. */
    if (s_nav_pf_str_left > 0) {
        /* NO `first` ON THE OVERRIDE, on purpose: the pad is written on every controller poll (~2.15 per
         * guest frame), so an override that only holds on the first poll is overwritten by the law on the
         * next one - the same trap 5z 27bc found in the first autopilot. `first` gates the COUNT only. */
        sx = 0.0f; sy = 1.0f; srx = 0.0f; sry = 0.0f;
        if (first && --s_nav_pf_str_left == 0) {
            const f32 ldx = s_nav_tx - px, ldz = s_nav_tz - pz;
            const f32 wdx = px - 171.1f, wdz = pz + 482.9f;
            printf("[Nav] f%d POSTFREE straight done at (%.1f,%.1f) after %d frame(s): %.1f from the "
                   "wall, d(leg)=%.1f - the law resumes\n", frame, px, pz, s_nav_pf_str_armed,
                   sqrtf(wdx * wdx + wdz * wdz), sqrtf(ldx * ldx + ldz * ldz));
            fflush(stdout);
            s_nav_dprev = 0.0f; s_nav_stagnant = 0; s_nav_pseeded = 0;
        }
    }

    *lx = sx; *ly = sy; *rx = srx; *ry = sry;

    if (first && frame - s_nav_log_frame >= nav_log_every()) {
        s_nav_log_frame = frame;
        /* The second position is the one the game's own trigger volumes test (0x80899110, dossier
         * 27az): printed next to 2624's target so the two readouts can be compared in the field
         * rather than assumed equal. */
        f32 px2 = resolve_guest_pointer(ctx, 0x80899118u) ? nav_f32(ctx, 0x80899110u) : 0.0f;
        f32 pz2 = resolve_guest_pointer(ctx, 0x80899118u) ? nav_f32(ctx, 0x80899118u) : 0.0f;
        printf("[Nav] f%d p=(%.1f,%.1f,%.1f) p2=(%.1f,%.1f) d=%.1f err=%.1f yaw=%.1f hd=%.1f lx=%.0f rx=%.0f mode=%d",
               frame, px, py, pz, px2, pz2, dist, err, have,
               s_nav_have_heading ? s_nav_heading : have, sx, srx, s_nav_mode);
        /* THE CORRIDOR LAW'S OWN COLUMNS (5z 27bp), appended after `mode=` so the parsers that end
         * there keep working: cor = 0 off / 1 straight / 2 turning / 3 settling / -1 disabled,
         * fc = the manager affine's heading (the instrument that measured the negative), fv = the
         * row votes as one number (v0*1 + v1*10 + v2*100 + v3*1000), rt = the calibrated rate. */
        printf(" cor=%d fc=%.1f fv=%d rt=%.2f",
               s_nav_corridor != 1 ? 0 : (s_nav_cor_dead ? -1 :
                    (s_nav_cor_block > 0 ? 4 : (s_nav_cor_turn > 0 ? 2 : (s_nav_cor_pend ? 3 : 1)))),
               s_nav_face_ok ? s_nav_face : 0.0f,
               s_nav_face_votes[0] + 10 * s_nav_face_votes[1] + 100 * s_nav_face_votes[2] +
                   1000 * s_nav_face_votes[3],
               s_nav_rate);
        /* The leg is APPENDED (5z 27bj) so tools/nav_read.py's regex, which is not end-anchored,
         * keeps parsing this line unchanged - and a run's leg history is read off the same rows as
         * its trajectory. Absent when no waypoint list was given, so an old log reads as before. */
        if (s_nav_wp_count > 0)
            printf(" wp=%d/%d t=(%.1f,%.1f) adv=%d", s_nav_wp_index + 1, s_nav_wp_count,
                   s_nav_tx, s_nav_tz, s_nav_wp_advances);
        /* The retarget window is appended here so a per-frame run shows, on the SAME row as the
         * position and the stick, which way the law was steering and how many frames it had left
         * (5z 27cn 29) - the 60-frame decision is read off lx on these rows, not inferred. */
        if (pf_active)
            printf(" pf=(%.1f,%.1f) pfn=%d", s_nav_pf_x, s_nav_pf_z, s_nav_pf_left);
        if (s_nav_jams > 0 || s_nav_sweep_on)
            printf(" jam=%d sw=%d%s", s_nav_jams, s_nav_sweeps, s_nav_sweep_on ? " SWEEP" : "");
        /* THE TIME BASE, ON THE SAMPLE ITSELF (2026-11-22, 5z 27cf). Appended LAST so every parser
         * that reads this row keeps working: tools/nav_read.py's regex is not end-anchored and
         * tools/nav_ab.py's SAMPLE_RE stops at `mode=`/`cor=`/`wp=`, both of which precede this
         * field. Having `tb` on the same row as `p=`/`yaw=`/`hd=` is what makes the route diff and
         * the determinism diff ONE file: the first sample whose position moved can be checked
         * against the first sample whose timebase moved, without aligning two prints by frame. */
        printf(" tb=%llu", (unsigned long long)ctx->timebase);
        /* THE FORWARD STICK (2026-11-27, 5z 27cn 41). `lx` has been on this row since the first autopilot and
         * `ly` never was - and the corpus's ONE successful walk into the passage cannot be read without it:
         * `drive6` f19 720-19 780 walks 36.6 u at bearing 142.1 with `yaw 144.1`, `lx=+1` and `hd` flipping
         * 53.1 -> 142.1, and "a walk" and "a slide on the lateral" (§27cn 19) differ only in whether the
         * forward stick was on. Appended AFTER `tb` on `tb`'s own rule: fields go at the END of this row so
         * every parser that reads it keeps working. */
        printf(" ly=%.0f", sy);
        printf("\n");
        fflush(stdout);
    }
    return 1;
}

/* ---------------------------------------------------------------------------
 * State-triggered accept press.
 *
 * A frame-indexed script cannot press at the right moment when the frame at which
 * the title reaches a mode varies between runs (it does - streaming timing). So
 * allow a press *triggered by the guest's own state*: when the title task enters
 * one of the modes named in TLS_AUTO_ACCEPT ("1" by default), press A for a short
 * hold. This is still just a button press - nothing is written to guest state
 * except the same controller data the keyboard writes.
 *
 * Note: the "the title gate is first-press-only" premise this comment used to carry
 * was a symptom of TLS_INPUT_SCRIPT only ever loading its first entry (see the
 * strtok note above), not of the gate. With multi-entry scripts the gate behaves
 * exactly as the DOL code reads: it opens once the fade value at task[0x48]+0x100
 * reaches the 150 at +0xA0, which the first accepted press is what sets.
 * ------------------------------------------------------------------------- */
#define TLS_AUTO_ACCEPT_MAX 16
static int s_accept_modes[TLS_AUTO_ACCEPT_MAX];
static int s_accept_mode_count = -1;
static int s_accept_press_frames = 0;
static int s_accept_press_delay = 0;

static int tls_auto_accept_configured(void) {
    if (s_accept_mode_count >= 0) return s_accept_mode_count;
    s_accept_mode_count = 0;
    const char* spec = getenv("TLS_AUTO_ACCEPT");
    if (!spec || !*spec) return 0;
    char buf[128];
    strncpy(buf, spec, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';
    for (char* tok = strtok(buf, ","); tok && s_accept_mode_count < TLS_AUTO_ACCEPT_MAX; tok = strtok(NULL, ",")) {
        s_accept_modes[s_accept_mode_count++] = atoi(tok);
    }
    printf("[Input] auto-accept on title mode(s):");
    for (int i = 0; i < s_accept_mode_count; i++) printf(" %d", s_accept_modes[i]);
    printf("\n");
    fflush(stdout);
    return s_accept_mode_count;
}

/* Called from the title update hook when the mode changes. */
static void tls_auto_accept_on_mode(int mode) {
    if (tls_auto_accept_configured() == 0) return;
    for (int i = 0; i < s_accept_mode_count; i++) {
        if (s_accept_modes[i] == mode) {
            /* Start the press on the *next* frame: the pad manager's per-frame update
             * may already have run for the frame in which the mode changed, so a press
             * that begins immediately can be seen only as a partial edge (measured:
             * frame 357 of mode 1 produced action bit 12 from the classic Y alias but
             * not bit 11 from A). */
            s_accept_press_delay = 1;
            s_accept_press_frames = 20;
            return;
        }
    }
}

static void tls_auto_accept_apply(u32* core, u32* cl) {
    if (s_accept_press_delay > 0 || s_accept_press_frames <= 0) return;
    *core |= WPAD_BUTTON_A | WPAD_BUTTON_2;
    *cl |= WPAD_CL_BUTTON_A | WPAD_CL_BUTTON_Y;
}

/* Counted once per frame in tls_input_new_frame(): tls_service_controller_input()
 * runs several times per frame (main loop plus one call per KPADRead channel), so
 * decrementing there burned the whole press inside a single frame and the pad
 * manager never observed a held button. */
static void tls_auto_accept_tick(void) {
    if (s_accept_press_delay > 0) {
        s_accept_press_delay--;
        return;
    }
    if (s_accept_press_frames > 0) s_accept_press_frames--;
}


void tls_input_new_frame(void) {
    tls_auto_accept_tick();
    s_latched_core_trig = 0;
    s_latched_cl_trig = 0;
    s_latched_core_release = 0;
    s_latched_cl_release = 0;
}

#ifdef _WIN32
typedef struct _XINPUT_GAMEPAD_LOCAL {
    WORD  wButtons;
    BYTE  bLeftTrigger;
    BYTE  bRightTrigger;
    SHORT sThumbLX;
    SHORT sThumbLY;
    SHORT sThumbRX;
    SHORT sThumbRY;
} XINPUT_GAMEPAD_LOCAL;

typedef struct _XINPUT_STATE_LOCAL {
    DWORD                dwPacketNumber;
    XINPUT_GAMEPAD_LOCAL Gamepad;
} XINPUT_STATE_LOCAL;

typedef DWORD (WINAPI *PFN_XInputGetStateLocal)(DWORD dwUserIndex, XINPUT_STATE_LOCAL* pState);
static PFN_XInputGetStateLocal s_pfnXInputGetState = NULL;
static int s_xinput_checked = 0;

static void init_xinput_dynamic(void) {
    if (s_xinput_checked) return;
    s_xinput_checked = 1;
    HMODULE h = LoadLibraryA("xinput1_4.dll");
    if (!h) h = LoadLibraryA("xinput1_3.dll");
    if (!h) h = LoadLibraryA("xinput9_1_0.dll");
    if (h) {
        s_pfnXInputGetState = (PFN_XInputGetStateLocal)GetProcAddress(h, "XInputGetState");
        if (s_pfnXInputGetState) {
            printf("[TLS Controller] Dynamic XInput support active\n");
            fflush(stdout);
        }
    }
}
#endif

static void write_guest_f32(CPUState* ctx, u32 addr, f32 val) {
    u32 raw;
    memcpy(&raw, &val, 4);
    mem_write32(ctx, addr, raw);
}

static f32 read_guest_f32(CPUState* ctx, u32 addr) {
    u32 raw = mem_read32(ctx, addr);
    f32 val;
    memcpy(&val, &raw, 4);
    return val;
}

static void fill_kpad_status(CPUState* ctx, u32 status_addr) {
    u8* p = (u8*)resolve_guest_pointer(ctx, status_addr);
    if (p) memset(p, 0, 0xF0);

    // 0x00: Wiimote core buttons
    mem_write32(ctx, status_addr + 0x00, s_ctrl_state.core_hold);
    mem_write32(ctx, status_addr + 0x04, s_ctrl_state.core_trig);
    mem_write32(ctx, status_addr + 0x08, s_ctrl_state.core_release);

    // 0x0C: Accelerometer (default neutral gravity upright: 0, 0, 1)
    write_guest_f32(ctx, status_addr + 0x0C, 0.0f);
    write_guest_f32(ctx, status_addr + 0x10, 0.0f);
    write_guest_f32(ctx, status_addr + 0x14, 1.0f);
    write_guest_f32(ctx, status_addr + 0x18, 1.0f); // acc_value
    write_guest_f32(ctx, status_addr + 0x1C, 0.0f); // acc_speed

    // 0x20: Pointer position
    write_guest_f32(ctx, status_addr + 0x20, s_ctrl_state.ir_x);
    write_guest_f32(ctx, status_addr + 0x24, s_ctrl_state.ir_y);
    write_guest_f32(ctx, status_addr + 0x28, 0.0f); // vec.x
    write_guest_f32(ctx, status_addr + 0x2C, 0.0f); // vec.y
    write_guest_f32(ctx, status_addr + 0x30, 0.0f); // speed

    // 0x34: Device type (standard KPADStatus: 2 = Classic Controller)
    mem_write8(ctx, status_addr + 0x34, 2);
    // 0x35: Error (0 = OK)
    mem_write8(ctx, status_addr + 0x35, 0);
    mem_write16(ctx, status_addr + 0x36, 0);

    // 0x38: Classic Controller Extension (standard KPADStatus)
    mem_write32(ctx, status_addr + 0x38, s_ctrl_state.cl_hold);
    mem_write32(ctx, status_addr + 0x3C, s_ctrl_state.cl_trig);
    mem_write32(ctx, status_addr + 0x40, s_ctrl_state.cl_release);
    write_guest_f32(ctx, status_addr + 0x44, s_ctrl_state.stick_l_x);
    write_guest_f32(ctx, status_addr + 0x48, s_ctrl_state.stick_l_y);
    write_guest_f32(ctx, status_addr + 0x4C, s_ctrl_state.stick_r_x);
    write_guest_f32(ctx, status_addr + 0x50, s_ctrl_state.stick_r_y);
    write_guest_f32(ctx, status_addr + 0x54, s_ctrl_state.trigger_l);
    write_guest_f32(ctx, status_addr + 0x58, s_ctrl_state.trigger_r);

    // 0x5C: Extended Device Type (used by TLS PadManager at 0x800DDD18 and 0x806572E0)
    mem_write8(ctx, status_addr + 0x5C, 2); // WPAD_DEV_CLASSIC
    mem_write8(ctx, status_addr + 0x5D, 0); // WPAD_ERR_NONE
    mem_write8(ctx, status_addr + 0x5E, 0);
    mem_write8(ctx, status_addr + 0x5F, 0);

    // 0x60: Extended Classic Controller buttons & sticks (TLS PadManager layout)
    mem_write32(ctx, status_addr + 0x60, s_ctrl_state.cl_hold);
    mem_write32(ctx, status_addr + 0x64, s_ctrl_state.cl_trig);
    mem_write32(ctx, status_addr + 0x68, s_ctrl_state.cl_release);
    write_guest_f32(ctx, status_addr + 0x6C, s_ctrl_state.stick_l_x);
    write_guest_f32(ctx, status_addr + 0x70, s_ctrl_state.stick_l_y);
    write_guest_f32(ctx, status_addr + 0x74, s_ctrl_state.stick_r_x);
    write_guest_f32(ctx, status_addr + 0x78, s_ctrl_state.stick_r_y);
    write_guest_f32(ctx, status_addr + 0x7C, s_ctrl_state.trigger_l);
    write_guest_f32(ctx, status_addr + 0x80, s_ctrl_state.trigger_r);
}

/* WinMM's joyGetPosEx costs ~10 ms PER CALL on a host where the id is unplugged (it asks
 * the joystick driver to discover that), and this service runs twice a frame for
 * JOYSTICKID1..JOYSTICKID2. Measured on this machine with no pad attached:
 * joyGetPosEx(0) 28.5 / 11.8 / 10.0 / 10.3 / 10.2 / 10.4 / 9.9 / 9.7 / 11.2 / 10.1 ms and
 * joyGetPosEx(1) 10.8 / 10.9 / 11.1 / 11.1 / 9.7 / 9.6 / 9.4 / 13.0 / 10.5 / 9.7 ms, i.e.
 * ~21 ms of every frame spent learning that two pads do not exist. (XInputGetState is not
 * in this class: 3.4 ms once, then 0.07 ms per call.)
 *
 * So: cache which ids answered, poll only those, and re-probe the absent ones every 2 s -
 * a controller plugged in mid-run is still picked up, at the cost of one 20 ms probe per
 * 2 s instead of 21 ms per frame. TLS_JOY_ALWAYS_PROBE=1 restores the old every-frame
 * probe for an A/B on one binary (tools/flag_ab.ps1 -ArmEnv). This cannot change the
 * picture: the same buttons map to the same pads, only the polling rate of *absent*
 * devices changes. */
static unsigned s_joy_present = 0;                    /* bit (jid - JOYSTICKID1) */
static unsigned long long s_joy_next_probe_ms = 0;
static int joy_always_probe(void) {
    static int s_on = -1;
    if (s_on < 0) {
        const char* e = getenv("TLS_JOY_ALWAYS_PROBE");
        s_on = (e && *e && *e != '0') ? 1 : 0;
    }
    return s_on;
}

/* TLS_IGNORE_HOST_INPUT=1 (2026-12-27, session 51): skip the physical keyboard, XInput and WinMM
 * joystick polling and let TLS_INPUT_SCRIPT / TLS_NAV / TLS_AUTO_ACCEPT be the only pad source.
 * The host's GetAsyncKeyState is GLOBAL, so typing in another window during an automated run
 * produces real guest B presses (measured: 357 B=1 presses in ev123b, mostly title/menu; the
 * game opened its in-game MAIN MENU over the field). That is a contaminated run, not a game
 * state. Default OFF: without the variable every host input path is unchanged. */
static int tls_ignore_host_input(void) {
    static int s_on = -1;
    if (s_on < 0) {
        const char* e = getenv("TLS_IGNORE_HOST_INPUT");
        s_on = (e && *e && *e != '0') ? 1 : 0;
    }
    return s_on;
}

/* 2026-12-29 (session 63 goal round 9): set around the KPADRead-hook calls so the optional
 * TLS_PAD_TRACE can tell which service call (top of frame vs poll) writes the pad masks. */
int g_tls_pad_poll = 0;
int tls_service_controller_input(CPUState* ctx) {
    (void)ctx;
    u32 cur_core = 0;
    u32 cur_cl = 0;
    f32 lx = 0.0f, ly = 0.0f;
    f32 rx = 0.0f, ry = 0.0f;
    f32 tl = 0.0f, tr = 0.0f;

#ifdef _WIN32
    if (!tls_ignore_host_input()) {
    init_xinput_dynamic();
    if (s_pfnXInputGetState) {
        XINPUT_STATE_LOCAL xi;
        for (DWORD i = 0; i < 4; i++) {
            if (s_pfnXInputGetState(i, &xi) == 0) { // ERROR_SUCCESS = 0
                WORD w = xi.Gamepad.wButtons;
                if (w & 0x0001) { cur_core |= WPAD_BUTTON_UP;    cur_cl |= WPAD_CL_BUTTON_UP; }
                if (w & 0x0002) { cur_core |= WPAD_BUTTON_DOWN;  cur_cl |= WPAD_CL_BUTTON_DOWN; }
                if (w & 0x0004) { cur_core |= WPAD_BUTTON_LEFT;  cur_cl |= WPAD_CL_BUTTON_LEFT; }
                if (w & 0x0008) { cur_core |= WPAD_BUTTON_RIGHT; cur_cl |= WPAD_CL_BUTTON_RIGHT; }
                if (w & 0x1000) { cur_core |= WPAD_BUTTON_A;     cur_cl |= WPAD_CL_BUTTON_A; }
                if (w & 0x2000) { cur_core |= WPAD_BUTTON_B;     cur_cl |= WPAD_CL_BUTTON_B; }
                if (w & 0x4000) { cur_core |= WPAD_BUTTON_1;     cur_cl |= WPAD_CL_BUTTON_X; }
                if (w & 0x8000) { cur_core |= WPAD_BUTTON_2;     cur_cl |= WPAD_CL_BUTTON_Y; }
                if (w & 0x0010) { cur_core |= WPAD_BUTTON_PLUS;  cur_cl |= WPAD_CL_BUTTON_PLUS; }
                if (w & 0x0020) { cur_core |= WPAD_BUTTON_MINUS; cur_cl |= WPAD_CL_BUTTON_MINUS; }
                if (w & 0x0100) { cur_cl |= WPAD_CL_BUTTON_ZL; }
                if (w & 0x0200) { cur_cl |= WPAD_CL_BUTTON_ZR; }
                if (xi.Gamepad.bLeftTrigger > 30) {
                    cur_cl |= WPAD_CL_BUTTON_FULL_L;
                    if (tl == 0.0f) tl = (f32)xi.Gamepad.bLeftTrigger / 255.0f;
                }
                if (xi.Gamepad.bRightTrigger > 30) {
                    cur_cl |= WPAD_CL_BUTTON_FULL_R;
                    if (tr == 0.0f) tr = (f32)xi.Gamepad.bRightTrigger / 255.0f;
                }
                if (abs(xi.Gamepad.sThumbLX) > 7849 && lx == 0.0f) lx = (f32)xi.Gamepad.sThumbLX / 32767.0f;
                if (abs(xi.Gamepad.sThumbLY) > 7849 && ly == 0.0f) ly = (f32)xi.Gamepad.sThumbLY / 32767.0f;
                if (abs(xi.Gamepad.sThumbRX) > 8689 && rx == 0.0f) rx = (f32)xi.Gamepad.sThumbRX / 32767.0f;
                if (abs(xi.Gamepad.sThumbRY) > 8689 && ry == 0.0f) ry = (f32)xi.Gamepad.sThumbRY / 32767.0f;
            }
        }
    }

    // Direct WinMM joystick polling (DirectInput, DualSense native, virtual controllers)
    // Only ids that answered last time (see joy_always_probe above); re-probe the absent
    // ones every 2 s so a pad connected later is still found.
    unsigned long long joy_now = GetTickCount64();
    bool joy_reprobe = joy_always_probe() || joy_now >= s_joy_next_probe_ms;
    if (joy_reprobe) s_joy_next_probe_ms = joy_now + 2000ull;
    for (UINT jid = JOYSTICKID1; jid <= JOYSTICKID2; jid++) {
        unsigned joy_bit = 1u << (jid - JOYSTICKID1);
        if (!joy_reprobe && !(s_joy_present & joy_bit)) continue;
        JOYINFOEX ji = {0};
        ji.dwSize = sizeof(JOYINFOEX);
        ji.dwFlags = JOY_RETURNALL;
        UINT joy_ret = joyGetPosEx(jid, &ji);
        if (joy_ret == JOYERR_NOERROR) s_joy_present |= joy_bit;
        else                           s_joy_present &= ~joy_bit;
        if (joy_ret == JOYERR_NOERROR) {
            DWORD b = ji.dwButtons;
            if (b & 0x01) { cur_core |= WPAD_BUTTON_A; cur_cl |= WPAD_CL_BUTTON_A; }
            if (b & 0x02) { cur_core |= WPAD_BUTTON_B; cur_cl |= WPAD_CL_BUTTON_B; }
            if (b & 0x04) { cur_core |= WPAD_BUTTON_1; cur_cl |= WPAD_CL_BUTTON_X; }
            if (b & 0x08) { cur_core |= WPAD_BUTTON_2; cur_cl |= WPAD_CL_BUTTON_Y; }
            if (b & 0x10) { cur_cl |= WPAD_CL_BUTTON_ZL; }
            if (b & 0x20) { cur_cl |= WPAD_CL_BUTTON_ZR; }
            if (b & 0x40) { cur_cl |= WPAD_CL_BUTTON_FULL_L; }
            if (b & 0x80) { cur_cl |= WPAD_CL_BUTTON_FULL_R; }
            if (b & 0x100) { cur_core |= WPAD_BUTTON_MINUS; cur_cl |= WPAD_CL_BUTTON_MINUS; }
            if (b & 0x200) { cur_core |= WPAD_BUTTON_PLUS;  cur_cl |= WPAD_CL_BUTTON_PLUS; }
            if (ji.dwPOV != 0xFFFF && ji.dwPOV != 65535) {
                if (ji.dwPOV == 0 || ji.dwPOV == 4500 || ji.dwPOV == 31500) { cur_core |= WPAD_BUTTON_UP; cur_cl |= WPAD_CL_BUTTON_UP; }
                if (ji.dwPOV == 9000 || ji.dwPOV == 4500 || ji.dwPOV == 13500) { cur_core |= WPAD_BUTTON_RIGHT; cur_cl |= WPAD_CL_BUTTON_RIGHT; }
                if (ji.dwPOV == 18000 || ji.dwPOV == 13500 || ji.dwPOV == 22500) { cur_core |= WPAD_BUTTON_DOWN; cur_cl |= WPAD_CL_BUTTON_DOWN; }
                if (ji.dwPOV == 27000 || ji.dwPOV == 22500 || ji.dwPOV == 31500) { cur_core |= WPAD_BUTTON_LEFT; cur_cl |= WPAD_CL_BUTTON_LEFT; }
            }
        }
    }

    // Win32 Keyboard Mapping (WASD & Arrows, Space/Enter=A, Esc/X=B, etc.)
    if ((GetAsyncKeyState(VK_LEFT) & 0x8000) || (GetAsyncKeyState('A') & 0x8000)) {
        cur_core |= WPAD_BUTTON_LEFT;  cur_cl |= WPAD_CL_BUTTON_LEFT;  lx = -1.0f;
    }
    if ((GetAsyncKeyState(VK_RIGHT) & 0x8000) || (GetAsyncKeyState('D') & 0x8000)) {
        cur_core |= WPAD_BUTTON_RIGHT; cur_cl |= WPAD_CL_BUTTON_RIGHT; lx = 1.0f;
    }
    if ((GetAsyncKeyState(VK_UP) & 0x8000) || (GetAsyncKeyState('W') & 0x8000)) {
        cur_core |= WPAD_BUTTON_UP;    cur_cl |= WPAD_CL_BUTTON_UP;    ly = 1.0f;
    }
    if ((GetAsyncKeyState(VK_DOWN) & 0x8000) || (GetAsyncKeyState('S') & 0x8000)) {
        cur_core |= WPAD_BUTTON_DOWN;  cur_cl |= WPAD_CL_BUTTON_DOWN;  ly = -1.0f;
    }
    if ((GetAsyncKeyState(VK_RETURN) & 0x8000) || (GetAsyncKeyState(VK_SPACE) & 0x8000) || (GetAsyncKeyState('Z') & 0x8000) || (GetAsyncKeyState('E') & 0x8000) || (GetAsyncKeyState('F') & 0x8000) || (GetAsyncKeyState(VK_LBUTTON) & 0x8000) || (GetAsyncKeyState('2') & 0x8000)) {
        cur_core |= WPAD_BUTTON_A | WPAD_BUTTON_2;
        cur_cl   |= WPAD_CL_BUTTON_A | WPAD_CL_BUTTON_Y;
    }
    if ((GetAsyncKeyState(VK_ESCAPE) & 0x8000) || (GetAsyncKeyState(VK_BACK) & 0x8000) || (GetAsyncKeyState('X') & 0x8000) || (GetAsyncKeyState('Q') & 0x8000) || (GetAsyncKeyState(VK_RBUTTON) & 0x8000)) {
        cur_core |= WPAD_BUTTON_B; cur_cl |= WPAD_CL_BUTTON_B;
    }
    if (GetAsyncKeyState('C') & 0x8000) {
        cur_core |= WPAD_BUTTON_1; cur_cl |= WPAD_CL_BUTTON_X;
    }
    if (GetAsyncKeyState('V') & 0x8000) {
        cur_core |= WPAD_BUTTON_2; cur_cl |= WPAD_CL_BUTTON_Y;
    }
    if ((GetAsyncKeyState(VK_TAB) & 0x8000) || (GetAsyncKeyState('1') & 0x8000)) {
        cur_core |= WPAD_BUTTON_PLUS; cur_cl |= WPAD_CL_BUTTON_PLUS;
    }
    if ((GetAsyncKeyState(VK_OEM_MINUS) & 0x8000) || (GetAsyncKeyState('M') & 0x8000)) {
        cur_core |= WPAD_BUTTON_MINUS; cur_cl |= WPAD_CL_BUTTON_MINUS;
    }
    if (GetAsyncKeyState(VK_SHIFT) & 0x8000) {
        cur_cl |= WPAD_CL_BUTTON_ZL;
    }
    if (GetAsyncKeyState(VK_CONTROL) & 0x8000) {
        cur_cl |= WPAD_CL_BUTTON_ZR;
    }
    }

    extern int g_runner_current_frame;
    /* Scripted presses land in the same state the keyboard fills, so the guest's own
     * action evaluator sees ordinary edges. Replaces the old hardcoded "press A at
     * frames 250/460/800" schedule, which produced presses the engine never asked for. */
    tls_input_script_apply(g_runner_current_frame, &cur_core, &cur_cl);
    /* TLS_NAV's arrival attack (5z 27bc): set at the end of the previous frame, ORed here so the
     * engine sees an ordinary A edge. Zero unless the autopilot has arrived. */
    cur_core |= s_nav_btn_core;
    cur_cl |= s_nav_btn_cl;
    tls_auto_accept_apply(&cur_core, &cur_cl);
#endif

    u32 new_core_trig = cur_core & ~s_last_core_hold;
    u32 new_cl_trig   = cur_cl & ~s_last_cl_hold;
    u32 new_core_rel  = ~cur_core & s_last_core_hold;
    u32 new_cl_rel    = ~cur_cl & s_last_cl_hold;

    s_latched_core_trig |= new_core_trig;
    s_latched_cl_trig   |= new_cl_trig;
    s_latched_core_release |= new_core_rel;
    s_latched_cl_release   |= new_cl_rel;

    s_ctrl_state.core_hold = cur_core;
    s_ctrl_state.core_trig = s_latched_core_trig;
    s_ctrl_state.core_release = s_latched_core_release;

    s_ctrl_state.cl_hold = cur_cl;
    s_ctrl_state.cl_trig = s_latched_cl_trig;
    s_ctrl_state.cl_release = s_latched_cl_release;

    if (s_ctrl_state.cl_trig != 0) {
        printf("[Input] Player Pressed: 0x%08X (A=%d, B=%d, X=%d, Y=%d, Dpad=%d, Stick=[%.2f, %.2f])\n",
               s_ctrl_state.cl_trig,
               (s_ctrl_state.cl_trig & WPAD_CL_BUTTON_A) ? 1 : 0,
               (s_ctrl_state.cl_trig & WPAD_CL_BUTTON_B) ? 1 : 0,
               (s_ctrl_state.cl_trig & WPAD_CL_BUTTON_X) ? 1 : 0,
               (s_ctrl_state.cl_trig & WPAD_CL_BUTTON_Y) ? 1 : 0,
               (s_ctrl_state.cl_trig & (WPAD_CL_BUTTON_UP | WPAD_CL_BUTTON_DOWN | WPAD_CL_BUTTON_LEFT | WPAD_CL_BUTTON_RIGHT)) ? 1 : 0,
               lx, ly);
        fflush(stdout);
    }

    s_ctrl_state.stick_l_x = lx;
    s_ctrl_state.stick_l_y = ly;
    s_ctrl_state.stick_r_x = rx;
    s_ctrl_state.stick_r_y = ry;
    s_ctrl_state.trigger_l = tl;
    s_ctrl_state.trigger_r = tr;
    {
        extern int g_runner_current_frame;
        tls_input_trigger_apply(g_runner_current_frame, &s_ctrl_state.trigger_l, &s_ctrl_state.trigger_r);
    }

    /* Scripted stick windows override the host poll (dossier 5z 23): applied HERE, after the poll
     * has assigned the stick and before anything writes it to the guest, so the script is the only
     * thing that decides these four values on the frames it names. */
    {
        f32 sx = 0.0f, sy = 0.0f, srx = 0.0f, sry = 0.0f;
        extern int g_runner_current_frame;
        if (tls_input_script_stick(g_runner_current_frame, &sx, &sy, &srx, &sry)) {
            s_ctrl_state.stick_l_x = sx;
            s_ctrl_state.stick_l_y = sy;
            s_ctrl_state.stick_r_x = srx;
            s_ctrl_state.stick_r_y = sry;
        }
        /* TLS_NAV (5z 27bc) drives the stick from the player's own position, AFTER the script and
         * only from its own start frame - so the tested prefix before that frame is untouched and
         * the controller owns the tail. Inert unless the env var is set. */
        {
            f32 nlx = s_ctrl_state.stick_l_x, nly = s_ctrl_state.stick_l_y;
            f32 nrx = s_ctrl_state.stick_r_x, nry = s_ctrl_state.stick_r_y;
            if (tls_nav_apply(ctx, g_runner_current_frame, &nlx, &nly, &nrx, &nry)) {
                s_ctrl_state.stick_l_x = nlx;
                s_ctrl_state.stick_l_y = nly;
                s_ctrl_state.stick_r_x = nrx;
                s_ctrl_state.stick_r_y = nry;
            }
        }
    }

    s_last_core_hold = cur_core;
    s_last_cl_hold = cur_cl;

    s_controller_button_bits = (u8)cur_core;
    s_controller_poll_count++;

    // 1. Raw Bluetooth HID buffer emulation
    mem_write16(ctx, 0x8081FB5C, (u16)cur_core);
    mem_write16(ctx, 0x8081FB70, 0x0030); // report ID 0x30
    mem_write32(ctx, 0x8087FE80, 0);      // global controller error flag
    mem_write32(ctx, 0x8087FDE0, 0);

    // 2. WPAD Subsystem state
    u8* wpad_state = (u8*)resolve_guest_pointer(ctx, 0x8082E508);
    if (wpad_state) *wpad_state = 3; // WPAD_STATE_SETUP (ready)
    u8* pad_init_done = (u8*)resolve_guest_pointer(ctx, 0x808801A4);
    if (pad_init_done) *pad_init_done = 1;

    // 3. Channel 0 Internal Controller Buffer at 0x80828318
    mem_write32(ctx, 0x80828318 + 0x00, s_ctrl_state.core_hold);
    mem_write32(ctx, 0x80828318 + 0x04, s_ctrl_state.core_trig);
    mem_write32(ctx, 0x80828318 + 0x08, s_ctrl_state.core_release);
    mem_write8(ctx,  0x80828318 + 0x5c, 2); // Dev type = Classic Controller
    mem_write8(ctx,  0x80828318 + 0x5d, 0); // err = 0
    mem_write8(ctx,  0x80828318 + 0x5e, 0);
    mem_write8(ctx,  0x80828318 + 0x5f, 0);
    mem_write32(ctx, 0x80828318 + 0x60, s_ctrl_state.cl_hold);
    mem_write32(ctx, 0x80828318 + 0x64, s_ctrl_state.cl_trig);
    mem_write32(ctx, 0x80828318 + 0x68, s_ctrl_state.cl_release);
    mem_write8(ctx,  0x80828318 + 0x17b, 1); // 1 sample queued

    // Queued sample at 0x80828318 + 0x180
    mem_write16(ctx, 0x80828318 + 0x180 + 0x00, (u16)s_ctrl_state.core_hold);
    mem_write8(ctx,  0x80828318 + 0x180 + 0x29, 0);
    mem_write16(ctx, 0x80828318 + 0x180 + 0x2a, (u16)s_ctrl_state.cl_hold);
    mem_write8(ctx,  0x80828318 + 0x180 + 0x40, 0);

    // Controller connection & enable flags (ensure reset flag 0x640 is 0 so SDK does not error out)
    mem_write8(ctx, 0x80828318 + 0x640, 0); // No reset pending
    mem_write8(ctx, 0x80828318 + 0x641, 0);
    mem_write8(ctx, 0x80828318 + 0x642, 1);
    mem_write8(ctx, 0x80828318 + 0x643, 2); // Dev type = Classic
    mem_write8(ctx, 0x80828318 + 0x645, 1); // Connected
    mem_write8(ctx, 0x80828318 + 0x648, 1); // Enabled
    mem_write8(ctx, 0x80828318 + 0x649, 1); // Enabled

    // Ensure DVD drive initialized flag at 0x8087FE44 (-22964 from r13) is set so DVDGetDriveStatus sees ready drive
    mem_write32(ctx, 0x8087FE44, 1);

    // 4. Game Pad Managers: primary at 0x8087F150, home/system check at 0x8087F018, title/menu at 0x8087EF70
    u32 pad_mgrs[3];
    pad_mgrs[0] = mem_read32(ctx, 0x8087F150);
    pad_mgrs[1] = mem_read32(ctx, 0x8087F018);
    pad_mgrs[2] = mem_read32(ctx, 0x8087EF70);
    /* 2026-12-27 (ev90/ev91): 0x8087EF70 is NOT a pad manager. Its value 0x8099DCD0 is the 1-byte
       atn singleton created by fn_800A5508 (r3=1, RTTI "atn::ParseTree"); the real pad manager is
       0x8087F018 (0x80E99A00, 0x40F8 bytes, fn_800DDA70). The status stores at
       +0x5C/+0x3C00/+0x3C18/+0x3C28/+0x3C38/+0x40C0 into that singleton put 0x02 at 0x8099DD2C on
       every poll, which is the AI::Script class object vtable slot fn_8001E0A8 writes
       (0x80777230 -> 0x02007230 at f2605) and the loaded field's null virtual call (ev86/87).
       PROMOTED (ev91: 0 null calls; ev92b control: 30): the third manager is no longer written.
       TLS_PAD_MGR_LEGACY=1 (default OFF, diagnostic) restores the old third write for A/B. */
    static int s_pad_mgr_legacy = -1;
    if (s_pad_mgr_legacy < 0) s_pad_mgr_legacy = getenv("TLS_PAD_MGR_LEGACY") ? 1 : 0;
    int pad_mgr_count = s_pad_mgr_legacy ? 3 : 2;

    u32 mask = 0;
    if ((cur_core & WPAD_BUTTON_LEFT)  || (cur_cl & WPAD_CL_BUTTON_LEFT))  mask |= (1 << 0);
    if ((cur_core & WPAD_BUTTON_RIGHT) || (cur_cl & WPAD_CL_BUTTON_RIGHT)) mask |= (1 << 1);
    if ((cur_core & WPAD_BUTTON_DOWN)  || (cur_cl & WPAD_CL_BUTTON_DOWN))  mask |= (1 << 2);
    if ((cur_core & WPAD_BUTTON_UP)    || (cur_cl & WPAD_CL_BUTTON_UP))    mask |= (1 << 3);
    if ((cur_core & WPAD_BUTTON_B)     || (cur_cl & WPAD_CL_BUTTON_B))     mask |= (1 << 4) | (1 << 10);  // Cancel / Action 5 (bit 10)
    if ((cur_core & WPAD_BUTTON_A)     || (cur_cl & WPAD_CL_BUTTON_A))     mask |= (1 << 14) | (1 << 11); // Confirm / Action 4 (bit 11)
    if ((cur_core & WPAD_BUTTON_1)     || (cur_cl & WPAD_CL_BUTTON_X))     mask |= (1 << 10);
    if ((cur_core & WPAD_BUTTON_2)     || (cur_cl & WPAD_CL_BUTTON_Y))     mask |= (1 << 11);
    if ((cur_core & WPAD_BUTTON_PLUS)  || (cur_cl & WPAD_CL_BUTTON_PLUS))  mask |= (1 << 12) | (1 << 11); // Plus also triggers confirm
    if ((cur_core & WPAD_BUTTON_MINUS) || (cur_cl & WPAD_CL_BUTTON_MINUS)) mask |= (1 << 13);
    /* 2026-12-29 (session 63 goal round 2, dossier 27cn round 35): the hand-built mask above
     * mapped only bits 0..14 and omitted the Classic Controller trigger / analog-trigger buttons
     * that the game's own pad update fn_800DDD18 (jump table 0x80779950) maps: ZR -> bit 19
     * (0x80000, the bit the action-7 evaluator fn_80122D48 returns as code 32), ZL -> bits 13|18,
     * FULL_L -> bit 16, FULL_R -> bit 17. This function runs once per frame BEFORE the guest's
     * pad update, and again from each KPADRead, so on the frames between fn_800DDD18's rebuilds
     * it overwrote the trigger bits with 0. The field control ticks on odd frames (after this
     * write, before the next fn_800DDD18 rebuild) and its action-7 query (fn_800E7494) therefore
     * never saw ZR, while the console's does. Same bit positions as fn_800DDD18. */
    if (cur_cl & WPAD_CL_BUTTON_ZR)     mask |= (1 << 19);
    if (cur_cl & WPAD_CL_BUTTON_ZL)     mask |= (1 << 18) | (1 << 13);
    if (cur_cl & WPAD_CL_BUTTON_FULL_L) mask |= (1 << 16);
    if (cur_cl & WPAD_CL_BUTTON_FULL_R) mask |= (1 << 17);

    static u32 s_last_game_mask = 0;
    u32 trig = mask & ~s_last_game_mask;
    u32 rel = ~mask & s_last_game_mask;
    {
        static int s_pt_lo = -2, s_pt_hi = -1;
        if (s_pt_lo == -2) {
            const char* w = getenv("TLS_PAD_TRACE");
            if (w) sscanf(w, "%d-%d", &s_pt_lo, &s_pt_hi);
            else s_pt_lo = -1;
        }
        extern int g_runner_current_frame;
        if (s_pt_lo >= 0 && g_runner_current_frame >= s_pt_lo && g_runner_current_frame <= s_pt_hi) {
            u32 pm = mem_read32(ctx, 0x8087F018);
            printf("[PadTrace] frame=%d who=%s core=%08X cl=%08X mask=%08X trig=%08X last=%08X C18=%08X C28=%08X C38=%08X\n",
                   g_runner_current_frame, g_tls_pad_poll ? "poll" : "top", cur_core, cur_cl, mask,
                   trig, s_last_game_mask, pm ? mem_read32(ctx, pm + 0x3c18) : 0,
                   pm ? mem_read32(ctx, pm + 0x3c28) : 0, pm ? mem_read32(ctx, pm + 0x3c38) : 0);
            fflush(stdout);
        }
    }
    s_last_game_mask = mask;

    for (int i = 0; i < pad_mgr_count; i++) {
        u32 pad_mgr = pad_mgrs[i];
        if (pad_mgr != 0) {
            mem_write32(ctx, pad_mgr + 0x40c0, 1); // Channel 0 enabled
            mem_write32(ctx, pad_mgr + 0x3c00, 1); // Channel 0 connected
            mem_write8(ctx,  pad_mgr + 0x5c, 2);   // Classic Controller attached
            mem_write8(ctx,  pad_mgr + 0x5d, 0);   // err = 0
            /* 2026-12-29 (session 63 goal round 11): the game's fn_800DDD18 owns the
             * held/pressed/release words (+0x3C18/+0x3C28/+0x3C38) and builds them from the
             * status. The runner's writes pre-seed the held word, so fn_800DDD18's edge
             * detector never sees a transition and drops the pressed bit (round 42 trace).
             * TLS_PAD_MASK_WRITE=0 disables these three writes (status still written) so
             * fn_800DDD18 builds the real edges; default ON keeps the historical behaviour. */
            static int s_pad_mask_write = -1;
            if (s_pad_mask_write < 0) {
                const char* mw = getenv("TLS_PAD_MASK_WRITE");
                s_pad_mask_write = (mw && *mw == '0') ? 0 : 1;
            }
            if (s_pad_mask_write) {
                mem_write32(ctx, pad_mgr + 0x3c18, mask);
                mem_write32(ctx, pad_mgr + 0x3c28, trig);
                mem_write32(ctx, pad_mgr + 0x3c38, rel);
            }
        }
    }

    return (cur_core != 0 || cur_cl != 0);
}

/* System time the OS uses for alarms: __OSGetSystemTime() = OSGetTime() + *(OSTime*)0x800030D8 */
u64 tls_guest_system_time(CPUState* ctx) {
    u64 bias = ((u64)mem_read32(ctx, 0x800030D8) << 32) | mem_read32(ctx, 0x800030DC);
    return guest_time_now(ctx) + bias;
}

static void format_and_print_osreport(CPUState* ctx, const char* fmt) {
    int gpr_idx = 4;
    printf("[TLS OSReport] ");
    for (const char* p = fmt; *p != '\0'; p++) {
        if (*p == '%' && *(p+1) != '\0') {
            p++;
            if (*p == '%') {
                putchar('%');
                continue;
            }
            // Skip width / precision / flags
            while (*p == '-' || *p == '+' || *p == ' ' || *p == '#' || *p == '0' || (*p >= '0' && *p <= '9') || *p == '.') p++;
            while (*p == 'l' || *p == 'h' || *p == 'z') p++;
            if (*p == 's') {
                u32 s_addr;
                if (gpr_idx <= 10) {
                    s_addr = ctx->gpr[gpr_idx++];
                } else {
                    s_addr = 0;
                }
                const char* s = (const char*)resolve_guest_pointer(ctx, s_addr);
                fputs(s ? s : "(null)", stdout);
            } else if (*p == 'd' || *p == 'i') {
                s32 v;
                if (gpr_idx <= 10) {
                    v = (s32)ctx->gpr[gpr_idx++];
                } else {
                    v = 0;
                }
                printf("%d", v);
            } else if (*p == 'u') {
                u32 v;
                if (gpr_idx <= 10) {
                    v = ctx->gpr[gpr_idx++];
                } else {
                    v = 0;
                }
                printf("%u", v);
            } else if (*p == 'x' || *p == 'X') {
                u32 v;
                if (gpr_idx <= 10) {
                    v = ctx->gpr[gpr_idx++];
                } else {
                    v = 0;
                }
                printf((*p == 'x') ? "%x" : "%X", v);
            } else if (*p == 'p') {
                u32 v;
                if (gpr_idx <= 10) {
                    v = ctx->gpr[gpr_idx++];
                } else {
                    v = 0;
                }
                printf("0x%08X", v);
            } else if (*p == 'c') {
                u32 v;
                if (gpr_idx <= 10) {
                    v = ctx->gpr[gpr_idx++];
                } else {
                    v = 0;
                }
                putchar((char)v);
            } else {
                putchar('%');
                putchar(*p);
            }
        } else {
            putchar(*p);
        }
    }
    fflush(stdout);
}

/* ------------------------------------------------------------------
 * Host-backed DVD asset serving (Task 3)
 *
 * The retail disc's FST is absent in the static-recomp runner
 * (FstStart_8087FCE8 == 0), so the SDK's __DVDConvertPathToEntrynum /
 * DVDFastOpen cannot resolve anything and no asset can be loaded.
 *
 * We bypass the FST entirely:
 *   __DVDConvertPathToEntrynum(path)  -> synthetic id for a host file
 *   DVDFastOpen(entrynum, fileInfo)   -> expose size + id in DVDFileInfo
 *   DVDReadAsyncPrio(...)             -> copy bytes straight from the host
 *
 * Guest memory is big-endian, so all DVDFileInfo fields go through
 * mem_read32 / mem_write32.
 * ------------------------------------------------------------------ */
#define TLS_MAX_HOST_FILES 4096
#define TLS_PATH_MAX 256

typedef struct HostAsset {
    char path[TLS_PATH_MAX];
    u32 size;
} HostAsset;

static HostAsset s_host_assets[TLS_MAX_HOST_FILES];
static u32 s_host_asset_count = 0;
static const char* s_asset_root = NULL;
static u32 s_dvd_read_ok = 0;
static u32 s_dvd_read_fail = 0;

static const char* asset_root(void) {
    if (!s_asset_root) {
        const char* env = getenv("TLS_ASSET_ROOT");
        s_asset_root = (env && env[0]) ? env : "orig/DATA/files";
    }
    return s_asset_root;
}

char g_tls_stage_override[32] = {0};
uint32_t g_last_vi_framebuffer = 0;

static void asset_full_path(const char* rel, char* out, size_t out_size) {
    snprintf(out, out_size, "%s/%s", asset_root(), rel);
}

/* Map a guest disc path to a synthetic entry number (0 = not found). */
static u32 host_asset_lookup(const char* guest_path) {
    if (!guest_path) {
        return 0;
    }
    const char* p = guest_path;
    while (*p == '/' || *p == '\\') {
        p++;
    }
    char rel[TLS_PATH_MAX];
    size_t i = 0;
    for (; p[i] && i < sizeof(rel) - 1; i++) {
        rel[i] = (p[i] == '\\') ? '/' : p[i];
    }
    rel[i] = '\0';
    if (i == 0) {
        return 0;
    }

    for (u32 k = 0; k < s_host_asset_count; k++) {
        if (strcmp(s_host_assets[k].path, rel) == 0) {
            return k + 1; /* cached */
        }
    }
    if (s_host_asset_count >= TLS_MAX_HOST_FILES) {
        return 0;
    }

    char full[512];
    asset_full_path(rel, full, sizeof(full));
    FILE* f = fopen(full, "rb");
    if (!f) {
        return 0;
    }
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return 0;
    }
    long size = ftell(f);
    fclose(f);
    if (size < 0) {
        return 0;
    }

    strncpy(s_host_assets[s_host_asset_count].path, rel, TLS_PATH_MAX - 1);
    s_host_assets[s_host_asset_count].path[TLS_PATH_MAX - 1] = '\0';
    s_host_assets[s_host_asset_count].size = (u32)size;
    s_host_asset_count++;
    return s_host_asset_count;
}

static const HostAsset* host_asset_by_id(u32 id) {
    if (id == 0 || id > s_host_asset_count) {
        return NULL;
    }
    return &s_host_assets[id - 1];
}

/* Fill a DVDFileInfo: +0x0C state, +0x30 startAddr, +0x34 length, +0x38 callback */
static void dvd_fill_file_info(CPUState* ctx, u32 fi_addr, u32 id, const HostAsset* asset) {
    mem_write32(ctx, fi_addr + 0x0C, 0);          /* DVD_STATE_END */
    mem_write32(ctx, fi_addr + 0x30, id);         /* synthetic host file id */
    mem_write32(ctx, fi_addr + 0x34, asset->size);
    mem_write32(ctx, fi_addr + 0x38, 0);          /* no pending callback */
}

/* ------------------------------------------------------------------
 * Deferred DVD completion callbacks.
 *
 * Retail invokes DVDReadAsyncPrio's callback later, from the DVD
 * thread, and the caller inspects r3 immediately after the call
 * (e.g. 0x8046CAD4 branches on it), so the callback cannot run inline.
 * We queue (callback, fileInfo) and let the runner's frame loop drain
 * the queue, mirroring how the retail DVD thread completes transfers.
 * ------------------------------------------------------------------ */
/* The deferred-completion ring has to hold a whole frame's burst of reads once
 * TLS_ASYNC_IO_COMPLETE routes the streaming loader through it: the loader submits up to
 * two slots per file handle and many handles per frame, and a dropped entry is a slot
 * that never completes. */
#define TLS_DVD_MAX_PENDING 512
#define TLS_DVD_IDLE_PC 0x805F50B0u /* OS scheduler idle loop used by the runner */

/* TLS_HOST_CALLBACK_SENTINEL (0xFFFFFFFC) is declared in replacements.h because
 * host_runner.c plants it in LR before entering guest callbacks. */

typedef struct PendingDvdCallback {
    u32 callback;
    u32 file_info;
    s32 result;
} PendingDvdCallback;

static PendingDvdCallback s_dvd_pending[TLS_DVD_MAX_PENDING];
static u32 s_dvd_pending_head = 0;
static u32 s_dvd_pending_tail = 0;
static u32 s_dvd_callbacks_run = 0;

#define TLS_MQ_MAX 32

typedef struct PendingMessageQueueWakeup {
    u32 queue_addr;
    u32 message_addr;
} PendingMessageQueueWakeup;

static PendingMessageQueueWakeup s_pending_mq[TLS_MQ_MAX];
static u32 s_pending_mq_head = 0;
static u32 s_pending_mq_tail = 0;
static u32 s_pending_mq_count = 0;

static void dvd_queue_callback(u32 callback, u32 file_info, s32 result) {
    if (!callback) {
        return;
    }
    u32 next = (s_dvd_pending_tail + 1) % TLS_DVD_MAX_PENDING;
    if (next == s_dvd_pending_head) {
        /* Queue full: dropping a completion leaves the guest polling a slot that will
         * never say "done", so a silent drop turns into a stall. Report it: with
         * TLS_ASYNC_IO_COMPLETE the whole streaming pipeline goes through this queue. */
        static u32 s_full_reports = 0;
        if (s_full_reports++ < 16 || (s_full_reports % 1000) == 0) {
            printf("[TLS DVD] completion queue FULL #%u (dropping cb=0x%08X fi=0x%08X)\n",
                   s_full_reports, callback, file_info);
            fflush(stdout);
        }
        return;
    }
    s_dvd_pending[s_dvd_pending_tail].callback = callback;
    s_dvd_pending[s_dvd_pending_tail].file_info = file_info;
    s_dvd_pending[s_dvd_pending_tail].result = result;
    s_dvd_pending_tail = next;
}


/* Sets up the guest to run one queued callback. Returns 1 when a call was staged. */
int tls_dvd_service_callback(CPUState* ctx) {
    if (s_dvd_pending_head == s_dvd_pending_tail) {
        return 0;
    }
    // Drain any lightweight 0x8046BBE0 stream callbacks directly without requiring a thread context switch
    while (s_dvd_pending_head != s_dvd_pending_tail) {
        PendingDvdCallback* pending = &s_dvd_pending[s_dvd_pending_head];
        if (pending->callback == 0x8046BBE0) {
            u32 fi_addr = pending->file_info;
            u32 target = fi_addr ? mem_read32(ctx, fi_addr + 0x2C) : 0;
            if (target != 0x807C6F60 && target != 0x800000E4 && resolve_guest_pointer(ctx, target)) {
                mem_write32(ctx, target, 2);
            } else {
                /* The completion is dropped for this target, so whatever waits on it spins
                 * forever. Make that visible instead of silent (handover 5c.21). */
                static u32 s_drop_reports = 0;
                if (s_drop_reports++ < 16 || (s_drop_reports % 500) == 0) {
                    printf("[TLS DVD] stream completion DROPPED #%u fi=0x%08X target=0x%08X "
                           "res=%d resolved=%d\n",
                           s_drop_reports, fi_addr, target, pending->result,
                           resolve_guest_pointer(ctx, target) ? 1 : 0);
                    fflush(stdout);
                }
            }
            s_dvd_callbacks_run++;
            s_dvd_pending_head = (s_dvd_pending_head + 1) % TLS_DVD_MAX_PENDING;
            continue;
        }
        break;
    }
    if (s_dvd_pending_head == s_dvd_pending_tail) {
        return 0;
    }
    if (!tls_is_idle_address(ctx->pc)) {
        return 0;
    }
    PendingDvdCallback pending = s_dvd_pending[s_dvd_pending_head];
    s_dvd_pending_head = (s_dvd_pending_head + 1) % TLS_DVD_MAX_PENDING;
    if (!pending.callback) {
        return 0;
    }

    ctx->gpr[3] = (u32)pending.result; /* result: bytes transferred (or error code) */
    ctx->gpr[4] = pending.file_info;   /* DVDFileInfo* */
    ctx->lr = TLS_DVD_IDLE_PC;         /* return into the scheduler idle point */
    ctx->pc = pending.callback;
    s_dvd_callbacks_run++;
    if (getenv("TLS_DVD_TRACE") && s_dvd_callbacks_run <= 128) {
        printf("[TLS DVD] callback #%u -> %08X fileInfo=%08X res=%d\n", s_dvd_callbacks_run,
               pending.callback, pending.file_info, pending.result);
        fflush(stdout);
    }
    return 1;
}

#define TLS_IPC_MAX_PENDING 64
typedef struct {
    u32 callback;
    s32 result;
    u32 usrdata;
    int frame; /* runner frame the completion was produced on */
} PendingIpcCallback;

extern int g_runner_current_frame;

/* How many frames an IOS completion must wait before it is delivered.
 *
 * On hardware a /dev/fs request completes asynchronously, and the guest's task
 * loops tick once per frame in between: measured, the save manager's driver calls
 * fn_800A48B8 (which stores state 1 into the manager) and then tears the request
 * down in the SAME frame, so the state-1 handler - the one that decides whether to
 * NANDCreateAsync - is never dispatched by an Update tick. TLS_IPC_DELAY makes the
 * completion land on a later frame, as a device round trip would. 0 keeps the old
 * same-frame behaviour. */
static int tls_ipc_delay_frames(void) {
    static int v = -1;
    if (v < 0) {
        const char* env = getenv("TLS_IPC_DELAY");
        v = env ? atoi(env) : 0;
        if (v < 0) v = 0;
        if (v > 8) v = 8;
    }
    return v;
}

static PendingIpcCallback s_ipc_pending[TLS_IPC_MAX_PENDING];
static u32 s_ipc_pending_head = 0;
static u32 s_ipc_pending_tail = 0;

static void tls_ipc_enqueue_callback(u32 callback, s32 result, u32 usrdata) {
    if (!callback) return;
    u32 next = (s_ipc_pending_tail + 1) % TLS_IPC_MAX_PENDING;
    if (next == s_ipc_pending_head) return;
    s_ipc_pending[s_ipc_pending_tail].callback = callback;
    s_ipc_pending[s_ipc_pending_tail].result = result;
    s_ipc_pending[s_ipc_pending_tail].usrdata = usrdata;
    s_ipc_pending[s_ipc_pending_tail].frame = g_runner_current_frame;
    s_ipc_pending_tail = next;
}

int tls_ipc_service_callback(CPUState* ctx) {
    if (s_ipc_pending_head == s_ipc_pending_tail) {
        return 0;
    }
    if (!tls_is_idle_address(ctx->pc)) {
        return 0;
    }
    {
        int delay = tls_ipc_delay_frames();
        int ready = s_ipc_pending[s_ipc_pending_head].frame + delay;
        if (delay > 0 && g_runner_current_frame < ready) {
            return 0; /* not yet: let the guest's own per-frame ticks run first */
        }
    }
    PendingIpcCallback pending = s_ipc_pending[s_ipc_pending_head];
    s_ipc_pending_head = (s_ipc_pending_head + 1) % TLS_IPC_MAX_PENDING;
    if (!pending.callback) {
        return 0;
    }

    ctx->gpr[3] = (u32)pending.result;
    ctx->gpr[4] = pending.usrdata;
    ctx->lr = TLS_DVD_IDLE_PC;
    ctx->pc = pending.callback;
    return 1;
}

int tls_service_message_queues(CPUState* ctx) {
    (void)ctx;
    return 0;
}

/* ======================================================================
 * HOST-SIDE STATE IN THE GUEST CHECKPOINT (2026-12-29, session 61).
 *
 * The host-backed DVD layer assigns every asset a synthetic id at its first
 * lookup (host_asset_lookup: id = table index + 1), and the guest keeps that id
 * in its DVDFileInfo / pack handles.  A checkpoint that restored only guest RAM
 * therefore resumed with an EMPTY host asset table: every later read of a file
 * opened before the save failed, and the first new resource load after the
 * resume - phase 15's Event-414 material preload - was skipped.  Measured:
 * full run s60d decompresses 6 materials at f28354; the resumed run logged
 * "[TLS DVD] read FAIL id=2 off=6146624 len=49472 ... dst=9226B120" for the
 * same pack (pack/filesystem.pk) and the story tore down 50 frames after
 * phase 15's gvar 1000=15.
 *
 * This blob carries the asset table (path, size, id order) plus the three
 * host-side deferred rings (DVD completions, IOS/IPC completions, message-queue
 * wakeups).  Everything else host-side (GX/aurora/audio) is still not saved.
 * ====================================================================== */
#define TLS_HOST_SNAP_MAGIC   0x54485354u /* "THST" */
#define TLS_HOST_SNAP_VERSION 1u
typedef struct TlsHostSnapHeader {
    u32 magic;
    u32 version;
    u32 asset_count;
    u32 dvd_head, dvd_tail, dvd_callbacks_run;
    u32 ipc_head, ipc_tail;
    u32 mq_head, mq_tail, mq_count;
    u32 dvd_ok, dvd_fail;
} TlsHostSnapHeader;

size_t tls_host_state_size(void) {
    return sizeof(TlsHostSnapHeader)
         + (size_t)s_host_asset_count * sizeof(HostAsset)
         + sizeof(s_dvd_pending)
         + sizeof(s_ipc_pending)
         + sizeof(s_pending_mq);
}

int tls_host_state_save(void* buf, size_t size) {
    if (!buf || size != tls_host_state_size() || s_host_asset_count > TLS_MAX_HOST_FILES) {
        return 0;
    }
    TlsHostSnapHeader h;
    memset(&h, 0, sizeof h);
    h.magic = TLS_HOST_SNAP_MAGIC;
    h.version = TLS_HOST_SNAP_VERSION;
    h.asset_count = s_host_asset_count;
    h.dvd_head = s_dvd_pending_head;
    h.dvd_tail = s_dvd_pending_tail;
    h.dvd_callbacks_run = s_dvd_callbacks_run;
    h.ipc_head = s_ipc_pending_head;
    h.ipc_tail = s_ipc_pending_tail;
    h.mq_head = s_pending_mq_head;
    h.mq_tail = s_pending_mq_tail;
    h.mq_count = s_pending_mq_count;
    h.dvd_ok = s_dvd_read_ok;
    h.dvd_fail = s_dvd_read_fail;
    u8* p = (u8*)buf;
    memcpy(p, &h, sizeof h);
    p += sizeof h;
    if (s_host_asset_count) {
        size_t n = (size_t)s_host_asset_count * sizeof(HostAsset);
        memcpy(p, s_host_assets, n);
        p += n;
    }
    memcpy(p, s_dvd_pending, sizeof s_dvd_pending);
    p += sizeof s_dvd_pending;
    memcpy(p, s_ipc_pending, sizeof s_ipc_pending);
    p += sizeof s_ipc_pending;
    memcpy(p, s_pending_mq, sizeof s_pending_mq);
    return 1;
}

int tls_host_state_load(const void* buf, size_t size) {
    const u8* p = (const u8*)buf;
    if (!buf || size < sizeof(TlsHostSnapHeader)) {
        return 0;
    }
    TlsHostSnapHeader h;
    memcpy(&h, p, sizeof h);
    if (h.magic != TLS_HOST_SNAP_MAGIC || h.version != TLS_HOST_SNAP_VERSION) {
        fprintf(stderr, "[Snapshot] host-state blob bad magic/version (%08X/%u, expected %08X/%u)\n",
                h.magic, h.version, TLS_HOST_SNAP_MAGIC, TLS_HOST_SNAP_VERSION);
        return 0;
    }
    if (h.asset_count > TLS_MAX_HOST_FILES) {
        fprintf(stderr, "[Snapshot] host-state blob asset_count %u out of range\n", h.asset_count);
        return 0;
    }
    size_t want = sizeof(TlsHostSnapHeader)
                + (size_t)h.asset_count * sizeof(HostAsset)
                + sizeof(s_dvd_pending) + sizeof(s_ipc_pending) + sizeof(s_pending_mq);
    if (size != want) {
        fprintf(stderr, "[Snapshot] host-state blob size %u, expected %u\n", (u32)size, (u32)want);
        return 0;
    }
    if (h.dvd_head >= TLS_DVD_MAX_PENDING || h.dvd_tail >= TLS_DVD_MAX_PENDING ||
        h.ipc_head >= TLS_IPC_MAX_PENDING || h.ipc_tail >= TLS_IPC_MAX_PENDING ||
        h.mq_head >= TLS_MQ_MAX || h.mq_tail >= TLS_MQ_MAX) {
        fprintf(stderr, "[Snapshot] host-state blob ring index out of range\n");
        return 0;
    }
    p += sizeof h;
    s_host_asset_count = h.asset_count;
    if (s_host_asset_count) {
        size_t n = (size_t)s_host_asset_count * sizeof(HostAsset);
        memcpy(s_host_assets, p, n);
        p += n;
    }
    memcpy(s_dvd_pending, p, sizeof s_dvd_pending);
    p += sizeof s_dvd_pending;
    memcpy(s_ipc_pending, p, sizeof s_ipc_pending);
    p += sizeof s_ipc_pending;
    memcpy(s_pending_mq, p, sizeof s_pending_mq);
    s_dvd_pending_head = h.dvd_head;
    s_dvd_pending_tail = h.dvd_tail;
    s_dvd_callbacks_run = h.dvd_callbacks_run;
    s_ipc_pending_head = h.ipc_head;
    s_ipc_pending_tail = h.ipc_tail;
    s_pending_mq_head = h.mq_head;
    s_pending_mq_tail = h.mq_tail;
    s_pending_mq_count = h.mq_count;
    s_dvd_read_ok = h.dvd_ok;
    s_dvd_read_fail = h.dvd_fail;
    return 1;
}

/* High-frequency draw-path telemetry. These prints fire per draw call (thousands
 * per frame); a single run produced ~120k lines and spent milliseconds per frame in
 * synchronous console I/O. TLS_DRAW_TRACE=1 restores them. */
static int tls_draw_trace_enabled(void) {
    static int s_on = -1;
    if (s_on < 0) s_on = getenv("TLS_DRAW_TRACE") ? 1 : 0;
    return s_on;
}

/* Ring buffer of the most recent dispatched guest functions, for stall diagnosis.
 * Each entry carries the caller-visible state at dispatch time: a bare PC list
 * says where the guest was but not why it got there, while (lr, sp, r3, r12)
 * together name the call site and the receiver of a virtual call. */
#define TLS_RECENT_MAX 64
static u32 s_recent_calls[TLS_RECENT_MAX];
static u32 s_recent_lr[TLS_RECENT_MAX];
static u32 s_recent_sp[TLS_RECENT_MAX];
static u32 s_recent_r3[TLS_RECENT_MAX];
static u32 s_recent_r12[TLS_RECENT_MAX];
static int s_recent_frames[TLS_RECENT_MAX];
static u32 s_recent_count = 0;
static u32 s_recent_pos = 0;

int tls_is_idle_address(u32 address) {
    return (address >= 0x805F50B0u && address <= 0x805F50BCu);
}

void tls_record_recent_call(CPUState* ctx, u32 address) {
    if (tls_is_idle_address(address)) {
        return;
    }
    extern int g_runner_current_frame;
    s_recent_calls[s_recent_pos] = address;
    s_recent_lr[s_recent_pos] = ctx->lr;
    s_recent_sp[s_recent_pos] = ctx->gpr[1];
    s_recent_r3[s_recent_pos] = ctx->gpr[3];
    s_recent_r12[s_recent_pos] = ctx->gpr[12];
    s_recent_frames[s_recent_pos] = g_runner_current_frame;
    s_recent_pos = (s_recent_pos + 1) % TLS_RECENT_MAX;
    if (s_recent_count < TLS_RECENT_MAX) {
        s_recent_count++;
    }
}

void tls_dump_recent_calls(void) {
    printf("\n[Runner] Last %u non-idle guest functions (oldest first):\n", s_recent_count);
    for (u32 i = 0; i < s_recent_count; i++) {
        u32 idx = (s_recent_pos + TLS_RECENT_MAX - s_recent_count + i) % TLS_RECENT_MAX;
        printf("         0x%08X  frame=%d  lr=0x%08X sp=0x%08X r3=0x%08X r12=0x%08X\n",
               s_recent_calls[idx], s_recent_frames[idx], s_recent_lr[idx],
               s_recent_sp[idx], s_recent_r3[idx], s_recent_r12[idx]);
    }
    fflush(stdout);
}

u32 g_count_c1c8 = 0;
u32 g_count_bbf0 = 0;

/* Depth of host-driven guest callback execution; see TLS_HOST_CALLBACK_SENTINEL. */
int g_host_callback_depth = 0;

static inline bool is_valid_task_node(CPUState* ctx, u32 node) {
    if (node < 0x80000000 || node >= 0x82000000 || (node & 3) != 0) return false;
    u32 vt = mem_read32(ctx, node);
    if (vt < 0x80003000 || vt >= 0x80800000 || (vt & 3) != 0) return false;
    // Task vtable must have a valid Init method at vt + 0x0C in DOL executable code
    u32 fn_init = mem_read32(ctx, vt + 0x0C);
    if (fn_init < 0x80003000 || fn_init >= 0x80730000 || (fn_init & 3) != 0) return false;
    return true;
}

static void sanitize_task_tree(CPUState* ctx, u32 node, int depth) {
    (void)ctx; (void)node; (void)depth;
}

static inline void sanitize_task_children(CPUState* ctx, u32 parent) {
    sanitize_task_tree(ctx, parent, 0);
}

typedef struct {
    FILE* fp;
    char path[128];
    uint32_t mode;
    bool in_use;
} IosFile;

static IosFile s_ios_files[16] = {0};

static void fs_path_to_host(const char* guest_path, char* out, size_t outsz);

/* Open the host stand-in for a NAND file.
 *
 * The guest's save-data check distinguishes "no save data yet" (a fresh console)
 * from "the data is corrupt" purely by what the NAND layer answers, so fabricating
 * a file when there is none makes every first boot take the corrupt path -
 * measured: the title asks "The save data cannot be used because the data is
 * corrupted. Recreate save data?" instead of offering a new game.
 *
 * 5c.40 retires the last fabrication in here: this used to answer `mode & 2` by
 * *creating* the file and filling it with 0x159580 zero bytes. ISFS_Open does not
 * create (the guest must issue CreateFile, command 9, first), and writing a
 * guessed 1 414 528 zeroes invented the save's contents. The file is opened only
 * when the host really holds it; the guest's own create+write path fills it. */
static bool ios_open_nand_file(const char* guest_path, uint32_t mode, FILE** out_fp) {
    char host[160];
    fs_path_to_host(guest_path, host, sizeof(host));
    FILE* fp = fopen(host, (mode & 2u) ? "r+b" : "rb");
    if (!fp) return false;
    *out_fp = fp;
    return true;
}

/* Is this an ISFS path (a file on the NAND) rather than an IOS device node? */
static int isfs_is_nand_file_path(const char* path) {
    return path && path[0] == '/' && strncmp(path, "/dev/", 5) != 0;
}

static int ios_alloc_fd(const char* path, uint32_t mode, FILE* fp) {
    for (int i = 1; i < 16; i++) {
        if (!s_ios_files[i].in_use) {
            s_ios_files[i].in_use = true;
            s_ios_files[i].fp = fp;
            s_ios_files[i].mode = mode;
            strncpy(s_ios_files[i].path, path ? path : "", sizeof(s_ios_files[i].path) - 1);
            return i;
        }
    }
    return 1;
}

static void ios_close_fd(int fd) {
    if (fd >= 1 && fd < 16 && s_ios_files[fd].in_use) {
        if (s_ios_files[fd].fp) {
            fclose(s_ios_files[fd].fp);
            s_ios_files[fd].fp = NULL;
        }
        s_ios_files[fd].in_use = false;
    }
}

/* ---------------------------------------------------------------------------
 * NAND / ISFS / IOS-file probe -- TLS_NAND_PROBE=1, inert by default.
 *
 * The title's save-data check (mode 5) is guest code: fn_800A472C calls
 * NANDGetLength(info, out_len) and, on a nonzero error, maps that error to a
 * dialog with fn_800A4494 and takes the "save data cannot be used" branch. The
 * length itself comes from the *open fd's* stats through
 *   fn_8061B860(fd, out8) -> IOS_Ioctl(fd, cmd=11, NULL, 0, out8, 8)
 * and the ISFS/NAND open above it is an async callback chain
 *   fn_80620220(path, info, mode, ..., cb, arg) -> cb(result)
 * So every fact that decides "corrupt" is one of the HLE answers below. Print
 * the question and the answer at each layer instead of guessing which one the
 * guest is reading. Rate-limited by a global cap; a boot makes ~10 NAND calls.
 * ------------------------------------------------------------------------- */
static int tls_nand_probe_on(void) {
    static int v = -1;
    if (v < 0) v = getenv("TLS_NAND_PROBE") ? 1 : 0;
    return v;
}

static int tls_nand_probe_slot(const char* what) {
    static int s_count = 0;
    if (s_count >= 200) return 0;
    s_count++;
    printf("[TLS NAND] #%d %s\n", s_count, what);
    fflush(stdout);
    return 1;
}

/* Host FILE* behind an HLE fd, or NULL for the device fds (/dev/fs, ...). */
static FILE* ios_fd_file(u32 fd) {
    return (fd >= 1 && fd < 16 && s_ios_files[fd].in_use) ? s_ios_files[fd].fp : NULL;
}

static const char* ios_fd_path(u32 fd) {
    return (fd >= 1 && fd < 16 && s_ios_files[fd].in_use) ? s_ios_files[fd].path : "";
}

/* Length currently visible through an HLE fd (0 when there is no backing file). */
static u32 ios_fd_length(u32 fd) {
    FILE* fp = ios_fd_file(fd);
    if (!fp) return 0;
    long here = ftell(fp);
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, here, SEEK_SET);
    return (size > 0) ? (u32)size : 0u;
}

#define TLS_NAND_DIR "savedata"
#define TLS_TITLE_DATA_DIR_HOST TLS_NAND_DIR "/title/00010000/534c5345/data"

/* ---------------------------------------------------------------------------
 * Host NAND root initialisation (5c.41 H).
 *
 * With /dev/es answered (5c.41 G) the guest asks about its real paths, and a real
 * console that has this title installed already holds the directories the NAND
 * keeps for it - most importantly /title/00010000/534c5345/data, the title's own
 * data directory. Our host tree was empty, so GetAttr/GetUsage/ReadDir on that
 * directory answered "missing", which is not what a console says. These are
 * device facts, not guest state: no file content is invented, only the directory
 * skeleton an installed title has.
 * ------------------------------------------------------------------------- */
static void tls_nand_host_init(void) {
    static int done = 0;
    if (done) return;
    done = 1;
#ifdef _WIN32
    static const char* dirs[] = {
        TLS_NAND_DIR,
        TLS_NAND_DIR "/title",
        TLS_NAND_DIR "/title/00010000",
        TLS_NAND_DIR "/title/00010000/534c5345",
        TLS_TITLE_DATA_DIR_HOST,
        TLS_NAND_DIR "/meta",
        TLS_NAND_DIR "/ticket",
        TLS_NAND_DIR "/shared2",
        TLS_NAND_DIR "/shared2/sys",
        /* 5c.42 D: the space check sweeps these numeric title pools, one GetUsage
         * each; a console has them (they are the per-title-type block accounts), so
         * they must exist or every sweep accumulates -106 instead of a real pool. */
        TLS_NAND_DIR "/title/00010001",
        TLS_NAND_DIR "/title/00010003",
        TLS_NAND_DIR "/title/00010004",
        TLS_NAND_DIR "/title/00010005",
        TLS_NAND_DIR "/title/00010006",
        TLS_NAND_DIR "/title/00010007",
        TLS_NAND_DIR "/shared2/title",
    };
    for (unsigned i = 0; i < sizeof(dirs) / sizeof(dirs[0]); i++) {
        CreateDirectoryA(dirs[i], NULL);
    }
#endif
}

/* Map a guest ISFS path onto the host NAND tree under savedata/.
 *
 * 5c.41 G: before /dev/es answered the title-id and home-dir queries, every guest
 * path was root-relative ("/savedata.dat") and a flat file set was enough. With the
 * title directory answered, the paths are the real ones, e.g.
 *   /title/00010000/534c5345/data/savedata.dat
 * so the host mirrors that tree: a file the guest creates lands where a real NAND
 * would keep it, and ReadDir/GetAttr/GetUsage operate on real directories. */
static void fs_path_to_host(const char* guest_path, char* out, size_t outsz) {
    const char* p = guest_path;
    while (p && *p == '/') p++;
    if (!p || !*p) p = "unnamed.dat";
    size_t n = (size_t)snprintf(out, outsz, "savedata/");
    for (; *p && n + 1 < outsz; p++) {
        char c = *p;
        if (c == '\\' || c == ':') c = '_';
        if (c == '/' && (n == 0 || out[n - 1] == '/')) continue; /* collapse // */
        out[n++] = c;
    }
    out[n] = '\0';
}

/* Create every parent directory of a host path (savedata/a/b/c.dat -> a, then b). */
static void fs_make_parents(char* host_path) {
#ifdef _WIN32
    for (char* q = host_path; *q; q++) {
        if (*q != '/') continue;
        char save = *q;
        *q = '\0';
        if (*host_path) CreateDirectoryA(host_path, NULL);
        *q = save;
    }
#else
    (void)host_path;
#endif
}

/* Read the NUL-terminated guest path an ISFS request carries in its input buffer. */
static u32 isfs_read_guest_path(CPUState* ctx, u32 buf, u32 len, char* out, size_t outsz) {
    if (!outsz) return 0;
    out[0] = '\0';
    if (!buf || !len) return 0;
    u32 n = 0;
    for (; n + 1 < outsz && n < len; n++) {
        u8 c = mem_read8(ctx, buf + n);
        out[n] = (char)c;
        if (!c) return n;
    }
    out[outsz - 1] = '\0';
    return n;
}

/* Does the host NAND hold this guest path, and what length does it have? */
static int isfs_host_file_size(const char* guest_path, u32* size_out) {
    char host[160];
    fs_path_to_host(guest_path, host, sizeof(host));
    FILE* f = fopen(host, "rb");
    if (!f) return 0;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fclose(f);
    if (size_out) *size_out = (sz > 0) ? (u32)sz : 0u;
    return 1;
}

/* 5c.42 G: the fn_800A4228 fabrication can be retired for measurement. It must be
 * checked BEFORE the fabricated writes, otherwise the state is zeroed first and the
 * "retired" run is really the fabricated one (which is what 5c.40 measured). */
static int tls_no_4228_fabrication(void) {
    static int v = -1;
    if (v < 0) v = getenv("TLS_NO_4228_FABRICATION") ? 1 : 0;
    return v;
}

static int tls_isfs_service_on(void) {
    /* ON by default since 5c.40: it is now a device model, not a stub. With the
     * service off the guest gets "success" for commands that were never executed,
     * which is exactly the fabrication 5c.39/5c.40 removed. TLS_ISFS_SERVICE=0
     * restores the old stub for A/B comparison. */
    static int v = -1;
    if (v < 0) {
        const char* env = getenv("TLS_ISFS_SERVICE");
        v = (env && env[0] == '0') ? 0 : 1;
    }
    return v;
}

/* Copy the NUL-terminated guest path a /dev/fs vector carries, or "" if none. */
static u32 isfs_path_of_vec(CPUState* ctx, u32 vecs, u32 index, char* out, size_t outsz) {
    if (!outsz) return 0;
    out[0] = '\0';
    u32 in_ptr = mem_read32(ctx, vecs + index * 8);
    if (!in_ptr) return 0;
    u32 n = 0;
    for (; n + 1 < outsz; n++) {
        u8 c = mem_read8(ctx, in_ptr + n);
        out[n] = (char)c;
        if (!c) return n;
    }
    out[outsz - 1] = '\0';
    return n;
}

/* ---- /dev/fs (ISFS) device model, from the guest's own SDK wrappers ----------
 *
 * Command numbers, payload sizes and reply layouts are read from src/isfs.c, not
 * guessed. Every wrapper below is named by the SDK symbol it belongs to:
 *
 *   3  CreateDir(path, owner, group, attr)   ioctl,   0x4c-byte request
 *   4  ReadDir(path, *count, [entries])      ioctlv,  count-only or count*13 bytes
 *   6  GetAttr(path) -> 0x4c reply           ioctl
 *   7  Delete(path)                          ioctl
 *   8  Rename(old, new)                      ioctl,   two 0x40-byte paths
 *   9  CreateFile(path, owner, group, attr)  ioctl,   0x4c-byte request
 *  12  GetUsage(path) -> two words           ioctlv,  the create path's space probe
 *
 * Request layout for 3/9 (fn_8061A880 / fn_8061B4D0): the NUL-terminated path,
 * then owner at +0x49, group at +0x46, attr at +0x47 and +0x48.
 * Reply layout for 6 (fn_8061AD30): u32 length at +0, u16 mode at +4, and the
 * same three attribute bytes at +0x49/+0x46/+0x47/+0x48.
 * ReadDir 13-byte entry records: type byte first, then up to 12 name bytes.
 *
 * 5c.39 retired a fabrication here: command 4 used to create a host file, so a
 * plain *ReadDir* made empty files for "/savedata.dat" and "/banner.bin".
 *
 * 5c.40 retires two more, both measured:
 *
 *  A) ioctl commands were never serviced at all. The handler was gated on
 *     `num_io > 0`, and 3/6/7/8/9 are plain ioctls (num_io == 0), so Delete,
 *     CreateFile and CreateDir were dropped on the floor. The guest was told
 *     "success" for a delete that removed nothing.
 *  B) Missing paths answered "success" with zeroed payloads. The guest's own
 *     NAND layer treats exactly -106 (ENOENT, fn_80622310 tests `cmpwi r3,-0x6a`)
 *     as "this path does not exist", and its ReadDir callback (fn_80620C60) has
 *     no case for "success, zero entries" - it calls no continuation at all. So
 *     answering success/count=0 did not say "empty directory": it said nothing,
 *     and the create path never continued to CreateFile.
 *
 * The host NAND is a flat file set under savedata/, and the guest's own paths are
 * root-relative ("/savedata.dat"), so "" and "/" are the root directory listing.
 * ------------------------------------------------------------------------- */
#define TLS_ISFS_ENOENT (-106) /* ISFS/IPC "no such file", the code the guest maps */
#define TLS_ISFS_EEXIST (-105)

/* Is this guest path the NAND root? ("", "/", "//" ...) */
static int isfs_is_root_path(const char* p) {
    if (!p) return 1;
    for (; *p; p++) if (*p != '/') return 0;
    return 1;
}

/* Host directory that backs the NAND root. */

/* Number of entries in a host NAND directory (a directory listing). */
static u32 isfs_host_dir_count(const char* host_dir) {
    u32 n = 0;
#undef TLS_NAND_DIR_PATHSPEC
#ifdef _WIN32
    char spec[192];
    snprintf(spec, sizeof(spec), "%s\\*", host_dir);
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(spec, &fd);
    if (h == INVALID_HANDLE_VALUE) return 0;
    do {
        if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0) continue;
        n++;
    } while (FindNextFileA(h, &fd));
    FindClose(h);
#else
    DIR* d = opendir(host_dir);
    if (!d) return 0;
    struct dirent* e;
    while ((e = readdir(d))) {
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
        n++;
    }
    closedir(d);
#endif
    return n;
}

/* Copy up to `max` entries of a host directory as 13-byte ReadDir records
 * (type byte + name). A directory entry is type 1, a plain file type 0. */
static u32 isfs_host_dir_entries(CPUState* ctx, u32 buf, u32 max, const char* host_dir) {
    u32 written = 0;
#ifdef _WIN32
    char spec[192];
    snprintf(spec, sizeof(spec), "%s\\*", host_dir);
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(spec, &fd);
    if (h == INVALID_HANDLE_VALUE) return 0;
    do {
        if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0) continue;
        if (written >= max) break;
        u32 rec = buf + written * 13;
        if (!resolve_guest_pointer(ctx, rec)) break;
        mem_write8(ctx, rec + 0, (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? 1u : 0u);
        for (u32 i = 1; i < 13; i++) {
            char c = fd.cFileName[i - 1];
            mem_write8(ctx, rec + i, (u8)c);
            if (!c) break;
        }
        written++;
    } while (FindNextFileA(h, &fd));
    FindClose(h);
#else
    (void)ctx; (void)buf; (void)max; (void)host_dir;
#endif
    return written;
}

/* Is the host path a directory? */
static int fs_host_is_dir(const char* host_path) {
#ifdef _WIN32
    DWORD a = GetFileAttributesA(host_path);
    return (a != INVALID_FILE_ATTRIBUTES) && (a & FILE_ATTRIBUTE_DIRECTORY);
#else
    (void)host_path;
    return 0;
#endif
}

/* Blocks a file of this size occupies, in the unit the guest's own limits use:
 * fn_80622310 allows 0x400 (1024) of them per save and 0x4400 (17408) of them
 * for the whole NAND, i.e. 8 KiB NAND blocks. */
static u32 isfs_blocks_for_size(u32 size) { return (size + 0x1FFF) / 0x2000; }

/* Service an ISFS *ioctl* (commands 3, 6, 7, 8, 9): the request/reply travel as
 * plain in/out buffers, not as io vectors. Returns the ISFS result code. */
static s32 tls_isfs_ioctl_service(CPUState* ctx, u32 cmd, u32 in_buf, u32 in_len, u32 out_buf,
                                  u32 out_len) {
    tls_nand_host_init();
    char guest_path[80];
    char host_path[160];
    char made_path[200] = {0};
    guest_path[0] = '\0';
    /* 5c.42 H: the request layout depends on the command. fn_8061A880 (CreateDir)
     * and fn_8061B4D0 (CreateFile) build their 0x4c request with the path at **+6**
     * (`addi r3, r3, 0x6; bl memcpy`), followed by owner at +0x49, group at +0x46
     * and attr at +0x47/+0x48. fn_8061AD30 (GetAttr) and fn_8061AFD0 (Delete) put
     * the path at +0. Reading +0 for create produced a garbage path and a failed
     * create - measured: `cmd=9 path='\xNN\xNN!\xNN' -> -105`. */
    u32 path_off = (cmd == 3 || cmd == 9) ? 6u : 0u;
    u32 plen = isfs_read_guest_path(ctx, in_buf + path_off,
                                    in_len > path_off ? in_len - path_off : 0,
                                    guest_path, sizeof(guest_path));
    s32 result = 0;

    if (!plen) {
        if (tls_nand_probe_on()) tls_nand_probe_slot("ISFS ioctl with no path -> -101 (EINVAL)");
        return -101;
    }

    u32 size = 0;
    int exists = isfs_host_file_size(guest_path, &size);
    fs_path_to_host(guest_path, host_path, sizeof(host_path));

    switch (cmd) {
    case 3: /* CreateDir */
        if (exists) {
            result = TLS_ISFS_EEXIST;
        } else {
            fs_make_parents(host_path);
#ifdef _WIN32
            CreateDirectoryA(host_path, NULL);
#endif
            result = 0;
            snprintf(made_path, sizeof(made_path), "mkdir %s", guest_path);
        }
        break;
    case 6: { /* GetAttr -> 0x4c reply in the layout fn_8061AD30 reads */
        if (!exists) {
            result = TLS_ISFS_ENOENT;
            break;
        }
        if (out_buf && out_len >= 0x4c) {
            memset(resolve_guest_pointer(ctx, out_buf), 0, out_len);
            tls_dirty_mark_range(out_buf, out_len);   /* the reply buffer is guest RAM too */
            mem_write32(ctx, out_buf + 0x00, size); /* +0: length   */
            mem_write16(ctx, out_buf + 0x04, 0);    /* +4: mode     */
            mem_write8(ctx, out_buf + 0x46, 0);     /* +0x46: group  */
            mem_write8(ctx, out_buf + 0x47, 0);     /* +0x47: attr   */
            mem_write8(ctx, out_buf + 0x48, 0);     /* +0x48: attr2  */
            mem_write8(ctx, out_buf + 0x49, 0);     /* +0x49: owner  */
        }
        break;
    }
    case 7: /* Delete */
        if (!exists) {
            result = TLS_ISFS_ENOENT;
            break;
        }
        if (remove(host_path) == 0) {
            snprintf(made_path, sizeof(made_path), "delete %s", guest_path);
        } else {
            result = TLS_ISFS_ENOENT;
        }
        break;
    case 8: { /* Rename(old, new): two 0x40-byte paths in one buffer */
        char new_path[80];
        /* 5c.42 J: the second path starts at the fixed offset 0x40, not after the
         * first path's NUL. fn_8061B290 copies the old path to +0 (up to 0x40) and
         * the new path to +0x40, and sends the pair as one 0x80-byte request. Using
         * plen+1 read inside the first slot and produced "a.dat" from
         * "/tmp/savedata.dat" - measured, and it renamed the finished save to the
         * wrong name. */
        u32 off = 0x40u;
        u32 n = isfs_read_guest_path(ctx, in_buf + off, in_len > off ? in_len - off : 0,
                                     new_path, sizeof(new_path));
        if (!exists) {
            result = TLS_ISFS_ENOENT;
        } else if (!n) {
            result = -101;
        } else {
            char host_new[160];
            fs_path_to_host(new_path, host_new, sizeof(host_new));
            remove(host_new);
            if (rename(host_path, host_new) == 0) {
                snprintf(made_path, sizeof(made_path), "rename %s -> %s", guest_path, new_path);
            } else {
                result = TLS_ISFS_ENOENT;
            }
        }
        break;
    }
    case 9: /* CreateFile: the guest writes the contents through IOS_Write */
        if (exists) {
            result = TLS_ISFS_EEXIST;
        } else {
#ifdef _WIN32
            CreateDirectoryA(TLS_NAND_DIR, NULL);
#endif
            fs_make_parents(host_path);
            FILE* f = fopen(host_path, "wb");
            if (!f) {
                result = -102; /* ISFS_EIO */
            } else {
                fclose(f);
                snprintf(made_path, sizeof(made_path), "create %s -> %s", guest_path, host_path);
                printf("[TLS ISFS] CreateFile '%s' -> %s\n", guest_path, host_path);
                fflush(stdout);
            }
        }
        break;
    default:
        /* Not a plain ioctl command: leave the buffer alone rather than inventing
         * a reply. The caller reports 0 like the hardware does for unknown cmds. */
        break;
    }

    if (tls_nand_probe_on()) {
        char msg[400];
        snprintf(msg, sizeof(msg), "ISFS ioctl cmd=%u path='%s' -> %d%s%s", cmd, guest_path,
                 result, made_path[0] ? " " : "", made_path[0] ? made_path : "");
        tls_nand_probe_slot(msg);
    }
    return result;
}

/* ---------------------------------------------------------------------------
 * /dev/es device model (5c.41 G).
 *
 * Measured: the game issues ES ioctlv cmd=32 with one 8-byte OUTPUT vector, and
 * cmd=29 with one 8-byte input plus one 30-byte OUTPUT vector. Nothing answered
 * them, so both replies stayed zero: the title id read back as 0 and the "home
 * directory" string came back empty. That is why every ISFS path this game builds
 * is root-relative ("/savedata.dat") instead of living under /title/<tid>/data as
 * Dolphin's NAND has it.
 *
 * The title is SLSEXJ, so title id = 0x00010000534C5345, and 30 bytes is exactly
 * "/title/00010000/534c5345/data" plus its NUL (29 characters) - the shape the
 * 30-byte vector asks for. Both answers come from the game's own title id.
 * ------------------------------------------------------------------------- */
#define TLS_TITLE_ID_HI 0x00010000u
#define TLS_TITLE_ID_LO 0x534C5345u
#define TLS_TITLE_DATA_DIR "/title/00010000/534c5345/data"

static s32 tls_es_ioctlv_service(CPUState* ctx, u32 cmd, u32 num_in, u32 num_io, u32 vecs) {
#define ES_VEC_DATA(i) mem_read32(ctx, vecs + (i) * 8)
#define ES_VEC_LEN(i) mem_read32(ctx, vecs + (i) * 8 + 4)
    if (cmd == 32 && num_io >= 1) {
        /* ES_GetTitleId -> u64 title id */
        u32 p = ES_VEC_DATA(num_in), len = ES_VEC_LEN(num_in);
        if (p && len >= 8 && resolve_guest_pointer(ctx, p)) {
            mem_write32(ctx, p + 0, TLS_TITLE_ID_HI);
            mem_write32(ctx, p + 4, TLS_TITLE_ID_LO);
            if (tls_nand_probe_on()) tls_nand_probe_slot("ES GetTitleId -> 0x00010000534C5345");
        }
    } else if (cmd == 29 && num_io >= 1) {
        /* the reply vector carries the title's data directory as a C string */
        u32 p = ES_VEC_DATA(num_in), len = ES_VEC_LEN(num_in);
        if (p && len >= 2 && resolve_guest_pointer(ctx, p)) {
            u32 maxn = (u32)(sizeof(TLS_TITLE_DATA_DIR) - 1);
            u32 n = (len - 1 < maxn) ? len - 1 : maxn;
            for (u32 i = 0; i < n; i++) mem_write8(ctx, p + i, (u8)TLS_TITLE_DATA_DIR[i]);
            mem_write8(ctx, p + n, 0);
            if (tls_nand_probe_on()) {
                char m[96];
                snprintf(m, sizeof(m), "ES cmd29 -> home dir '%s'", TLS_TITLE_DATA_DIR);
                tls_nand_probe_slot(m);
            }
        }
    }
#undef ES_VEC_DATA
#undef ES_VEC_LEN
    return 0;
}

/* Service an ISFS *ioctlv* (commands 4 ReadDir, 12 GetUsage). Returns the ISFS
 * result code, which the SDK's callback (_isfsFuncCb) only passes its payload
 * copy through when it is >= 0 - so an error code here is what makes the guest's
 * completion handler run at all. */
static s32 tls_isfs_ioctlv_service(CPUState* ctx, u32 fd, u32 cmd, u32 num_in, u32 num_io,
                                   u32 vecs) {
    tls_nand_host_init();
    char guest_path[80];
    char made_path[200] = {0};
    guest_path[0] = '\0';
    isfs_path_of_vec(ctx, vecs, 0, guest_path, sizeof(guest_path));
    s32 result = 0;

    /* Vector data/length accessors: vecs is an array of {void* data; u32 size;}. */
    #define ISFS_VEC_DATA(i) mem_read32(ctx, vecs + (i) * 8)
    #define ISFS_VEC_LEN(i)  mem_read32(ctx, vecs + (i) * 8 + 4)

    if (cmd == 4) {
        /* fn_8061AA80 / fn_8061ABE0: with an entries buffer the vectors are
         *   in  = {path, requested count}          io = {entries, returned count}
         * and with entries == NULL (count only)
         *   in  = {path}                           io = {returned count}. */
        u32 count_out = (num_in >= 2) ? ISFS_VEC_DATA(num_in + 1) : ISFS_VEC_DATA(1);
        u32 entries = (num_in >= 2) ? ISFS_VEC_DATA(num_in) : 0;
        u32 max_entries = (num_in >= 2) ? (ISFS_VEC_LEN(num_in) / 13) : 0;

        /* 5c.41 G: with /dev/es answering the home dir, the guest asks about real
         * paths ("/title/00010000/534c5345/data/savedata.dat"), so ReadDir is a
         * directory query on the mirrored host tree: a real directory lists, a file
         * answers -101 (EINVAL, "not a directory"), a missing path -106. */
        char host_dir[192];
        fs_path_to_host(guest_path, host_dir, sizeof(host_dir));
        if (fs_host_is_dir(host_dir)) {
            u32 count = isfs_host_dir_count(host_dir);
            if (entries && count_out) {
                u32 want = max_entries ? max_entries : count;
                u32 written = isfs_host_dir_entries(ctx, entries, want, host_dir);
                mem_write32(ctx, count_out, written);
                snprintf(made_path, sizeof(made_path), "listing %u/%u", written, count);
            } else if (count_out) {
                mem_write32(ctx, count_out, count);
                snprintf(made_path, sizeof(made_path), "count %u", count);
            }
        } else {
            /* A save file is not a directory. The guest's ReadDir callback has no
             * "success, zero entries" case, so a truthful "not a directory" error
             * is what lets the NAND layer continue instead of going quiet. */
            u32 size = 0;
            result = isfs_host_file_size(guest_path, &size) ? -101 /* EINVAL: not a dir */
                                                            : TLS_ISFS_ENOENT;
            if (count_out) mem_write32(ctx, count_out, 0);
        }
    } else if (cmd == 12) {
        /* fn_8061B3A0: {path} in, {u32 used, u32 used} out. fn_80622310 walks a
         * 20-entry path table accumulating both words; it tests for -0x6a and
         * keeps going, so "missing" must be an error, not a zero. */
        u32 out0 = (num_io >= 1) ? ISFS_VEC_DATA(num_in) : 0;
        u32 out1 = (num_io >= 2) ? ISFS_VEC_DATA(num_in + 1) : 0;
        u32 size = 0;
        char host_dir12[192];
        fs_path_to_host(guest_path, host_dir12, sizeof(host_dir12));
        if (isfs_host_file_size(guest_path, &size)) {
            if (out0) mem_write32(ctx, out0, isfs_blocks_for_size(size));
            if (out1) mem_write32(ctx, out1, 1); /* one file */
            snprintf(made_path, sizeof(made_path), "%u blocks, 1 file of %u bytes",
                     isfs_blocks_for_size(size), size);
        } else if (fs_host_is_dir(host_dir12)) {
            u32 n = isfs_host_dir_count(host_dir12);
            if (out0) mem_write32(ctx, out0, 0);
            if (out1) mem_write32(ctx, out1, n);
            snprintf(made_path, sizeof(made_path), "0 blocks, %u entries", n);
        } else {
            result = TLS_ISFS_ENOENT;
        }
    }

    #undef ISFS_VEC_DATA
    #undef ISFS_VEC_LEN

    if (tls_nand_probe_on()) {
        char msg[400];
        snprintf(msg, sizeof(msg), "ISFS cmd=%u fd=%u nin=%u nio=%u path='%s' -> %d%s%s",
                 cmd, fd, num_in, num_io, guest_path, result,
                 made_path[0] ? " " : "", made_path[0] ? made_path : "");
        tls_nand_probe_slot(msg);
    }
    return result;
}

/* Wait-loop probe. The Chapter 1 handoff wedges with the guest parked inside
 * OSSleepThread on the queue at 0x807C6F60, called from the drain loop at
 * 0x80071CFC..0x80071D44, ~175 times per frame. That loop reads two halfwords
 * (0x807C6FB8 / 0x807C6FBA) and keeps sleeping while their difference says the
 * producer is more than one entry ahead of the consumer - so either the counter
 * is never advanced by whatever "consumes" it, or the waiter is not the party
 * that is supposed to be woken. Name the waiter (guest back chain) and the exact
 * counter values instead of guessing which of those it is.
 * Inert unless TLS_WAIT_PROBE=1. */
static void tls_wait_probe(CPUState* ctx, u32 queue_addr) {
    static int s_enabled = -1;
    static int s_all = 0;
    static u32 s_calls = 0;
    static u32 s_reports = 0;
    static u32 s_seen_q[16];
    static int s_seen_n = 0;
    if (s_enabled < 0) {
        const char* env = getenv("TLS_WAIT_PROBE");
        s_enabled = env ? 1 : 0;
        s_all = (env && env[0] == 'a') ? 1 : 0;   /* TLS_WAIT_PROBE=all */
    }
    if (!s_enabled) return;
    if (!s_all && (queue_addr < 0x807C0000u || queue_addr >= 0x807D0000u)) return;

    s_calls++;
    bool full = false;
    if (s_all) {
        /* One detailed report per distinct queue: regime matters, per-call spam
         * does not. */
        int known = 0;
        for (int i = 0; i < s_seen_n; i++) if (s_seen_q[i] == queue_addr) known = 1;
        if (known) return;
        if (s_seen_n < 16) s_seen_q[s_seen_n++] = queue_addr;
        full = true;
    } else {
        full = (s_calls <= 6) || (s_calls % 2000u) == 0u;
        if (!full && (s_calls % 250u) != 0u) return;
        if (!full && s_reports > 400u) return;
    }
    s_reports++;

    u32 w = mem_read16(ctx, 0x807C6FB8);
    u32 r = mem_read16(ctx, 0x807C6FBA);
    u32 runbits = mem_read32(ctx, 0x8087FC60);
    u32 cur = mem_read32(ctx, 0x800000E4);
    u32 tstate = cur ? (u32)mem_read16(ctx, cur + 0x2C8) : 0;
    s32 tsusp = cur ? (s32)mem_read32(ctx, cur + 0x2CC) : 0;
    u32 tqueue = cur ? mem_read32(ctx, cur + 0x2DC) : 0;
    printf("[TLS WAIT] #%u q=0x%08X W=%u R=%u lr=0x%08X runbits=0x%08X cur=0x%08X st=%u susp=%d tq=0x%08X r30=0x%08X\n",
           s_calls, queue_addr, w, r, ctx->lr, runbits, cur, tstate, tsusp, tqueue, ctx->gpr[30]);
    if (full) {
        /* Guest stack walk: each frame starts with the caller's SP then its LR. */
        u32 sp = ctx->gpr[1];
        for (int depth = 0; depth < 10; depth++) {
            if (sp < 0x80000000u || sp >= 0x84000000u || (sp & 3u)) break;
            u32 back = mem_read32(ctx, sp);
            u32 saved_lr = mem_read32(ctx, sp + 4);
            printf("           frame %d sp=0x%08X lr=0x%08X back=0x%08X\n",
                   depth, sp, saved_lr, back);
            if (back <= sp) break;
            sp = back;
        }
    }
    fflush(stdout);
}

/* Registry of every OSThreadQueue the guest has slept on, plus a dump of the
 * ones that still hold waiters. The Chapter 1 wedge leaves the guest parked in
 * the OS idle loop (0x805F50B0) with RunQueueBits == 0, which means every thread
 * is blocked and nothing on the host side ever signals the queue they are on.
 * Enumerating the still-occupied queues names the missing wake source directly
 * instead of guessing at it. */
#define TLS_SLEEP_QUEUE_MAX 48
static u32 s_sleep_queues[TLS_SLEEP_QUEUE_MAX];
static u32 s_sleep_queue_lr[TLS_SLEEP_QUEUE_MAX];
static u32 s_sleep_queue_count = 0;

static void tls_note_sleep_queue(u32 queue_addr, u32 caller_lr) {
    if (queue_addr < 0x80000000u || queue_addr >= 0x94000000u) return;
    for (u32 i = 0; i < s_sleep_queue_count; i++) {
        if (s_sleep_queues[i] == queue_addr) return;
    }
    if (s_sleep_queue_count < TLS_SLEEP_QUEUE_MAX) {
        s_sleep_queue_lr[s_sleep_queue_count] = caller_lr;
        s_sleep_queues[s_sleep_queue_count++] = queue_addr;
    }
}
void tls_dump_sleep_queues(CPUState* ctx) {
    printf("\n[Runner] OSThreadQueues that still hold waiters (%u queues observed):\n",
           s_sleep_queue_count);
    for (u32 i = 0; i < s_sleep_queue_count; i++) {
        u32 q = s_sleep_queues[i];
        u32 head = mem_read32(ctx, q);
        if (!head) continue;
        if (head < 0x80000000u || head >= 0x94000000u) {
            printf("         queue 0x%08X: head 0x%08X (not a thread pointer)\n", q, head);
            continue;
        }
        printf("         queue 0x%08X (first sleep from lr=0x%08X):\n", q, s_sleep_queue_lr[i]);
        u32 t = head;
        for (int n = 0; n < 8 && t >= 0x80000000u && t < 0x94000000u; n++) {
            u16 state = mem_read16(ctx, t + 0x2C8);
            s32 susp = (s32)mem_read32(ctx, t + 0x2CC);
            u32 prio = mem_read32(ctx, t + 0x2D0);
            u32 srr0 = mem_read32(ctx, t + 0x198);   /* context.srr0 = resume PC */
            u32 lr = mem_read32(ctx, t + 0x084);     /* context.lr */
            u32 sp = mem_read32(ctx, t + 0x004);     /* context.gpr[1] */
            printf("            thread 0x%08X state=%u susp=%d prio=%u resumePC=0x%08X lr=0x%08X sp=0x%08X\n",
                   t, state, susp, prio, srr0, lr, sp);
            /* Walk the blocked thread's own stack: each frame stores the caller's
             * SP then the caller's LR, so these return addresses name the call
             * chain that blocked it. */
            u32 f = sp;
            for (int depth = 0; depth < 6; depth++) {
                if (f < 0x80000000u || f >= 0x84000000u || (f & 3u)) break;
                u32 back = mem_read32(ctx, f);
                printf("               sp=0x%08X callerLR=0x%08X back=0x%08X\n",
                       f, mem_read32(ctx, f + 4), back);
                if (back <= f) break;
                f = back;
            }
            u32 next = mem_read32(ctx, t + 0x2E0);
            if (next == t) break;
            t = next;
        }
    }
    fflush(stdout);
}

/* Wake registry: who signals which OSThreadQueue. A deadlock is usually a queue
 * that has waiters and never receives a wakeup, so counting OSWakeupThread per
 * queue (and printing the first caller) separates "nobody signals it" from "the
 * signal is delivered but does not release the waiter". Dumped at shutdown. */
#define TLS_WAKE_QUEUE_MAX 64
static u32 s_wake_q[TLS_WAKE_QUEUE_MAX];
static u32 s_wake_count[TLS_WAKE_QUEUE_MAX];
static u32 s_wake_lr[TLS_WAKE_QUEUE_MAX];
static u32 s_wake_qn = 0;

static void tls_note_wake(u32 queue_addr, u32 caller_lr) {
    if (queue_addr < 0x80000000u || queue_addr >= 0x94000000u) return;
    for (u32 i = 0; i < s_wake_qn; i++) {
        if (s_wake_q[i] == queue_addr) { s_wake_count[i]++; return; }
    }
    if (s_wake_qn < TLS_WAKE_QUEUE_MAX) {
        s_wake_q[s_wake_qn] = queue_addr;
        s_wake_count[s_wake_qn] = 1;
        s_wake_lr[s_wake_qn] = caller_lr;
        s_wake_qn++;
    }
}

void tls_dump_wake_queues(CPUState* ctx) {
    (void)ctx;
    printf("\n[Runner] OSWakeupThread calls per queue (%u queues signalled):\n", s_wake_qn);
    for (u32 i = 0; i < s_wake_qn; i++) {
        printf("         0x%08X  x%-6u first caller lr=0x%08X\n",
               s_wake_q[i], s_wake_count[i], s_wake_lr[i]);
    }
    fflush(stdout);
}

/* Method activity taps. When the Chapter-1 task stops progressing it is not
 * obvious which of the four sequence-unit methods (IsReady / Init / Update /
 * Draw) stopped being called first, and "no Update" looks the same whether the
 * driver stopped or the task refused to advance. Record count + first/last frame
 * per method and print them at shutdown. */
#define TLS_TAPS 8
static const char* s_tap_name[TLS_TAPS];
static u32 s_tap_count[TLS_TAPS];
static int s_tap_first[TLS_TAPS];
static int s_tap_last[TLS_TAPS];

static void tls_tap(int id, const char* name, int frame) {
    if (id < 0 || id >= TLS_TAPS) return;
    if (s_tap_count[id] == 0) {
        s_tap_name[id] = name;
        s_tap_first[id] = frame;
    }
    s_tap_count[id]++;
    s_tap_last[id] = frame;
}

void tls_dump_taps(void) {
    printf("\n[Runner] Method activity (first/last frame each was dispatched):\n");
    for (int i = 0; i < TLS_TAPS; i++) {
        if (s_tap_count[i] == 0) continue;
        printf("         %-24s calls=%-6u first=%-5d last=%-5d\n",
               s_tap_name[i] ? s_tap_name[i] : "?", s_tap_count[i],
               s_tap_first[i], s_tap_last[i]);
    }
    fflush(stdout);
}

/* Tail ring of OSSleepThread calls. First-sleep-per-queue (TLS_WAIT_PROBE=all)
 * lists the queues in use but not which sleep came last: when the whole engine
 * loop stops at one particular frame, the final sleeps identify the thread that
 * never came back. TLS_SLEEP_TAIL=1 keeps the last 32 and prints them at
 * shutdown with the queue, the caller and the sleeping thread. */
#define TLS_SLEEP_TAIL_N 32
static u32 s_sleep_tail_q[TLS_SLEEP_TAIL_N];
static u32 s_sleep_tail_lr[TLS_SLEEP_TAIL_N];
static u32 s_sleep_tail_thr[TLS_SLEEP_TAIL_N];
static int s_sleep_tail_frame[TLS_SLEEP_TAIL_N];
static u32 s_sleep_tail_n = 0;
static u32 s_sleep_tail_pos = 0;
static int s_sleep_tail_on = -1;

static void tls_note_sleep_tail(CPUState* ctx, u32 queue_addr) {
    extern int g_runner_current_frame;
    if (s_sleep_tail_on < 0) s_sleep_tail_on = getenv("TLS_SLEEP_TAIL") ? 1 : 0;
    if (!s_sleep_tail_on) return;
    s_sleep_tail_q[s_sleep_tail_pos] = queue_addr;
    s_sleep_tail_lr[s_sleep_tail_pos] = ctx->lr;
    s_sleep_tail_thr[s_sleep_tail_pos] = mem_read32(ctx, 0x800000E4);
    s_sleep_tail_frame[s_sleep_tail_pos] = g_runner_current_frame;
    s_sleep_tail_pos = (s_sleep_tail_pos + 1) % TLS_SLEEP_TAIL_N;
    if (s_sleep_tail_n < TLS_SLEEP_TAIL_N) s_sleep_tail_n++;
}

void tls_dump_sleep_tail(void) {
    if (s_sleep_tail_n == 0) return;
    printf("\n[Runner] Last %u OSSleepThread calls (oldest first):\n", s_sleep_tail_n);
    for (u32 i = 0; i < s_sleep_tail_n; i++) {
        u32 idx = (s_sleep_tail_pos + TLS_SLEEP_TAIL_N - s_sleep_tail_n + i) % TLS_SLEEP_TAIL_N;
        printf("         frame=%-5d thread=0x%08X queue=0x%08X lr=0x%08X\n",
               s_sleep_tail_frame[idx], s_sleep_tail_thr[idx],
               s_sleep_tail_q[idx], s_sleep_tail_lr[idx]);
    }
    fflush(stdout);
}

void tls_dump_watched_object(CPUState* ctx) {
    const char* env = getenv("TLS_DUMP_OBJ");
    if (!env) return;
    u32 base = (u32)strtoul(env, NULL, 0);
    if (base < 0x80000000u || !resolve_guest_pointer(ctx, base)) return;
    printf("\n[Runner] Object dump at 0x%08X (TLS_DUMP_OBJ):\n", base);
    for (u32 off = 0; off < 0x80; off += 16) {
        printf("         0x%08X:", base + off);
        for (u32 j = 0; j < 16; j += 4) printf(" %08X", mem_read32(ctx, base + off + j));
        printf("\n");
    }
    /* Follow the first heap-looking pointers: a stalled operation manager keeps
     * its pending request in one of its fields, and request objects often carry
     * the source file name as inline text. */
    for (u32 off = 0; off < 0x40; off += 4) {
        u32 p = mem_read32(ctx, base + off);
        if (p < 0x80000000u || p >= 0x94000000u || (p & 3u) || !resolve_guest_pointer(ctx, p)) continue;
        printf("         -> [0x%02X] 0x%08X:\n", off, p);
        for (u32 k = 0; k < 0x40; k += 16) {
            printf("            0x%08X:", p + k);
            for (u32 j = 0; j < 16; j += 4) printf(" %08X", mem_read32(ctx, p + k + j));
            printf("\n");
        }
        for (u32 off2 = 0; off2 < 0x40; off2++) {
            const char* s = (const char*)resolve_guest_pointer(ctx, p + off2);
            if (!s) continue;
            if ((s[0] >= 'a' && s[0] <= 'z') && (s[1] >= 'a' && s[1] <= 'z') && s[2] == '/') {
                printf("            name@0x%02X: '%s'\n", off2, s);
                break;
            }
        }
    }
    fflush(stdout);
}

/* The anime-track "safeguards" that used to live here clamped gpr[24], gpr[25] and
 * the words at 300(r26)/316(r29) whenever they exceeded 256. Their premise was wrong:
 * the recompiled code at 0x80200D00 loads 304(r26) - a pointer - and 0x80200D7C loads
 * 312(r29); neither is a track count, so the clamps rewrote memory the loop never
 * reads. One of them also zeroed gpr[24] before fn_801FFA04 sized a staging buffer,
 * which left the buffer NULL and made the engine memcpy animation data to address 0,
 * destroying __OSCurrentThread at 0x800000E4 and the rest of the OS low page. Verified
 * by TLS_MEMCPY_PROBE: memcpy(dst=0x00000000, src=0x90303F14, len=450) from
 * lr=0x801FFFB4 stopped happening once the generated chunks were re-lifted with
 * DolRecomp and the in-chunk copies of these clamps were gone. They are removed for
 * good; TLS_MEMCPY_PROBE / TLS_WATCH_CURRENT_THREAD still watch for their return. */

/* Fixed-size ring of the last TLS_TAIL_N dispatches with the whole argument set.
 * The 64-entry tls_dump_recent_calls ring is too coarse to follow one deep call
 * chain into a bad return, and streaming every dispatch from a frame boundary
 * would overflow before the defect. Keeping a 256-dispatch tail in memory and
 * dumping it at the moment the guest leaves code shows the exact call chain.
 * Inert unless TLS_TAIL_RING=1. */
#define TLS_TAIL_N 256
typedef struct {
    u32 pc, lr, sp, r3, r4, r5, r6, r7, ctr;
    int frame;
    int cb;
} TlsTailEntry;
static TlsTailEntry s_tailbuf[TLS_TAIL_N];
static u32 s_tailpos = 0, s_tailcount = 0;

static int tls_tail_enabled(void) {
    static int s_on = -1;
    if (s_on < 0) s_on = getenv("TLS_TAIL_RING") ? 1 : 0;
    return s_on;
}

static void tls_tail_push(CPUState* ctx, u32 pc) {
    if (!tls_tail_enabled()) return;
    extern int g_runner_current_frame;
    TlsTailEntry* e = &s_tailbuf[s_tailpos];
    e->pc = pc; e->lr = ctx->lr; e->sp = ctx->gpr[1];
    e->r3 = ctx->gpr[3]; e->r4 = ctx->gpr[4]; e->r5 = ctx->gpr[5];
    e->r6 = ctx->gpr[6]; e->r7 = ctx->gpr[7]; e->ctr = ctx->ctr;
    e->frame = g_runner_current_frame; e->cb = g_host_callback_depth;
    s_tailpos = (s_tailpos + 1) % TLS_TAIL_N;
    if (s_tailcount < TLS_TAIL_N) s_tailcount++;
}

static void tls_tail_dump(const char* why) {
    if (!tls_tail_enabled() || s_tailcount == 0) return;
    printf("\n[TLS TailRing] %s - last %u dispatches (oldest first):\n", why, s_tailcount);
    for (u32 i = 0; i < s_tailcount; i++) {
        u32 idx = (s_tailpos + TLS_TAIL_N - s_tailcount + i) % TLS_TAIL_N;
        TlsTailEntry* e = &s_tailbuf[idx];
        printf("   f=%d cb=%d pc=0x%08X lr=0x%08X sp=0x%08X r3=0x%08X r4=0x%08X r5=0x%08X "
               "r6=0x%08X r7=0x%08X ctr=0x%08X\n",
               e->frame, e->cb, e->pc, e->lr, e->sp, e->r3, e->r4, e->r5, e->r6, e->r7, e->ctr);
    }
    fflush(stdout);
}

/* ---- Mode-25 handover probe (handover 5c.25) ------------------------------
 * Mode 25 is the title's LAST mode (jump table 0x807939B8[25] -> 0x80535B14) and
 * it is the one that actually hands the game over: its state-0 path ends in
 * `fn_80572B70(..., "Game")` (0x80535D00), which stores a name->id lookup of the
 * sequence "Game" into g_seqmgr->[80]. Everything else is gating:
 *
 *   0x80535B34  r3 = *(u32*)(task + 0x2C8);        // object made by fn_8006A250
 *   0x80535B38  r0 = *(u32*)(r3 + 76);
 *   0x80535B3C  if (r0 < 60) return;               // gate A: counter must reach 60
 *   0x80535B44  if (fn_800CB538(task + 0x284) != 0) return;   // gate B: handle idle
 *   0x80535B6C  switch (*(u32*)(task + 0x2B4)) { 0: build req; 1/2: log only }
 *
 * fn_800CB538(slot) is `slot[0] ? progressOf(slot[0][4]) : 0` and progressOf is
 * fn_8070ABE0's ratio of fields +108/+112, reduced to "is it non-zero" - so gate B
 * opens when the handle's object reports zero progress (either not started or
 * finished; the difference is what this probe measures).
 *
 * TLS_MODE25_PROBE=1 dumps gate A's counter and gate B's handle whenever either
 * changes, plus a periodic line while stuck. Inert unless set. */
static int tls_mode25_probe_on(void) {
    static int s = -1;
    if (s < 0) s = getenv("TLS_MODE25_PROBE") ? 1 : 0;
    return s;
}
static u32 g_m25_task = 0;        /* task pointer seen in mode 25 (for gate B) */
static u32 g_m25_cb_n = 0;        /* fn_800CB538 calls seen for that handle */
static int g_m25_seen = 0;

/* ---- Chapter-1 scene state machine probe (handover 5c.26) -------------------
 * `GameTask::Update` (0x80368280) is entered with r3 = the game task object.
 * Its state word is +0x5538 (21816): compared against 9 at 0x8036830C and
 * dispatched through a jump table built as
 *
 *     0x80368314  lis  r4, 0x8079
 *     0x8036831C  addi r4, r4, -23960      -> 0x8078A268
 *
 * NOTE: 5c.25 recorded that table as 0x8079A268; the words at 0x8079A268 are
 * float data (0x3CADB61C, ...) and decode as nonsense instructions. The real
 * table entries, read from the DOL, are
 *
 *   0 -> 0x8036A10C (just `b 0x8036B420`; state 0 itself is taken by the
 *                    `beq` at 0x80368304, which lands on 0x8036A110)
 *   1 -> 0x8036832C   2 -> 0x8036881C   3 -> 0x80368864   4 -> 0x80368B94
 *   5 -> 0x80368DB8   6 -> 0x803690EC   7 -> 0x8036919C   8 -> 0x803691EC
 *   9 -> 0x80369454   >9 -> 0x8036B420 (the shared tail)
 *
 * +0x5744 is the frame counter the function increments first, +0x5748 a
 * countdown it decrements, and +0x4424 a 15-frame clock derived from +0x5744
 * by the two `mulhw` steps at 0x803682EC..0x803682FC.
 *
 * `blr` leaves the chunk through dolrecomp_call, so every jump-table entry is
 * seen by this dispatcher exactly once per dispatch - which is what the hit
 * counters below count.
 *
 * TLS_SCENE_SM_PROBE=1 logs the state word on every change (with the operands
 * the state's own handler will test) and a heartbeat every 120 entries. Inert
 * unless set. */
static int tls_scene_sm_probe_on(void) {
    static int s = -1;
    if (s < 0) s = getenv("TLS_SCENE_SM_PROBE") ? 1 : 0;
    return s;
}

/* CHAPTER-1 ENTRY CHAIN (5c.46 AP-AH). The outer state word +0x5538 can become 1
 * in exactly ONE place in the whole image: 0x8036F5D8, inside fn_8036F268, as
 *     0x8036F5C8  lwz     r0, 0x54F0(r31)   ; requested state
 *     0x8036F5CC  li/addic r3, r0 + 1
 *     0x8036F5D8  stw     r3, 0x5538(r31)   ; outer state = request + 1
 * so request 0 -> state 1 (start the scene), request 1 -> state 2 (loading),
 * request 2 -> state 3. The other ten stores to +0x5538 are the state machine's
 * own transitions (0x80368458..0x80369A2C), and none of them stores 1.
 * The request word is written by two leaf helpers - fn_80370B78 (request 1) and
 * fn_80370BD0 (request 2) - and zeroed by the constructor at 0x80365970.
 * This probe reports the chain instead of inferring it: the consumer's entry (with
 * the request it will consume), both request setters (with their caller's lr), the
 * four callers of the consumer, and the global the two direct call sites pass as
 * `this` (`*(r13-25232)` = 0x8087F010). Inert unless TLS_ENTRY_PROBE=1. */
static int tls_entry_probe_on(void) {
    static int s = -1;
    if (s < 0) s = getenv("TLS_ENTRY_PROBE") ? 1 : 0;
    return s;
}

static void tls_entry_line(CPUState* ctx, const char* what, u32 obj, u32 a, u32 b) {
    extern int g_runner_current_frame;
    u32 req = 0xFFFFFFFFu, st = 0xFFFFFFFFu, ph = 0xFFFFFFFFu;
    if (obj >= 0x80000000u && obj < 0x83000000u && resolve_guest_pointer(ctx, obj)) {
        req = mem_read32(ctx, obj + 0x54F0);
        st  = mem_read32(ctx, obj + 0x5538);
        ph  = mem_read32(ctx, obj + 0x54E4);
    }
    printf("[TLS Entry] f=%d %-20s obj=0x%08X req(54F0)=0x%08X state(5538)=0x%08X ph(54E4)=0x%08X a=0x%08X b=0x%08X lr=0x%08X\n",
           g_runner_current_frame, what, obj, req, st, ph, a, b, ctx->lr);
    fflush(stdout);
}
static u32 g_ssm_task = 0;
static u32 g_ssm_state = 0xFFFFFFFFu;
static u32 g_ssm_phase = 0xFFFFFFFFu;
static u32 g_ssm_hits[10];
static long g_ssm_entries = 0;
static int g_ssm_call_1231 = 0;
static int g_ssm_call_3e44 = 0;
static int g_ssm_g0_call = 0;
static u32 g_ssm_last_cmd = 0xFFFFFFFFu;
static int g_ph13_update_calls = 0;
static u32 g_ssm_g2w = 0xFFFFFFFFu;

/* Chapter-1 sub-phase machine (a SECOND jump table, not the +0x5538 one).
 * State 0's common tail at 0x8036A444 dispatches on +0x54E4:
 *     0x8036A450  lis r3, 0x8079
 *     0x8036A458  addi r3, r3, -24020        -> 0x8078A22C
 *     0x8036A45C  lwzx; mtlr; blr
 * decode (0..14): 0->8036A554 1->8036A468 2,3,4->8036B198(tail) 5->8036A484
 * 6->8036A8E8 7->8036A940 8->8036AAB8 9->8036B01C 10,11->8036B058
 * 12->8036B110 13->8036B134 14->8036AA44
 * Phase 1 (0x8036A468) is the one that clears +0x54F0, and GameTask::Init
 * (0x8036F5D8) sets the OUTER state to *(task+0x54F0)+1 - so phase 1 is the
 * bridge from "outer state 0, no game" to the playable states. */
static const u32 g_ssm_phase_entry[15] = {
    0x8036A554u, 0x8036A468u, 0x8036B198u, 0x8036B198u, 0x8036B198u,
    0x8036A484u, 0x8036A8E8u, 0x8036A940u, 0x8036AAB8u, 0x8036B01Cu,
    0x8036B058u, 0x8036B058u, 0x8036B110u, 0x8036B134u, 0x8036AA44u
};

static void tls_scene_sm_hit(int idx) {
    if (!tls_scene_sm_probe_on()) return;
    if (idx >= 0 && idx < 10) g_ssm_hits[idx]++;
}

/* Task-manager census (handover 5c.30 synthesis): the Chapter-1 stall and "no
 * player/scene task is ever created" may be the same defect seen from two ends.
 * [0x8087EE94] is the task manager; +0 is the count, +8 the array, 20 bytes per
 * slot (+12 update fn, +16 task). Print on EVERY change so a transient
 * registration cannot hide between the periodic telemetry dumps. */
static void tls_task_census(CPUState* ctx) {
    extern int g_runner_current_frame;
    static u32 s_cnt = 0xFFFFFFFFu;
    static u32 s_slots = 0xFFFFFFFFu;
    u32 mgr = mem_read32(ctx, 0x8087EE94u);
    if (!mgr) return;
    u32 cnt = mem_read32(ctx, mgr);
    u32 arr = mem_read32(ctx, mgr + 8);
    /* The COUNT is not the whole story (AP-AQ item 18): a task can be REPLACED in place - the count stays 3
     * while a slot's update/task pointer changes - and a count-only watch reports that as "no change", which is
     * exactly how the field's task graph looked static while the popup came and went. Hash the slot contents too
     * and print whenever either the count or a slot moves. */
    u32 slots = 0x811c9dc5u;
    {
        u32 i;
        for (i = 0; i < cnt && i < 8; i++) {
            u32 slot = arr + i * 20u;
            slots = (slots ^ mem_read32(ctx, slot + 12)) * 0x01000193u;
            slots = (slots ^ mem_read32(ctx, slot + 16)) * 0x01000193u;
            slots = (slots ^ mem_read32(ctx, slot + 0)) * 0x01000193u;
        }
    }
    if (cnt == s_cnt && slots == s_slots) return;
    s_cnt = cnt;
    s_slots = slots;
    {
        u32 i;
        printf("[TLS SceneSM] f=%d TASKS count=%u arr=0x%08X:", g_runner_current_frame, cnt, arr);
        for (i = 0; i < cnt && i < 8; i++) {
            u32 slot = arr + i * 20u;
            printf(" [%u up=0x%08X task=0x%08X w0=0x%08X]", i, mem_read32(ctx, slot + 12),
                   mem_read32(ctx, slot + 16), mem_read32(ctx, slot + 0));
        }
        printf("\n");
        fflush(stdout);
    }
}

static void tls_scene_sm_enter(CPUState* ctx, u32 task) {
    extern int g_runner_current_frame;
    tls_task_census(ctx);
    /* Sequence manager census. The telemetry dump has said `Sequence: 'UnknownSeq'` for
     * the WHOLE Chapter-1 run, which was never questioned. If the manager never actually
     * switched to the 'Game' sequence, then everything the sequence's own setup does -
     * including creating the player/scene task - never runs, and the phase-13 stall is a
     * symptom of that. SetNextSequence only stores a pending id (g->[80]); the transition
     * itself has to move it into the current-sequence fields. Print them on change. */
    {
        static u32 s_key = 0xFFFFFFFFu;
        /* The REAL sequence manager is *(r13-26368) - the object SetNextSequence uses
         * (measured 0x80BB5CC0). [0x8087EE90] (0x80E9DB00) is a DIFFERENT object whose
         * +0x48/+0x50/+0x80 are all zero; reading it produced a false "the sequence was
         * never set" reading. SetNextSequence('Game') does succeed: it stores id 12 into
         * manager+80 (measured at frame 1728). So watch +80 (pending) and the surrounding
         * fields for the transition being consumed. */
        u32 mgr = mem_read32(ctx, ctx->gpr[13] - 26368u);
        if (mgr) {
            u32 f76 = mem_read32(ctx, mgr + 76);
            u32 f80 = mem_read32(ctx, mgr + 80);
            u32 f84 = mem_read32(ctx, mgr + 84);
            u32 f88 = mem_read32(ctx, mgr + 88);
            u32 key = (f80 & 0xFFu) | ((f84 & 0xFFu) << 8) | ((f88 & 0xFFu) << 16);
            if (key != s_key) {
                s_key = key;
                printf("[TLS SceneSM] f=%d SEQ mgr=0x%08X at76=0x%08X at80=0x%08X at84=0x%08X at88=0x%08X\n",
                       g_runner_current_frame, mgr, f76, f80, f84, f88);
                /* at88 looks like the current-sequence object; +4 is what the telemetry
                 * helper treats as a name pointer. Dump the leading words and any
                 * resolvable strings so the sequence can be NAMED, not just numbered. */
                if (f88 >= 0x80000000u && f88 < 0x83000000u) {
                    int i;
                    u32 sp  = mem_read32(ctx, f88 + 4);
                    u32 sp2 = mem_read32(ctx, f88 + 8);
                    const char* s1 = (sp  >= 0x80000000u && sp  < 0x83000000u) ?
                                     (const char*)resolve_guest_pointer(ctx, sp) : 0;
                    const char* s2 = (sp2 >= 0x80000000u && sp2 < 0x83000000u) ?
                                     (const char*)resolve_guest_pointer(ctx, sp2) : 0;
                    printf("[TLS SceneSM] f=%d SEQOBJ 0x%08X:", g_runner_current_frame, f88);
                    for (i = 0; i < 8; i++) printf(" %08X", mem_read32(ctx, f88 + (u32)i * 4));
                    printf(" | +4:%s | +8:%s\n",
                           (s1 && s1[0] >= 0x20 && s1[0] <= 0x7E) ? s1 : "-",
                           (s2 && s2[0] >= 0x20 && s2[0] <= 0x7E) ? s2 : "-");
                    /* One-shot deeper dump: if the 'Game' sequence carries a step/progress
                     * field, it should be somewhere in here - and a stuck counter would name
                     * the thing that never advances. */
                    {
                        static int s_deep = 0;
                        if (!s_deep) {
                            s_deep = 1;
                            printf("[TLS SceneSM] f=%d SEQOBJ24 0x%08X:", g_runner_current_frame, f88);
                            for (i = 0; i < 24; i++)
                                printf(" %08X", mem_read32(ctx, f88 + (u32)i * 4));
                            printf("\n");
                        }
                    }
                    /* The words at +0x48..+0x5C are small integers (measured 0,2,4,1 at
                     * frame 2115) - the shape of a step/index set. Watch them: a counter
                     * that should advance but never does names the stuck step. */
                    {
                        static u32 s_ck = 0xFFFFFFFFu;
                        u32 w48 = mem_read32(ctx, f88 + 0x48);
                        u32 w4c = mem_read32(ctx, f88 + 0x4C);
                        u32 w50 = mem_read32(ctx, f88 + 0x50);
                        u32 w54 = mem_read32(ctx, f88 + 0x54);
                        u32 w58 = mem_read32(ctx, f88 + 0x58);
                        u32 ck = (w48 & 0xFFu) | ((w4c & 0xFFu) << 8) |
                                 ((w50 & 0xFFu) << 16) | ((w54 & 0xFFu) << 24);
                        (void)w58;
                        if (ck != s_ck) {
                            s_ck = ck;
                            printf("[TLS SceneSM] f=%d SEQSTEP +48=%u +4C=%u +50=%u +54=%u +58=%u\n",
                                   g_runner_current_frame, w48, w4c, w50, w54, w58);
                            fflush(stdout);
                        }
                    }
                }
                fflush(stdout);
            }
        }
    }
    u32 st  = mem_read32(ctx, task + 0x5538);
    u32 ctr = mem_read32(ctx, task + 0x5744);
    u32 cd  = mem_read32(ctx, task + 0x5748);
    u32 clk = mem_read32(ctx, task + 0x4424);
    int changed = (st != g_ssm_state || task != g_ssm_task);
    u32 ph = mem_read32(ctx, task + 0x54E4);
    u32 g2v = mem_read32(ctx, ctx->gpr[13] - 25136u);
    u32 g2ok_v = (g2v >= 0x80000000u && g2v < 0x83000000u) ? g2v : 0;
    u32 g2_3468 = g2ok_v ? mem_read32(ctx, g2ok_v + 3468) : 0;
    g_ssm_entries++;
    if (g2_3468 != g_ssm_g2w) {
        printf("[TLS SceneSM] f=%d g2_3468 %u -> %u (phase=%u state=%u)\n",
               g_runner_current_frame, g_ssm_g2w, g2_3468, ph, st);
        fflush(stdout);
        g_ssm_g2w = g2_3468;
    }
    if (ph != g_ssm_phase) {
        printf("[TLS SceneSM] f=%d PHASE %d -> %u (outer state=%u ctr=%u f54e8=%u f54ec=%u f54f0=0x%08X)\n",
               g_runner_current_frame, (int)g_ssm_phase, ph, st, ctr,
               mem_read32(ctx, task + 0x54E8), mem_read32(ctx, task + 0x54EC),
               mem_read32(ctx, task + 0x54F0));
        fflush(stdout);
        g_ssm_phase = ph;
    }
    if (changed) {
        int i;
        printf("[TLS SceneSM] f=%d ENTER obj=0x%08X state=%u (was %d) ctr=%u cd=%u clk=%u prev_hits=",
               g_runner_current_frame, task, st, (int)g_ssm_state, ctr, cd, clk);
        for (i = 0; i < 10; i++) printf("%s%u", i ? "," : "", g_ssm_hits[i]);
        printf("\n");
        fflush(stdout);
        memset(g_ssm_hits, 0, sizeof(g_ssm_hits));
        g_ssm_state = st;
        g_ssm_task  = task;
    }
    if (changed || (g_ssm_entries % 120) == 0) {
        /* State-0's own gate chain, read at its offsets (0x8036A110..):
         *   0x8036A1C8  g = *(r13 - 26136); if (*(g + 404) == 0) -> tail
         *   0x8036A1D8  f54e4 = *(task + 0x54E4); if == 8 -> ctr--
         *   0x8036A1F0  if (ctr < 0x5460) -> tail
         *   0x8036A1FC  if (f54e4 == 6) { handle = *(task+0x575C); ... }
         *   0x8036A224  if (*(task+0x575C) == 0) -> create the object via fn_8006A250
         * so print all of them verbatim rather than reading the branches. */
        u32 gA   = mem_read32(ctx, ctx->gpr[13] - 26136u);
        u32 gAok = (gA >= 0x80000000u && gA < 0x83000000u) ? gA : 0;
        u32 a404 = gAok ? mem_read32(ctx, gAok + 404) : 0;
        u32 gB   = mem_read32(ctx, ctx->gpr[13] - 24096u);
        u32 gBok = (gB >= 0x80000000u && gB < 0x83000000u) ? gB : 0;
        u32 b72  = gBok ? mem_read32(ctx, gBok + 72) : 0;
        u32 bOk2 = (b72 >= 0x80000000u && b72 < 0x83000000u) ? b72 : 0;
        u32 f54e4 = mem_read32(ctx, task + 0x54E4);
        u32 f54e8 = mem_read32(ctx, task + 0x54E8);
        u32 f54ec = mem_read32(ctx, task + 0x54EC);
        u32 f566c = mem_read32(ctx, task + 0x566C);
        u32 f5674 = mem_read32(ctx, task + 0x5674);
        u32 f575c = mem_read32(ctx, task + 0x575C);
        u32 f5624 = mem_read32(ctx, task + 0x5624);
        u32 f56ec = mem_read32(ctx, task + 0x56EC);
        u32 f10d8 = mem_read32(ctx, task + 0x10D8);
        /* Phase 0's success gate (0x8036A554..0x8036A5C0):
         *   g2 = *(r13 - 25136)
         *   if (g2->[3468] == 1 && fn_801231D0(singleton + 0x48C, 1)) {
         *       fn_803E4478(g2);        <- the only path out of phase 0 that
         *       return tail;               does any work
         *   }
         * so print g2 and its +3468 word, and count the two calls. */
        {
            u32 g2   = mem_read32(ctx, ctx->gpr[13] - 25136u);
            u32 g2ok = (g2 >= 0x80000000u && g2 < 0x83000000u) ? g2 : 0;
            u32 sub  = gAok ? gAok + 0x48C : 0;
            printf("[TLS SceneSM] f=%d GATES2 phase=%u g2=0x%08X g2_3468=%u | "
                   "call801231D0=%d call803E4478=%d\n",
                   g_runner_current_frame, ph, g2ok,
                   g2ok ? mem_read32(ctx, g2ok + 3468) : 0,
                   g_ssm_call_1231, g_ssm_call_3e44);
            if (sub) {
                int i;
                printf("[TLS SceneSM] f=%d SUB48C 0x%08X:", g_runner_current_frame, sub);
                for (i = 0; i < 10; i++) printf(" %08X", mem_read32(ctx, sub + i * 4));
                printf("\n");
            }
            /* Phase 13's only exits (0x8036B134..0x8036B174):
             *   obj = *(task+0x56EC)
             *   if ((obj->[0x38] & 2) == 2 && obj->[0x88] == 0)  fn_805BA358(next+608)
             *   else if (obj->[0x88] == 4)                        fn_80376568(task)
             * so these two words are the whole decision. */
            {
                u32 o56ec = mem_read32(ctx, task + 0x56EC);
                u32 ok    = (o56ec >= 0x80000000u && o56ec < 0x83000000u) ? o56ec : 0;
                u32 o38   = ok ? mem_read32(ctx, ok + 0x38) : 0;
                u32 o88   = ok ? mem_read32(ctx, ok + 0x88) : 0;
                printf("[TLS SceneSM] f=%d PH13OBJ obj=0x%08X o38=0x%08X (bit1=%u) o88=%u (%s)\n",
                       g_runner_current_frame, ok, o38, (o38 >> 1) & 1u, o88,
                       (o88 == 0) ? "zero" : (o88 == 4 ? "FOUR" : "other"));
            }
        }
        printf("[TLS SceneSM] f=%d GATES state=%u ctr=%u/21600 f54e4=%u f54e8=%u f54ec=%u | "
               "gA=0x%08X gA404=%u | gB=0x%08X gB72=0x%08X b12a4=0x%08X bC48=0x%08X | "
               "f566c=%u f5674=%u f575c=0x%08X f5624=0x%08X f56ec=0x%08X f10d8=0x%08X\n",
               g_runner_current_frame, st, ctr, f54e4, f54e8, f54ec,
               gAok, a404, gBok, b72,
               bOk2 ? mem_read32(ctx, bOk2 + 0x12A4) : 0,
               bOk2 ? mem_read32(ctx, bOk2 + 0xC48) : 0,
               f566c, f5674, f575c, f5624, f56ec, f10d8);
        fflush(stdout);
    }
}

/* Earliest frame the async-pool probe reports from (TLS_ASYNC_PROBE_FROM). The pool's
 * one known burst is at frame 376; a later start makes a long run answer "is anything
 * ever posted again" instead of spending the whole report on that burst. */
static int tls_async_probe_from(void) {
    static int v = -2;
    if (v == -2) {
        const char* e = getenv("TLS_ASYNC_PROBE_FROM");
        v = e ? atoi(e) : 0;
        if (v < 0) v = 0;
    }
    return v;
}

/* TLS_ASYNC_IO_COMPLETE=1: deliver streaming (0x8046BBE0) read completions through the
 * guest's own async route - queued and dispatched at the guest's idle point by
 * tls_dvd_service_callback - instead of finishing them inside DVDReadAsyncPrio.
 * Default off: every streaming read in the engine (title, menu, Chapter 1) goes through
 * that one call, so this is an experiment to be judged on the invariant hash, not a fix. */
static int tls_async_io_complete(void) {
    static int v = -1;
    if (v < 0) v = getenv("TLS_ASYNC_IO_COMPLETE") ? 1 : 0;
    return v;
}

/* Dump a dispatch/type table ONCE, as it exists in the RUNNING image. The on-disk ELF cannot
 * be used for this: the game constructs these tables at runtime, so `build/SLSEXJ/main.elf`
 * shows data addresses where the live table holds code (measured: the layout container's
 * vptr 0x80782A80 has 0x80782A70/+0x10 0x8074C788 on disk and 0x801EF894/0x801EF944 live).
 * Slots that land in the text range are marked so a probe target is picked from evidence. */
static void tls_dump_live_table(CPUState* ctx, u32 tv, u32* seen, int* n, const char* what) {
    if (!tv) return;
    for (int k = 0; k < *n; k++) if (seen[k] == tv) return;
    if (*n >= 12) return;
    seen[(*n)++] = tv;
    printf("[PageTree]  %s 0x%08X live words:\n", what, tv);
    for (int w = 0; w < 16; w++) {
        u32 v = mem_read32(ctx, tv + (u32)w * 4);
        printf("[PageTree]    +%02X = 0x%08X%s\n", w * 4, v,
               (v >= 0x80000000u && v <= 0x8071B2F8u) ? "  <TEXT>" : "");
    }
    fflush(stdout);
}

/* Resource-load probe (handover 5c.46 AP-L addendum 3).
 *
 * The two remaining page-art defects are batches 37/38 sampling 0x90D19B80 (a 64x64 CMPR
 * slot in the 0x90D19xxx MEM2 arena) and reading opaque black, while a `CXDecompressFast`
 * lands 0xE0 bytes below it (`dst=0x90D19AA0`). The loader `fn_8046C2D4` is what fills these
 * buffers: it allocates `(size+0x20)&~31` bytes, decompresses into it (or memcpy's), then
 * publishes the pair on the request node as `+0x54 = data, +0x50 = size` and calls
 * `fn_80473104(req, 2)`. Reading that pair at the state-2 call is the *measured* byte extent
 * of every resource loaded at the page, so "did the crest's buffer get written, and how much
 * of it" stops being an inference from a dst address alone.
 *
 * TLS_RES_LOAD_PROBE=1            print (frame, req, ptr, size, name) for every state-2 load
 * TLS_RES_LOAD_DUMP=<lo>,<hi>     also write build/recomp/resload_f<frame>_<ptr>.bin for
 *                                 every load whose [ptr,ptr+size) intersects [lo,hi)
 * TLS_RES_LOAD_FROM=<frame>       suppress both before this frame (a whole run loads
 *                                 thousands of resources; the page window is the subject)
 * Both default off; nothing is printed or written unless set. */
static void tls_res_load_probe(CPUState* ctx) {
    extern int g_runner_current_frame;
    static int s_on = -1, s_from = 0;
    static u32 s_lo = 0, s_hi = 0;
    if (s_on < 0) {
        const char* e = getenv("TLS_RES_LOAD_PROBE");
        s_on = (e && *e && *e != '0') ? 1 : 0;
        const char* f = getenv("TLS_RES_LOAD_FROM");
        if (f) s_from = atoi(f);
        const char* d = getenv("TLS_RES_LOAD_DUMP");
        if (d) {
            unsigned lo = 0, hi = 0;
            if (sscanf(d, "%x,%x", &lo, &hi) == 2 && hi > lo) { s_lo = lo; s_hi = hi; s_on = 1; }
        }
    }
    if (!s_on) return;
    if (ctx->gpr[4] != 2) return;             /* only the "loaded" transition */
    if (g_runner_current_frame < s_from) return;
    u32 req = ctx->gpr[3];
    if (req < 0x80000000u || !resolve_guest_pointer(ctx, req)) return;
    u32 ptr = mem_read32(ctx, req + 0x54);
    u32 size = mem_read32(ctx, req + 0x50);
    char name[72];
    int n = 0;
    for (; n < 63; n++) {
        u8 c = mem_read8(ctx, req + 6 + (u32)n);
        if (!c) break;
        name[n] = (c >= 32 && c < 127) ? (char)c : '.';
    }
    name[n] = 0;
    /* Which arena slot the load touches, so a log line answers "is this the crest?" directly. */
    char hits[160];
    hits[0] = 0;
    if (ptr && size) {
        struct { u32 addr; const char* what; u32 len; } slots[] = {
            { 0x90D19B80u, "crest64x64", 2048u },   /* batches 37/38 sample this */
            { 0x90D1A400u, "next32x32",   512u },
        };
        for (unsigned k = 0; k < sizeof(slots) / sizeof(slots[0]); k++) {
            if (ptr < slots[k].addr + slots[k].len && slots[k].addr < ptr + size) {
                char one[64];
                sprintf(one, " OVERLAPS:%s@+0x%X", slots[k].what, (unsigned)(slots[k].addr - ptr));
                strncat(hits, one, sizeof(hits) - strlen(hits) - 1);
            }
        }
    }
    printf("[ResLoad] f=%d req=0x%08X ptr=0x%08X size=0x%X name='%s'%s\n",
           g_runner_current_frame, req, ptr, size, name, hits);
    fflush(stdout);
    if (s_lo && size && ptr && ptr < s_hi && s_lo < ptr + size) {
        const u8* base = (const u8*)resolve_guest_pointer(ctx, ptr);
        u32 want = size > (1u << 20) ? (1u << 20) : size;
        if (base) {
            char path[160];
            sprintf(path, "build/recomp/resload_f%d_%08X.bin", g_runner_current_frame, ptr);
            FILE* f = fopen(path, "wb");
            if (f) {
                fwrite(base, 1, want, f);
                fclose(f);
                printf("[ResLoad]   wrote %s (%u of 0x%X bytes)\n", path, want, size);
                fflush(stdout);
            }
        }
    }
}

/* Repair impossible child links in the TLSF allocator's large-block table.
 *
 * Why this exists (session 71, dg004_02 stall): when the large allocator splits a
 * free block, the remainder is inserted into a bin and its +0x10/+0x14 tree links
 * are not initialised. If the block's user area still holds stale pointers from an
 * earlier heap layout, the next large request can follow one into an IN-USE block.
 * In the chapter-27 reload this happened at 0x92264898 -> 0x922546A0 (the stale
 * pointer had been left in the coalesced waist-model free chunk since at least
 * phase 14); the 0x1B5A0 motion buffer then landed on top of the live player
 * waist model, its node count became 0x2EB403EC and fn_80091C10 looped forever.
 *
 * Only a link that can never be a heap block (out of range, unaligned, or a size
 * field larger than the arena) is cleared. Manager sentinels (addresses inside
 * the heap manager, not in the arena) are traversed but never modified. The
 * repair is default-on; TLS_ALLOC_REPAIR_OFF=1 restores the old behaviour for an
 * A/B. It writes only when an impossible link is found (first 12 are logged). */
static void tls_alloc_repair_walk(CPUState* ctx, u32 base, u32 end, u32 node,
                                  u32* seen, int* nseen, int depth) {
    if (depth > 48 || !node || !resolve_guest_pointer(ctx, node)) return;
    for (int i = 0; i < *nseen; i++) if (seen[i] == node) return;
    if (*nseen >= 256) return;
    seen[(*nseen)++] = node;
    bool node_is_real = (node >= base && node < end && (node & 7u) == 0u);
    for (int field = 0; field < 2; field++) {
        u32 off = 0x10u + 4u * (u32)field;
        u32 c = mem_read32(ctx, node + off);
        if (!c) continue;
        bool ok = false;
        if (c >= base && c < end && (c & 7u) == 0u) {
            u32 size = mem_read32(ctx, c + 4) & ~3u;
            if (size >= 0x10u && size <= 0x4000000u && (size & 7u) == 0u &&
                c + size <= end)
                ok = true;
        }
        if (ok) {
            tls_alloc_repair_walk(ctx, base, end, c, seen, nseen, depth + 1);
        } else if (node_is_real) {
            mem_write32(ctx, node + off, 0);
            extern int g_runner_current_frame;
            static int s_reports = 0;
            if (s_reports < 12) {
                s_reports++;
                printf("[TLS AllocRepair] f=%d node=0x%08X+0x%X stale=0x%08X cleared\n",
                       g_runner_current_frame, node, off, c);
                fflush(stdout);
            }
        }
    }
}

static void tls_alloc_repair_free_links(CPUState* ctx, u32 mgr) {
    static int s_off = -1;
    if (s_off < 0) s_off = getenv("TLS_ALLOC_REPAIR_OFF") ? 1 : 0;
    if (s_off) return;
    if (!mgr || !resolve_guest_pointer(ctx, mgr)) return;
    u32 base = mem_read32(ctx, mgr + 0x10);
    if (!base || (base & 7u) != 0u) return;
    u32 end = (base < 0x90000000u) ? 0x84000000u : 0x94000000u;
    u32 seen[256];
    int nseen = 0;
    for (int root = 0; root < 32; root++) {
        u32 first = mem_read32(ctx, mgr + 0x12C + (u32)root * 4);
        if (!first) continue;
        tls_alloc_repair_walk(ctx, base, end, first, seen, &nseen, 0);
    }
}

/* ============================================================================================
 * THE REPLACEMENT-DISPATCH GATE (merge of track-b b453ce56, phase 2).
 *
 * `dolrecomp_dispatch_replacement` is called once per guest block, i.e. ~321 000 times per
 * Chapter-1 field frame, and its body is a 355-case `switch (address)` over a sparse u32 range,
 * so GCC lowers it to a decision tree of compare/branch pairs that every block pays before the
 * recompiled code runs. The addresses come from `recomp/tls_repl_gate_table.inc`, which
 * tools/gen_repl_gate.py generates from this switch's own case labels at build time, and a
 * 1024-slot open-addressed hash answers "is this one of them" in one or two L1 loads.
 *
 * WHY THIS IS SOUND AND A LEARNED CACHE IS NOT: `return 0` from this function means "let the
 * original run", but several handlers do that CONDITIONALLY on guest state (they are intercepts
 * that only fire in some states), so "this address returned 0 once" does not imply it will again
 * - track-b measured that a memo of that kind wedges the field (0 vtx / 0 batches at guest frame
 * 2100 where the same build without it draws 261 681 vtx / 70 batches). The gate never reasons
 * about behaviour: an address is either one of the switch's labels or it is not, which is a
 * static property. A hit rate of 100 % or 0 % for a given address is therefore always correct.
 *
 * The instrumentation below (recent-call ring, tail ring) stays OUTSIDE the gate on purpose:
 * it is the crash-dump context (tls_dump_recent_calls names the chain that reached exit()), and
 * losing it would trade a diagnostic for a few nanoseconds. -DTLS_PERF_NO_REPLGATE builds the
 * ungated dispatch so the cost can be re-measured.
 * ============================================================================================ */
#ifndef TLS_PERF_NO_REPLGATE
#define TLS_REPL_GATE_BITS 10
#define TLS_REPL_GATE_SIZE (1u << TLS_REPL_GATE_BITS)
static u32 s_repl_gate[TLS_REPL_GATE_SIZE];
static int s_repl_gate_ready;

static void tls_repl_gate_init(void) {
    static const u32 tls_repl_addrs[] = {
#include "tls_repl_gate_table.inc"
    };
    unsigned n = (unsigned)(sizeof(tls_repl_addrs) / sizeof(tls_repl_addrs[0]));
    for (unsigned i = 0; i < n; i++) {
        u32 h = (tls_repl_addrs[i] * 2654435761u) >> (32u - TLS_REPL_GATE_BITS);
        while (s_repl_gate[h]) h = (h + 1u) & (TLS_REPL_GATE_SIZE - 1u);
        s_repl_gate[h] = tls_repl_addrs[i];
    }
    s_repl_gate_ready = 1;
}

static inline int tls_repl_gate_hit(u32 address) {
    u32 h = (address * 2654435761u) >> (32u - TLS_REPL_GATE_BITS);
    for (unsigned probe = 0; probe < 32u; probe++) {
        u32 key = s_repl_gate[h];
        if (key == address) return 1;
        if (!key) return 0;
        h = (h + 1u) & (TLS_REPL_GATE_SIZE - 1u);
    }
    return 1; /* pathological probe chain: fall through to the switch rather than mis-handle it */
}
#endif /* !TLS_PERF_NO_REPLGATE */

/* 27cn 70: read the atn::Model matrix-set view used by atn_Model_updateMatrices. out[]:
 * 0 slot, 1 flags, 2 mode (*(*(r13-0x670C)+0x2F8)), 3 chosen slot base, 4 container,
 * 5 matrix set, 6..9 counts at +0x14, +0x1c, +0x24, +0x2c (from the mset, or low memory
 * when the pointer is null). Diagnostic only; no guest state is written. */
static void tls_matrix_set_probe(CPUState* ctx, u32 model, u32 out[10]) {
    u32 slot = 0, flags = 0, mode = 0, base = 0, cont = 0, mset = 0;
    if (model) {
        slot = mem_read32(ctx, model + 0x50u);
        flags = mem_read32(ctx, model + 0x20Cu);
        base = model + 0x164u + slot * 0x18u;
        if ((flags & 0x30u) == 0x30u) {
            u32 g = mem_read32(ctx, 0x8087EB94u); /* lwz r3,-0x670c(r13), r13=0x808852A0 */
            if (g && resolve_guest_pointer(ctx, g + 0x2F8u))
                mode = mem_read32(ctx, g + 0x2F8u);
            if (mode == 3u) base = model + 0x1C4u;
        }
        cont = resolve_guest_pointer(ctx, base + 8u) ? mem_read32(ctx, base + 8u) : 0;
        if (cont && resolve_guest_pointer(ctx, cont + 0x38u))
            mset = mem_read32(ctx, cont + 0x38u);
    }
    out[0] = slot; out[1] = flags; out[2] = mode; out[3] = base; out[4] = cont; out[5] = mset;
    u32 m = mset ? mset : 0u;
    out[6] = mem_read32(ctx, m + 0x14u);
    out[7] = mem_read32(ctx, m + 0x1Cu);
    out[8] = mem_read32(ctx, m + 0x24u);
    out[9] = mem_read32(ctx, m + 0x2Cu);
}

int dolrecomp_dispatch_replacement(CPUState* ctx, u32 address) {
    /* 2026-11-16 (5z 23): the per-dispatch diagnostics are switched by the IN-RUN CPU A/B's arm so
     * they can be priced on a loaded host. -1 (the shipped state) means "everything exactly as
     * before": every test below is `arm >= 0` first. bit 0 = the recent-call ring off, bit 1 = the
     * rest of the preamble (the tail ring, the field-task capture, TLS_DUMP_AT_PC, TLS_TRACE_FROM,
     * TLS_MEMCPY_PROBE) off. None of them touches guest state; they only record. */
    extern int g_cpu_ab_arm;
#ifndef TLS_PERF_NODIAG
    if (!(g_cpu_ab_arm >= 0 && (g_cpu_ab_arm & 1))) tls_record_recent_call(ctx, address);
    if (!(g_cpu_ab_arm >= 0 && (g_cpu_ab_arm & 2))) {
        tls_tail_push(ctx, address);

        /* Remember the Chapter-1 field task object (5c.46 AP-AG). `0x811671C0` in the measured
         * run is one instance; the address is heap-allocated and moves between runs, so the
         * pointer is captured from the single dispatch of the task's update instead of being
         * hardcoded. Used by TLS_FORCE_FIELD_STATE (host_runner.c) to test whether this object's
         * state machine is what holds the game back. Inert unless the env is read. */
        if (address == 0x80368280u) {
            extern u32 g_field_task_obj;
            if (!g_field_task_obj) g_field_task_obj = ctx->gpr[3];
        }
    }
#else
    (void)address;
#endif

    /* 5z 23: the REST of the per-dispatch preamble, under the A/B's bit 1. Every block in here is
     * "read an env-cached flag, almost always find it off" - TLS_DUMP_AT_PC, TLS_TRACE_FROM and
     * TLS_MEMCPY_PROBE - plus two `address == <const>` compares that are false on essentially every
     * dispatch. The arm's whole point is to price that per-block scaffolding against the shipped
     * build; the shipped build leaves g_cpu_ab_arm at -1, so this guard is one load and a test and
     * everything inside runs exactly as before. */
    if (!(g_cpu_ab_arm >= 0 && (g_cpu_ab_arm & 2))) {

    /* Dump guest memory at the moment a chosen function is ENTERED, not at a frame
     * boundary (handover 5c.46 AP-R). A frame-end dump of the hero bake's source proved
     * nothing: the same address measures a uniform FF00FF00 fill at 1915 while the EFB
     * copies of frame 1910 are capturing real content (avg 47,62,76), i.e. the buffer is
     * written *during* the frame and cleared (or re-filled) before the frame boundary.
     * TLS_DUMP_AT_PC=<hex pc>:<hex addr>:<hex len>:<max dumps> writes
     * build/recomp/atpc_<pc>_<n>_<addr>.bin on the first <max> dispatches of <pc>.
     * Inert unless set. */
    {
        static int s_init = 0;
        static u32 s_pc[8] = {0};
        static int s_npc = 0;
        static u32 s_addr = 0, s_len = 0;
        static int s_max = 0, s_n = 0, s_minframe = -1;
        static int s_reg = -1;   /* addr field given as r3..r9 instead of a literal */
        /* TLS_DUMP_AT_PC_EVERY=<n>: take a dump only on frames where frame % n == 0.
         * WHY (2026-11-17, thirteenth session): the hit counter is the wrong clock for a long run.
         * Every per-frame function is called several times per frame (quest_checkCondition 5x,
         * atn_Model_loadNodeMatrices ~850x), so `<max>` hits spans a few frames at most and a
         * 112 000-frame walk can only be sampled in ONE 6-frame window. With a cadence the same
         * probe becomes a TIME SERIES: TLS_DUMP_AT_PC_EVERY=2000 with max 57 covers a whole walk.
         * 1 (the default) leaves the old behaviour exactly as it was. */
        static int s_every = 1;
        static int s_last_frame = -1;   /* one dump per sampled frame, not the first frame's hits */
        if (!s_init) {
            s_init = 1;
            {
                const char* ev = getenv("TLS_DUMP_AT_PC_EVERY");
                if (ev) { s_every = atoi(ev); if (s_every < 1) s_every = 1; }
            }
            const char* e = getenv("TLS_DUMP_AT_PC");
            if (e) {
                char pctok[128] = {0};
                char addrtok[16] = {0};
                unsigned pc = 0, len = 0;
                int mx = 1, mf = -1;
                /* <pc>[:<pc2>...]:<addr|rN>:<len>:<max>[:<minframe>]. Several comma-separated
                 * PCs share one addr/len/max, which is what answers "does this MODULE ever
                 * run in gameplay": one run instead of one run per function (handover 5c.46
                 * AP-AB - the party manager's entry turned out never to be dispatched, and
                 * proving that for a whole module needs this). */
                if (sscanf(e, "%127[^:]:%15[^:]:%x:%d:%d", pctok, addrtok, &len, &mx, &mf) >= 3 &&
                    len && len <= 65536) {
                    s_len = len;
                    s_max = (mx > 0) ? mx : 1;
                    s_minframe = mf;
                    if (addrtok[0] == 'r' && addrtok[1] >= '3' && addrtok[1] <= '9' && !addrtok[2]) {
                        s_reg = addrtok[1] - '3';
                    } else {
                        s_addr = (u32)strtoul(addrtok, NULL, 16);
                    }
                    char* p = pctok;
                    while (*p && s_npc < 8) {
                        pc = (unsigned)strtoul(p, &p, 16);
                        if (pc) s_pc[s_npc++] = pc;
                        while (*p == ',' || *p == ' ') p++;
                    }
                }
            }
        }
        int hit_pc = 0;
        u32 hit_pc_val = 0;
        for (int i = 0; i < s_npc; i++) { if (s_pc[i] == address) { hit_pc = 1; hit_pc_val = s_pc[i]; break; } }
        if (hit_pc && s_n < s_max && (s_minframe < 0 || g_runner_current_frame >= s_minframe) &&
            (s_every <= 1 || ((g_runner_current_frame % s_every) == 0 &&
                              g_runner_current_frame != s_last_frame))) {
            s_last_frame = g_runner_current_frame;
            if (s_reg >= 0) s_addr = ctx->gpr[3 + s_reg];
            { extern unsigned g_efb_copy_seq; extern int g_efb_copy_last_replay;
              printf("[DumpAtPc] copiesseq=%u lastreplay=%d\n", g_efb_copy_seq, g_efb_copy_last_replay); }
            const u8* base = (const u8*)host_resolve_gx_guest_addr(s_addr);
            printf("[DumpAtPc] pc=0x%08X frame=%d r3=0x%08X r4=0x%08X r5=0x%08X r6=0x%08X "
                   "r7=0x%08X r8=0x%08X r9=0x%08X lr=0x%08X\n",
                   hit_pc_val, g_runner_current_frame, ctx->gpr[3], ctx->gpr[4], ctx->gpr[5],
                   ctx->gpr[6], ctx->gpr[7], ctx->gpr[8], ctx->gpr[9], ctx->lr);
            if (base) {
                char path[160];
                snprintf(path, sizeof(path), "build/recomp/atpc_%08X_%d_%08X.bin", hit_pc_val, s_n, s_addr);
                FILE* f = fopen(path, "wb");
                if (f) {
                    fwrite(base, 1, s_len, f);
                    fclose(f);
                    printf("[DumpAtPc] wrote %s (%u bytes)\n", path, s_len);
                }
                /* Same checksum the EFB copy path prints for its destination, over the same
                 * window, so the two views of one address can be compared in ONE run. */
                {
                    uint32_t sum = 0, nzb = 0, n = (s_len < 0x4000u) ? s_len : 0x4000u;
                    for (uint32_t i = 0; i < n; i++) { sum += base[i]; if (base[i]) nzb++; }
                    printf("[DumpAtPcSum] addr=0x%08X sum=%u nonzero=%u/%u\n", s_addr, sum, nzb, n);
                }
            } else {
                printf("[DumpAtPc] 0x%08X unmapped\n", s_addr);
            }
            fflush(stdout);
            s_n++;
        }
    }

    /* Instruction-level dispatch trace from a given frame onward. The recent-call
     * ring only keeps 64 entries, which is not enough to follow one deep call
     * chain into a bad return; this prints every dispatch with the registers a
     * call site actually passes. TLS_TRACE_FROM=<frame> (cap: TLS_TRACE_MAX,
     * default 400). Inert unless set. */
    {
        extern int g_runner_current_frame;
        static int s_trace_from = -2, s_trace_cap = 400, s_trace_n = 0;
        if (s_trace_from == -2) {
            const char* e = getenv("TLS_TRACE_FROM");
            const char* c = getenv("TLS_TRACE_MAX");
            s_trace_from = e ? atoi(e) : -1;
            if (c) s_trace_cap = atoi(c);
        }
        if (s_trace_from >= 0 && g_runner_current_frame >= s_trace_from && s_trace_n < s_trace_cap) {
            s_trace_n++;
            printf("[TRACE] f=%d pc=0x%08X lr=0x%08X sp=0x%08X r3=0x%08X r4=0x%08X r5=0x%08X "
                   "r6=0x%08X r7=0x%08X ctr=0x%08X cb=%d\n",
                   g_runner_current_frame, address, ctx->lr, ctx->gpr[1], ctx->gpr[3], ctx->gpr[4],
                   ctx->gpr[5], ctx->gpr[6], ctx->gpr[7], ctx->ctr, g_host_callback_depth);
            fflush(stdout);
        }
    }

    /* memcpy watch for writes into the OS low page. A byte-copy through
     * memcpy (0x800062F8, whose tail loop is 0x80006460) with a NULL destination
     * overwrote 0x80000000-0x800001C1 - including __OSCurrentThread at
     * 0x800000E4 - whenever fn_801FFA04's staging buffer had been zeroed. Nothing
     * in the game should ever copy into the first 16 KB of MEM1, so name the
     * caller, destination, source and length of any such copy. Inert unless
     * TLS_MEMCPY_PROBE=1. */
    if (address == 0x800062F8u) {
        static int s_probe = -1;
        static int s_reports = 0;
        if (s_probe < 0) s_probe = getenv("TLS_MEMCPY_PROBE") ? 1 : 0;
        if (s_probe) {
            u32 dst = ctx->gpr[3], src = ctx->gpr[4], len = ctx->gpr[5];
            if (dst < 0x80004000u && s_reports < 16) {
                s_reports++;
                printf("[TLS MEMCPY] dst=0x%08X src=0x%08X len=%u lr=0x%08X sp=0x%08X\n",
                       dst, src, len, ctx->lr, ctx->gpr[1]);
                fflush(stdout);
            }
        }
    }
    }   /* end of the A/B bit-1 preamble guard (5z 23) */

    // Host callback sentinel: the runner enters guest callbacks (OSAlarm
    // handlers, DVD/IPC completion routines) with LR = TLS_HOST_CALLBACK_SENTINEL
    // so the callback's `blr` returns control to the host.
    //
    // This address is NOT guest code. Dispatching it as a basic block used to
    // self-loop here at ~zero cost: the interpreter then burned its entire
    // block budget every frame without rendering or reaching the idle loop,
    // which is why a wedged run kept reporting a healthy 60 FPS over a black
    // screen (frame_blocks == 300000 + 5000 + 4*4000 == 321000 every frame).
    //
    // It also starved host_service_alarms(), which only fires while PC sits at
    // the idle point, so the DVD/alarm work that could have unstuck the guest
    // never ran again. Reaching the sentinel means "this guest call frame
    // returned to the host": park at the scheduler idle point and let the
    // runner service alarms/wakeups and schedule the next ready thread.
    if (address == TLS_HOST_CALLBACK_SENTINEL) {
        if (g_host_callback_depth > 0) {
            // The callback returned to the host. Produce nothing further: report
            // "no block executed" so the interpreter slice ends right here and the
            // runner resumes ownership of the CPU state immediately. Running on
            // from a sentinel PC would execute the OS dispatch loop with the
            // callback's register state and then be thrown away by the caller's
            // saved-state restore, mutating guest scheduling state for nothing.
            return 0;
        }

        // Sentinel reached outside any host callback: some guest frame was left
        // with the sentinel in its return address (e.g. a handler that let the
        // scheduler run saved it into a thread context). Park at the scheduler
        // idle point instead of self-looping, which also re-enables
        // host_service_alarms() - it only services alarms while PC is idle.
        static u32 s_sentinel_hits = 0;
        if (s_sentinel_hits < 8) {
            printf("[TLS HostCallback] Stray host sentinel in frame execution #%u "
                   "(lr=0x%08X sp=0x%08X cur_thread=0x%08X run_bits=0x%08X) -> scheduler idle\n",
                   s_sentinel_hits + 1, ctx->lr, ctx->gpr[1],
                   mem_read32(ctx, 0x800000E4), mem_read32(ctx, 0x8087FC60));
            fflush(stdout);
        }
        s_sentinel_hits++;
        {
            static int s_tail2 = -1;
            if (s_tail2 < 0) s_tail2 = getenv("TLS_TAIL_PROBE") ? 1 : 0;
            if (s_tail2 && s_sentinel_hits == 1) {
                printf("[TLS TailProbe] stray sentinel reached; dispatch tail follows\n");
                tls_dump_recent_calls();
                tls_tail_dump("stray host sentinel");
            }
        }
        /* Parking at the idle PC used to be the recovery, and it is unrecoverable:
         * tls_is_system_idle() then reports idle for every following frame, no block
         * is ever executed again, and the run ends at a healthy 60 FPS over a black
         * screen. That is exactly how this run died (one stray sentinel, then 370
         * silent frames). Resume the current thread from its own saved OSContext
         * instead: the sentinel only leaked into LR, the context still holds the
         * thread's real return address. Only if that is not a valid code address
         * fall back to the idle park. TLS_SENTINEL_PARK=1 restores the old path. */
        {
            static int s_park = -1;
            if (s_park < 0) s_park = getenv("TLS_SENTINEL_PARK") ? 1 : 0;
            u32 cur = mem_read32(ctx, 0x800000E4);
            bool ctx_ok = (cur >= 0x80000000u && cur < 0x94000000u && (cur & 3u) == 0u);
            u32 saved_lr = ctx_ok ? mem_read32(ctx, cur + 0x84) : 0;
            u32 saved_pc = ctx_ok ? mem_read32(ctx, cur + 0x198) : 0;
            u32 resume = (saved_lr >= 0x80003000u && saved_lr < 0x80730000u) ? saved_lr : saved_pc;
            if (!s_park && resume >= 0x80003000u && resume < 0x80730000u) {
                ctx->lr = resume;
                ctx->pc = resume;
                return 1;
            }
        }
        ctx->pc = TLS_DVD_IDLE_PC;
        ctx->lr = TLS_DVD_IDLE_PC;
        return 1;
    }

    /* MEM1 physical addressing. The OS's exception-return helper (0x805F2E90:
     * `mtsrr0 r3; mfmsr; mtsrr1; rfi`) hands `rfi` a *physical* address because the
     * exception context runs with translation off, and the Wii maps MEM1 physical 0
     * to cached 0x80000000. The emulator keeps a flat mapping, so a jump to e.g.
     * 0x005F2A10 is really "resume at 0x805F2A10". Translate instead of treating it
     * as corruption: that removes the last two boot-time non-code dispatches without
     * weakening the safeguard (only addresses that land inside the DOL text are
     * translated, and each is reported once). */
    if (address < 0x80000000u && address >= 0x00003000u) {
        u32 cached = address + 0x80000000u;
        if (cached >= 0x80003000u && cached < 0x80730000u) {
            static u32 s_seen[8];
            static int s_seen_n = 0;
            bool known = false;
            for (int i = 0; i < s_seen_n; i++) if (s_seen[i] == address) known = true;
            if (!known) {
                if (s_seen_n < 8) s_seen[s_seen_n++] = address;
                printf("[TLS PhysMap] physical 0x%08X -> cached 0x%08X (lr=0x%08X) - exception-context "
                       "return translated to the MEM1 cached alias\n", address, cached, ctx->lr);
                fflush(stdout);
            }
            ctx->pc = cached;
            return 1;
        }
    }

    // Generic non-code address safeguard (null pointer / corrupt indirect calls / heap calls)
    // Guest executable DOL code strictly exists between 0x80003100 and 0x80730000.
    if (address < 0x80003000 || address >= 0x80730000) {
        // CharaTask model LoadAsync call sites (0x80135B50, 0x80135F64)
        if (ctx->lr == 0x80135B54 || ctx->lr == 0x80135F68) {
            u32 path_ptr = ctx->gpr[4];
            const char* path = (const char*)resolve_guest_pointer(ctx, path_ptr);
            printf("[TLS CharaTask] LoadAsync redirect (LR=0x%08X): lh=0x%08X path='%s'\n",
                   ctx->lr, ctx->gpr[3], path ? path : "(null)");
            fflush(stdout);
            mem_write32(ctx, ctx->gpr[3], 0x8078FBB0); // restore atn::LH_Binary vtable
            ctx->pc = 0x804705B8; // call atn::LH_Binary::LoadAsync
            return 1;
        }

        // Float-vector virtual calls in fn_800F29D0 (copy/destruct of function delegates)
        if (ctx->lr == 0x800F2AC4 || ctx->lr == 0x800F2B00 || ctx->lr == 0x800F2B9C) {
            ctx->pc = ctx->lr;
            ctx->gpr[3] = 0;
            return 1;
        }

        static u32 s_invalid_addr_count = 0;
        /* The FIRST non-code address of a run is the defect; the recoveries that
         * follow are consequences of it (each one resumes somewhere arbitrary).
         * Dump the dispatch tail here so the calls that led into it are named.
         * Inert unless TLS_TAIL_PROBE=1. */
        {
            static int s_tail = -1;
            static int s_tail_dumps = 0;
            if (s_tail < 0) s_tail = getenv("TLS_TAIL_PROBE") ? 1 : 0;
            if (s_tail && s_invalid_addr_count == 0) {
                if (s_tail_dumps == 0) {
                    printf("[TLS TailProbe] first non-code address 0x%08X (lr=0x%08X)\n",
                           address, ctx->lr);
                    tls_dump_recent_calls();
                }
                if (s_tail_dumps < 3) {
                    char why[64];
                    s_tail_dumps++;
                    snprintf(why, sizeof(why), "non-code address 0x%08X #%d", address, s_tail_dumps);
                    tls_tail_dump(why);
                }
            }
        }
        if (++s_invalid_addr_count <= 30) {
            printf("[TLS Safeguard] Bypassed invalid jump to 0x%08X (LR=0x%08X, SP=0x%08X, r3=0x%08X, r12=0x%08X)\n",
                   address, ctx->lr, ctx->gpr[1], ctx->gpr[3], ctx->gpr[12]);
            if (ctx->gpr[3] >= 0x80000000 && ctx->gpr[3] < 0x82000000) {
                u32 node = ctx->gpr[3];
                printf("  [TLS Safeguard] r3 obj 0x%08X (+0..+0x20): %08X %08X %08X %08X %08X %08X %08X %08X %08X\n",
                       node,
                       mem_read32(ctx, node), mem_read32(ctx, node + 4),
                       mem_read32(ctx, node + 8), mem_read32(ctx, node + 12),
                       mem_read32(ctx, node + 16), mem_read32(ctx, node + 20),
                       mem_read32(ctx, node + 24), mem_read32(ctx, node + 28),
                       mem_read32(ctx, node + 32));
            }
            fflush(stdout);
        }
        if (ctx->lr < 0x80003000 || ctx->lr >= 0x80730000) {
            u32 caller_lr = 0;
            u32 restored_sp = 0;
            // 1. Walk the current stack frame chain from ctx->gpr[1]
            u32 cur_sp = ctx->gpr[1];
            for (int depth = 0; depth < 16 && cur_sp >= 0x80000000 && cur_sp < 0x83000000; depth++) {
                u32 cand = mem_read32(ctx, cur_sp + 4);
                if (cand >= 0x80003000 && cand < 0x80730000) {
                    caller_lr = cand;
                    restored_sp = cur_sp;
                    break;
                }
                u32 nxt = mem_read32(ctx, cur_sp);
                if (nxt <= cur_sp || nxt >= 0x83000000) break;
                cur_sp = nxt;
            }
            // 2. If address itself was a stack pointer (e.g. 0x808993A0), check its chain
            if (caller_lr == 0 && address >= 0x80000000 && address < 0x83000000) {
                u32 addr_sp = address;
                for (int depth = 0; depth < 8 && addr_sp >= 0x80000000 && addr_sp < 0x83000000; depth++) {
                    u32 cand = mem_read32(ctx, addr_sp + 4);
                    if (cand >= 0x80003000 && cand < 0x80730000) {
                        caller_lr = cand;
                        restored_sp = addr_sp;
                        break;
                    }
                    u32 nxt = mem_read32(ctx, addr_sp);
                    if (nxt <= addr_sp || nxt >= 0x83000000) break;
                    addr_sp = nxt;
                }
            }
            // 3. If r3 is a Task object (tag XTASKTAG 0x58544153), recover to Task scheduler return site
            if (caller_lr == 0) {
                u32 node = ctx->gpr[3];
                if (node >= 0x80000000 && node < 0x83000000 && mem_read32(ctx, node + 8) == 0x58544153) {
                    caller_lr = 0x800D28FC; // Task::Execute return site in fn_800D2868
                    printf("[TLS Safeguard] Recovered Task 0x%08X to Task scheduler (0x800D28FC)\n", node);
                    fflush(stdout);
                }
            }

            if (caller_lr != 0) {
                ctx->pc = caller_lr;
                if (restored_sp != 0) {
                    ctx->gpr[1] = restored_sp;
                }
            } else {
                ctx->pc = 0x800D28FC; // Default to task scheduler loop instead of idle!
            }
        } else {
            if ((ctx->lr >= 0x800D2868 && ctx->lr <= 0x800D2AD8) ||
                (ctx->pc >= 0x800D2868 && ctx->pc <= 0x800D2AD8)) {
                // Task::Execute / Task::InitLoop / Task::DrawLoop
                // Recover directly to 0x800D2AB0 (cleanly advance to next sibling r29->0x1C)
                ctx->pc = 0x800D2AB0;
                ctx->gpr[3] = 0;
            } else {
                ctx->pc = ctx->lr;
                ctx->gpr[3] = 0;
            }
        }
        return 1;
    }

    /* The gate sits HERE, immediately before the 355-case switch: everything above (the
     * recent-call ring, the tail ring, the field-task capture, TLS_DUMP_AT_PC) still runs for
     * every dispatch exactly as before, so no diagnostic changes. Only the decision tree is
     * skipped for the addresses that provably have no case label. */
#ifndef TLS_PERF_NO_REPLGATE
    if (!s_repl_gate_ready) tls_repl_gate_init();
    if (!tls_repl_gate_hit(address)) return 0;
#endif
    switch (address) {
        // OSReport: printf diagnostic messages to host console
        case 0x805EE0D0: {
            u32 fmt_addr = ctx->gpr[3];
            const char* fmt = (const char*)resolve_guest_pointer(ctx, fmt_addr);
            if (fmt) {
                format_and_print_osreport(ctx, fmt);
            }
            ctx->pc = ctx->lr;
            return 1;
        }

        // OSPanic: halt with message
        case 0x805EE160: {
            u32 file_addr = ctx->gpr[3];
            u32 line = ctx->gpr[4];
            u32 msg_addr = ctx->gpr[5];
            const char* file = (const char*)resolve_guest_pointer(ctx, file_addr);
            const char* msg = (const char*)resolve_guest_pointer(ctx, msg_addr);
            printf("[TLS OSPanic] %s:%u: %s\n", file ? file : "<unknown>", line, msg ? msg : "");
            fflush(stdout);
            ctx->pc = ctx->lr;
            return 1;
        }

        // OSGetTime: 64-bit timebase in (r3, r4)
        case 0x805F5F90: {
            ctx->timebase += 200;
            s_tb_os_time_calls++;
            u64 tb = ctx->timebase;
            ctx->gpr[3] = (u32)(tb >> 32);
            ctx->gpr[4] = (u32)(tb & 0xFFFFFFFF);
            ctx->pc = ctx->lr;
            return 1;
        }

        // OSGetTick: 32-bit tick counter in r3
        case 0x805F5FB0: {
            ctx->timebase += 100;
            s_tb_os_tick_calls++;
            ctx->gpr[3] = (u32)(ctx->timebase & 0xFFFFFFFF);
            ctx->pc = ctx->lr;
            return 1;
        }

        // __OSGetSystemTime: 64-bit system time in (r3, r4)
        case 0x805F5FC0: {
            ctx->timebase += 200;
            s_tb_os_time_calls++;
            u64 tb = tls_guest_system_time(ctx);
            ctx->gpr[3] = (u32)(tb >> 32);
            ctx->gpr[4] = (u32)(tb & 0xFFFFFFFF);
            ctx->pc = ctx->lr;
            return 1;
        }

        case 0x8059F878: {
            u32 r3 = ctx->gpr[3];
            // Self-healing guard: repair any corrupted LinkLists in nw4r SoundArchivePlayer
            for (int offset = 72; offset <= 152; offset += 40) {
                u32 count = mem_read32(ctx, r3 + offset);
                u32 head = mem_read32(ctx, r3 + offset + 4);
                u32 sentinel = r3 + offset + 4;
                if (count > 0 && (head == 0 || head == sentinel)) {
                    printf("[TLS 8059F878] Healing corrupted list at r3+0x%X (count=%u, head=0x%08X) -> reset to empty\n",
                           offset, count, head);
                    mem_write32(ctx, r3 + offset, 0);
                    mem_write32(ctx, r3 + offset + 4, sentinel);
                    mem_write32(ctx, r3 + offset + 8, sentinel);
                }
            }
            return 0;
        }

        case 0x8059EA18: {
            return 0;
        }

        case 0x80724DF0: {
            u32 file_addr = ctx->gpr[3];
            u32 line = ctx->gpr[4];
            u32 msg_addr = ctx->gpr[5];
            const char* file = (const char*)resolve_guest_pointer(ctx, file_addr);
            const char* msg = (const char*)resolve_guest_pointer(ctx, msg_addr);
            printf("[TLS ASSERT 80724DF0] %s:%u: %s (caller LR=0x%08X, r1=0x%08X)\n",
                   file ? file : "<null>", line, msg ? msg : "<null>", ctx->lr, ctx->gpr[1]);
            fflush(stdout);
            return 0;
        }

        // abort() / panic() handler (0x80686EA4)
                // 0x8022B114 (dlfree / MSL free safe bounds check)
        case 0x8022B114: {
            u32 heap = ctx->gpr[3];
            u32 ptr = ctx->gpr[4];
            if (!ptr) {
                ctx->pc = ctx->lr;
                return 1;
            }
            if (!resolve_guest_pointer(ctx, heap) || !resolve_guest_pointer(ctx, ptr)) {
                ctx->pc = ctx->lr;
                return 1;
            }
            u32 heap_start = mem_read32(ctx, heap + 16);
            if (ptr < heap_start + 8 || ptr >= 0x94000000) {
                ctx->pc = ctx->lr;
                return 1;
            }
            return 0; // Run original code safely
        }

        // abort() / panic() handler (0x80686EA4)
        case 0x80686EA4: {
            /* Rate-limited: a guest that loops on abort()/exit() used to write one line per
             * iteration, which produced an 11 GB log in one run and filled the disk
             * (handover 5c.46 AP-Q item 8). First 20 calls, then every 10 000th. */
            static unsigned s_abort_calls = 0;
            s_abort_calls++;
            if (s_abort_calls <= 20u || (s_abort_calls % 10000u) == 0u)
                printf("[TLS WARNING] abort() called from LR=0x%08X! Bypassing termination to keep game running. (call %u)\n",
                       ctx->lr, s_abort_calls);
            fflush(stdout);
            ctx->pc = ctx->lr;
            return 1;
        }

        // exit() handler (0x805F8930)
        case 0x805F8930: {
            static int s_exit_reports = 0;
            static unsigned s_exit_calls = 0;
            s_exit_calls++;
            if (s_exit_calls <= 20u || (s_exit_calls % 10000u) == 0u)
                printf("[TLS WARNING] exit(%d) called from LR=0x%08X (pc=0x%08X sp=0x%08X)! Bypassing termination to keep game running. (call %u)\n",
                       (int)ctx->gpr[3], ctx->lr, ctx->pc, ctx->gpr[1], s_exit_calls);
            /* WHO called exit? `lr` is already inside the C runtime, so print a
             * return-address scan of the caller's frame: PowerPC does not chain frames,
             * but every function that calls anything stores LR in its own frame, so the
             * words just above sp are usually a recent call chain. Only words that land in
             * the code range are printed, which is enough to name the caller. Added for
             * 5c.46 AP-Q: under stream-order EFB copies the guest calls exit(0) at ~2700
             * and the run dies, and this is how the caller gets identified. */
            if (s_exit_reports < 3) {
                s_exit_reports++;
                /* The dispatch ring is populated unconditionally (tls_record_recent_call
                 * runs at the top of every dispatch), so dumping it here names the call
                 * chain that reached exit() with no extra run cost - the exit stub then
                 * spins forever at PC=0x800041B4 and every other trace is drowned out. */
                tls_dump_recent_calls();
                tls_tail_dump("exit(0) reached");
                const uint8_t* base = (const uint8_t*)host_resolve_gx_guest_addr(ctx->gpr[1]);
                if (base) {
                    printf("[TLS EXIT] return-address scan above sp=0x%08X:\n", ctx->gpr[1]);
                    for (int i = 0; i < 128; i++) {
                        const uint8_t* b = base + i * 4;
                        uint32_t v = ((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) |
                                     ((uint32_t)b[2] << 8) | (uint32_t)b[3];
                        if (v >= 0x80000000u && v < 0x81800000u) {
                            printf("[TLS EXIT]   sp+%3d = 0x%08X\n", i * 4, v);
                        }
                    }
                    fflush(stdout);
                }
            }
            fflush(stdout);
            ctx->pc = ctx->lr;
            return 1;
        }

        /* __OSSetInterruptHandler(type, handler) - log every registration once.
         * The engine parks in the OS idle loop waiting for an interrupt, and the
         * host simulates vblank by poking memory instead of delivering one, so the
         * VI handler's address is what would let the host raise a real retrace. */
        case 0x805F1EF0: {
            static int s_irq_cap = 0;
            static u32 s_seen_type[16];
            static int s_seen_n = 0;
            u32 type = ctx->gpr[3], handler = ctx->gpr[4];
            int known = 0;
            for (int i = 0; i < s_seen_n; i++) if (s_seen_type[i] == type) known = 1;
            if (!known && s_seen_n < 16) {
                s_seen_type[s_seen_n++] = type;
                if (s_irq_cap++ < 16) {
                    printf("[TLS IRQ] __OSSetInterruptHandler type=%u handler=0x%08X lr=0x%08X\n",
                           type, handler, ctx->lr);
                    fflush(stdout);
                }
            }
            return 0;
        }

        // OSSleepThread probe & queue sanity check
        case 0x805F5C70: {
            u32 queue_addr = ctx->gpr[3];
            tls_wait_probe(ctx, queue_addr);
            tls_note_sleep_queue(queue_addr, ctx->lr);
            tls_note_sleep_tail(ctx, queue_addr);
            /* Lost-wakeup test for the Chapter-1 stall. The engine's worker at
             * 0x8071D950 sleeps while *(r30+0x24) != 0; queue r30+0x2C is the one it
             * blocks on. If it ever enqueues while that field is already 0, the
             * producer cleared the condition without delivering the wakeup, which is
             * a different defect from "the producer never ran". */
            {
                static int s_lw = -1;
                static int s_lw_reports = 0;
                if (s_lw < 0) s_lw = getenv("TLS_LOSTWAKE_PROBE") ? 1 : 0;
                if (s_lw && ctx->lr == 0x8071D984u && s_lw_reports < 20) {
                    extern int g_runner_current_frame;
                    u32 base = ctx->gpr[30];
                    u32 pending = (base && resolve_guest_pointer(ctx, base))
                                      ? mem_read32(ctx, base + 36) : 0;
                    s_lw_reports++;
                    /* queue head/tail before the enqueue: if both are null the thread is going
                     * onto an EMPTY queue while its condition is already clear, i.e. the wakeup
                     * that should have found it has already happened and been consumed. */
                    u32 qh = mem_read32(ctx, queue_addr);
                    u32 qt = mem_read32(ctx, queue_addr + 4);
                    printf("[TLS LOSTWAKE] frame=%d base=0x%08X queue=0x%08X head=0x%08X tail=0x%08X pending(+0x24)=0x%08X %s\n",
                           g_runner_current_frame, base, queue_addr, qh, qt, pending,
                           pending == 0 ? "<-- sleeping with the condition ALREADY satisfied" : "");
                    fflush(stdout);
                }
            }
            /* TLS_NUDGE_SLEEP=1: when the worker at lr=0x8071D984 is about to sleep on
             * queue r30+0x2C while its condition (r30+0x24) is ALREADY clear, the wakeup it
             * is waiting for has already been consumed (5c.46 S). Skipping that sleep lets the
             * worker make progress instead of parking forever. This is an emulation allowance,
             * NOT a fix: it papers over a timing difference between this runner and the
             * console, so it stays opt-in and must be evaluated on what the page gains. */
            {
                static int s_nudge = -1;
                if (s_nudge < 0) s_nudge = getenv("TLS_NUDGE_SLEEP") ? 1 : 0;
                if (s_nudge && ctx->lr == 0x8071D984u) {
                    u32 nb = ctx->gpr[30];
                    u32 npending = (nb && resolve_guest_pointer(ctx, nb))
                                       ? mem_read32(ctx, nb + 36) : 1;
                    if (npending == 0) {
                        static int s_skips = 0;
                        if (s_skips++ < 20) {
                            extern int g_runner_current_frame;
                            printf("[TLS NUDGE] frame=%d skipped a spurious sleep on 0x%08X (condition already clear)\n",
                                   g_runner_current_frame, queue_addr);
                            fflush(stdout);
                        }
                        return 1;   /* handled: do not block */
                    }
                }
            }
            {
                static int s_tl = -1;
                if (s_tl < 0) s_tl = getenv("TLS_WAKE_TIMELINE") ? 1 : 0;
                extern int g_runner_current_frame;
                if (s_tl && g_runner_current_frame >= 150 && g_runner_current_frame <= 400) {
                    printf("[WakeTL] frame=%d SLEEP queue=0x%08X lr=0x%08X head=0x%08X\n",
                           g_runner_current_frame, queue_addr, ctx->lr, mem_read32(ctx, queue_addr));
                    fflush(stdout);
                }
            }
            static u32 count_sleep = 0;
            if (++count_sleep <= 50 || count_sleep % 100 == 0) {
                printf("[TLS OSSleepThread] #%u queue=0x%08X lr=0x%08X\n",
                       count_sleep, queue_addr, ctx->lr);
                fflush(stdout);
            }
            if (queue_addr >= 0x80000000 && queue_addr < 0x82000000) {
                u32 head = mem_read32(ctx, queue_addr);
                if (head != 0 && (head < 0x80000000 || head >= 0x82000000)) {
                    static int s_qreset_log = 0;
                    if (++s_qreset_log <= 5) {
                        printf("[TLS OSSleepThread] Resetting invalid queue head 0x%08X at 0x%08X\n", head, queue_addr);
                        fflush(stdout);
                    }
                    mem_write32(ctx, queue_addr, 0);
                    mem_write32(ctx, queue_addr + 4, 0);
                }
            }
            return 0; // Let original SDK OSSleepThread run
        }

        // OSWakeupThread probe
        case 0x805F5D60: {
            static u32 count_wakeup = 0;
            /* TLS_WAKE_TIMELINE=1: one line per sleep/wakeup inside the window where the
             * workers actually run, so the signal and the enqueue can be ordered on ONE
             * timeline (handover 5c.46 U). */
            {
                static int s_tl = -1;
                if (s_tl < 0) s_tl = getenv("TLS_WAKE_TIMELINE") ? 1 : 0;
                extern int g_runner_current_frame;
                if (s_tl && g_runner_current_frame >= 150 && g_runner_current_frame <= 400) {
                    printf("[WakeTL] frame=%d WAKE queue=0x%08X lr=0x%08X head=0x%08X\n",
                           g_runner_current_frame, ctx->gpr[3], ctx->lr, mem_read32(ctx, ctx->gpr[3]));
                    fflush(stdout);
                }
            }
            tls_note_wake(ctx->gpr[3], ctx->lr);
            if (++count_wakeup <= 50) {
                printf("[TLS OSWakeupThread] #%u queue=0x%08X lr=0x%08X\n", count_wakeup, ctx->gpr[3], ctx->lr);
                fflush(stdout);
            }
            return 0;
        }

        /* The drain function that blocks the Chapter-1 handoff. It walks three
         * 12-byte list heads, runs a virtual destructor per entry, then sleeps on
         * queue manager+0x34 until manager+0x24 (the pending-operation pointer)
         * clears. Naming the manager instance is what lets the pending request be
         * identified; report each distinct one once. */
        case 0x8071D860: {
            static u32 s_seen[8];
            static int s_seen_n = 0;
            static int s_reports = 0;
            u32 mgr = ctx->gpr[3];
            int known = 0;
            for (int i = 0; i < s_seen_n; i++) if (s_seen[i] == mgr) known = 1;
            if (!known) {
                if (s_seen_n < 8) s_seen[s_seen_n++] = mgr;
                if (s_reports++ < 12) {
                    extern int g_runner_current_frame;
                    u32 pending = (mgr && resolve_guest_pointer(ctx, mgr)) ? mem_read32(ctx, mgr + 0x24) : 0;
                    printf("[TLS Drain] frame=%d manager=0x%08X pending(+0x24)=0x%08X lr=0x%08X\n",
                           g_runner_current_frame, mgr, pending, ctx->lr);
                    fflush(stdout);
                }
            }
            return 0;
        }

        /* OSCreateThread(thread, func, param, stack, stackSize, prio, attr):
         * record which guest function each thread was created to run, so thread
         * objects seen blocked in the deadlock dump can be named. */
        case 0x805F51B0: {
            static int s_thr_cap = 0;
            extern int g_runner_current_frame;
            if (s_thr_cap < 24) {
                s_thr_cap++;
                printf("[TLS OSCreateThread] frame=%d thread=0x%08X entry=0x%08X param=0x%08X stack=0x%08X size=0x%X prio=%u\n",
                       g_runner_current_frame, ctx->gpr[3], ctx->gpr[4], ctx->gpr[5],
                       ctx->gpr[6], ctx->gpr[7], ctx->gpr[8]);
                fflush(stdout);
            }
            return 0;
        }

        // OSSleepTicks probe
        case 0x805F5EE0: {
            static u32 count_ticks = 0;
            if (++count_ticks <= 50) {
                u64 ticks = ((u64)ctx->gpr[3] << 32) | ctx->gpr[4];
                printf("[TLS OSSleepTicks] #%u ticks=%lld lr=0x%08X\n", count_ticks, (long long)ticks, ctx->lr);
                fflush(stdout);
            }
            return 0;
        }

        // __OSReschedule probe
        case 0x805F5190: {
            static u32 count_resched = 0;
            if (++count_resched <= 20) {
                printf("[TLS __OSReschedule] #%u lr=0x%08X\n", count_resched, ctx->lr);
                fflush(stdout);
            }
            return 0;
        }

        // NAND PlayRecord alarm callbacks (0x805F7040 / 0x805F7050) - no-op on PC
        case 0x805F7040:
        case 0x805F7050: {
            ctx->pc = ctx->lr;
            return 1;
        }

        // __VIDelay: timing delay loop on video encoder
        case 0x806056D0: {
            ctx->pc = ctx->lr;
            return 1;
        }

        // fn_80071AFC: Display copy and frame queue submission
        case 0x80071AFC: {
            static int s_71afc_count = 0;
            if (tls_draw_trace_enabled() && (++s_71afc_count <= 20 || s_71afc_count % 300 == 0)) {
                printf("[TLS 80071AFC DisplayCopy] #%d lr=0x%08X r3=0x%08X\n",
                       s_71afc_count, ctx->lr, ctx->gpr[3]);
                fflush(stdout);
            }
            return 0; // Let original recompiled code run to perform GX display list flush and frame copy
        }

        // Model material lighting channel setup (fn_8009C508)
        case 0x8009C508: {
            u32 r3 = ctx->gpr[3];
            u32 r4 = (r3 >= 0x80000000 && r3 < 0x94000000) ? mem_read32(ctx, r3 + 8) : 0;
            u32 r30 = (r4 >= 0x80000000 && r4 < 0x94000000) ? mem_read32(ctx, r4 + 16) : 0;
            if (r30 < 0x80000000 || r30 >= 0x94000000) {
                // Invalid or null lightgroup pointer -- return immediately to avoid corrupt dereference / infinite loop
                ctx->pc = ctx->lr;
                return 1;
            }
            return 0; // Valid lightgroup, execute original recompiled code
        }

        /* fn_8022A054 is the engine's TLSF allocator: it walks the free-list table at
         * manager+0x12C. After the title->game handoff the guest burns the whole block
         * budget every frame with the PC parked inside it (handover 5c.10 follow-up),
         * so count the calls per frame and name each caller before assuming the free
         * list is corrupt. TLS_ALLOC_PROBE=1. */
        case 0x8022A054: {
            static int s_alloc = -1;
            if (s_alloc < 0) s_alloc = getenv("TLS_ALLOC_PROBE") ? 1 : 0;
            if (s_alloc) {
                extern int g_runner_current_frame;
                static int s_frame = -1;
                static unsigned s_in_frame = 0, s_first_size = 0, s_last_size = 0;
                if (g_runner_current_frame != s_frame) {
                    if (s_in_frame > 0 && (s_in_frame > 100 || s_frame % 60 == 0)) {
                        printf("[TLS Alloc] frame %d: %u allocator calls (first size=%u last=%u)\n",
                               s_frame, s_in_frame, s_first_size, s_last_size);
                        fflush(stdout);
                    }
                    s_frame = g_runner_current_frame;
                    s_in_frame = 0;
                    s_first_size = ctx->gpr[4];
                }
                s_last_size = ctx->gpr[4];
                s_in_frame++;
            }
            /* TLS_ALLOC_PROBE=2 additionally inspects the free-list table
             * (manager+0x12C, 32 roots, blocks linked through +0x10) for a cycle.
             * The allocator's search loop only terminates when the next pointer reads
             * 0, so a self-referencing or circular chain is why the guest can burn the
             * whole block budget inside one call. */
            if (s_alloc >= 2) {
                extern int g_runner_current_frame;
                static int s_table_reports = 0;
                u32 mgr = ctx->gpr[3];
                if (s_table_reports < 6 && mgr && resolve_guest_pointer(ctx, mgr)) {
                    bool bad = false;
                    int bad_root = -1;
                    u32 cycle_at = 0, chain_len = 0;
                    for (int root = 0; root < 32 && !bad; root++) {
                        u32 b = mem_read32(ctx, mgr + 0x12C + (u32)root * 4);
                        u32 seen[128];
                        int n = 0;
                        u32 len = 0;
                        while (b && len < 4096) {
                            bool repeat = false;
                            for (int k = 0; k < n; k++) if (seen[k] == b) { repeat = true; break; }
                            if (repeat) { bad = true; bad_root = root; cycle_at = b; chain_len = len; break; }
                            if (n < 128) seen[n++] = b;
                            if (!resolve_guest_pointer(ctx, b)) { bad = true; bad_root = root; cycle_at = b; chain_len = len; break; }
                            b = mem_read32(ctx, b + 0x10);
                            len++;
                        }
                    }
                    if (bad) {
                        s_table_reports++;
                        printf("[TLS Alloc] frame=%d size=%u lr=0x%08X mgr=0x%08X: FREE LIST BROKEN "
                               "(root=%d cycle_at=0x%08X after %u blocks)\n",
                               g_runner_current_frame, ctx->gpr[4], ctx->lr, mgr, bad_root, cycle_at, chain_len);
                        for (int root = 0; root < 32; root++) {
                            u32 b = mem_read32(ctx, mgr + 0x12C + (u32)root * 4);
                            if (!b) continue;
                            printf("        root[%2d]=0x%08X hdr[0]=0x%08X hdr[4]=0x%08X next10=0x%08X next14=0x%08X\n",
                                   root, b, mem_read32(ctx, b), mem_read32(ctx, b + 4),
                                   mem_read32(ctx, b + 0x10), mem_read32(ctx, b + 0x14));
                        }
                        fflush(stdout);
                    }
                }
            }
            tls_alloc_repair_free_links(ctx, ctx->gpr[3]);
            return 0; // Run original code
        }

        // Diagnostic monitoring for resource pipeline
        case 0x8046DD60: {
            static int s_dd60_cnt = 0;
            if (tls_draw_trace_enabled() && (++s_dd60_cnt <= 10 || s_dd60_cnt % 60 == 0)) {
                u32 sm = ctx->gpr[3];
                u32 q40 = sm ? mem_read32(ctx, sm + 0x4040) : 0;
                u32 cnt38 = sm ? mem_read32(ctx, sm + 0x4038) : 0;
                u32 cur_req = q40 ? mem_read32(ctx, q40 + 8) : 0;
                u8 cur_st = cur_req ? mem_read8(ctx, cur_req + 4) : 0;
                char cur_name[64] = {0};
                if (cur_req) {
                    for (int c = 0; c < 63; c++) cur_name[c] = (char)mem_read8(ctx, cur_req + 6 + c);
                }
                printf("[TLS 8046DD60] StreamManager::Update #%d sm=0x%08X (q40=0x%08X, cnt38=%u, req=0x%08X st=%u '%s', lr=0x%08X)\n",
                       s_dd60_cnt, sm, q40, cnt38, cur_req, cur_st, cur_name, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }
        case 0x8046C1C8: {
            if (++g_count_c1c8 <= 60) {
                printf("[TLS 8046C1C8] #%u lr=0x%08X\n", g_count_c1c8, ctx->lr);
                fflush(stdout);
            }
            return 0; // continue to original code
        }
        case 0x8046BBF0: {
            if (++g_count_bbf0 <= 300) {
                u32 item = ctx->gpr[4];
                u32 st = mem_read32(ctx, item);
                u32 cnt = mem_read32(ctx, item + 80);
                u32 sub0 = mem_read32(ctx, item + 84);
                u32 req = sub0 ? mem_read32(ctx, sub0) : 0;
                char name[64] = {0};
                if (req) {
                    for (int c = 0; c < 63; c++) name[c] = (char)mem_read8(ctx, req + 6 + c);
                }
                printf("[TLS 8046BBF0] #%u item=0x%08X (buf=0x%08X, len=%u) cnt=%u sub0=0x%08X: req=0x%08X st=%u (4=%u, 8=0x%08X, 28=%u, 32=%u) name='%s'\n",
                       g_count_bbf0, item, mem_read32(ctx, item + 4), mem_read32(ctx, item + 8),
                       cnt, sub0, req, req ? mem_read8(ctx, req + 4) : 0,
                       sub0 ? mem_read32(ctx, sub0 + 4) : 0, sub0 ? mem_read32(ctx, sub0 + 8) : 0,
                       sub0 ? mem_read32(ctx, sub0 + 28) : 0, sub0 ? mem_read32(ctx, sub0 + 32) : 0,
                       name);
                fflush(stdout);
            }
            return 0; // continue to original code
        }
        case 0x806254D0: {
            /* The frame is part of the evidence: these lines carry no frame and a previous
             * round read three of them as "frames 3700-3800" when the hook never said so
             * (handover 5c.46 AP-L addendum 3 / AP-M). */
            {
                extern int g_runner_current_frame;
                printf("[TLS CXDecompressFast] f=%d ENTER src=0x%08X dst=0x%08X (lr=0x%08X)\n",
                       g_runner_current_frame, ctx->gpr[3], ctx->gpr[4], ctx->lr);
            }
            fflush(stdout);
            return 0;
        }
        case 0x80695720: {
            u32 arr = ctx->gpr[3];
            u32 ctor = ctx->gpr[4];
            u32 elem_sz = ctx->gpr[6];
            u32 cnt = ctx->gpr[7];
            static int s_cna_cnt = 0;
            if (++s_cna_cnt <= 30 || cnt > 1000) {
                printf("[TLS MSL __construct_new_array] #%d arr=0x%08X ctor=0x%08X elem_sz=%u count=%u (lr=0x%08X)\n",
                       s_cna_cnt, arr, ctor, elem_sz, cnt, ctx->lr);
                fflush(stdout);
            }
            if (arr == 0 || !resolve_guest_pointer(ctx, arr) || cnt > 65536) {
                printf("[TLS MSL __construct_new_array] SAFELY SKIPPED CORRUPT ARRAY: arr=0x%08X cnt=%u (lr=0x%08X)!\n",
                       arr, cnt, ctx->lr);
                fflush(stdout);
                ctx->pc = ctx->lr;
                return 1;
            }
            return 0; // Run original code
        }
        case 0x80625728: {
            printf("[TLS CXUncompressLZ] EXIT dst=0x%08X (lr=0x%08X)\n",
                   ctx->gpr[4], ctx->lr);
            fflush(stdout);
            return 0;
        }
        case 0x80473104: {
            static u32 count_3104 = 0;
            if (++count_3104 <= 80) {
                u32 req = ctx->gpr[3];
                u32 new_st = ctx->gpr[4];
                printf("[TLS SetReqStatus] #%u req=0x%08X -> %u (lr=0x%08X)\n",
                       count_3104, req, new_st, ctx->lr);
                fflush(stdout);
            }
            /* TLS_RES_LOAD_PROBE / TLS_RES_LOAD_DUMP: the loaded (data,size) pair every
             * resource publishes here (see tls_res_load_probe). Inert unless set. */
            tls_res_load_probe(ctx);
            return 0;
        }
        case 0x80473184: {
            static u32 count_3184 = 0;
            if (++count_3184 <= 80) {
                u32 req = ctx->gpr[3];
                printf("[TLS ReqDoneCb] #%u req=0x%08X status=%u (lr=0x%08X)\n",
                       count_3184, req, mem_read8(ctx, req + 4), ctx->lr);
                fflush(stdout);
            }
            return 0;
        }

        // 0x800A0A68: Gauge / Actor node map registration
        case 0x800A0A68: {
            static u32 s_a68_cnt = 0;
            if (tls_draw_trace_enabled() && (++s_a68_cnt <= 20 || s_a68_cnt % 50 == 0)) {
                u32 slot = ctx->gpr[3];
                u32 k0 = slot ? mem_read32(ctx, slot) : 0;
                u32 k1 = slot ? mem_read32(ctx, slot + 4) : 0;
                printf("[TLS 800A0A68] #%u slot=0x%08X (k0=0x%08X, k1=0x%08X) r4=0x%08X r5=0x%08X (lr=0x%08X)\n",
                       s_a68_cnt, slot, k0, k1, ctx->gpr[4], ctx->gpr[5], ctx->lr);
                fflush(stdout);
            }
            extern u32 g_tls_rbtree_b04_cnt;
            extern u32 g_tls_rbtree_b88_cnt;
            g_tls_rbtree_b04_cnt = 0;
            g_tls_rbtree_b88_cnt = 0;
            return 0;
        }

        // 0x800A0C3C & 0x800A0CB8: Red-Black tree upward traversal loops in std::map::erase
        // Only break if explicitly looping back to header node 0x807C73CC
        case 0x800A0C3C: {
            if (ctx->gpr[3] == 0x807C73CC || ctx->gpr[29] == 0x807C73CC) {
                ctx->pc = 0x800A0CF8;
                return 1;
            }
            return 0;
        }
        case 0x800A0CB8: {
            if (ctx->gpr[3] == 0x807C73CC || ctx->gpr[30] == 0x807C73CC) {
                ctx->pc = 0x800A0CF8;
                return 1;
            }
            return 0;
        }

        // 0x800A1F84: _Rb_tree_rebalance_for_erase in fn_800A1F84
        // Bypassed to eliminate all infinite tree rotation cycles on circular or corrupted UI gauge nodes
        case 0x800A1F84: {
            static u32 s_1f84_cnt = 0;
            if (tls_draw_trace_enabled() && (++s_1f84_cnt <= 10 || s_1f84_cnt % 50 == 0)) {
                printf("[TLS RBTree] Bypassed _Rb_tree_rebalance_for_erase (#%u, z=0x%08X root=0x%08X lr=0x%08X)\n",
                       s_1f84_cnt, ctx->gpr[3], ctx->gpr[4], ctx->lr);
                fflush(stdout);
            }
            ctx->pc = ctx->lr;
            return 1;
        }

        // 0x8003E120 & 0x8003E130: _Rb_tree_rebalance (insertion)
        case 0x8003E120: {
            u32 node = ctx->gpr[3];
            u32 root = ctx->gpr[4];
            if (node) {
                u32 ea = node + 8;
                mem_write32(ctx, ea, mem_read32(ctx, ea) | 1);
            }
            if (root) {
                u32 ea = root + 8;
                mem_write32(ctx, ea, mem_read32(ctx, ea) & ~1u);
            }
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x8003E130: {
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x805F3A80: // dead: mid-function address inside OS init (disassembly: `bl 0x805F6C70`)
        case 0x805F3B00: // dead: not a function entry either
        case 0x805F3B40: { // dead: not a function entry either
            /* These three are not function entries - 0x805F3A80 is the middle of a
             * larger OS-init routine - so the dispatcher can only reach them if
             * something jumps into the middle of that function, which intra-chunk
             * control flow does with a plain goto, not a dispatch. The stubs are
             * therefore never executed and are NOT the reason any caller misbehaves.
             * The runtime's real message-queue entry points are OSSendMessage at
             * 0x805F26D0 and OSReceiveMessage at 0x805F27A0, and those run the
             * recompiled code (verified: the sender bumps mq->used at +0x1C and wakes
             * mq+8; the receiver sleeps on mq+8). Kept only so the addresses are not
             * silently handed to the interpreter if that ever changes. */
            ctx->pc = ctx->lr;
            return 1;
        }

        // __AIClockInit: Audio Interface clock calibration
        case 0x805ECC80:
        // __OSInitAudioSystem: Audio System DSP/ARAM hardware initialization
        case 0x805ECEA0: {
            ctx->pc = ctx->lr;
            return 1;
        }

        // EXISync: Immediately acknowledge transfer complete
        case 0x805E7FB0: {
            u32 chan = ctx->gpr[3];
            u32 ecb = 0x807CAF50 + (chan & 3) * 64;
            u32 st = mem_read32(ctx, ecb + 0x0C);
            mem_write32(ctx, ecb + 0x0C, st & ~0x7u);
            ctx->gpr[3] = 1;
            ctx->pc = ctx->lr;
            return 1;
        }

        // Interrupt controls (dummy pass-through on native host)
        case 0x805F1E80: // OSDisableInterrupts
        case 0x805F1EA0: // OSEnableInterrupts
        case 0x805F1EC0: { // OSRestoreInterrupts
            ctx->gpr[3] = 1; // previous state = enabled
            ctx->pc = ctx->lr;
            return 1;
        }

        // OSYieldThread (0x805EAA00: sc; blr)
        case 0x805EAA00: {
            ctx->pc = ctx->lr;
            return 1;
        }

        // Cache control fallbacks (no-ops on modern cache-coherent PC x64)
        case 0x805ED140: // DCEnable
        case 0x805ED160: // DCInvalidateRange
        case 0x805ED190: // DCFlushRange
        case 0x805ED1F0: // DCFlushRangeNoSync
        case 0x805ED220: // DCZeroRange
        case 0x805ED250: // ICInvalidateRange
        case 0x805ED290: // ICFlashInvalidate
        case 0x805ED2A0: { // ICEnable
            ctx->pc = ctx->lr;
            return 1;
        }

        // IOS / Starlet IPC services
        //
        // NAND / ISFS probe (TLS_NAND_PROBE=1, inert by default).
        //
        // The save-data verdict is decided *above* the host file: the title's mode 5
        // runs fn_800A472C, which is
        //     *out_err = 0;
        //     err = NANDGetLength(mgr + 0x234, out_len);   // fn_8061EF90
        //     if (err == 0) return 1;
        //     *out_err = nandErrorToMsg(err);              // fn_800A4494
        //     return 0;
        // and the caller (0x80534C7C..0x80534CFC) turns that into mode 6 (error /
        // save confirm) or mode 9 (the "corrupted" dialog). NANDGetLength asks
        // ISFS for the *open fd's* stats: fn_8061B860 -> fn_8061D080(fd, cmd=11,
        // in=NULL, in_len=0, out, out_len=8) and takes the first word of the reply
        // as the file length. Every one of those answers is produced by the HLE
        // below, so this probe prints the question and the answer at each layer.
        // Count-capped: a boot makes only a handful of NAND calls.
        case 0x8061C590:
        case 0x8061C650: { // IOS_OpenAsync
            u32 path_addr = ctx->gpr[3];
            u32 mode = ctx->gpr[4];
            u32 cb = ctx->gpr[5];
            u32 usrdata = ctx->gpr[6];
            const char* path = (const char*)resolve_guest_pointer(ctx, path_addr);
            printf("[TLS IOS_OpenAsync] %s (mode=%u cb=0x%08X)\n", path ? path : "(null)", mode, cb);
            fflush(stdout);

            if (path && strstr(path, "/dev/net")) {
                printf("[TLS IOS_OpenAsync] %s -> device does not exist (offline code -6)\n", path);
                fflush(stdout);
                tls_ipc_enqueue_callback(cb, -6, usrdata);
                ctx->gpr[3] = 0;
                ctx->pc = ctx->lr;
                return 1;
            }

            /* Every non-/dev path is a file on the NAND, so it must be opened from
             * the host file set rather than handed a fabricated fd with no backing
             * file. 5c.40: this used to special-case only names containing
             * "savedata", so IOS_OpenAsync("/banner.bin") *succeeded* with
             * fp=none and the following 29 344-byte read returned 0 - a lie that
             * let the guest believe an absent banner had been read.
             * /shared2/sys/SYSCONF is the one exception: we hold no SYSCONF image
             * (a separate defect - it carries boot settings, not save data), so it
             * keeps answering an empty configuration for now. */
            FILE* fp = NULL;
            if (isfs_is_nand_file_path(path) && strcmp(path, "/shared2/sys/SYSCONF") != 0) {
                if (!ios_open_nand_file(path, mode, &fp)) {
                    printf("[TLS IOS_OpenAsync] %s -> no such file (-6), NAND has no such file\n", path);
                    fflush(stdout);
                    tls_ipc_enqueue_callback(cb, -6, usrdata); // IPC_RESULT_NOEXISTS
                    ctx->gpr[3] = 0; // IPC_ERR_NONE
                    ctx->pc = ctx->lr;
                    return 1;
                }
            }

            int fd = ios_alloc_fd(path, mode, fp);
            if (tls_nand_probe_on()) {
                char msg[256];
                snprintf(msg, sizeof(msg), "IOS_OpenAsync '%s' mode=%u -> fd=%d fp=%s",
                         path ? path : "(null)", mode, fd, fp ? "host-file" : "none");
                tls_nand_probe_slot(msg);
            }
            tls_ipc_enqueue_callback(cb, fd, usrdata); // Return fd
            ctx->gpr[3] = 0; // IPC_ERR_NONE
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x8061C6B0: { // IOS_Open
            u32 path_addr = ctx->gpr[3];
            u32 mode = ctx->gpr[4];
            const char* path = (const char*)resolve_guest_pointer(ctx, path_addr);
            printf("[TLS IOS_Open] %s (mode=%u)\n", path ? path : "(null)", mode);
            fflush(stdout);

            if (path && strstr(path, "/dev/net")) {
                printf("[TLS IOS_Open] %s -> device does not exist (offline code -6)\n", path);
                fflush(stdout);
                ctx->gpr[3] = (u32)-6; // IPC_RESULT_NOEXISTS
                ctx->pc = ctx->lr;
                return 1;
            }

            /* Same rule as IOS_OpenAsync: a NAND path with no host file does not
             * open. /shared2/sys/SYSCONF stays the documented exception. */
            FILE* fp = NULL;
            if (isfs_is_nand_file_path(path) && strcmp(path, "/shared2/sys/SYSCONF") != 0) {
                if (!ios_open_nand_file(path, mode, &fp)) {
                    printf("[TLS IOS_Open] %s -> no such file (-6), NAND has no such file\n", path);
                    fflush(stdout);
                    ctx->gpr[3] = (u32)-6; // IPC_RESULT_NOEXISTS
                    ctx->pc = ctx->lr;
                    return 1;
                }
            }
            int fd = ios_alloc_fd(path, mode, fp);
            if (tls_nand_probe_on()) {
                char msg[256];
                snprintf(msg, sizeof(msg), "IOS_Open '%s' mode=%u -> fd=%d fp=%s",
                         path ? path : "(null)", mode, fd, fp ? "host-file" : "none");
                tls_nand_probe_slot(msg);
            }
            ctx->gpr[3] = (u32)fd;
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x8061C7E0: { // IOS_CloseAsync
            u32 fd = ctx->gpr[3];
            u32 cb = ctx->gpr[4];
            u32 usrdata = ctx->gpr[5];
            ios_close_fd(fd);
            /* 5c.42 I: this used to be handled as *synchronous* IOS_Close, so the
             * completion callback was dropped and any async close left the guest
             * waiting forever. The SDK settles it: src/isfs.c fn_8061BB80 is an async
             * wrapper (it allocates a context and passes _isfsFuncCb), and its only
             * jump target is this function with (fd, cb, usrdata). Measured symptom:
             * the save manager parks at state 18 after opening /tmp/savedata.dat for
             * write, with no further NAND traffic. */
            if (cb >= 0x80003000u && cb < 0x80800000u && (cb & 3u) == 0) {
                tls_ipc_enqueue_callback(cb, 0, usrdata);
            }
            ctx->gpr[3] = 0; // Success
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x8061C840: { // IOS_CloseAsync
            u32 fd = ctx->gpr[3];
            u32 cb = ctx->gpr[4];
            u32 usrdata = ctx->gpr[5];
            ios_close_fd(fd);
            tls_ipc_enqueue_callback(cb, 0, usrdata);
            ctx->gpr[3] = 0;
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x8061C8A0: { // IOS_Read
            u32 fd = ctx->gpr[3];
            u32 buf_addr = ctx->gpr[4];
            u32 len = ctx->gpr[5];
            void* buf = resolve_guest_pointer(ctx, buf_addr);
            u32 got = 0;
            /* 5c.40: an fd that was never opened is an error, not a successful
             * zero-filled read. The save manager keeps operating on fd 0 after its
             * open of /savedata.dat fails (10 000-frame trace: 17 NANDSeek calls at
             * lr=0x800A4DA8 walking slot offsets 0x20, 0x13580, 0x26AE0 ... with no
             * open fd behind them), because every fd-0 read/seek answered "fine". */
            if (!(fd >= 1 && fd < 16 && s_ios_files[fd].in_use)) {
                if (tls_nand_probe_on()) {
                    char msg[192];
                    snprintf(msg, sizeof(msg), "IOS_Read fd=%u NOT OPEN -> -6", fd);
                    tls_nand_probe_slot(msg);
                }
                ctx->gpr[3] = (u32)-6;
                ctx->pc = ctx->lr;
                return 1;
            }
            if (buf && len > 0) {
                FILE* fp = ios_fd_file(fd);
                if (fp) {
                    /* Report what was actually read. Claiming `len` unconditionally
                     * fabricates data past EOF, and the guest's save-header checksum
                     * then fails on bytes that were never in any file. */
                    got = (u32)fread(buf, 1, len, fp);
                    if (got < len) memset((uint8_t*)buf + got, 0, len - got);
                } else {
                    memset(buf, 0, len);
                }
            }
            if (tls_nand_probe_on()) {
                char msg[256];
                snprintf(msg, sizeof(msg), "IOS_Read fd=%u '%s' len=%u -> %u",
                         fd, ios_fd_path(fd), len, got);
                tls_nand_probe_slot(msg);
            }
            ctx->gpr[3] = (u32)got; // bytes actually read
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x8061C950: { // IOS_ReadAsync
            u32 fd = ctx->gpr[3];
            u32 buf_addr = ctx->gpr[4];
            u32 len = ctx->gpr[5];
            u32 cb = ctx->gpr[6];
            u32 usrdata = ctx->gpr[7];
            void* buf = resolve_guest_pointer(ctx, buf_addr);
            u32 got = 0;
            if (!(fd >= 1 && fd < 16 && s_ios_files[fd].in_use)) {
                if (tls_nand_probe_on()) {
                    char msg[192];
                    snprintf(msg, sizeof(msg), "IOS_ReadAsync fd=%u NOT OPEN -> -6", fd);
                    tls_nand_probe_slot(msg);
                }
                tls_ipc_enqueue_callback(cb, -6, usrdata);
                ctx->gpr[3] = 0;
                ctx->pc = ctx->lr;
                return 1;
            }
            if (buf && len > 0) {
                FILE* fp = ios_fd_file(fd);
                if (fp) {
                    got = (u32)fread(buf, 1, len, fp);
                    if (got < len) memset((uint8_t*)buf + got, 0, len - got);
                } else {
                    memset(buf, 0, len);
                }
            }
            if (tls_nand_probe_on()) {
                char msg[256];
                snprintf(msg, sizeof(msg), "IOS_ReadAsync fd=%u '%s' len=%u -> %u",
                         fd, ios_fd_path(fd), len, got);
                tls_nand_probe_slot(msg);
            }
            tls_ipc_enqueue_callback(cb, (s32)got, usrdata);
            ctx->gpr[3] = 0;
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x8061CA50: // IOS_Write
        case 0x8061CAB0: {
            u32 fd = ctx->gpr[3];
            u32 buf_addr = ctx->gpr[4];
            u32 len = ctx->gpr[5];
            void* buf = resolve_guest_pointer(ctx, buf_addr);
            if (!(fd >= 1 && fd < 16 && s_ios_files[fd].in_use)) {
                if (tls_nand_probe_on()) {
                    char msg[192];
                    snprintf(msg, sizeof(msg), "IOS_Write fd=%u NOT OPEN -> -6", fd);
                    tls_nand_probe_slot(msg);
                }
                ctx->gpr[3] = (u32)-6;
                ctx->pc = ctx->lr;
                return 1;
            }
            if (buf && len > 0) {
                FILE* fp = s_ios_files[fd].fp;
                if (fp) {
                    fwrite(buf, 1, len, fp);
                    fflush(fp);
                }
            }
            ctx->gpr[3] = len; // Return bytes written = len
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x8061CB60: { // IOS_WriteAsync
            u32 fd = ctx->gpr[3];
            u32 buf_addr = ctx->gpr[4];
            u32 len = ctx->gpr[5];
            u32 cb = ctx->gpr[6];
            u32 usrdata = ctx->gpr[7];
            void* buf = resolve_guest_pointer(ctx, buf_addr);
            if (!(fd >= 1 && fd < 16 && s_ios_files[fd].in_use)) {
                if (tls_nand_probe_on()) {
                    char msg[192];
                    snprintf(msg, sizeof(msg), "IOS_WriteAsync fd=%u NOT OPEN -> -6", fd);
                    tls_nand_probe_slot(msg);
                }
                tls_ipc_enqueue_callback(cb, -6, usrdata);
                ctx->gpr[3] = 0;
                ctx->pc = ctx->lr;
                return 1;
            }
            if (buf && len > 0) {
                FILE* fp = s_ios_files[fd].fp;
                if (fp) {
                    fwrite(buf, 1, len, fp);
                    fflush(fp);
                }
            }
            tls_ipc_enqueue_callback(cb, (s32)len, usrdata);
            ctx->gpr[3] = 0;
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x8061CC60: { // IOS_Seek
            u32 fd = ctx->gpr[3];
            s32 offset = (s32)ctx->gpr[4];
            u32 origin = ctx->gpr[5];
            int whence = SEEK_SET;
            if (origin == 1) whence = SEEK_CUR;
            else if (origin == 2) whence = SEEK_END;
            long cur_pos = 0;
            if (!(fd >= 1 && fd < 16 && s_ios_files[fd].in_use)) {
                if (tls_nand_probe_on()) {
                    char msg[192];
                    snprintf(msg, sizeof(msg), "IOS_Seek fd=%u NOT OPEN off=0x%X -> -6", fd, offset);
                    tls_nand_probe_slot(msg);
                }
                ctx->gpr[3] = (u32)-6;
                ctx->pc = ctx->lr;
                return 1;
            }
            FILE* fp = s_ios_files[fd].fp;
            if (fp) {
                fseek(fp, offset, whence);
                cur_pos = ftell(fp);
            }
            ctx->gpr[3] = (u32)cur_pos;
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x8061CD70: { // IOS_SeekAsync
            u32 fd = ctx->gpr[3];
            s32 offset = (s32)ctx->gpr[4];
            u32 origin = ctx->gpr[5];
            u32 cb = ctx->gpr[6];
            u32 usrdata = ctx->gpr[7];
            int whence = SEEK_SET;
            if (origin == 1) whence = SEEK_CUR;
            else if (origin == 2) whence = SEEK_END;
            long cur_pos = 0;
            if (!(fd >= 1 && fd < 16 && s_ios_files[fd].in_use)) {
                if (tls_nand_probe_on()) {
                    char msg[192];
                    snprintf(msg, sizeof(msg), "IOS_SeekAsync fd=%u NOT OPEN off=0x%X -> -6", fd, offset);
                    tls_nand_probe_slot(msg);
                }
                tls_ipc_enqueue_callback(cb, -6, usrdata);
                ctx->gpr[3] = 0;
                ctx->pc = ctx->lr;
                return 1;
            }
            FILE* fp = s_ios_files[fd].fp;
            if (fp) {
                fseek(fp, offset, whence);
                cur_pos = ftell(fp);
            }
            tls_ipc_enqueue_callback(cb, (s32)cur_pos, usrdata);
            ctx->gpr[3] = 0;
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x8061CE50:
        case 0x8061D080: { // IOS_Ioctl
            u32 fd = ctx->gpr[3];
            u32 cmd = ctx->gpr[4];
            u32 in_buf = ctx->gpr[5];
            u32 in_len = ctx->gpr[6];
            u32 out_buf = ctx->gpr[7];
            u32 out_len = ctx->gpr[8];
            u32 first_out = 0xDEADBEEFu;
            /* An fd that was never opened must not answer "success". The title's
             * save check opens /savedata.dat, and when that open fails the SDK's
             * NAND handle keeps fd 0, so NANDGetLength -> ISFS_GetFileStats(fd=0)
             * -> this ioctl (cmd 11) landed here. Answering success with the
             * length of a non-existent FILE* (0) made the guest see "the save
             * exists and is 0 bytes", which the mode-5 comparison at 0x80534CC8
             * reads as "lengths equal" -> mode 9, the "data is corrupted" dialog.
             * A stats query on an unopened fd is an error on hardware too. */
            if (!(fd >= 1 && fd < 16 && s_ios_files[fd].in_use)) {
                if (tls_nand_probe_on()) {
                    char msg[192];
                    snprintf(msg, sizeof(msg),
                             "IOS_Ioctl fd=%u NOT OPEN cmd=%u -> -6 (IPC_NOEXISTS)",
                             fd, cmd);
                    tls_nand_probe_slot(msg);
                }
                ctx->gpr[3] = (u32)-6; // IPC_RESULT_NOEXISTS
                ctx->pc = ctx->lr;
                return 1;
            }
            /* /dev/fs is a device with ioctl commands of its own (3 CreateDir,
             * 6 GetAttr, 7 Delete, 8 Rename, 9 CreateFile). 5c.40: they used to be
             * dropped because the servicer was gated on `num_io > 0`. Service them
             * here, as ioctls, and let the result stand in for the reply. */
            if (strcmp(ios_fd_path(fd), "/dev/fs") == 0 && tls_isfs_service_on()) {
                s32 r = tls_isfs_ioctl_service(ctx, cmd, in_buf, in_len, out_buf, out_len);
                ctx->gpr[3] = (u32)r;
                ctx->pc = ctx->lr;
                return 1;
            }
            /* ISFS GetAttr (cmd 6 on /dev/fs). The SDK sends the NUL-terminated guest
             * path in the input buffer and expects a 76-byte attribute reply. Until now
             * every path was answered "success" with a zeroed reply, i.e. "the file
             * exists, permissions 0, length 0" - and /savedata.dat is exactly the path
             * the save manager asks about first. On a console with no save file that lie
             * makes the manager open a file that was never there, fail, and report the
             * save as corrupted (handover 5c.38). The host NAND is the only filesystem
             * this player has: a path it does not hold does not exist, and the faithful
             * answer is IPC_NOEXISTS (-6), which the guest's own NAND layer already maps
             * like a missing file. A path that does exist is reported with its real
             * length instead of a fabricated zero. */
            int isfs_getattr = (strcmp(ios_fd_path(fd), "/dev/fs") == 0 && cmd == 6);
            u32 isfs_size = 0;
            if (isfs_getattr) {
                char gp[80];
                u32 plen = isfs_read_guest_path(ctx, in_buf, in_len, gp, sizeof(gp));
                if (!(plen > 0 && isfs_host_file_size(gp, &isfs_size))) {
                    if (tls_nand_probe_on()) {
                        char msg[224];
                        snprintf(msg, sizeof(msg),
                                 "ISFS GetAttr '%s' -> -6 (IPC_NOEXISTS: not on this NAND)",
                                 gp);
                        tls_nand_probe_slot(msg);
                    }
                    ctx->gpr[3] = (u32)-6;
                    ctx->pc = ctx->lr;
                    return 1;
                }
            }
            void* dst = (out_buf && out_len > 0) ? resolve_guest_pointer(ctx, out_buf) : NULL;
            /* ISFS command 11 is the file-stats query on an open fd: an 8-byte
             * reply {u32 length; u32 offset}, and NANDGetLength (fn_8061EF90)
             * takes the first word as the save file's length. Answering "success"
             * with the buffer untouched leaves whatever the IOS heap happens to
             * contain in there, which is not a length of anything. */
            if (dst) {
                if (isfs_getattr) {
                    memset(dst, 0, out_len);
                    if (out_len >= 4) mem_write32(ctx, out_buf + 0, isfs_size);
                } else if (cmd == 11 && out_len >= 8) {
                    mem_write32(ctx, out_buf + 0, ios_fd_length(fd));
                    FILE* fp = ios_fd_file(fd);
                    mem_write32(ctx, out_buf + 4, fp ? (u32)ftell(fp) : 0u);
                } else {
                    memset(dst, 0, out_len);
                }
                first_out = mem_read32(ctx, out_buf);
            }
            if (tls_nand_probe_on()) {
                char msg[256];
                if (strcmp(ios_fd_path(fd), "/dev/fs") == 0 && (cmd == 4 || cmd == 6 || cmd == 8) && in_buf) {
                    /* /dev/fs carries the NUL-terminated guest path in the input buffer;
                     * print it, because "cmd=6 -> success" is meaningless without knowing
                     * which file it was asked about (handover 5c.38). */
                    char gp[80];
                    u32 n = 0;
                    for (; n + 1 < sizeof(gp) && n < in_len; n++) {
                        u8 c = mem_read8(ctx, in_buf + n);
                        gp[n] = (char)c;
                        if (!c) break;
                    }
                    gp[sizeof(gp) - 1] = '\0';
                    snprintf(msg, sizeof(msg),
                             "IOS_Ioctl fd=%u '/dev/fs' cmd=%u path='%s' out=0x%08X/%u -> out0=%u",
                             fd, cmd, gp, out_buf, out_len, first_out);
                } else {
                    snprintf(msg, sizeof(msg),
                             "IOS_Ioctl fd=%u '%s' cmd=%u in=0x%08X/%u out=0x%08X/%u -> out0=%u",
                             fd, ios_fd_path(fd), cmd, in_buf, in_len, out_buf, out_len, first_out);
                }
                tls_nand_probe_slot(msg);
            }
            ctx->gpr[3] = 0; // Success
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x8061CF40:
        case 0x8061CF80:
        case 0x8061D1B0: { // IOS_IoctlAsync
            u32 fd = ctx->gpr[3];
            u32 cmd = ctx->gpr[4];
            u32 in_buf = ctx->gpr[5];
            u32 in_len = ctx->gpr[6];
            u32 out_buf = ctx->gpr[7];
            u32 out_len = ctx->gpr[8];
            u32 cb = ctx->gpr[9];
            u32 usrdata = ctx->gpr[10];
            /* Same rule as the synchronous ioctl: an fd that was never opened is an
             * error, not a successful stats query returning 0. */
            if (!(fd >= 1 && fd < 16 && s_ios_files[fd].in_use)) {
                if (tls_nand_probe_on()) {
                    char msg[192];
                    snprintf(msg, sizeof(msg),
                             "IOS_IoctlAsync fd=%u NOT OPEN cmd=%u -> -6 (IPC_NOEXISTS)",
                             fd, cmd);
                    tls_nand_probe_slot(msg);
                }
                tls_ipc_enqueue_callback(cb, -6, usrdata);
                ctx->gpr[3] = 0;
                ctx->pc = ctx->lr;
                return 1;
            }
            /* Same rule as the synchronous ioctl: /dev/fs ioctl commands are
             * serviced as a device (5c.40). The result goes into the callback, which
             * is where the SDK's async wrappers read it from. */
            if (strcmp(ios_fd_path(fd), "/dev/fs") == 0 && tls_isfs_service_on()) {
                s32 r = tls_isfs_ioctl_service(ctx, cmd, in_buf, in_len, out_buf, out_len);
                tls_ipc_enqueue_callback(cb, r, usrdata);
                ctx->gpr[3] = 0;
                ctx->pc = ctx->lr;
                return 1;
            }
            /* Same GetAttr rule as the synchronous ioctl (see there): a path the host
             * NAND does not hold answers ENOENT instead of "exists, 0 bytes". */
            u32 isfs_size = 0;
            int isfs_getattr = (strcmp(ios_fd_path(fd), "/dev/fs") == 0 && cmd == 6);
            if (isfs_getattr) {
                char gp[80];
                u32 plen = isfs_read_guest_path(ctx, in_buf, in_len, gp, sizeof(gp));
                if (!(plen > 0 && isfs_host_file_size(gp, &isfs_size))) {
                    if (tls_nand_probe_on()) {
                        char msg[224];
                        snprintf(msg, sizeof(msg),
                                 "ISFS GetAttrAsync '%s' -> -6 (IPC_NOEXISTS: not on this NAND)",
                                 gp);
                        tls_nand_probe_slot(msg);
                    }
                    tls_ipc_enqueue_callback(cb, -6, usrdata);
                    ctx->gpr[3] = 0;
                    ctx->pc = ctx->lr;
                    return 1;
                }
            }
            if (out_buf && out_len > 0) {
                void* dst = resolve_guest_pointer(ctx, out_buf);
                if (dst) {
                    if (isfs_getattr) {
                        memset(dst, 0, out_len);
                        if (out_len >= 4) mem_write32(ctx, out_buf + 0, isfs_size);
                    } else if (cmd == 11 && out_len >= 8) {
                        mem_write32(ctx, out_buf + 0, ios_fd_length(fd));
                        FILE* fp = ios_fd_file(fd);
                        mem_write32(ctx, out_buf + 4, fp ? (u32)ftell(fp) : 0u);
                    } else {
                        memset(dst, 0, out_len);
                    }
                }
            }
            if (tls_nand_probe_on()) {
                char msg[256];
                snprintf(msg, sizeof(msg),
                         "IOS_IoctlAsync fd=%u '%s' cmd=%u in=0x%08X/%u out=0x%08X/%u cb=0x%08X",
                         fd, ios_fd_path(fd), cmd, in_buf, in_len, out_buf, out_len, cb);
                tls_nand_probe_slot(msg);
            }
            tls_ipc_enqueue_callback(cb, 0, usrdata);
            ctx->gpr[3] = 0;
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x8061D2F0: { // IOS_IoctlvAsync
            u32 fd = ctx->gpr[3];
            u32 cmd = ctx->gpr[4];
            u32 num_in = ctx->gpr[5];
            u32 num_io = ctx->gpr[6];
            u32 vecs = ctx->gpr[7];
            u32 cb = ctx->gpr[8];
            u32 usrdata = ctx->gpr[9];
            if (tls_nand_probe_on()) {
                char msg[256];
                snprintf(msg, sizeof(msg),
                         "IOS_IoctlvAsync fd=%u '%s' cmd=%u nin=%u nio=%u vecs=0x%08X cb=0x%08X",
                         fd, ios_fd_path(fd), cmd, num_in, num_io, vecs, cb);
                tls_nand_probe_slot(msg);
            }
            /* ISFS: an operation on /dev/fs. The SDK's callback (_isfsFuncCb) copies
             * the reply payload only when the result is >= 0, so the result code is
             * part of the answer: a truthful error is what makes the guest's NAND
             * layer continue (see tls_isfs_ioctlv_service).
             * Only for /dev/fs: an "io" vector is bidirectional (it carries input
             * bytes too), so touching the /dev/es vectors would corrupt those
             * calls' inputs. */
            s32 isfs_result = 0;
            /* /dev/es: answer the title id and home-directory queries instead of
             * handing back zeroed buffers (5c.41 G). */
            if (strcmp(ios_fd_path(fd), "/dev/es") == 0) {
                tls_es_ioctlv_service(ctx, cmd, num_in, num_io, vecs);
            }
            if (num_io > 0 && strcmp(ios_fd_path(fd), "/dev/fs") == 0 && tls_isfs_service_on()) {
                isfs_result = tls_isfs_ioctlv_service(ctx, fd, cmd, num_in, num_io, vecs);
            }
            tls_ipc_enqueue_callback(cb, isfs_result, usrdata);
            ctx->gpr[3] = 0;
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x8061D3E0: { // IOS_Ioctlv
            u32 fd = ctx->gpr[3];
            u32 cmd = ctx->gpr[4];
            u32 num_in = ctx->gpr[5];
            u32 num_io = ctx->gpr[6];
            u32 vecs = ctx->gpr[7];
            if (tls_nand_probe_on()) {
                char msg[512];
                int n = snprintf(msg, sizeof(msg), "IOS_Ioctlv fd=%u '%s' cmd=%u nin=%u nio=%u vecs=0x%08X",
                                 fd, ios_fd_path(fd), cmd, num_in, num_io, vecs);
                /* Each IOSIoVector is {void* data; u32 size;}: print data+size and
                 * the first word of each, enough to recognise the ISFS request. */
                for (u32 i = 0; i < num_in + num_io && i < 6 && n > 0 && n < (int)sizeof(msg) - 40; i++) {
                    u32 vp = vecs + i * 8;
                    u32 d = mem_read32(ctx, vp);
                    u32 s = mem_read32(ctx, vp + 4);
                    u32 w0 = (d && resolve_guest_pointer(ctx, d)) ? mem_read32(ctx, d) : 0;
                    n += snprintf(msg + n, sizeof(msg) - n, " v%u[0x%08X/%u w0=0x%08X]", i, d, s, w0);
                }
                tls_nand_probe_slot(msg);
            }
            s32 isfs_result = 0;
            /* /dev/es: answer the title id and home-directory queries instead of
             * handing back zeroed buffers (5c.41 G). */
            if (strcmp(ios_fd_path(fd), "/dev/es") == 0) {
                tls_es_ioctlv_service(ctx, cmd, num_in, num_io, vecs);
            }
            if (num_io > 0 && strcmp(ios_fd_path(fd), "/dev/fs") == 0 && tls_isfs_service_on()) {
                isfs_result = tls_isfs_ioctlv_service(ctx, fd, cmd, num_in, num_io, vecs);
            }
            ctx->gpr[3] = (u32)isfs_result; // ISFS result, 0 = success
            ctx->pc = ctx->lr;
            return 1;
        }

        // ISFS / NAND entry points. Probe only: every one of these is guest SDK
        // code whose real work lands on the HLE'd IOS_* calls above, so run it.
        case 0x8061B6D0:   // ISFS_Open(path, mode)
        case 0x8061B7A0:   // ISFS_OpenAsync(path, mode, cb, arg)
        case 0x8061B860:   // ISFS get-file-stats on an open fd (cmd 11)
        case 0x8061EF90:   // NANDGetLength(info, u32* length)
        {
            if (tls_nand_probe_on()) {
                char msg[256];
                if (address == 0x8061EF90u) {
                    u32 info = ctx->gpr[3];
                    u32 fd = (info >= 0x80000000u && info < 0x94000000u) ? mem_read32(ctx, info) : 0;
                    snprintf(msg, sizeof(msg), "NANDGetLength info=0x%08X fd=%u out_len=0x%08X lr=0x%08X",
                             info, fd, ctx->gpr[4], ctx->lr);
                } else if (address == 0x8061B860u) {
                    u32 fd = ctx->gpr[3];
                    snprintf(msg, sizeof(msg), "ISFS_GetFileStats fd=%u out=0x%08X lr=0x%08X",
                             fd, ctx->gpr[4], ctx->lr);
                } else {
                    const char* p = (const char*)resolve_guest_pointer(ctx, ctx->gpr[3]);
                    snprintf(msg, sizeof(msg), "%s path='%s' mode=%u lr=0x%08X",
                             (address == 0x8061B6D0u) ? "ISFS_Open" : "ISFS_OpenAsync",
                             p ? p : "(null)", ctx->gpr[4], ctx->lr);
                }
                tls_nand_probe_slot(msg);
            }
            return 0; // Run the guest's own implementation
        }

        // SC (System Config) services
        case 0x80622F40: { // SCCheckStatus
            ctx->gpr[3] = 0; // SC_STATUS_READY (0 = ready, 1 = busy)
            ctx->pc = ctx->lr;
            return 1;
        }

        /* 5c.41 B: fn_800A2DE0 dispatches on mgr+348 through a 26-entry pointer
         * table at 0x807789D8 read with `lwzx`/`bctr`. In the static image only
         * entry 1 (0x803A41C4) is non-zero, so the table is filled at run time and
         * no static read can say which state owns a case. Dump it once per run. */
        case 0x800A2E18: {
            if (tls_nand_probe_on()) {
                static u32 s_tab_n = 0;
                if (s_tab_n < 1) {
                    s_tab_n++;
                    u32 mgr = ctx->gpr[3];
                    printf("[TLS StateTab] mgr=0x%08X state=%u table@0x807789D8:\n", mgr,
                           mgr ? mem_read32(ctx, mgr + 348) : 0);
                    for (u32 st = 0; st < 26; st++) {
                        u32 h = mem_read32(ctx, 0x807789D8 + st * 4);
                        if (h) printf("  state %2u -> 0x%08X\n", st, h);
                    }
                    fflush(stdout);
                }
            }
            return 0;
        }

        /* 5c.41 F: fn_800A4AD4 is the manager entry that sets kind=0 (the branch that
         * holds NANDCreateAsync at 0x800A3198) and state=2. Its only caller is the
         * TITLE task, at 0x80535674 - inside the mode-12/16/20 stretch that answers
         * the save dialog. fn_800A48B8 (kind 2/3, state 1) is what the save driver
         * calls instead. Inert probe: is the kind-0 request ever made? */
        case 0x800A4AD4: case 0x80535678: {
            if (tls_nand_probe_on()) {
                static u32 s_4ad4 = 0;
                if (s_4ad4 < 20) {
                    s_4ad4++;
                    u32 obj = ctx->gpr[3];
                    char msg[224];
                    snprintf(msg, sizeof(msg),
                             "SAVEKIND0 pc=0x%08X obj=0x%08X kind(+72)=%u state=%u "
                             "result(+344)=%u lr=0x%08X",
                             ctx->pc, obj,
                             obj ? mem_read32(ctx, obj + 72) : 0,
                             obj ? mem_read32(ctx, obj + 348) : 0,
                             obj ? mem_read32(ctx, obj + 344) : 0, ctx->lr);
                    tls_nand_probe_slot(msg);
                }
            }
            return 0;
        }

        /* 5c.41 D: the save driver's four fn_800A48B8 calls, at their RETURN
         * addresses (a bl return address is a dispatch point, so these fire). The
         * API entry stores 1 into +348, but no Update ever then sees state 1, so
         * print the state immediately after each call returns to see who clears it. */
        case 0x803B81E8: case 0x803B8E14: case 0x803B8F30: case 0x803B8FD4: {
            if (tls_nand_probe_on()) {
                static u32 s_ret = 0;
                if (s_ret < 30) {
                    s_ret++;
                    u32 obj = ctx->gpr[31];
                    char msg[224];
                    snprintf(msg, sizeof(msg),
                             "SAVEDRV ret=0x%08X r3=0x%08X obj(r31)=0x%08X state(+348)=%u "
                             "kind(+72)=%u wait(+368)=%d",
                             ctx->pc, ctx->gpr[3], obj,
                             obj ? mem_read32(ctx, obj + 348) : 0,
                             obj ? mem_read32(ctx, obj + 72) : 0,
                             obj ? (s32)mem_read32(ctx, obj + 368) : 0);
                    tls_nand_probe_slot(msg);
                }
            }
            return 0;
        }

        /* 5c.41 D: the state-1 handler's opening guards, 0x800A2E24..0x800A2E50:
         *   r4 = obj+368; if (r4 < 0) { obj+368 = r4-1; return; }   ; a wait counter
         *   kind = obj+72; if (kind in {2,3}) return;               ; nothing to do
         *   if (kind != 2) goto 0x800A2EA4                          ; the real work
         * The entry is a dispatch target, so probing it says whether the handler runs
         * at all and with which (counter, kind) - the driver calls fn_800A48B8 once. */
        case 0x800A2E24: case 0x800A2EA4: {
            if (tls_nand_probe_on()) {
                static u32 s_e24 = 0;
                if (s_e24 < 30) {
                    s_e24++;
                    u32 obj = ctx->gpr[3];
                    char msg[224];
                    snprintf(msg, sizeof(msg),
                             "STATE1 pc=0x%08X obj=0x%08X kind(+72)=%u wait(+368)=%d "
                             "state=%u result(+344)=%u lr=0x%08X",
                             ctx->pc, obj,
                             obj ? mem_read32(ctx, obj + 72) : 0,
                             obj ? (s32)mem_read32(ctx, obj + 368) : 0,
                             obj ? mem_read32(ctx, obj + 348) : 0,
                             obj ? mem_read32(ctx, obj + 344) : 0, ctx->lr);
                    tls_nand_probe_slot(msg);
                }
            }
            return 0;
        }

        /* 5c.41 J: the OTHER save module. 0x805FExxx..0x806001xx never runs (its chain
         * steps 0x805FF770.. are silent), and it is the only code that references the
         * save-file name table at 0x80873818 ("savedata.dat"/"banner.bin"). Probe its
         * public entry points - the ones called from outside the module - to settle
         * whether this whole create path is dead in our flow. */
        case 0x805FF240: case 0x805FF4B0: case 0x805FF4F0:
        case 0x805FF530: case 0x805FF5A0: case 0x805FF640: case 0x805FF6A0:
        case 0x805FF710: case 0x805FFEF0: {
            if (tls_nand_probe_on()) {
                static u32 s_mod_n = 0;
                if (s_mod_n < 20) {
                    s_mod_n++;
                    char msg[160];
                    snprintf(msg, sizeof(msg), "SAVEMOD entry pc=0x%08X lr=0x%08X", ctx->pc, ctx->lr);
                    tls_nand_probe_slot(msg);
                }
            }
            return 0;
        }

        /* 5c.41 D: fn_800A48B8 is the ONE manager API entry that stores 1 into
         * +348 (state 1, whose handler holds NANDCreateAsync at 0x800A3038). Its
         * only callers are 0x803B81E4, 0x803B8E10, 0x803B8F2C and 0x803B8FD0 - the
         * game's save-task driver. Inert probe: does the driver ever call it? */
        case 0x800A48B8: {
            if (tls_nand_probe_on()) {
                static u32 s_48b8 = 0;
                if (s_48b8 < 20) {
                    s_48b8++;
                    char msg[192];
                    snprintf(msg, sizeof(msg), "SAVEAPI 800A48B8(mgr=0x%08X) lr=0x%08X",
                             ctx->gpr[3], ctx->lr);
                    tls_nand_probe_slot(msg);
                }
            }
            return 0;
        }

        /* 5c.41: the save manager's create-vs-skip decision, read out of the lifted
         * code at 0x800A2F80..0x800A3010:
         *
         *   r3 = fn_80622050(path, &status)      ; fn_80621D70 -> ISFS_ReadDir(count-only)
         *   if (r3 == 0)            r0 = (status == 1)
         *   else if (r3 == -12)     r0 = 0
         *   else { mgr+344 = fn_800A4494(r3); r0 = 0 }
         *   if (r0 == 0)  -> state 4, NANDCreateAsync   <- the create
         *   else          -> state 8, no create
         *
         * and fn_80621D70 sets status = 1 only when ReadDir answered -101 (EINVAL,
         * "not a directory"); success or -102 give status 2. So the create is taken
         * unless the status probe succeeds *and* reports 1. Inert probe. */
        case 0x800A2FC0: case 0x800A300C: case 0x800A2FC8: case 0x800A2FB4:
        /* The state-3 handler (fn_800A2DE0 +0x2A4) dispatches on a *kind* field at
         * obj+72: 0 -> 0x800A30B0 (this branch holds the second NANDCreateAsync, at
         * 0x800A3198), 1 -> 0x800A31E0, 10 -> 0x800A3254. op=3 completes in every
         * run, so these four branch targets fire and say which kind is live. */
        case 0x800A30B0: case 0x800A31E0: case 0x800A3254: case 0x800A3260:
        case 0x800A3084: {
            if (tls_nand_probe_on()) {
                static u32 s_dec_n = 0;
                if (s_dec_n < 40) {
                    u32 obj0 = ctx->gpr[3];
                    u32 kind0 = obj0 ? mem_read32(ctx, obj0 + 72) : 0;
                    /* kind 3 is the no-op path (0x800A30AC: b 0x800A41CC); only a
                     * different kind can reach the create, so skip the noise. */
                    if (kind0 == 3) return 0;
                    s_dec_n++;
                    u32 obj = ctx->gpr[3];
                    char msg[224];
                    snprintf(msg, sizeof(msg),
                             "SAVECREATE3 pc=0x%08X obj=0x%08X kind(+72)=%u result(+344)=%u state=%u lr=0x%08X",
                             ctx->pc, obj,
                             obj ? mem_read32(ctx, obj + 72) : 0,
                             obj ? mem_read32(ctx, obj + 344) : 0,
                             obj ? mem_read32(ctx, obj + 348) : 0, ctx->lr);
                    tls_nand_probe_slot(msg);
                }
            }
            return 0; // run the guest's own code
        }

        /* NAND save-layer tracer (5c.40). Inert: prints the entry and lets the guest
         * code run (return 0). These are the guest's own NAND API wrappers and the
         * save layer that names "savedata.dat"/"banner.bin" (0x8073DAA0 /
         * 0x8073DE80), so this says *whether the create/write half is ever entered*
         * - measured with a 10 000-frame run, the title never gets there.
         * Cap: these fire a few dozen times at most. */
        case 0x8061E270: case 0x8061E2F0: case 0x8061E370: case 0x8061E3F0:
        case 0x805FFF70: case 0x805FF7A0: case 0x8061FBE0: case 0x8061FA70:
        case 0x8061E8C0: case 0x8061E9E0: case 0x8061E7D0:
        /* The save module's async chain (5c.40): the driver fn_80600010 wires
         * fn_805FFF70 (the NAND-create step) as a callback, and the steps below
         * chain into each other. Probing them all says *which* step the game
         * actually reaches - the create is the question. */
        case 0x80600010: case 0x806000A0:
        case 0x805FF770: case 0x805FF800: case 0x805FF900: case 0x805FFA60:
        case 0x805FFB20: case 0x805FFC10: case 0x805FFCB0: case 0x805FFDB0:
        case 0x805FFED0: {
            if (tls_nand_probe_on()) {
                static u32 s_nandlayer_n = 0;
                if (s_nandlayer_n < 60) {
                    s_nandlayer_n++;
                    char msg[224];
                    snprintf(msg, sizeof(msg),
                             "NAND-LAYER pc=0x%08X r3=0x%08X r4=0x%08X r5=0x%08X r6=0x%08X lr=0x%08X",
                             ctx->pc, ctx->gpr[3], ctx->gpr[4], ctx->gpr[5], ctx->gpr[6], ctx->lr);
                    tls_nand_probe_slot(msg);
                }
            }
            return 0; // run the guest's own code
        }

        // NAND error handlers
        // NANDSetAutoErrorMessaging (0x80622E20)
        case 0x80622E20: {
            printf("[TLS NAND] NANDSetAutoErrorMessaging(enable=%u) lr=0x%08X -> returning 0\n", ctx->gpr[3], ctx->lr);
            fflush(stdout);
            ctx->gpr[3] = 0; // previous state = disabled
            ctx->pc = ctx->lr;
            return 1;
        }

        // __NANDShowErrorMessage (0x80622BA0)
        case 0x80622BA0: {
            s32 err = (s32)ctx->gpr[3];
            printf("[TLS NAND] __NANDShowErrorMessage err=%d (0x%08X) caller lr=0x%08X -> bypassed\n",
                   err, (u32)err, ctx->lr);
            fflush(stdout);
            ctx->pc = ctx->lr;
            return 1;
        }

        // __NANDPrintErrorMessage (0x80622E80)
        case 0x80622E80: {
            s32 err = (s32)ctx->gpr[3];
            printf("[TLS NAND] __NANDPrintErrorMessage err=%d (0x%08X) caller lr=0x%08X -> bypassed\n",
                   err, (u32)err, ctx->lr);
            fflush(stdout);
            ctx->pc = ctx->lr;
            return 1;
        }

        // DVD services
        // __DVDCheckDevice (0x80600120) - Broadway disc drive security check
        case 0x80600120: {
            printf("[TLS DVD] __DVDCheckDevice called (lr=0x%08X) -> bypassed (returning 1)\n", ctx->lr);
            fflush(stdout);
            ctx->gpr[3] = 1; // Success
            ctx->pc = ctx->lr;
            return 1;
        }

        // __DVDShowFatalMessage (0x80600280) / fn_806003D0
        case 0x80600280:
        case 0x806003D0: {
            printf("[TLS DVD] Fatal disc dialog bypassed (pc=0x%08X lr=0x%08X)\n", ctx->pc, ctx->lr);
            fflush(stdout);
            ctx->pc = ctx->lr;
            return 1;
        }

        // DVD fatal alarm callbacks (fn_805FAD40, fn_805FAD50)
        case 0x805FAD40:
        case 0x805FAD50: {
            ctx->pc = ctx->lr;
            return 1;
        }

        case 0x80603FF0: { // DVDSync
            ctx->gpr[3] = 1; // DVD_STATE_END / Success
            ctx->pc = ctx->lr;
            return 1;
        }
        case 0x80605140: { // DVDClose
            ctx->gpr[3] = 1; // Success
            ctx->pc = ctx->lr;
            return 1;
        }

        // __VISendI2CData: I2C transmission to AVE-RVL video encoder
        case 0x80605AB0: {
            ctx->gpr[3] = 0; // Success
            ctx->pc = ctx->lr;
            return 1;
        }

        // VISetNextFrameBuffer: capture guest framebuffer pointer
        case 0x80607120: {
            u32 fb = ctx->gpr[3];
            g_last_vi_framebuffer = fb;
            static u32 s_last_fb = 0;
            if (fb != s_last_fb) {
                printf("[TLS VI] VISetNextFrameBuffer: 0x%08X (lr=0x%08X)\n", fb, ctx->lr);
                fflush(stdout);
                s_last_fb = fb;
            }
            if (ctx->gpr[13]) {
                mem_write32(ctx, ctx->gpr[13] - 22556, fb);
                u32 flags = mem_read32(ctx, ctx->gpr[13] - 22568);
                mem_write32(ctx, ctx->gpr[13] - 22568, flags | 0x10);
            }
            ctx->pc = ctx->lr;
            return 1;
        }

        // __DVDConvertPathToEntrynum(const char* path) -> synthetic host file id
        case 0x805F9EF0: {
            char* path = (char*)resolve_guest_pointer(ctx, ctx->gpr[3]);
            const char* stage_env = g_tls_stage_override[0] ? g_tls_stage_override : getenv("TLS_STAGE");
            if (stage_env && strlen(stage_env) == 8 && path) {
                char* found = strstr(path, "dg004_01");
                if (found) {
                    memcpy(found, stage_env, 8);
                }
            }
            u32 id = host_asset_lookup(path);
            printf("[TLS DVD] convert: \"%s\" -> id=%u\n", path ? path : "(bad ptr)", id);
            fflush(stdout);
            ctx->gpr[3] = id ? id : 0xFFFFFFFFu; // -1 when absent, like the SDK
            ctx->pc = ctx->lr;
            return 1;
        }

        // DVDFastOpen(s32 entrynum, DVDFileInfo* fileInfo)
        case 0x805FA200: {
            u32 entry = ctx->gpr[3];
            u32 fi_addr = ctx->gpr[4];
            u8* fi = (u8*)resolve_guest_pointer(ctx, fi_addr);
            const HostAsset* asset = host_asset_by_id(entry);
            if (!fi || !asset) {
                ctx->gpr[3] = 0;
                ctx->pc = ctx->lr;
                return 1;
            }
            dvd_fill_file_info(ctx, fi_addr, entry, asset);
            ctx->gpr[3] = 1;
            ctx->pc = ctx->lr;
            return 1;
        }

        // DVDReadAsyncPrio(fileInfo, addr, length, offset, callback, prio)
        // Served synchronously from the host file; the command block is left in
        // DVD_STATE_END so polling callers see the transfer as complete.
        //
        // KNOWN LIMITATION: the game's completion callback (passed in r7, also
        // stored at fileInfo+0x38) is *not* invoked yet. Retail runs it later
        // from the DVD thread, i.e. after the caller has resumed, and the caller
        // tests r3 immediately after the call (e.g. 0x8046CAD4 branches on the
        // return value), so invoking it inline would break that check. Servicing
        // queued callbacks from the runner's frame loop is the intended fix.
        case 0x805FA4E0: {
            u32 fi_addr = ctx->gpr[3];
            u32 dst_addr = ctx->gpr[4];
            s32 length = (s32)ctx->gpr[5];
            s32 offset = (s32)ctx->gpr[6];
            u32 callback = ctx->gpr[7];
            u8* fi = (u8*)resolve_guest_pointer(ctx, fi_addr);
            void* dst = resolve_guest_pointer(ctx, dst_addr);
            u32 id = fi ? mem_read32(ctx, fi_addr + 0x30) : 0;
            const HostAsset* asset = host_asset_by_id(id);
            int ok = 0;
            u32 transferred = 0;

            if (fi && asset && length >= 0 && offset >= 0) {
                if (length == 0) {
                    ok = 1;
                    transferred = 0;
                } else if (dst) {
                    char full[512];
                    asset_full_path(asset->path, full, sizeof(full));
                    FILE* f = fopen(full, "rb");
                    if (f) {
                        if (fseek(f, offset, SEEK_SET) == 0) {
                            transferred = (u32)fread(dst, 1, (size_t)length, f);
                            ok = 1; // a short read simply means the transfer hit EOF
                            /* The disc read lands in guest RAM without a single guest store, so
                             * the dirty bitmap never sees it - and a stale mirror here is a stale
                             * texture, which is exactly what the shadow instrument exists to catch
                             * (phase 2, dirty-page resync). */
                            tls_dirty_mark_range(dst_addr, transferred);
                        }
                        fclose(f);
                    }
                }
            }
            if (ok) {
                s_dvd_read_ok++;
                if (s_dvd_read_ok <= 256 || s_dvd_read_ok % 50 == 0) {
                    /* The frame is part of the record: the streaming loader's reads
                     * happen in bursts and the question "did the read that completes
                     * the job arrive at frame N" cannot be answered without it. */
                    extern int g_runner_current_frame;
                    printf("[TLS DVD] read #%u f=%d %s off=%d len=%d -> %u bytes lr=%08X cb=%08X\n",
                           s_dvd_read_ok, g_runner_current_frame, asset ? asset->path : "?", offset,
                           length, transferred, ctx->lr, callback);
                    fflush(stdout);
                }
            } else {
                s_dvd_read_fail++;
            }
            if (!ok && getenv("TLS_DVD_TRACE")) {
                printf("[TLS DVD] read FAIL id=%u off=%d len=%d fi=%08X dst=%08X\n",
                       id, offset, length, fi_addr, dst_addr);
                fflush(stdout);
            }
            if (fi) {
                mem_write32(ctx, fi_addr + 0x1C, transferred); // currTransferSize
                mem_write32(ctx, fi_addr + 0x20, transferred); // transferredSize
                mem_write32(ctx, fi_addr + 0x38, callback);
                mem_write32(ctx, fi_addr + 0x0C, 0); // DVD_STATE_END
            }
            if (ok) {
                if (callback == 0x8046BBE0 && !tls_async_io_complete()) {
                    u32 target = fi_addr ? mem_read32(ctx, fi_addr + 0x2C) : 0;
                    if (target != 0x807C6F60 && target != 0x800000E4 && resolve_guest_pointer(ctx, target)) {
                        mem_write32(ctx, target, 2);
                    }
                    s_dvd_callbacks_run++;
                } else {
                    /* TLS_ASYNC_IO_COMPLETE=1 sends the stream completion through the
                     * guest's own async route instead of finishing it inside the
                     * DVDReadAsyncPrio call: the runner's frame loop then delivers it at
                     * the guest's idle point, which is where the retail DVD thread's
                     * callback would run (5c.46 X). */
                    dvd_queue_callback(callback, fi_addr, (s32)transferred); // drained by the runner frame loop
                }
            }
            ctx->gpr[3] = ok ? 1 : 0;
            ctx->pc = ctx->lr;
            return 1;
        }

        // DVDReadPrio(fileInfo, addr, length, offset, prio) - synchronous read
        case 0x805FA5D0: {
            u32 fi_addr = ctx->gpr[3];
            u32 dst_addr = ctx->gpr[4];
            s32 length = (s32)ctx->gpr[5];
            s32 offset = (s32)ctx->gpr[6];
            u8* fi = (u8*)resolve_guest_pointer(ctx, fi_addr);
            void* dst = resolve_guest_pointer(ctx, dst_addr);
            u32 id = fi ? mem_read32(ctx, fi_addr + 0x30) : 0;
            const HostAsset* asset = host_asset_by_id(id);
            int ok = 0;
            u32 transferred = 0;

            if (fi && asset && length >= 0 && offset >= 0) {
                if (length == 0) {
                    ok = 1;
                    transferred = 0;
                } else if (dst) {
                    char full[512];
                    asset_full_path(asset->path, full, sizeof(full));
                    FILE* f = fopen(full, "rb");
                    if (f) {
                        if (fseek(f, offset, SEEK_SET) == 0) {
                            transferred = (u32)fread(dst, 1, (size_t)length, f);
                            ok = 1;
                            tls_dirty_mark_range(dst_addr, transferred);   /* see DVDReadAsyncPrio */
                        }
                        fclose(f);
                    }
                }
            }
            if (ok) {
                s_dvd_read_ok++;
                if (s_dvd_read_ok <= 256 || s_dvd_read_ok % 50 == 0) {
                    printf("[TLS DVD] sync read #%u %s off=%d len=%d -> %u bytes lr=%08X\n", s_dvd_read_ok,
                           asset ? asset->path : "?", offset, length, transferred, ctx->lr);
                    fflush(stdout);
                }
            } else {
                s_dvd_read_fail++;
            }
            if (!ok && getenv("TLS_DVD_TRACE")) {
                printf("[TLS DVD] sync read FAIL id=%u off=%d len=%d fi=%08X dst=%08X\n",
                       id, offset, length, fi_addr, dst_addr);
                fflush(stdout);
            }
            if (fi) {
                mem_write32(ctx, fi_addr + 0x1C, transferred); // currTransferSize
                mem_write32(ctx, fi_addr + 0x20, transferred); // transferredSize
                mem_write32(ctx, fi_addr + 0x0C, 0); // DVD_STATE_END
            }
            ctx->gpr[3] = ok ? (s32)transferred : -1;
            ctx->pc = ctx->lr;
            return 1;
        }

        // DVDClose(DVDFileInfo*) - SDK implementation, no host state to drop
        case 0x805FA390: {
            ctx->gpr[3] = 1;
            ctx->pc = ctx->lr;
            return 1;
        }

        // DVDGetDriveStatus() -> DVD_STATE_END (0 = ready / idle, no error)
        case 0x805FEB00: {
            ctx->gpr[3] = 0; // DVD_STATE_END
            ctx->pc = ctx->lr;
            return 1;
        }

        // fn_805FEF70: synchronous DVD command execution / wait
        case 0x805FEF70: {
            static u32 count_fef70 = 0;
            u32 block = ctx->gpr[3];
            if (block) {
                mem_write32(ctx, block + 0x0C, 0); // DVD_STATE_END
            }
            if (++count_fef70 <= 32) {
                printf("[TLS DVD] fn_805FEF70 #%u block=0x%08X (lr=0x%08X) -> completed\n",
                       count_fef70, block, ctx->lr);
                fflush(stdout);
            }
            ctx->gpr[3] = 1;
            ctx->pc = ctx->lr;
            return 1;
        }

        // DVDCheckDisk() / DVDGetCommandBlockStatus (0x805FF120) -> 1 (disc OK)
        case 0x805FF120: {
            ctx->gpr[3] = 1;
            ctx->pc = ctx->lr;
            return 1;
        }

        // WPAD / Bluetooth status: return 1 (ready / initialized)
        case 0x8062CA30:
        case 0x80632414: {
            u8* state = (u8*)resolve_guest_pointer(ctx, 0x80820666);
            if (state) *state = 5;
            ctx->gpr[3] = 1;
            ctx->pc = ctx->lr;
            return 1;
        }

        // WPAD legacy probe/poll stubs
        case 0x8062CB10:
        case 0x80632B40: {
            g_tls_pad_poll = 1; tls_service_controller_input(ctx); g_tls_pad_poll = 0;
            u8* state = (u8*)resolve_guest_pointer(ctx, 0x80820666);
            if (state) *state = 5;
            ctx->gpr[3] = s_controller_button_bits;
            ctx->pc = ctx->lr;
            return 1;
        }

        // WPADGetInfo(s32 chan, WPADInfo* info)
        case 0x80660D60:
        case 0x80660D80: {
            s32 chan = (s32)ctx->gpr[3];
            u32 info_addr = ctx->gpr[4];
            u8* info = (u8*)resolve_guest_pointer(ctx, info_addr);
            if (info) {
                memset(info, 0, 8);
                info[0] = 0; // dpd: 0
                info[1] = 1; // attach: 1 (Classic Controller / Extension attached)
                info[2] = 0; // lowBat: 0
                info[3] = 1; // led: LED 1
                info[4] = 0; // protocol
                info[5] = 0; // firmware
                info[6] = 4; // battery: 4 (full)
                info[7] = 0;
            }
            if (getenv("TLS_WPAD_TRACE")) {
                printf("[TLS WPADGetInfo] chan=%d info=0x%08X (attach=1, bat=4)\n", chan, info_addr);
                fflush(stdout);
            }
            ctx->gpr[3] = 0; // WPAD_ERR_NONE
            ctx->pc = ctx->lr;
            return 1;
        }

        // WPADGetInfoAsync(s32 chan, WPADInfo* info, WPADCallback cb)
        // Note: 0x80660DF0 is the true function entry, 0x80660E10 is after preamble
        case 0x80660DF0:
        case 0x80660E10: {
            s32 chan = (s32)ctx->gpr[3];
            u32 info_addr = ctx->gpr[4];
            u8* info = (u8*)resolve_guest_pointer(ctx, info_addr);
            if (info) {
                memset(info, 0, 8);
                info[0] = 0; // dpd: 0
                info[1] = 1; // attach: 1 (Classic Controller / Extension attached)
                info[2] = 0; // lowBat: 0
                info[3] = 1; // led: LED 1
                info[4] = 0; // protocol
                info[5] = 0; // firmware
                info[6] = 4; // battery: 4 (full)
                info[7] = 0;
            }
            if (getenv("TLS_WPAD_TRACE")) {
                printf("[TLS WPADGetInfoAsync] chan=%d info=0x%08X (attach=1, bat=4)\n", chan, info_addr);
                fflush(stdout);
            }
            ctx->gpr[3] = 0; // WPAD_ERR_NONE
            ctx->pc = ctx->lr;
            return 1;
        }

        // fn_80660FF0 (synchronous WPADGetInfo wait loop / thread sleep)
        case 0x80660FF0:
        case 0x80661010: {
            s32 chan = (s32)ctx->gpr[3];
            if (getenv("TLS_WPAD_TRACE")) {
                printf("[TLS WPADSyncWait] chan=%d bypassed (returning 0)\n", chan);
                fflush(stdout);
            }
            ctx->gpr[3] = 0; // WPAD_ERR_NONE
            ctx->pc = ctx->lr;
            return 1;
        }

        // KPADGetStatus (s32 chan) -> returns device type for channel
        case 0x80661B10: {
            s32 chan = (s32)ctx->gpr[3];
            if (chan == 0) {
                ctx->gpr[3] = 2; // 2 = WPAD_DEV_CLASSIC (Classic Controller attached)
            } else {
                ctx->gpr[3] = (u32)-1;
            }
            ctx->pc = ctx->lr;
            return 1;
        }

        // KPADRead(s32 chan, KPADStatus* status, u32 count)
        // 0x80661B60 is the SDK entry; 0x806572D0 and 0x806572E0 are the internal game-linked KPADRead functions!
        case 0x806572D0:
        case 0x806572E0:
        case 0x80661B60: {
            g_tls_pad_poll = 1; tls_service_controller_input(ctx); g_tls_pad_poll = 0;
            s32 chan = (s32)ctx->gpr[3];
            u32 status_addr = ctx->gpr[4];
            u32 count = ctx->gpr[5];
            if ((chan >= 0 && chan < 4) && status_addr != 0 && count > 0) {
                fill_kpad_status(ctx, status_addr);
                ctx->gpr[3] = 1; // 1 sample returned
            } else {
                if (status_addr != 0) {
                    mem_write8(ctx, status_addr + 0x5C, 0xFD);
                    mem_write8(ctx, status_addr + 0x5D, (u8)-1);
                }
                ctx->gpr[3] = 0;
            }
            static int s_kpad_reads = 0;
            int kpad_n = ++s_kpad_reads;
            if (kpad_n <= 10 || kpad_n % 60 == 0) {
                printf("[TLS KPADRead] #%d chan=%d status_addr=0x%08X count=%u hold=0x%04X trig=0x%04X\n",
                       kpad_n, chan, status_addr, count, s_ctrl_state.core_hold, s_ctrl_state.core_trig);
                fflush(stdout);
            }
            // Every read that actually carries a button press must be visible: the
            // periodic sampling above almost always misses a short press, which makes
            // "the game ignores my input" indistinguishable from "input never arrived".
            if ((s_ctrl_state.core_hold | s_ctrl_state.core_trig) != 0) {
                static int s_kpad_press_logs = 0;
                if (s_kpad_press_logs < 40) {
                    s_kpad_press_logs++;
                    printf("[TLS KPADRead] PRESS #%d chan=%d hold=0x%04X trig=0x%04X\n",
                           kpad_n, chan, s_ctrl_state.core_hold, s_ctrl_state.core_trig);
                    fflush(stdout);
                }
            }
            ctx->pc = ctx->lr;
            return 1;
        }

        // WPADGetStatus (0x8065F540) -> returns 3 (WPAD_STATE_SETUP)
        case 0x8065F540: {
            ctx->gpr[3] = 3;
            ctx->pc = ctx->lr;
            return 1;
        }

        // KPADGetUnifiedWpadStatus(s32 chan)
        case 0x80663160: {
            ctx->gpr[3] = 0; // WPAD_ERR_NONE
            ctx->pc = ctx->lr;
            return 1;
        }

        // WPADGetDevType(s32 chan) -> returns device type (2 = WPAD_DEV_CLASSIC)
        case 0x80663610: {
            s32 chan = (s32)ctx->gpr[3];
            ctx->gpr[3] = (chan == 0) ? 2 : (u32)-1;
            ctx->pc = ctx->lr;
            return 1;
        }

        // WPADProbe(s32 chan, u32* type)
        case 0x80660CF0: {
            s32 chan = (s32)ctx->gpr[3];
            u32 type_ptr = ctx->gpr[4];
            if (chan == 0) {
                if (type_ptr != 0) {
                    mem_write32(ctx, type_ptr, 2); // WPAD_DEV_CLASSIC
                }
                ctx->gpr[3] = 0; // WPAD_ERR_NONE
            } else {
                ctx->gpr[3] = (u32)-1; // WPAD_ERR_NO_CONTROLLER
            }
            ctx->pc = ctx->lr;
            return 1;
        }

        // WPADRead(s32 chan, void* buf)
        case 0x806616F0: {
            s32 chan = (s32)ctx->gpr[3];
            u32 buf_ptr = ctx->gpr[4];
            if (chan == 0 && buf_ptr != 0) {
                mem_write16(ctx, buf_ptr + 0x00, (u16)s_ctrl_state.core_hold);
                mem_write8(ctx,  buf_ptr + 0x29, 0); // err = 0
                mem_write16(ctx, buf_ptr + 0x2a, (u16)s_ctrl_state.cl_hold);
                mem_write8(ctx,  buf_ptr + 0x40, 0); // format = 0
                ctx->gpr[3] = 0; // WPAD_ERR_NONE
            } else {
                ctx->gpr[3] = (u32)-1;
            }
            ctx->pc = ctx->lr;
            return 1;
        }

        // KPAD configuration setters (PosParam, AccParam, StickClamp, ButtonFilter, Reset, Enable)
        case 0x80660EA0:
        case 0x80660B90:
        case 0x80660C50:
        case 0x80660C90:
        case 0x80661300:
        case 0x806631A0: {
            ctx->gpr[3] = 0;
            ctx->pc = ctx->lr;
            return 1;
        }


        // ARCInitHandle(void* arc_data, ARCHandle* handle)
        case 0x80625BF0: {
            u32 arc_addr = ctx->gpr[3];
            u32 handle_addr = ctx->gpr[4];
            u8* arc = (u8*)resolve_guest_pointer(ctx, arc_addr);
            u32* handle = (u32*)resolve_guest_pointer(ctx, handle_addr);
            printf("[TLS ARCInitHandle] arc=0x%08X handle=0x%08X\n", arc_addr, handle_addr);
            fflush(stdout);
            if (handle) {
                static const u8 s_empty_u8[48] = {
                    0x55, 0xAA, 0x38, 0x2D, // magic
                    0x00, 0x00, 0x00, 0x20, // nodes offset
                    0x00, 0x00, 0x00, 0x20, // header size
                    0x00, 0x00, 0x00, 0x40, // data offset
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    // Root node at 0x20
                    0x01, 0x00, 0x00, 0x00, // type=0x0100, name=0
                    0x00, 0x00, 0x00, 0x00, // data offset = 0
                    0x00, 0x00, 0x00, 0x01, // size = 1 node
                    0x00, 0x00, 0x00, 0x00  // string table (empty)
                };
                if (!arc || arc[0] != 0x55 || arc[1] != 0xAA || arc[2] != 0x38 || arc[3] != 0x2D) {
                    if (arc) {
                        memcpy(arc, s_empty_u8, sizeof(s_empty_u8));
                    }
                }
                u32 nodes_off = arc ? ((u32)arc[4]<<24 | (u32)arc[5]<<16 | (u32)arc[6]<<8 | (u32)arc[7]) : 0x20;
                u32 files_off = arc ? ((u32)arc[12]<<24 | (u32)arc[13]<<16 | (u32)arc[14]<<8 | (u32)arc[15]) : 0x40;
                u32 header_sz = arc ? ((u32)arc[8]<<24 | (u32)arc[9]<<16 | (u32)arc[10]<<8 | (u32)arc[11]) : 0x20;
                u8* nodes = arc ? (arc + nodes_off) : NULL;
                u32 count = nodes ? ((u32)nodes[8]<<24 | (u32)nodes[9]<<16 | (u32)nodes[10]<<8 | (u32)nodes[11]) : 1;

                handle[0] = arc_addr;
                handle[1] = arc_addr + nodes_off;
                handle[2] = arc_addr + files_off;
                handle[3] = count;
                handle[4] = arc_addr + nodes_off + count * 12;
                handle[5] = header_sz;
                handle[6] = 0;
            }
            ctx->gpr[3] = 1;
            ctx->pc = ctx->lr;
            return 1;
        }

        // HBMInit / HomeButtonMenuInit: no-op stub on PC
        case 0x805C3C70: {
            printf("[TLS HBMInit] Bypassing Home Button Menu initialization on PC\n");
            fflush(stdout);
            ctx->gpr[3] = 0;
            ctx->pc = ctx->lr;
            return 1;
        }

        // DSPInit / DSPReset hardware mailbox handshake: no-op on PC
        case 0x80610DA0: {
            printf("[TLS DSPReset] Completed simulated DSP hardware handshake\n");
            fflush(stdout);
            ctx->pc = ctx->lr;
            return 1;
        }

        // Table loader 10 (skill param table)
        case 0x80210ACC: {
            printf("[TLS Table] fn_80210ACC (skill_param_text) entered\n");
            fflush(stdout);
            return 0;
        }


        // Controller update called from main game loop (0x80479C34)
        case 0x800A5554: {
            static int s_pad_updates = 0;
            if (s_pad_updates++ % 60 == 0) {
                printf("\n=============================================================\n");
                printf("[TLS Engine] Active Main Game Loop: update #%d\n", s_pad_updates);
                printf("=============================================================\n\n");
            }
            return 0;
        }

        // fn_800A6BD4 / fn_800A6BDC: Animation curve / spline evaluator
        case 0x800A6BD4:
        case 0x800A6BDC: {
            /* SKIPPING THE GUEST'S SCRIPT EXECUTOR WAS THE ROOT CAUSE OF THE CHAPTER-1 STALL.
             * This override walked the bytecode with a heuristic opcode table and, when it
             * disliked a stream, returned to the caller WITHOUT running the guest evaluator
             * at all - so the script that was supposed to run simply never did.
             *
             * Measured (5c.34): with the skip enabled the sequence stayed on 'Title' forever,
             * the task list never grew past 3 and the intro never advanced. With the guest's
             * own evaluator running, the sequence progresses Boot -> Titl -> GAME, the Game
             * sequence submits ~231000 vertices per frame, and frame 3500 shows Chapter-1
             * gameplay (the cave pool, a character, and the "NEW TUTORIAL." prompt). The
             * "black title" that once justified the skip is simply the game having already
             * moved past the title by frame 1448 - a transition, not a failure.
             *
             * So the guest's evaluator now runs BY DEFAULT. The fabricated skip is opt-in via
             * TLS_SCRIPT_FILTER=1 for comparison only; TLS_NO_SCRIPT_FILTER is still honoured
             * as a no-op. Never make the skip the default again. */
            static int s_skip = -1;
            if (s_skip < 0) {
                s_skip = getenv("TLS_SCRIPT_FILTER") ? 1 : 0;
                if (getenv("TLS_NO_SCRIPT_FILTER")) s_skip = 0;   /* honoured, now a no-op */
            }
            if (!s_skip) return 0;   /* run the guest's own evaluator */
            if (address == 0x800A6BD4) {
                u32 ea = ctx->gpr[13] + (u32)(s32)(-26432);
                union { float f; u32 u; } conv;
                conv.f = (float)ctx->fpr[1];
                mem_write32(ctx, ea, conv.u);
            }
            u32 stream = ctx->gpr[3];
            if (stream < 0x80000000 || stream >= 0x94000000) {
                ctx->pc = ctx->lr;
                return 1;
            }
            // Robust stream validator: must terminate with 0xFF within 128 bytes with all valid opcodes
            u32 cur = stream;
            bool valid = false;
            for (int i = 0; i < 128; i++) {
                if (cur < 0x80000000 || cur >= 0x94000000) break;
                u8 op = mem_read8(ctx, cur);
                if (op == 0xFF) { valid = true; break; }
                if (op > 16) break; // Invalid opcode (> 16 and != 0xFF)
                if (op == 0 || op == 1 || (op >= 3 && op <= 11)) {
                    cur += 5;
                } else {
                    cur += 1;
                }
            }
            if (!valid) {
                ctx->pc = ctx->lr;
                return 1;
            }
            return 0; // Valid pointer & valid terminating bytecode: run recompiled evaluator!
        }

        // 0x80239D58: Item / Asset table lookup
        case 0x80239D58: {
            u32 container = ctx->gpr[3];
            if (container < 0x80000000 || container >= 0x94000000) {
                ctx->gpr[3] = 0; // Not found
                ctx->pc = ctx->lr;
                return 1;
            }
            u32 count = mem_read32(ctx, container + 216);
            u32 array = mem_read32(ctx, container + 224);
            if (count > 20000 || (count > 0 && (array < 0x80000000 || array >= 0x94000000))) {
                printf("[TLS 80239D58] Clamped invalid lookup: container=0x%08X count=%u arr=0x%08X (lr=0x%08X)\n",
                       container, count, array, ctx->lr);
                fflush(stdout);
                ctx->gpr[3] = 0;
                ctx->pc = ctx->lr;
                return 1;
            }
            return 0; // Run original code
        }

        // 0x80360A2C: Fade Coordinator
        case 0x80360A2C: {
            /* FAITHFUL BY DEFAULT since 5c.32. This used to return 0 ("fade complete")
             * unconditionally and skip the guest's fade coordinator, with the comment
             * admitting it existed "so GameTask::Init advances to State 2". It is exactly
             * the invented answer the recomp-debugging skill's Rule 1 forbids, and it was
             * measurably wrong: it pins a white fade across the Chapter-1 cinematics.
             *
             * Measured (5c.32, against reference run2/framedump_2000 = mean 25.1):
             *   fabricated path  -> Chapter-1 card frame f=2251 mean 183.9 (a white wash)
             *   guest's own path -> f=2251 mean  54.7 (a legible underground pool)
             * and the title invariant at frame 1448 is unchanged either way:
             *   default (fabricated)  mean=(102,188,205) p50=203
             *   guest's own           mean=(102,188,205) p50=202
             * so a previous note that "bypassing the overrides regresses the title
             * (p50 203 -> 174)" was mis-attributed: the regression comes from the SCRIPT
             * FILTER override, not this one. Measured in isolation:
             *   TLS_NO_SCRIPT_FILTER=1 alone -> mean=(2,2,2) p50=0 (title never renders)
             *   TLS_NO_FAKE_FADE=1 alone     -> mean=(102,188,205) p50=202 (intact)
             * The fabricated result is therefore opt-in via TLS_FAKE_FADE=1 for comparison
             * only; never make it the default again. */
            static int s_fake = -1;
            if (s_fake < 0) {
                s_fake = getenv("TLS_FAKE_FADE") ? 1 : 0;
                if (getenv("TLS_NO_FAKE_FADE")) s_fake = 0;   /* honoured, now a no-op */
            }
            if (!s_fake) {
                /* Watched because of 5c.32c: with the guest's own coordinator the A press
                 * reaches KPAD (hold=0x0800 trig=0x0800, bit 11 = A) but NOTHING consumes it
                 * and fn_800A555C is never called, while with the fabricated fade the same
                 * press advanced phase 0 -> 13 within two frames. Hypothesis: the real
                 * coordinator reports "still fading" indefinitely, and the game suppresses
                 * input while a fade is active. Rate-limited so this cannot throttle the
                 * run - only on change of any watched field. */
                extern int g_runner_current_frame;
                static u32 s_prev = 0xFFFFFFFFu;
                u32 o3   = ctx->gpr[3];
                u32 v408 = (o3 >= 0x80000000u && o3 < 0x94000000u) ? mem_read32(ctx, o3 + 408) : 0xFFFFFFFFu;
                u32 sm   = ctx->gpr[13] ? mem_read32(ctx, ctx->gpr[13] - 26672) : 0;
                u32 v1028 = (sm >= 0x80000000u && sm < 0x94000000u) ? mem_read32(ctx, sm + 1028) : 0xFFFFFFFFu;
                u32 v984  = (sm >= 0x80000000u && sm < 0x94000000u) ? mem_read32(ctx, sm + 984) : 0xFFFFFFFFu;
                u32 key = (v408 & 0xFFu) | ((v1028 & 0xFFu) << 8) | ((v984 & 0xFFu) << 16);
                static int s_n = 0;
                if (key != s_prev) {
                    s_prev = key;
                    if (s_n++ < 40) {
                        printf("[TLS FADE] f=%d obj=0x%08X 408=%u sm=0x%08X 1028=%u 984=%u lr=0x%08X\n",
                               g_runner_current_frame, o3, v408, sm, v1028, v984, ctx->lr);
                        fflush(stdout);
                    }
                }
                return 0;
            }
            static int s_fade_log_count = 0;
            u32 r3_obj = ctx->gpr[3];
            u32 val_408 = (r3_obj >= 0x80000000 && r3_obj < 0x94000000) ? mem_read32(ctx, r3_obj + 408) : 0xFFFFFFFF;
            u32 screen_mgr = ctx->gpr[13] ? mem_read32(ctx, ctx->gpr[13] - 26672) : 0;
            u32 val_1028 = (screen_mgr >= 0x80000000 && screen_mgr < 0x94000000) ? mem_read32(ctx, screen_mgr + 1028) : 0xFFFFFFFF;
            u32 val_984 = (screen_mgr >= 0x80000000 && screen_mgr < 0x94000000) ? mem_read32(ctx, screen_mgr + 984) : 0xFFFFFFFF;
            if (s_fade_log_count++ < 20 || (s_fade_log_count % 60 == 0)) {
                printf("[TLS 80360A2C #%d] r3=0x%08X 408=%u, screen_mgr=0x%08X (1028=%u, 984=%u), lr=0x%08X -> returning 0 (FADE COMPLETE)\n",
                       s_fade_log_count, r3_obj, val_408, screen_mgr, val_1028, val_984, ctx->lr);
                fflush(stdout);
            }
            ctx->gpr[3] = 0; // Signal fade completed so GameTask::Init advances to State 2
            ctx->pc = ctx->lr;
            return 1;
        }

        // fn_800A6E8C: UI/Script stream relocator & symbol fixup
        case 0x800A6E8C: {
            u32 desc = ctx->gpr[3];
            u32 r4_arg = ctx->gpr[4];
            if (!desc) {
                ctx->pc = ctx->lr;
                return 1;
            }
            u32 len = mem_read32(ctx, desc);
            u32 ptr = mem_read32(ctx, desc + 4);
            if (!len || !ptr) {
                ctx->pc = ctx->lr;
                return 1;
            }
            static int s_6e8c_calls = 0;
            if (tls_draw_trace_enabled() && (++s_6e8c_calls <= 10 || s_6e8c_calls % 50 == 0)) {
                printf("[TLS 800A6E8C] Relocating script stream #%d: desc=0x%08X ptr=0x%08X len=%u (lr=0x%08X)\n",
                       s_6e8c_calls, desc, ptr, len, ctx->lr);
                fflush(stdout);
            }
            u32 cur = ptr;
            u32 end = ptr + len;
            u32 r31_val = 0x8087EF80;
            while (cur < end) {
                u8 b = mem_read8(ctx, cur);
                if (b == 0xFF) {
                    cur += 1;
                } else if (b == 0) {
                    cur += 5;
                } else if (b == 1) {
                    u32 r29 = cur + 1;
                    u32 v = mem_read32(ctx, r29);
                    if (v != 0) {
                        u32 v_hi = (v + 0x00010000) >> 16;
                        if (v_hi == 0xFFFF || v == 0xFFFFFFFF) {
                            mem_write32(ctx, r29, r31_val);
                        } else {
                            u32 v_idx = v - 1;
                            u32 r28_base = r4_arg ? mem_read32(ctx, r4_arg) : 0;
                            if (r28_base) {
                                u32 target = mem_read32(ctx, r28_base + (v_idx * 4));
                                mem_write32(ctx, r29, target);
                            }
                        }
                    }
                    cur += 5;
                } else if ((b >= 2 && b <= 9) || b == 0x10) {
                    cur += 1;
                } else {
                    // Unknown token or padding byte: advance 1 byte to prevent infinite loop
                    cur += 1;
                }
            }
            ctx->pc = ctx->lr;
            return 1;
        }

        // Task / Scene node registration (fn_800D1D94)
        case 0x800D1D94: {
            static u32 count_1d94 = 0;
            u32 node = ctx->gpr[3];
            u32 parent = ctx->gpr[4];
            if (++count_1d94 <= 100 || (count_1d94 % 100 == 0) || parent == 0x818204E0) {
                printf("[TLS NodeReg] #%u node=0x%08X parent=0x%08X (lr=0x%08X)\n", count_1d94, node, parent, ctx->lr);
                if (parent) {
                    u32 c = mem_read32(ctx, parent + 24); // first child
                    printf("       parent=0x%08X child=0x%08X\n", parent, c);
                    int depth = 0;
                    while (c && depth < 20) {
                        u32 next = mem_read32(ctx, c + 28); // next sibling
                        printf("         [%d] child=0x%08X next=0x%08X\n", depth++, c, next);
                        if (next == c || next == node) {
                            printf("         CYCLE DETECTED: child=0x%08X next=0x%08X!\n", c, next);
                            break;
                        }
                        c = next;
                    }
                }
                fflush(stdout);
            }
            return 0; // continue to original code
        }

        // Loop inside fn_800D1D94 (finding end of child list)
        case 0x800D1DF0: {
            u32 slot = ctx->gpr[3];
            u32 child = mem_read32(ctx, slot);
            if (!resolve_guest_pointer(ctx, child) || (child & 3) != 0) {
                // Not a valid heap node pointer -> terminate traversal at slot!
                ctx->gpr[0] = 0;
                ctx->pc = 0x800D1E00;
                return 1;
            }
            u32 next = mem_read32(ctx, child + 28);
            if (next == child || (next != 0 && (!resolve_guest_pointer(ctx, next) || (next & 3) != 0))) {
                // Self-loop or invalid next pointer -> terminate traversal at child!
                ctx->gpr[0] = 0;
                ctx->gpr[3] = child + 28;
                ctx->pc = 0x800D1E00;
                return 1;
            }
            return 0; // normal valid traversal
        }

        /* PadManager update (0x800DDD18): the only code in the DOL that stores into
         * the per-channel action bitmask the whole input API queries
         * (`*(0x8087EBF8) + 0x3C28 + chan*4`). When menus ignore real button presses,
         * the first thing to establish is whether this runs at all and with which
         * object, so TLS_PADUPDATE_PROBE=1 names the call. */
        case 0x800DDD18: {
            static int s_pu_probe = -1;
            static int s_pu_n = 0;
            if (s_pu_probe < 0) s_pu_probe = getenv("TLS_PADUPDATE_PROBE") ? 1 : 0;
            if (s_pu_probe && (++s_pu_n <= 6 || s_pu_n % 120 == 0)) {
                extern int g_runner_current_frame;
                u32 pm = mem_read32(ctx, 0x8087EBF8);
                printf("[TLS PadUpdate] #%d frame=%d r3=0x%08X r4=0x%08X pm=0x%08X "
                       "mask0=0x%08X hold=0x%04X trig=0x%04X (lr=0x%08X)\n",
                       s_pu_n, g_runner_current_frame, ctx->gpr[3], ctx->gpr[4], pm,
                       pm ? mem_read32(ctx, pm + 15400) : 0,
                       s_ctrl_state.core_hold, s_ctrl_state.core_trig, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        /* memset (0x80006648). The pad update clears the action tables with three
         * 16-byte memsets at PadManager+0x3C28/0x3C38/0x3C48, so the first memset
         * targets the table the whole input API queries. Printing those names the
         * manager the update actually uses; if it differs from *(0x8087EBF8), input
         * can never be seen by the menus. TLS_MEMSET_PROBE=1. */
        case 0x80006648: {
            static int s_ms_probe = -1;
            static int s_ms_n = 0;
            if (s_ms_probe < 0) s_ms_probe = getenv("TLS_MEMSET_PROBE") ? 1 : 0;
            if (s_ms_probe && ctx->gpr[4] == 0 && ctx->gpr[5] == 16 && s_ms_n < 24 && ctx->lr == 0x800DDDD0u) {
                extern int g_runner_current_frame;
                s_ms_n++;
                printf("[TLS MemsetProbe] frame=%d dst=0x%08X (global=r13-26280) mask_before=0x%08X hold=0x%04X\n",
                       g_runner_current_frame, ctx->gpr[3], ctx->gpr[13] - 26280u,
                       mem_read32(ctx, ctx->gpr[3]), s_ctrl_state.core_hold);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // Game pad action trigger check (0x800A555C)
        case 0x800A555C: {            u32 action = ctx->gpr[5];
            static int s_a555c_calls = 0;
            /* which manager the caller passes and what its action table holds: two
             * PadManager instances would make "input arrives but nothing reacts" */
            static int s_a555c_probe = -1;
            if (s_a555c_probe < 0) s_a555c_probe = getenv("TLS_ACTION_PROBE") ? 1 : 0;
            if (tls_draw_trace_enabled() && (++s_a555c_calls <= 10 || s_a555c_calls % 120 == 0)) {
                printf("[TLS 0x800A555C] action=%u mgr=0x%08X chan=%u mask=0x%08X\n",
                       action, ctx->gpr[3], ctx->gpr[4],
                       (ctx->gpr[3] && resolve_guest_pointer(ctx, ctx->gpr[3] + 15400))
                           ? mem_read32(ctx, ctx->gpr[3] + 15400) : 0);
                fflush(stdout);
            }
            if (s_a555c_probe) {
                extern int g_runner_current_frame;
                /* TLS_ACTION_TRACE="395-405" prints every call inside that frame window. */
                static int s_trace_lo = -2, s_trace_hi = -1;
                if (s_trace_lo == -2) {
                    const char* w = getenv("TLS_ACTION_TRACE");
                    if (w) sscanf(w, "%d-%d", &s_trace_lo, &s_trace_hi);
                    else s_trace_lo = -1;
                }
                if (s_trace_lo >= 0 && g_runner_current_frame >= s_trace_lo && g_runner_current_frame <= s_trace_hi) {
                    u32 pm = ctx->gpr[13] - 26280u;
                    u32 mg = resolve_guest_pointer(ctx, pm) ? mem_read32(ctx, pm) : 0;
                    u32 mask = mg ? mem_read32(ctx, mg + 15400 + (ctx->gpr[4] & 3) * 4) : 0;
                    u32 real_action = 0;
                    u32 map = 0x807328A8u;
                    if (resolve_guest_pointer(ctx, map + (action & 31) * 4)) {
                        real_action = mem_read32(ctx, map + (action & 31) * 4);
                    }
                    printf("[TLS ActionTrace] frame=%d action=%u real=%u chan=%u mask=0x%08X bit=%d\n",
                           g_runner_current_frame, action, real_action, ctx->gpr[4], mask,
                           (mask >> (real_action & 31)) & 1);
                    fflush(stdout);
                }
                u32 mgr = ctx->gpr[3];
                u32 m0 = (mgr && resolve_guest_pointer(ctx, mgr + 15400)) ? mem_read32(ctx, mgr + 15400) : 0;
                static int s_last_f = -1;
                if (m0 != 0 && g_runner_current_frame != s_last_f) {
                    s_last_f = g_runner_current_frame;
                    printf("[TLS ActionProbe] frame=%d action=%u mgr=0x%08X mask0=0x%08X bit=%d hold=0x%04X\n",
                           g_runner_current_frame, action, mgr, m0, (m0 >> (action & 31)) & 1,
                           s_ctrl_state.core_hold);
                    fflush(stdout);
                }
            }
            // Filter Home button (action 17 / 0x11)
            if (action == 17 || action == 0x11) {
                ctx->gpr[3] = 0;
                ctx->pc = ctx->lr;
                return 1;
            }
            /* The `sim_press` fabrication that lived here (action 4 returned "pressed"
             * on call counts 10/50/130/190 while the runner was headless) is gone: it
             * answered the question instead of supplying the input, so the engine's
             * action evaluator never ran and the title could not hand the sequence
             * over. Input now comes only from the host state that TLS_INPUT_SCRIPT and
             * the keyboard feed, and the guest evaluates it itself. */
            return 0; // Run original code naturally via 0x800DEEDC (handles Dpad, sticks, all buttons)
        }

        // Game pad button trigger query by action (0x800DEEDC)
        case 0x800DEEDC: {
            /* This used to synthesize "pressed" for actions 11/3 (push-any-button and
             * confirm) as soon as any trigger bit was set, which skipped the evaluator's
             * own latch/edge bookkeeping the menus depend on. Supplying the input state
             * is enough; the guest decides. */
            /* The evaluator itself is trivial (`1 << action` tested against a per-channel
             * action bitmask at PadManager+0x3C28). When the menus ignore real input the
             * question is always whether that bitmask carries the press, so read it back:
             * TLS_PAD_PROBE=1 prints it whenever it changes, with the host state beside it. */
            static int s_pad_probe = -1;
            if (s_pad_probe < 0) s_pad_probe = getenv("TLS_PAD_PROBE") ? 1 : 0;
            if (s_pad_probe) {
                extern int g_runner_current_frame;
                /* The action API loads its manager with `lwz r3, -26280(r13)`; use the
                 * guest's own r13 instead of assuming the SDA base, so the probe cannot read
                 * a different word than the code does. */
                u32 pad_global = ctx->gpr[13] - 26280u;
                u32 pad_mgr = resolve_guest_pointer(ctx, pad_global) ? mem_read32(ctx, pad_global) : 0;
                u32 chan = ctx->gpr[4];
                u32 action = ctx->gpr[5];
                u32 mask = (pad_mgr && chan < 4 && resolve_guest_pointer(ctx, pad_mgr + 15400 + chan * 4))
                               ? mem_read32(ctx, pad_mgr + 15400 + chan * 4) : 0;
                static int s_last_frame = -1;
                static u32 s_last_mask = 0xDEADBEEF;
                /* One line per frame (first query of that frame) plus any mask change:
                 * per-change-only logging hides presses when the queried action ids
                 * repeat, which is exactly when "did my press reach the pad" matters. */
                if (g_runner_current_frame != s_last_frame || mask != s_last_mask) {
                    s_last_frame = g_runner_current_frame;
                    s_last_mask = mask;
                    printf("[TLS PadProbe] frame=%d pad=0x%08X chan=%u action=%u mask=0x%08X bit=%d "
                           "hold=0x%04X trig=0x%04X\n",
                           g_runner_current_frame, pad_mgr, chan, action, mask,
                           (mask >> (action & 31)) & 1, s_ctrl_state.core_hold, s_ctrl_state.core_trig);
                    fflush(stdout);
                }
            }
            return 0; // Run original code
        }

        // Controller trigger check called by StrapTask, TitleTask, menus (0x800A5920, 0x800A59F0, 0x800A5AA4)
        case 0x800A5920:
        case 0x800A59F0:
        case 0x800A5AA4: {
            // Run original PPC code naturally using PadManager and KPADRead!
            return 0;
        }

        // atn::LoadScene task update (0x80477D60)
        case 0x80477D60: {
            static int s_loadscene_calls = 0;
            if (tls_draw_trace_enabled() && (++s_loadscene_calls <= 20 || s_loadscene_calls % 60 == 0)) {
                printf("[TLS LoadScene] #%d task=0x%08X scene=0x%08X (lr=0x%08X)\n",
                       s_loadscene_calls, ctx->gpr[3], ctx->gpr[4], ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // SequenceManager::Update (0x800C3720)
        case 0x800C3720: {
            { extern int g_runner_current_frame; tls_tap(4, "SequenceManager::Update", g_runner_current_frame); }
            /* Which loop drives the sequence update? ctx->lr at entry is the
             * caller's continuation, so logging distinct callers names the loop
             * whose exit condition ends the whole game. */
            {
                static u32 s_callers[4];
                static int s_caller_n = 0;
                int known = 0;
                for (int i = 0; i < s_caller_n; i++) if (s_callers[i] == ctx->lr) known = 1;
                if (!known) {
                    if (s_caller_n < 4) s_callers[s_caller_n++] = ctx->lr;
                    printf("[TLS SequenceManager] caller lr=0x%08X sp=0x%08X\n", ctx->lr, ctx->gpr[1]);
                    fflush(stdout);
                }
            }
            static int s_seq_updates = 0;
            static u32 s_last_active = 0;
            u32 mgr = ctx->gpr[3];
            u32 active_task = mgr ? mem_read32(ctx, mgr + 72) : 0;
            u32 next_seq = mgr ? mem_read32(ctx, mgr + 80) : 0;
            u32 seq_84 = mgr ? mem_read32(ctx, mgr + 84) : 0;
            s_seq_updates++;

            static bool s_printed_units = false;
            if (!s_printed_units && mgr) {
                u32 arr_ptr = mem_read32(ctx, mgr + 0x4C + 4);
                u32 count = mem_read32(ctx, mgr + 0x4C + 8);
                printf("[TLS SequenceManager] Factory count: %u, arr_ptr=0x%08X\n", count, arr_ptr);
                for (u32 i = 0; i < count; i++) {
                    u32 unit = mem_read32(ctx, arr_ptr + i * 4);
                    u32 factory = unit ? mem_read32(ctx, unit + 4) : 0;
                    const char* uname = unit ? (const char*)resolve_guest_pointer(ctx, unit + 8) : "<null>";
                    printf("   [%u] unit=0x%08X factory=0x%08X name='%s'\n", i, unit, factory, uname ? uname : "<null>");
                }
                fflush(stdout);
                s_printed_units = true;
            }

            extern bool g_auto_start_game;
            static bool s_advanced_to_game = false;
            // Advance directly into "Game" (Sequence ID = 2: Chapter 1 Gurgan Cave) once boot preload completes (update >= 80):
            if (g_auto_start_game && !s_advanced_to_game && s_seq_updates >= 80 && mgr) {
                printf("\n=============================================================\n");
                printf("[TLS SequenceManager] Auto-Advancing to 'Game' (Sequence ID = 2: Chapter 1 Gurgan Cave)!\n");
                printf("=============================================================\n\n");
                fflush(stdout);
                mem_write32(ctx, mgr + 80, 2); // 2 = Game sequence!
                mem_write32(ctx, mgr + 72, 0); // Clear active task to trigger spawn of next sequence!
                s_advanced_to_game = true;
            }

            if (s_seq_updates <= 10 || s_seq_updates % 30 == 0 || next_seq != 0 || active_task != s_last_active) {
                u32 vt = active_task ? mem_read32(ctx, active_task) : 0;
                u32 name_ptr = active_task ? mem_read32(ctx, active_task + 4) : 0;
                const char* tname = name_ptr ? (const char*)resolve_guest_pointer(ctx, name_ptr) : "<none>";
                printf("[TLS SequenceManager] Update #%d mgr=0x%08X active=0x%08X ('%s' vt=0x%08X) next=0x%08X (+84=0x%08X)\n",
                       s_seq_updates, mgr, active_task, tname ? tname : "<null>", vt, next_seq, seq_84);
                if (vt) {
                    printf("     active vt: [0]=0x%08X [1]=0x%08X [2]=0x%08X [3]=0x%08X [4]=0x%08X [5]=0x%08X [6]=0x%08X [7]=0x%08X\n",
                           mem_read32(ctx, vt), mem_read32(ctx, vt + 4), mem_read32(ctx, vt + 8), mem_read32(ctx, vt + 12),
                           mem_read32(ctx, vt + 16), mem_read32(ctx, vt + 20), mem_read32(ctx, vt + 24), mem_read32(ctx, vt + 28));
                }
                fflush(stdout);
                s_last_active = active_task;
            }
            return 0; // Run original code
        }

        // fn_801FFA04 (Anime setup)
        case 0x801FFA04: {
            u32 r3 = ctx->gpr[3], r4 = ctx->gpr[4], r5 = ctx->gpr[5], r6 = ctx->gpr[6], r7 = ctx->gpr[7];
            static int s_ffa04_calls = 0;
            printf("[TLS 801FFA04] #%d r3=0x%08X r4=0x%08X r5=0x%08X r6=0x%08X r7=%u (lr=0x%08X)\n",
                   ++s_ffa04_calls, r3, r4, r5, r6, r7, ctx->lr);
            fflush(stdout);
            return 0; // Run original code
        }

        // CreateGameTask (0x80365708)
        case 0x80365708: {
            printf("[TLS CreateGameTask] Called! factory=0x%08X mgr=0x%08X (lr=0x%08X)\n",
                   ctx->gpr[3], ctx->gpr[4], ctx->lr);

            fflush(stdout);
            return 0; // Run original code
        }

        // GameTask::IsReady (0x80366454)
        case 0x80366454: {
            { extern int g_runner_current_frame; tls_tap(0, "GameTask::IsReady", g_runner_current_frame); }
            static int s_game_ready_calls = 0;
            s_game_ready_calls++;
            u32 task = ctx->gpr[3];
            printf("[TLS GameTask] IsReady #%d task=0x%08X (lr=0x%08X)\n", s_game_ready_calls, task, ctx->lr);
            fflush(stdout);
            return 0; // Run original code
        }

        // OSLockMutex (0x805F3130)
        // OSTryLockMutex (0x805F3350)
        case 0x805F3130:
        case 0x805F3350: {
            u32 mutex = ctx->gpr[3];
            if (mutex) {
                u32 cur_thread = mem_read32(ctx, 0x800000E4);
                u32 owner = mem_read32(ctx, mutex + 8);
                u32 count = mem_read32(ctx, mutex + 12);
                if (count == 0 && owner != 0) {
                    printf("[TLS OSMutex] Resetting stale owner 0x%08X on unlocked mutex 0x%08X (count=0, lr=0x%08X)\n",
                           owner, mutex, ctx->lr);
                    fflush(stdout);
                    mem_write32(ctx, mutex + 8, 0);
                } else if (owner != 0 && owner != cur_thread) {
                    if (owner < 0x807C0000 || owner >= 0x82000000) {
                        printf("[TLS OSMutex] Resetting invalid owner 0x%08X on mutex 0x%08X (count=%u, lr=0x%08X)\n",
                               owner, mutex, count, ctx->lr);
                        fflush(stdout);
                        mem_write32(ctx, mutex + 8, 0);
                        mem_write32(ctx, mutex + 12, 0);
                    } else {
                        printf("[TLS OSMutex] CONTENTION on mutex 0x%08X! owner=0x%08X (cur=0x%08X, count=%u, lr=0x%08X)\n",
                               mutex, owner, cur_thread, count, ctx->lr);
                        fflush(stdout);
                    }
                }
            }
            return 0; // Run original code
        }

        // ViewTask::Init (0x800F26D4)
        case 0x800F26D4: {
            u32 obj = ctx->gpr[3];
            static int s_vt_calls = 0;
            if (tls_draw_trace_enabled() && (++s_vt_calls <= 10 || s_vt_calls % 60 == 0)) {
                printf("[TLS ViewTask] Init #%d obj=0x%08X (lr=0x%08X)\n", s_vt_calls, obj, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // ViewTask::CheckResources (0x800F3490)
        case 0x800F3490: {
            static int s_vtr_calls = 0;
            if (tls_draw_trace_enabled() && (++s_vtr_calls <= 10 || s_vtr_calls % 60 == 0)) {
                u32 obj = ctx->gpr[3];
                printf("[TLS ViewTask] CheckResources (800F3490) #%d obj=0x%08X (lr=0x%08X)\n",
                       s_vtr_calls, obj, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // ViewTask::CheckPending (0x800F3B4C)
        case 0x800F3B4C: {
            static int s_vtp_calls = 0;
            if (tls_draw_trace_enabled() && (++s_vtp_calls <= 10 || s_vtp_calls % 60 == 0)) {
                u32 obj = ctx->gpr[3];
                printf("[TLS ViewTask] CheckPending (800F3B4C) #%d obj=0x%08X (lr=0x%08X)\n",
                       s_vtp_calls, obj, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // GameTask::Init (0x80366E54)
        case 0x80366E54: {
            { extern int g_runner_current_frame; tls_tap(1, "GameTask::Init", g_runner_current_frame); }
            u32 task = ctx->gpr[3];
            u32 state = task ? mem_read32(ctx, task + 0x10DC) : 0;
            static int s_gt_init_calls = 0;
            static u32 s_last_gt_state = 0xFFFFFFFF;
            if (++s_gt_init_calls <= 20 || s_gt_init_calls % 60 == 0 || state != s_last_gt_state) {
                printf("[TLS GameTask] Init #%d ENTER task=0x%08X state=%u (last=%u, lr=0x%08X)\n",
                       s_gt_init_calls, task, state, s_last_gt_state, ctx->lr);
                s_last_gt_state = state;
                if (task) {
                    u32 child = mem_read32(ctx, task + 0x18);
                    int c_idx = 0;
                    while (child && c_idx < 10) {
                        u32 vt = mem_read32(ctx, child);
                        u32 flags = mem_read32(ctx, child + 0x38);
                        printf("     child[%d]=0x%08X vt=0x%08X flags=0x%08X (init=%d)\n",
                               c_idx++, child, vt, flags, (flags & 2) != 0);
                        child = mem_read32(ctx, child + 0x1C);
                    }
                    u32 f4f0 = mem_read32(ctx, 0x8087F4F0);
                    u32 f470 = mem_read32(ctx, 0x8087F470);
                    /* The state-0 gate in GameTask::Init is:
                     *   0x80366EAC  bl 0x800D3FA4(task)      -> must be non-zero
                     *   0x80366EBC  bl 0x8044386C(*(r13-25040))-> must return 0
                     *   0x80366ED0  if (*(r13-25168) != 0) return
                     * r13 is 0x808852A0, so the two globals are at 0x8087EED0 and
                     * 0x8087E1F0. Print them so the failing gate is visible instead
                     * of inferred; f4f0/f470 are unrelated globals kept for history. */
                    u32 g2p = mem_read32(ctx, 0x8087EED0);
                    u32 g2v = (g2p && resolve_guest_pointer(ctx, g2p)) ? mem_read32(ctx, g2p) : 0;
                    u32 g3 = mem_read32(ctx, 0x8087E1F0);
                    printf("     State 0 gates: child=0x%08X g2arg=0x%08X g2arg[0]=0x%08X g3(r13-25168)=0x%08X | f4f0=0x%08X f470=0x%08X\n",
                           task ? mem_read32(ctx, task + 24) : 0,
                           g2p, g2v, g3, f4f0, f470);
                    if (state == 2) {
                        u32 f8a0 = mem_read32(ctx, 0x8087F8A0);
                        u32 t48 = f8a0 ? mem_read32(ctx, f8a0 + 0x48) : 0;
                        if (t48) {
                            u32 cur_f = mem_read32(ctx, t48 + 0x38);
                            if ((cur_f & 2) == 0) {
                                mem_write32(ctx, t48 + 0x38, cur_f | 2);
                            }
                        }
                        u32 f38 = t48 ? mem_read32(ctx, t48 + 0x38) : 0;
                        u32 f890 = mem_read32(ctx, 0x8087F890);
                        printf("     State 2 check: f8a0=0x%08X t48=0x%08X f38=0x%08X(init=%d) f890=0x%08X\n",
                               f8a0, t48, f38, (f38 & 2) != 0, f890);
                        if (f890) {
                            for (int i = 0; i < 6; i++) {
                                u32 ct = mem_read32(ctx, f890 + 0x5C + i * 4);
                                u32 cf = ct ? mem_read32(ctx, ct + 0x38) : 0;
                                printf("       chara[%d]=0x%08X flags=0x%08X (init=%d)\n",
                                       i, ct, cf, (cf & 2) != 0);
                            }
                        }
                    }
                }
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // fn_800D2494 (Task scheduler top-level Init)
        // fn_800D2494 (Task scheduler top-level Init)
        case 0x800D2494: {
            return 0; // Run original code
        }

        // fn_800D2868 (Task scheduler traverse and dispatch)
        case 0x800D2868: {
            static int s_2868_calls = 0;
            if (++s_2868_calls <= 10) {
                u32 parent = ctx->gpr[3];
                u32 first_child = parent ? mem_read32(ctx, parent + 0x18) : 0;
                printf("[TLS 800D2868] #%d parent=0x%08X child=0x%08X (lr=0x%08X)\n",
                       s_2868_calls, parent, first_child, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code naturally without any hijacking!
        }

        // fn_800D26A4 (Task scheduler recursive Init)
        case 0x800D26A4: {
            return 0; // Run original code
        }

        // fn_800D2AD8 (Task scheduler Draw traversal)
        case 0x800D2AD8: {
            return 0; // Run original code
        }


        // GameTask::Update (0x80368280)
        case 0x80368280: {
            { extern int g_runner_current_frame; tls_tap(2, "GameTask::Update", g_runner_current_frame); }
            static int s_game_updates = 0;
            u32 task = ctx->gpr[3];
            u32 state = task ? mem_read32(ctx, task + 0x54e4) : 0;
            u32 prev = task ? mem_read32(ctx, task + 0x54e8) : 0;
            u32 timer = task ? mem_read32(ctx, task + 0x54ec) : 0;
            /* Chapter-1 scene state machine: state word is +0x5538, not +0x54E4
             * (+0x54E4 is what state 0's handler at 0x8036A110 tests). */
            if (tls_scene_sm_probe_on() && task) tls_scene_sm_enter(ctx, task);
            if (tls_draw_trace_enabled() && (++s_game_updates <= 10 || s_game_updates % 60 == 0)) {
                printf("[TLS GameTask] Update #%d task=0x%08X state=%u prev=%u timer=%u (lr=0x%08X)\n",
                       s_game_updates, task, state, prev, timer, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code naturally
        }

        /* Jump-table handler entries of the Chapter-1 scene state machine
         * (0x80368280 dispatch -> table 0x8078A268). `blr` leaves the chunk
         * through dolrecomp_call, so each entry is observed here exactly once
         * per dispatch and the counters show which state body actually ran.
         * Inert unless TLS_SCENE_SM_PROBE=1. */
        case 0x8036A110: {
            tls_scene_sm_hit(0);
            if (tls_entry_probe_on()) {
                /* The two direct callers of the consumer (0x803710F4, 0x805201B8)
                 * pass `*(r13-25232)` as `this`, i.e. the global at 0x8087F010. If
                 * that global is null or holds a different object, the consumer
                 * either faults or writes the outer state on something that is not
                 * this task - which looks exactly like "never called" to a watch on
                 * the state word. Print it here on every change, together with the
                 * pending request, so attribution and value come from one line. */
                extern int g_runner_current_frame;
                static u32 s_key = 0xFFFFFFFFu;
                u32 obj = ctx->gpr[3];
                u32 g   = mem_read32(ctx, ctx->gpr[13] - 25232u);
                u32 req = obj ? mem_read32(ctx, obj + 0x54F0) : 0xFFFFFFFFu;
                u32 st  = obj ? mem_read32(ctx, obj + 0x5538) : 0xFFFFFFFFu;
                u32 key = req * 131u + st * 7919u +
                          (g == obj ? 0x40000000u : 0u) + (g ? 0x20000000u : 0u);
                if (key != s_key) {
                    s_key = key;
                    printf("[TLS Entry] f=%d STATE0 task=0x%08X req(54F0)=0x%08X state(5538)=0x%08X global(8087F010)=0x%08X %s\n",
                           g_runner_current_frame, obj, req, st, g,
                           (g == obj) ? "GLOBAL==TASK"
                                      : (g ? "GLOBAL!=TASK" : "GLOBAL=0"));
                    fflush(stdout);
                }
            }
            return 0;
        }
        case 0x8036832C: tls_scene_sm_hit(1); return 0;
        case 0x8036881C: tls_scene_sm_hit(2); return 0;
        case 0x80368864: tls_scene_sm_hit(3); return 0;
        case 0x80368B94: tls_scene_sm_hit(4); return 0;
        case 0x80368DB8: tls_scene_sm_hit(5); return 0;
        case 0x803690EC: tls_scene_sm_hit(6); return 0;
        case 0x8036919C: tls_scene_sm_hit(7); return 0;
        case 0x803691EC: tls_scene_sm_hit(8); return 0;
        case 0x80369454: tls_scene_sm_hit(9); return 0;

        /* ---- Chapter-1 ENTRY chain, see tls_entry_line() above. TLS_ENTRY_PROBE=1. ---- */
        case 0x8036F268: {   /* the ONLY writer that can produce state 1: state = request + 1 */
            if (tls_entry_probe_on()) {
                static int s_n = 0;
                if (++s_n <= 40)
                    tls_entry_line(ctx, "CONSUMER", ctx->gpr[3], ctx->gpr[8], ctx->gpr[10]);
            }
            return 0;
        }
        case 0x80370B78: {   /* request helper: +0x54F0 = 1  (lr names the requester) */
            if (tls_entry_probe_on()) {
                static int s_n = 0;
                if (++s_n <= 40) tls_entry_line(ctx, "REQUEST=1", ctx->gpr[3], ctx->gpr[4], 0);
            }
            return 0;
        }
        case 0x80370BD0: {   /* request helper: +0x54F0 = 2 */
            if (tls_entry_probe_on()) {
                static int s_n = 0;
                if (++s_n <= 40) tls_entry_line(ctx, "REQUEST=2", ctx->gpr[3], ctx->gpr[4], 0);
            }
            return 0;
        }
        /* The four functions that call the consumer at all (0x803710F4/0x80371128 in
         * fn_80370F8C, 0x803712A0 in fn_80371164, 0x8039D974 in fn_8039D930,
         * 0x805201B8 in fn_8052009C). If none of these runs, the consumer is
         * unreachable no matter what the request says. */
        case 0x80370F8C:
        case 0x80371164:
        case 0x8039D930:
        case 0x8052009C: {
            if (tls_entry_probe_on()) {
                static int s_n = 0;
                if (++s_n <= 20) tls_entry_line(ctx, "CALLER", ctx->gpr[3], ctx->gpr[4], 0);
            }
            return 0;
        }

        /* The phase-0 success gate, read at its return point. 0x8036A570 is
         * `bl 0x801231D0` and 0x8036A574 is `cmpwi r3, 0`, so when the callee
         * blr's back into 0x8036A574 this dispatcher sees r3 = the predicate
         * result. Print it next to g2+3468 so the two halves of
         *      if (g2->[3468] == 1 && fn_801231D0(singleton + 0x48C, 1))
         * are measured rather than inferred. */
        case 0x8036A574: {
            if (tls_scene_sm_probe_on()) {
                extern int g_runner_current_frame;
                static int s_n = 0;
                u32 g2   = mem_read32(ctx, ctx->gpr[13] - 25136u);
                u32 g2ok = (g2 >= 0x80000000u && g2 < 0x83000000u) ? g2 : 0;
                s_n++;
                /* Always print a non-zero predicate: the gate's operand is a
                 * per-frame button-edge test, so the whole point is to catch the
                 * frame on which it goes 1, and a stride would miss it. */
                if (s_n <= 40 || s_n % 120 == 0 || ctx->gpr[3] != 0) {
                    printf("[TLS SceneSM] f=%d GATE0 predicate=0x%08X (%s) g2_3468=%u  #%d\n",
                           g_runner_current_frame, ctx->gpr[3], ctx->gpr[3] ? "OPEN" : "closed",
                           g2ok ? mem_read32(ctx, g2ok + 3468) : 0, s_n);
                    fflush(stdout);
                }
            }
            return 0;
        }

        /* Phase-0's success gate (see the SceneSM probe comment): the predicate
         * that has to answer 1, and the function that runs when it does.
         * Counting them says whether the branch is even reachable. */
        case 0x801231D0: {
            if (tls_scene_sm_probe_on()) {
                g_ssm_call_1231++;
                g_ssm_last_cmd = ctx->gpr[4];
                g_ssm_g0_call = (ctx->lr == 0x8036A574u);
                if (g_ssm_g0_call) {
                    extern int g_runner_current_frame;
                    static int s_g0 = 0;
                    if (++s_g0 <= 5)
                        printf("[TLS SceneSM] f=%d fn_801231D0 GATE CALL obj=0x%08X arg=%u lr=0x%08X #%d\n",
                               g_runner_current_frame, ctx->gpr[3], ctx->gpr[4], ctx->lr, s_g0);
                    fflush(stdout);
                }
                if (g_ssm_call_1231 <= 6 || g_ssm_call_1231 % 300 == 0) {
                    extern int g_runner_current_frame;
                    printf("[TLS SceneSM] f=%d fn_801231D0(obj=0x%08X, arg=%u) lr=0x%08X #%d\n",
                           g_runner_current_frame, ctx->gpr[3], ctx->gpr[4], ctx->lr, g_ssm_call_1231);
                    fflush(stdout);
                }
            }
            return 0;
        }
        /* Inside fn_801231D0's arg<=3 path (0x801237A0):
         *   0x801237A8  bl 0x80122C70        ; -> index
         *   0x801237AC  r4 = r0 + 1
         *   0x801237B0  bl 0x80121F08        ; tail call with (r3=index, r4=index+1)
         *   0x801237B4  b epilogue           ; r3 = the value the gate sees
         * The gate calls it as fn_801231D0(singleton + 0x48C, 1), so these two
         * return points expose the index and the value it resolves to. */
        case 0x801237A0: {
            if (tls_scene_sm_probe_on()) {
                extern int g_runner_current_frame;
                static int s_a = 0;
                if (++s_a <= 5)
                    printf("[TLS SceneSM] f=%d fn_801231D0 DEFAULT-PATH obj=0x%08X arg=%u lr=0x%08X\n",
                           g_runner_current_frame, ctx->gpr[3], ctx->gpr[4], ctx->lr);
                fflush(stdout);
            }
            return 0;
        }
        case 0x801237AC: {
            if (tls_scene_sm_probe_on() && g_ssm_g0_call) {
                extern int g_runner_current_frame;
                printf("[TLS SceneSM] f=%d GATE0 index=0x%08X obj=0x%08X words:",
                       g_runner_current_frame, ctx->gpr[3], ctx->gpr[29]);
                for (int i = 0; i < 12; i++) printf(" %08X", mem_read32(ctx, ctx->gpr[29] + i * 4));
                printf("\n");
                fflush(stdout);
            }
            return 0;
        }
        case 0x801237B4: {
            if (tls_scene_sm_probe_on() && g_ssm_g0_call) {
                extern int g_runner_current_frame;
                printf("[TLS SceneSM] f=%d GATE0 result=0x%08X\n", g_runner_current_frame, ctx->gpr[3]);
                fflush(stdout);
                g_ssm_g0_call = 0;
            }
            return 0;
        }
        /* fn_80121F08(code, 1) is the leaf that answers the phase-0 gate. Its
         * structure (0x80121F08..0x80121FC8):
         *   if (code == 33)            return 0;
         *   if (arg2 == 0)             goto ALLOW;
         *   gC = *(r13-25232); if (!gC || gC->[0x54E4] != 0) goto ZERO;
         *   gD = *(r13-23752); if (!gD || gD->[2672] != 0)   goto ZERO;
         *   gB = *(r13-24096); r3 = gB ? gB->[72] : 0; if (!r3) goto ZERO;
         *   r0 = (fn_8017C974(r3) == 1);
         *   if (r0) return 0;                       (0x80121F9C)
         * ZERO: r0 = 0;
         * ALLOW: r3 = fn_800A555C(*(r13-26448), 0, code);   (0x80121FB0)
         *        return r3 & 1;
         * so in practice the answer is "is flag `code` set in *(r13-26448)", and
         * `code` comes from fn_80122C70(singleton+0x48C, 0). Print both. */
        case 0x80121FA4: {
            if (tls_scene_sm_probe_on() && g_ssm_g0_call) {
                extern int g_runner_current_frame;
                static int s_n = 0;
                u32 tab = mem_read32(ctx, ctx->gpr[13] - 26448u);
                if (++s_n <= 6)
                    printf("[TLS SceneSM] f=%d FLAGQ code=%u (r31=0x%08X) table=0x%08X #%d\n",
                           g_runner_current_frame, ctx->gpr[31], ctx->gpr[31], tab, s_n);
                fflush(stdout);
            }
            return 0;
        }
        case 0x8036B1A8: {
            /* Phase 13 (0x8036B134..0x8036B1AC) is
             *     if (fn_801231D0(*(r13-26136)+0x48C, 16)) {
             *         if (fn_8036E170(task)) { obj[120]=18; fn_8006A900(obj);
             *             task[0x5684]=1; task[0x5688]=0; task[0x568C]=0; }
             *     }
             * so 0x8036B1A8 is the return point and r3 is the cmd-16 answer.
             * Report it on change: this is the only thing between the phase-0
             * gate (which an A press opens) and the next phase. */
            if (tls_scene_sm_probe_on()) {
                extern int g_runner_current_frame;
                static u32 s_last = 0xFFFFFFFFu;
                static int s_n = 0;
                u32 v = ctx->gpr[3];
                s_n++;
                if (v != s_last || s_n <= 3) {
                    printf("[TLS SceneSM] f=%d PHASE13 cmd16=%u (%s) #%d\n",
                           g_runner_current_frame, v, v ? "OPEN" : "closed", s_n);
                    fflush(stdout);
                    s_last = v;
                }
            }
            return 0;
        }

        case 0x8036B1B8: {
            /* Same tail: 0x8036B1B4 is `bl 0x8036E170`, 0x8036B1B8 is
             * `cmpwi r3, 0`. The phase-13 advance needs cmd16 AND this, on the
             * SAME frame - and cmd16 is an edge, so a held button cannot retry. */
            if (tls_scene_sm_probe_on()) {
                extern int g_runner_current_frame;
                static u32 s_last = 0xFFFFFFFFu;
                static int s_n = 0;
                u32 v = ctx->gpr[3];
                s_n++;
                if (v != s_last || s_n <= 3) {
                    printf("[TLS SceneSM] f=%d PHASE13 fn_8036E170=0x%08X (%s) #%d\n",
                           g_runner_current_frame, v, v ? "TRUE" : "false", s_n);
                    fflush(stdout);
                    s_last = v;
                }
            }
            return 0;
        }

        /* The phase-13 waiter is a 1480-byte polymorphic object (ctor 0x805B9FC8,
         * vtable 0x807979B0 -> function table from 0x807979B8: dtor 0x805BD3B0,
         * 0x805BA16C, 0x805BAC18, 0x805BB5A0). Its +0x88 lifecycle is
         *      ctor -> (the id arg)  1
         *      0x805BBEBC -> 2   (only when *(this+0x484) != 0)
         *      0x805BB42C -> 3   (from fn_80244CAC)
         *      0x805BC134 -> 4   (`li r0,4` then `stw r0,136(r31)`)
         * and phase 13 exits when it reads 4 (or 0). It is stuck at 1, so the
         * question is whether this object is ever ticked at all - which is the
         * same shape as "no player/scene task is ever created". */
        case 0x805BAC18: {
            if (tls_scene_sm_probe_on()) {
                extern int g_runner_current_frame;
                static u32 s_key = 0xFFFFFFFFu;
                u32 o = ctx->gpr[3];
                u32 ok = (o >= 0x80000000u && o < 0x83000000u) ? o : 0;
                u32 o88 = ok ? mem_read32(ctx, ok + 0x88) : 0;
                u32 o5b0 = ok ? mem_read32(ctx, ok + 0x5B0) : 0;
                u32 key = (o88 << 8) ^ (o5b0 & 0xFFu);
                g_ph13_update_calls++;
                if (key != s_key || g_ph13_update_calls <= 2) {
                    int i;
                    s_key = key;
                    printf("[TLS SceneSM] f=%d WAITER this=0x%08X o88=%u o5b0=%u rec[i]=(w0,w10):",
                           g_runner_current_frame, ok, o88, o5b0);
                    {
                        /* payload +4 (the field the ctor does NOT set) for slots 0 and 1,
                         * sampled whenever the machine changes, so we can see WHEN it is
                         * written rather than only what it holds at frame 3604. */
                        u32 p0 = ok ? mem_read32(ctx, ok + 0x474u + 4u) : 0;
                        u32 p1 = ok ? mem_read32(ctx, ok + 0x474u + 76u + 4u) : 0;
                        u32 n0 = (p0 >= 0x80000000u && p0 < 0x94000000u) ? mem_read32(ctx, p0 + 4u) : 0;
                        u32 n1 = (p1 >= 0x80000000u && p1 < 0x94000000u) ? mem_read32(ctx, p1 + 4u) : 0;
                        printf("[TLS SceneSM] f=%d P4 p0=0x%08X(pay0.p4=0x%08X) p1=0x%08X(pay1.p4=0x%08X)\n",
                               g_runner_current_frame, p0, n0, p1, n1);
                    }
                    for (i = 0; i < 4; i++) {
                        u32 base = ok + 0x474u + (u32)i * 76u;
                        printf(" (%u,%u)", ok ? mem_read32(ctx, base) : 0,
                               ok ? mem_read32(ctx, base + 0x10) : 0);
                    }
                    printf("\n");
                    fflush(stdout);
                }
                /* One-shot full dump of records 0 and 1 once the counter has settled at 1:
                 * slot 0 got its resource and slot 1 did not, so whatever distinguishes them
                 * is inside these 76 bytes. 76 = 19 words. */
                {
                    static int s_full = 0;
                    if (!s_full && ok && o5b0 == 1 && o88 == 1) {
                        int rec, wd;
                        s_full = 1;
                        for (rec = 0; rec < 2; rec++) {
                            u32 base = ok + 0x474u + (u32)rec * 76u;
                            u32 pay  = mem_read32(ctx, base + 4);
                            printf("[TLS SceneSM] f=%d REC%d 0x%08X:", g_runner_current_frame, rec, base);
                            for (wd = 0; wd < 19; wd++) printf(" %08X", mem_read32(ctx, base + (u32)wd * 4));
                            printf("\n");
                            /* The payloads are LayoutTasks and slot 1's is never drawn.
                             * Diff the two objects' leading words: whatever marks "registered
                             * for draw" should show up here as a field only slot 0 has. */
                            if (pay >= 0x80000000u && pay < 0x83000000u) {
                                printf("[TLS SceneSM] f=%d PAY%d 0x%08X:", g_runner_current_frame, rec, pay);
                                for (wd = 0; wd < 20; wd++) printf(" %08X", mem_read32(ctx, pay + (u32)wd * 4));
                                printf("\n");
                                /* w1 of slot 0 is PAY0-8, which round 13 read as a parent/base
                                 * pointer. Test that reading: what is actually at payload-8? */
                                printf("[TLS SceneSM] f=%d PRE%d [pay-16..pay-4]:", g_runner_current_frame, rec);
                                for (wd = 0; wd < 4; wd++) printf(" %08X", mem_read32(ctx, pay - 16u + (u32)wd * 4));
                                printf("\n");
                            }
                        }
                        fflush(stdout);
                        /* Settle the (a)/(b) ambiguity: did the GUEST keep a reference to slot 1's
                         * payload anywhere? A manager that received it and failed to link it leaves
                         * references behind; a layout the guest deliberately parked leaves few or
                         * none. One-shot scan over the globals region and the heap where these
                         * objects live (0x8186xxxx), so the cost stays bounded. */
                        {
                            u32 tgt[2];
                            int t;
                            tgt[0] = mem_read32(ctx, ok + 0x474u + 4u);
                            tgt[1] = mem_read32(ctx, ok + 0x474u + 76u + 4u);
                            for (t = 0; t < 2; t++) {
                                u32 lo[2] = { 0x80B00000u, 0x81000000u };
                                u32 hi[2] = { 0x80E00000u, 0x81A00000u };
                                int r, cnt = 0;
                                printf("[TLS SceneSM] f=%d SCAN 0x%08X refs:", g_runner_current_frame, tgt[t]);
                                for (r = 0; r < 2; r++) {
                                    u32 a;
                                    for (a = lo[r]; a < hi[r]; a += 4u) {
                                        if (mem_read32(ctx, a) == tgt[t]) {
                                            if (cnt < 12) printf(" 0x%08X", a);
                                            cnt++;
                                        }
                                    }
                                }
                                printf("  total=%d\n", cnt);
                                fflush(stdout);
                            }
                        }
                    }
                }
            }
            return 0;
        }
        case 0x805BB5A0: {
            if (tls_scene_sm_probe_on()) {
                extern int g_runner_current_frame;
                static int s_n = 0;
                g_ph13_update_calls++;
                if (++s_n <= 5) {
                    u32 o = ctx->gpr[3];
                    u32 ok = (o >= 0x80000000u && o < 0x83000000u) ? o : 0;
                    printf("[TLS SceneSM] f=%d WAITER vfn[3](this=0x%08X) o88=%u o484=%u #%d\n",
                           g_runner_current_frame, ok, ok ? mem_read32(ctx, ok + 0x88) : 0,
                           ok ? mem_read32(ctx, ok + 0x484) : 0, s_n);
                    fflush(stdout);
                }
            }
            return 0;
        }

        case 0x80476664: {
            /* vtable 0x8078FE50 entry 3 - the per-slot payload object's virtual. Both
             * Chapter-1 waiter slots spawn one of this class (slot 0 -> 0x8186DF60,
             * slot 1 -> 0x81863F60) but only slot 0 ever produces its resource, so the
             * question is whether slot 1's payload is ticked at all. Count calls per
             * `this` and report periodically. */
            if (tls_scene_sm_probe_on()) {
                extern int g_runner_current_frame;
                static u32 seen[8];
                static long counts[8];
                static int seen_n = 0;
                static int last_f = -1;
                u32 th = ctx->gpr[3];
                int i, found = -1;
                for (i = 0; i < seen_n; i++) if (seen[i] == th) { found = i; break; }
                if (found < 0 && seen_n < 8) {
                    found = seen_n;
                    seen[seen_n] = th;
                    counts[seen_n] = 0;
                    seen_n++;
                    printf("[TLS SceneSM] f=%d VT76664 NEW this=0x%08X\n",
                           g_runner_current_frame, th);
                    fflush(stdout);
                }
                if (found >= 0) counts[found]++;
                if (g_runner_current_frame != last_f) {
                    last_f = g_runner_current_frame;
                    if ((g_runner_current_frame % 300) == 0) {
                        printf("[TLS SceneSM] f=%d VT76664 calls:", g_runner_current_frame);
                        for (i = 0; i < seen_n; i++) printf(" 0x%08X=%ld", seen[i], counts[i]);
                        printf("\n");
                        fflush(stdout);
                    }
                }
            }
            return 0;
        }

        case 0x80084320: {
            /* The engine allocator: r3 = size, r4 = align, r5/r6 = name, r7 = 0, result in r3.
             * The two Chapter-1 waiter payloads (LayoutTasks 0x8186DF60 / 0x81863F60, ids
             * 0x0A93/0x0A94) are created back-to-back around frame 3414, so logging every
             * allocation in a frame window names the factory by its return address - which is
             * how to read the parenting step instead of inferring it from object memory.
             * TLS_ALLOC_WINDOW=<lo>,<hi> selects the window (default 3380..3430). */
            if (tls_scene_sm_probe_on()) {
                extern int g_runner_current_frame;
                static int s_lo = -2, s_hi = 0, s_n = 0;
                if (s_lo == -2) {
                    const char* w = getenv("TLS_ALLOC_WINDOW");
                    int a = 3380, b = 3430;
                    if (w) sscanf(w, "%d,%d", &a, &b);
                    s_lo = a; s_hi = b;
                }
                if (g_runner_current_frame >= s_lo && g_runner_current_frame <= s_hi && s_n < 240) {
                    s_n++;
                    printf("[TLS SceneSM] f=%d ALLOC size=%u lr=0x%08X #%d\n",
                           g_runner_current_frame, ctx->gpr[3], ctx->lr, s_n);
                    fflush(stdout);
                }
            }
            return 0;   /* run the original allocator */
        }

        /* Phase 13's two exits (0x8036B134..0x8036B174). Neither has ever been observed
         * to run; test it rather than assume:
         *   (obj->[0x38] & 2) == 2 && obj->[0x88] == 0   -> fn_805BA358(next + 608)
         *   obj->[0x88] == 4                              -> fn_80376568(task)
         * If BOTH counts stay zero for a whole run, phase 13 is genuinely inert and the
         * stall is entirely in the slot list - which is what the rest of the thread assumes. */
        case 0x805BA358: {
            /* Also the page-enter path (5c.46 AP): it walks class+0x474 + i*0x4C and, for every non-empty
             * mode slot, does [layout+0x38] |= 4. If this fires at the page start, the pre-created content
             * node 0x81359B80 is a foreign child of the page and the missing activation belongs elsewhere;
             * if it never fires, the missing call is one level up (the page-enter opcode). */
            {
                static int s_pe = -1, s_pe_from = -1;
                static u32 s_pe_n = 0;
                extern int g_runner_current_frame;
                if (s_pe < 0) s_pe = getenv("TLS_PAGE_ENTER_PROBE") ? 1 : 0;
                if (s_pe_from < 0) { const char* e = getenv("TLS_PAGE_ENTER_FROM"); s_pe_from = e ? atoi(e) : 0; }
                if (s_pe && s_pe_n < 40 && g_runner_current_frame >= s_pe_from) {
                    u32 cls = ctx->gpr[3];
                    s_pe_n++;
                    printf("[PageEnter] f=%d class=0x%08X r4=0x%08X slots:", g_runner_current_frame, cls, ctx->gpr[4]);
                    for (u32 i = 0; i < 4u && cls; i++) {
                        u32 slot = cls + 0x474u + i * 0x4Cu;
                        u32 lay = mem_read32(ctx, slot + 4);
                        printf(" [%u]=0x%08X(38=0x%08X,fc=0x%08X)", i, lay,
                               lay ? mem_read32(ctx, lay + 0x38) : 0,
                               lay ? mem_read32(ctx, lay + 0xFC) : 0);
                    }
                    printf("\n");
                    /* Every layout field one mode slot carries, not just the d2a one (5c.46 AP-L).
                     * fn_805BA16C (the page's "hide all modes" verb) touches slot+0x40, and the
                     * page start fills slot+0x478 / +0x4B0 / +0x4B4, so a content layout attached
                     * to the page class would be sitting in one of those four. */
                    for (u32 i = 0; i < 4u && cls; i++) {
                        u32 slot = cls + 0x474u + i * 0x4Cu;
                        printf("[PageSlot] f=%d mode=%u slot=0x%08X", g_runner_current_frame, i + 1, slot);
                        static const u32 offs[4] = { 0x40u, 0x478u, 0x4B0u, 0x4B4u };
                        for (u32 k = 0; k < 4u; k++) {
                            u32 lay = mem_read32(ctx, slot + offs[k]);
                            printf(" +%03X=0x%08X(38=0x%08X fc=0x%08X cnt=%u)", offs[k], lay,
                                   lay ? mem_read32(ctx, lay + 0x38) : 0,
                                   lay ? mem_read32(ctx, lay + 0xFC) : 0,
                                   lay ? mem_read32(ctx, lay + 0x4C) : 0);
                        }
                        printf("\n");
                    }
                    fflush(stdout);
                }
            }
            if (tls_scene_sm_probe_on()) {
                extern int g_runner_current_frame;
                static int s_n = 0;
                if (++s_n <= 6 || s_n % 120 == 0) {
                    printf("[TLS SceneSM] f=%d PH13-EXIT-A fn_805BA358(r3=0x%08X) #%d\n",
                           g_runner_current_frame, ctx->gpr[3], s_n);
                    fflush(stdout);
                }
            }
            /* 5c.46 AP-L: this is the page's ENTER verb - it is where the page declares that
             * its layouts are on screen ([layout+0x38] |= 4 for every non-empty mode slot), and
             * it fires once, at f=3659, eleven frames after the page start built the layouts and
             * one frame after the per-mode hide pass. Showing the page's content node here is the
             * only missing step in the measured chain: the node is fully built (4 panes), its
             * manager still holds it at +0x3EC, and fn_801F4514 drops its entire subtree purely
             * on [node+0xFC] bit 30, which nothing has set since frame 1696. */
            tls_page_content_set(ctx, 1, "page enter");
            return 0;
        }
        case 0x80376568: {
            if (tls_scene_sm_probe_on()) {
                extern int g_runner_current_frame;
                static int s_n = 0;
                if (++s_n <= 6 || s_n % 120 == 0) {
                    printf("[TLS SceneSM] f=%d PH13-EXIT-B fn_80376568(task=0x%08X) #%d\n",
                           g_runner_current_frame, ctx->gpr[3], s_n);
                    fflush(stdout);
                }
            }
            return 0;
        }

        /* The mode-25 call site's return address (lr = 0x80535D04) is a dispatch point, so
         * the sequence manager's pending/current fields can be read AFTER SetNextSequence
         * has computed them - the existing 0x80572B70 hook can only show the arguments.
         * The manager is *(r13-26368) (= 0x80BB5CC0), NOT the object at [0x8087EE90]:
         * those are different objects and reading the wrong one showed all-zero fields,
         * which would have been a false "the sequence was never set" conclusion. */
        case 0x80535D04: {
            if (tls_scene_sm_probe_on()) {
                extern int g_runner_current_frame;
                u32 mgr = mem_read32(ctx, ctx->gpr[13] - 26368u);
                printf("[TLS SceneSM] f=%d SetNextSequence RETURN mgr=0x%08X at76=0x%08X at80=0x%08X\n",
                       g_runner_current_frame, mgr,
                       mgr ? mem_read32(ctx, mgr + 76) : 0,
                       mgr ? mem_read32(ctx, mgr + 80) : 0);
                fflush(stdout);
            }
            return 0;
        }

        /* Return point of the fade coordinator call at 0x80360A2C (its caller's lr). A
         * dispatch point, so the guest's actual return value can be read here even on the
         * faithful path. This is the measurement that decides 5c.32c's hypothesis: if the
         * coordinator keeps returning non-zero ("still fading"), the game plausibly
         * suppresses input; if it returns 0, the fade is complete and is NOT the reason the
         * A press at ~3400 goes unconsumed. */
        case 0x803673E4: {
            if (tls_scene_sm_probe_on() || getenv("TLS_FADE_RET")) {
                extern int g_runner_current_frame;
                static u32 s_prev = 0xFFFFFFFFu;
                static int s_n = 0;
                u32 r = ctx->gpr[3];
                if (r != s_prev || s_n < 5) {
                    s_prev = r;
                    if (s_n++ < 60) {
                        printf("[TLS FADERET] f=%d r3=0x%08X\n", g_runner_current_frame, r);
                        fflush(stdout);
                    }
                }
            }
            return 0;
        }

        case 0x80121FB4: {
            if (tls_scene_sm_probe_on()) {
                extern int g_runner_current_frame;
                static int s_n = 0;
                /* fn_801231D0(obj, cmd) dispatches through the 54-entry handler
                 * table at 0x8077A228; the handler returns a `code`, and
                 * fn_800A555C(mgr, 0, code) tests bit tableB[code] of the pad
                 * trigger word at mgr+0x3C28 (tableB at 0x807328A8: 0->3, 1->2,
                 * 2->0, 3->1, 4->11, 5->10, 6->14, 7->4, 8->12, 9->13, 10->16,
                 * 11->17). So code 4 == bit 11 == A, which is exactly the
                 * phase-0 gate that opened at frame 3400 on an A press. */
                static const unsigned char c_bit[12] = {3,2,0,1,11,10,14,4,12,13,16,17};
                u32 code = ctx->gpr[31];
                if (++s_n <= 60)
                    printf("[TLS SceneSM] f=%d BTNQ cmd=%u code=%u bit=%u set?=%u\n",
                           g_runner_current_frame, g_ssm_last_cmd, code,
                           (code < 12u) ? (u32)c_bit[code] : 0xFFu,
                           ctx->gpr[3] & 1u);
                fflush(stdout);
            }
            return 0;
        }
        case 0x803E4478: {
            if (tls_scene_sm_probe_on()) {
                g_ssm_call_3e44++;
                if (g_ssm_call_3e44 <= 6 || g_ssm_call_3e44 % 120 == 0) {
                    extern int g_runner_current_frame;
                    printf("[TLS SceneSM] f=%d fn_803E4478(obj=0x%08X) lr=0x%08X #%d\n",
                           g_runner_current_frame, ctx->gpr[3], ctx->lr, g_ssm_call_3e44);
                    fflush(stdout);
                }
            }
            return 0;
        }

        // GameTask::Draw (0x8036B7F4)
        case 0x8036B7F4: {
            { extern int g_runner_current_frame; tls_tap(3, "GameTask::Draw", g_runner_current_frame); }
            static int s_game_draws = 0;
            u32 task = ctx->gpr[3];
            u32 state = task ? mem_read32(ctx, task + 0x54e4) : 0;
            u32 f8a0 = mem_read32(ctx, 0x8087F8A0);
            u32 t48 = f8a0 ? mem_read32(ctx, f8a0 + 0x48) : 0;
            if (tls_draw_trace_enabled() && (++s_game_draws <= 10 || s_game_draws % 60 == 0)) {
                u32 r868 = task ? mem_read32(ctx, task + 0x868) : 0;
                u32 r56d4 = task ? mem_read32(ctx, task + 0x56d4) : 0;
                u32 r5590 = task ? mem_read32(ctx, task + 0x5590) : 0;
                u32 r10d8 = task ? mem_read32(ctx, task + 0x10d8) : 0;
                u32 r64 = r10d8 ? mem_read32(ctx, r10d8 + 0x64) : 0;
                u32 r48_cam = r64 ? mem_read32(ctx, r64 + 0x48) : 0;
                u32 r4c_cam = r64 ? mem_read32(ctx, r64 + 0x4C) : 0;
                u32 t48_flags = t48 ? mem_read32(ctx, t48 + 0x38) : 0;
                u32 z_55c = t48 ? mem_read32(ctx, t48 + 0x55c) : 0;
                u32 z_560 = t48 ? mem_read32(ctx, t48 + 0x560) : 0;
                u32 z_1450 = t48 ? mem_read32(ctx, t48 + 0x1450) : 0;
                u32 z_12a4 = t48 ? mem_read32(ctx, t48 + 0x12a4) : 0;
                f32 zx = t48 ? read_guest_f32(ctx, t48 + 0x528) : 0.0f;
                f32 zy = t48 ? read_guest_f32(ctx, t48 + 0x52c) : 0.0f;
                f32 zz = t48 ? read_guest_f32(ctx, t48 + 0x530) : 0.0f;
                u32 zm = t48 ? mem_read32(ctx, t48 + 0xB0) : 0;
                printf("[TLS GameTask] Draw #%d task=0x%08X state=%u 5590=0x%08X cam=0x%08X r64=0x%08X (48=%u, 4c=%u)\n"
                       "     Zael=0x%08X flags=0x%08X 55c=%u 560=%u 1450=%u 12a4=0x%08X pos=(%.2f, %.2f, %.2f) zm=0x%08X\n",
                       s_game_draws, task, state, r5590, r10d8, r64, r48_cam, r4c_cam,
                       t48, t48_flags, z_55c, z_560, z_1450, z_12a4, zx, zy, zz, zm);
                u32 efa8 = mem_read32(ctx, 0x8087EFA8);
                if (efa8) {
                    printf("     RenderMgr(efa8=0x%X): d4=[%.2f, %.2f, %.2f, %.2f] e4=[%.2f, %.2f, %.2f, %.2f] 374=[%.2f, %.2f, %.2f, %.2f]\n",
                           efa8,
                           read_guest_f32(ctx, efa8 + 0xd4), read_guest_f32(ctx, efa8 + 0xd8), read_guest_f32(ctx, efa8 + 0xdc), read_guest_f32(ctx, efa8 + 0xe0),
                           read_guest_f32(ctx, efa8 + 0xe4), read_guest_f32(ctx, efa8 + 0xe8), read_guest_f32(ctx, efa8 + 0xec), read_guest_f32(ctx, efa8 + 0xf0),
                           read_guest_f32(ctx, efa8 + 0x374), read_guest_f32(ctx, efa8 + 0x378), read_guest_f32(ctx, efa8 + 0x37c), read_guest_f32(ctx, efa8 + 0x380));
                }
                if (r64) {
                    printf("     Cam r64=0x%X: +0=[%.2f, %.2f, %.2f, %.2f] +10=[%.2f, %.2f, %.2f, %.2f] +20=[%.2f, %.2f, %.2f, %.2f]\n",
                           r64,
                           read_guest_f32(ctx, r64 + 0x00), read_guest_f32(ctx, r64 + 0x04), read_guest_f32(ctx, r64 + 0x08), read_guest_f32(ctx, r64 + 0x0C),
                           read_guest_f32(ctx, r64 + 0x10), read_guest_f32(ctx, r64 + 0x14), read_guest_f32(ctx, r64 + 0x18), read_guest_f32(ctx, r64 + 0x1C),
                           read_guest_f32(ctx, r64 + 0x20), read_guest_f32(ctx, r64 + 0x24), read_guest_f32(ctx, r64 + 0x28), read_guest_f32(ctx, r64 + 0x2C));
                }
                fflush(stdout);
            }

            // GameTask::Draw
            return 0; // Run original code
        }

        // 0x802368B0 (RenderQueue::Dispatch)
        case 0x802368B0: {
            static int s_rq_disp = 0;
            if (tls_draw_trace_enabled() && (++s_rq_disp <= 10 || s_rq_disp % 60 == 0)) {
                printf("[TLS RenderQueue] Dispatch #%d r3=0x%08X r4=0x%08X (lr=0x%08X)\n",
                       s_rq_disp, ctx->gpr[3], ctx->gpr[4], ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // 0x80235BF8 (RenderQueue::Flush/Draw)
        case 0x80235BF8: {
            static int s_rq_flush = 0;
            if (tls_draw_trace_enabled() && (++s_rq_flush <= 10 || s_rq_flush % 60 == 0)) {
                printf("[TLS RenderQueue] Flush #%d r3=0x%08X (lr=0x%08X)\n",
                       s_rq_flush, ctx->gpr[3], ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // 0x800BDBC8 (RenderQueue::DrawPasses - Main 3D pass renderer)
        case 0x800BDBC8: {
            static int s_rq_draw_passes = 0;
            u32 rq = ctx->gpr[3];
            u32 efa8 = mem_read32(ctx, 0x8087EFA8);
            u32 f104 = efa8 ? mem_read32(ctx, efa8 + 0x104) : 0;
            if (efa8 && f104 == 0) {
                // Ensure pass 3 gate is open
                mem_write32(ctx, efa8 + 0x104, 1);
            }

            if (rq) {
                // Ensure pass renderers have their active flag set if they have pending items
                for (int p = 0; p < 20; p++) {
                    u32 cnt = mem_read32(ctx, rq + 0xA0 + p * 4);
                    u32 pr = mem_read32(ctx, rq + p * 4);
                    if (pr && cnt > 0) {
                        u32 pr_f4 = mem_read32(ctx, pr + 4);
                        if (pr_f4 == 0) {
                            mem_write32(ctx, pr + 4, 1);
                        }
                    }
                }
            }

            if (tls_draw_trace_enabled() && (++s_rq_draw_passes <= 10 || s_rq_draw_passes % 60 == 0)) {
                printf("[TLS 800BDBC8] RenderQueue::DrawPasses #%d rq=0x%08X efa8=0x%08X(104=%u) lr=0x%08X\n",
                       s_rq_draw_passes, rq, efa8, f104, ctx->lr);
                if (rq) {
                    printf("     Active passes: ");
                    for (int p = 0; p < 20; p++) {
                        u32 cnt = mem_read32(ctx, rq + 0xA0 + p * 4);
                        u32 pr = mem_read32(ctx, rq + p * 4);
                        u32 head = mem_read32(ctx, rq + 0x50 + p * 4);
                        if (cnt > 0 || head != 0) {
                            printf("P%d(cnt=%u,pr=0x%X,f4=%u,hd=0x%X) ",
                                   p, cnt, pr, pr ? mem_read32(ctx, pr + 4) : 0, head);
                        }
                    }
                    printf("\n");
                }
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // 0x800BDB58 (RenderQueue::Push)
        case 0x800BDB58: {
            static int s_rq_push = 0;
            if (tls_draw_trace_enabled() && (++s_rq_push <= 20 || s_rq_push % 100 == 0)) {
                printf("[TLS 800BDB58] RenderQueue::Push #%d rq=0x%08X item=0x%08X pass=%u (lr=0x%08X)\n",
                       s_rq_push, ctx->gpr[3], ctx->gpr[4], ctx->gpr[5], ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // 0x8008B140 (Model::Update)
        case 0x8008B140: {
            static int s_model_updates = 0;
            u32 model = ctx->gpr[3];
            u32 st = model ? (mem_read32(ctx, model + 0x20c) >> 24) : 0;
            if (tls_draw_trace_enabled() && (++s_model_updates <= 10 || s_model_updates % 200 == 0)) {
                printf("[TLS 8008B140] Model::Update #%d model=0x%08X st=%u (20c=0x%08X, lr=0x%08X)\n",
                       s_model_updates, model, st, model ? mem_read32(ctx, model + 0x20c) : 0, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // 0x800804D0 (Model::FindNodeIndexByType)
        case 0x800804D0: {
            u32 node_tbl = ctx->gpr[3];
            u32 type = ctx->gpr[4];
            if (!resolve_guest_pointer(ctx, node_tbl)) {
                ctx->gpr[3] = 0xFFFFFFFFu; // -1 (not found)
                ctx->pc = ctx->lr;
                return 1;
            }
            u8 count = mem_read8(ctx, node_tbl + 0x4A);
            u32 arr = mem_read32(ctx, node_tbl + 0x0C);
            if (!resolve_guest_pointer(ctx, arr) || count > 64) {
                ctx->gpr[3] = 0xFFFFFFFFu; // -1 (not found)
                ctx->pc = ctx->lr;
                return 1;
            }
            for (u32 i = 0; i < count; i++) {
                s8 t = (s8)mem_read8(ctx, arr + i * 0x14 + 0x10);
                if (t == (s8)type) {
                    ctx->gpr[3] = i;
                    ctx->pc = ctx->lr;
                    return 1;
                }
            }
            ctx->gpr[3] = 0xFFFFFFFFu;
            ctx->pc = ctx->lr;
            return 1;
        }

        // 0x8008BD10 (Model::InitSubmeshes)
        case 0x8008BD10: {
            u32 model = ctx->gpr[3];
            u32 f16c = model ? mem_read32(ctx, model + 0x16c) : 0;
            static int s_initsub_cnt = 0;
            if (++s_initsub_cnt <= 15) {
                printf("[TLS 8008BD10] Model::InitSubmeshes #%d model=0x%08X f16c=0x%08X (lr=0x%08X)\n",
                       s_initsub_cnt, model, f16c, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code (chunk 33 handles NULL r4 safely at label_8008BD2C)
        }

        // 0x8008C444 (Model::InitSubmeshes loop condition safeguard)
        case 0x8008C444: {
            return 0; // Run original code
        }

        // 0x8008CD60 (Model::Render)
        case 0x8008CD60: {
            static int s_model_render = 0;
            u32 model = ctx->gpr[3];
            u32 f164 = model ? mem_read32(ctx, model + 0x164) : 0;
            u32 f168 = model ? mem_read32(ctx, model + 0x168) : 0;
            u32 f16c = model ? mem_read32(ctx, model + 0x16c) : 0;
            u32 s5c = f168 ? mem_read32(ctx, f168 + 0x5C) : 0;
            u32 buf58 = model ? mem_read32(ctx, model + 0x58) : 0;
            u32 st = model ? (mem_read32(ctx, model + 0x20c) >> 24) : 0;

            u32 sub_cnt = model ? mem_read32(ctx, model + 260) : 0;

            if (tls_draw_trace_enabled() && (++s_model_render <= 20 || s_model_render % 100 == 0)) {
                sub_cnt = mem_read32(ctx, model + 260);
                printf("[TLS 8008CD60] Model::Render #%d model=0x%08X st=%u 20c=0x%X sub=%u 164=0x%X 168=0x%X 16c=0x%X s5c=0x%X (lr=0x%08X)\n",
                       s_model_render, model, (mem_read32(ctx, model + 0x20c) >> 24), mem_read32(ctx, model + 0x20c), sub_cnt, f164, f168, mem_read32(ctx, model + 0x16c), s5c, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // 0x800709F4 (ChunkAABBOverlapCheck)
        case 0x800709F4: {
            static int s_709f4_calls = 0;
            if (tls_draw_trace_enabled() && (++s_709f4_calls <= 10 || s_709f4_calls % 100 == 0)) {
                printf("[TLS 800709F4] ChunkAABBOverlapCheck #%d r3=0x%08X r4=0x%08X (lr=0x%08X)\n",
                       s_709f4_calls, ctx->gpr[3], ctx->gpr[4], ctx->lr);
                fflush(stdout);
            }
            ctx->gpr[3] = 1; // Always visible (hardware rasterizer performs true depth and clipping)
            ctx->pc = ctx->lr;
            return 1;
        }

        // 0x8004FF58 (FrustumSphereCull)
        case 0x8004FF58: {
            static int s_cull_calls = 0;
            if (tls_draw_trace_enabled() && (++s_cull_calls <= 10 || s_cull_calls % 1000 == 0)) {
                u32 frustum = ctx->gpr[3];
                u32 sphere = ctx->gpr[4];
                f32 sx = read_guest_f32(ctx, sphere);
                f32 sy = read_guest_f32(ctx, sphere + 4);
                f32 sz = read_guest_f32(ctx, sphere + 8);
                f32 sr = read_guest_f32(ctx, sphere + 12);
                printf("[TLS 8004FF58] FrustumCull #%d frustum=0x%08X sphere=(%.2f, %.2f, %.2f, r=%.2f)\n",
                       s_cull_calls, frustum, sx, sy, sz, sr);
                fflush(stdout);
            }
            ctx->gpr[3] = 1; // Always visible (hardware D3D11 rasterizer performs true clip & depth culling)
            ctx->pc = ctx->lr;
            return 1;
        }

        // 0x8008D6C0 (Model::DrawPass2Callback)
        case 0x8008D6C0: {
            static int s_d6c0_calls = 0;
            u32 model = ctx->gpr[3];
            u32 cur20c = model ? mem_read32(ctx, model + 0x20c) : 0;
            u32 st = cur20c >> 24;
            u32 buf58 = model ? mem_read32(ctx, model + 0x58) : 0;

            if (tls_draw_trace_enabled() && (++s_d6c0_calls <= 20 || s_d6c0_calls % 100 == 0)) {
                u32 sub_cnt = model ? mem_read32(ctx, model + 260) : 0;
                printf("[TLS 8008D6C0] Model::DrawPass2 #%d model=0x%08X st=%u 20c=0x%08X sub_cnt=%u (lr=0x%08X)\n",
                       s_d6c0_calls, model, st, model ? mem_read32(ctx, model + 0x20c) : 0, sub_cnt, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // 0x8008D78C (Model::DrawMeshDirect)
        case 0x8008D78C: {
            static int s_d78c_calls = 0;
            if (tls_draw_trace_enabled() && (++s_d78c_calls <= 20 || s_d78c_calls % 100 == 0)) {
                printf("[TLS 8008D78C] Model::DrawMeshDirect #%d model=0x%08X rq=0x%08X (lr=0x%08X)\n",
                       s_d78c_calls, ctx->gpr[3], ctx->gpr[4], ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // 0x8054F9E0 (Event::Sequence state update) - diagnostic transition-ordering hold, 27cn 74
        case 0x8054F9E0: {
            /* 27cn 74 (2026-12-26, session 49): the console s01 (black transition) has event 403 in
             * state 5 while the world transition fade is active (world+0x54F0=1, block+0x48=1,
             * +0x4C=32); s02 has the event at state 10 after the fade (block+0x48=0, flags=2). In
             * the port Event::Sequence state 5 advances to 6 at f4428 (fn_8054F9E0 -> fn_8053F6F0)
             * while the fade is still active until f4539. This diagnostic ONLY (default OFF) holds
             * an Event::Sequence in state 5 while the world transition fade is active, to test the
             * ordering hypothesis (the event starts before the transition has finished). It does
             * not change the event's state itself and does not repair anything. */
            static int s_delay = -1;
            static int s_delay_hits = 0;
            if (s_delay < 0) s_delay = getenv("TLS_EVENT_DELAY_TRANSITION") ? 1 : 0;
            if (s_delay) {
                u32 ev = ctx->gpr[3];
                u32 id = ev ? mem_read32(ctx, ev + 0x190u) : 0;
                u32 state = ev ? mem_read32(ctx, ev + 0x194u) : 0;
                u32 world = mem_read32(ctx, 0x8087F430u);
                u32 flag = (world && resolve_guest_pointer(ctx, world + 0x54F0u)) ? mem_read32(ctx, world + 0x54F0u) : 0;
                u32 p = (world && resolve_guest_pointer(ctx, world + 0x5620u)) ? mem_read32(ctx, world + 0x5620u) : 0;
                u32 fade = (p && resolve_guest_pointer(ctx, p + 0x48u)) ? mem_read32(ctx, p + 0x48u) : 0;
                if (state == 5u && flag != 0u && fade != 0u) {
                    s_delay_hits++;
                    if (s_delay_hits <= 20 || (s_delay_hits % 100) == 0) {
                        printf("[EventDelayGuard] frame=%d hit=%d id=0x%X state=%u world=0x%08X flag=%u block=0x%08X fade=%u\n",
                               g_runner_current_frame, s_delay_hits, id, state, world, flag, p, fade);
                        fflush(stdout);
                    }
                    ctx->pc = ctx->lr;
                    return 1; // diagnostic: hold the event in state 5 while the transition fade is active
                }
            }
            return 0; // Run original code
        }

        // 0x80091684 (Model::SetupSkinningAndDrawSubmeshes)
        case 0x80091684: {
            static int s_91684_calls = 0;
            u32 mdl = ctx->gpr[3];
            u32 buf58 = mdl ? mem_read32(ctx, mdl + 0x58) : 0;
            if (buf58 < 0x80800000) {
                // No skinning matrix buffer allocated for this model! Skip to prevent static data corruption.
                ctx->pc = ctx->lr;
                return 1;
            }
            /* 27cn 70 (2026-12-26, session 49): the character-texture bake's GXCopyTex at f4 435
             * zeros the field character model container 0x91D8D550 +0x38 (the matrix-set pointer)
             * and its node array. At f4 456 atn_Model_updateMatrices reads that null pointer and
             * then the transform count/descriptor from low memory (0x2C/0x30): 0x8000002C is
             * OSBootInfo consoleType, clobbered from 2 to 0x07040002 at f4437 by fn_8007AC30's
             * stores through an allocator returned low pointer. The huge matrix loop then writes
             * floats over Event::Sequence/EventMgr/GameEventScript. This guard is diagnostic ONLY
             * (default OFF): skip the model update when the effective transform count is
             * implausibly large (the slot is 0x164+slot*0x18, or 0x1c4 when the flag bits and
             * *(* (r13-0x670C)+0x2F8) == 3 select the special path). It does not repair the
             * overwrite. */
            static int s_mat_guard = -1;
            static int s_mat_hits = 0;
            static int s_mat_late = 0;
            if (s_mat_guard < 0) s_mat_guard = getenv("TLS_MATRIX_SET_GUARD") ? 1 : 0;
            if (s_mat_guard) {
                u32 v[10];
                tls_matrix_set_probe(ctx, mdl, v);
                u32 count14 = v[6], count1c = v[7], count24 = v[8], count2c = v[9];
                if ((s32)count14 > 0x10000 || (s32)count1c > 0x100000 ||
                    (s32)count24 > 0x100000 || (s32)count2c > 0x100000) {
                    s_mat_hits++;
                    int log_it = (s_mat_hits <= 20 || (s_mat_hits % 1000) == 0 ||
                                  (g_runner_current_frame >= 4400 && s_mat_late < 20));
                    if (log_it) {
                        if (g_runner_current_frame >= 4400) s_mat_late++;
                        printf("[MatrixSetGuard] frame=%d hit=%d model=0x%08X slot=%u flags=0x%08X mode=%u special=%u container=0x%08X mset=0x%08X c14=0x%08X c1c=0x%08X c24=0x%08X c2c=0x%08X lr=0x%08X\n",
                               g_runner_current_frame, s_mat_hits, mdl, v[0], v[1], v[2],
                               v[3] == mdl + 0x1C4u, v[4], v[5], count14, count1c, count24, count2c, ctx->lr);
                        fflush(stdout);
                    }
                    ctx->pc = ctx->lr;
                    return 1; // diagnostic: skip the model update with an invalid transform count
                }
            }
            if (tls_draw_trace_enabled() && (++s_91684_calls <= 20 || s_91684_calls % 100 == 0)) {
                printf("[TLS 80091684] SetupSkinning #%d model=0x%08X buf58=0x%08X (lr=0x%08X)\n",
                       s_91684_calls, mdl, buf58, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // 0x80091A90 (model update caller of atn_Model_updateMatrices) - diagnostic caller guard, 27cn 70
        case 0x80091A90: {
            /* 27cn 70: fn_80091A90 calls atn_Model_updateMatrices at 0x80091AE0/0x80091B0C. Those
             * calls are in the same chunk as the callee and use `goto label_80091684` when the
             * budget is not exhausted, so the replacement at 0x80091684 cannot see them. This
             * function itself is called cross-chunk from 0x8008E6FC, so it is always dispatched.
             * Diagnostic ONLY (default OFF): skip the whole caller when the model's effective
             * matrix-set counts are implausibly large. */
            static int s_caller_guard = -1;
            static int s_caller_hits = 0;
            if (s_caller_guard < 0) s_caller_guard = getenv("TLS_MATRIX_CALLER_GUARD") ? 1 : 0;
            if (s_caller_guard) {
                u32 model = ctx->gpr[3];
                u32 v[10];
                tls_matrix_set_probe(ctx, model, v);
                u32 count14 = v[6], count1c = v[7], count24 = v[8], count2c = v[9];
                if ((s32)count14 > 0x10000 || (s32)count1c > 0x100000 ||
                    (s32)count24 > 0x100000 || (s32)count2c > 0x100000) {
                    s_caller_hits++;
                    if (s_caller_hits <= 20 || (s_caller_hits % 1000) == 0) {
                        printf("[MatrixCallerGuard] frame=%d hit=%d model=0x%08X slot=%u flags=0x%08X mode=%u container=0x%08X mset=0x%08X c14=0x%08X c1c=0x%08X c24=0x%08X c2c=0x%08X lr=0x%08X\n",
                               g_runner_current_frame, s_caller_hits, model, v[0], v[1], v[2], v[4], v[5],
                               count14, count1c, count24, count2c, ctx->lr);
                        fflush(stdout);
                    }
                    ctx->pc = ctx->lr;
                    return 1; // diagnostic: skip the model caller with invalid matrix-set counts
                }
            }
            return 0; // Run original code
        }

        // 0x800910D4 (matrix transform pass) - diagnostic invalid-count guard, 27cn 70
        case 0x800910D4: {
            /* 27cn 70 (2026-12-26, session 49): the null matrix-set path loads fn_800910D4's count
             * from low memory 0x2C. OSBootInfo consoleType at 0x8000002C is overwritten at f4437
             * with 0x07040002 by fn_8007AB38's stores through an allocator-returned low pointer;
             * fn_800910D4 then runs that many matrix iterations and clobbers MEM1. This guard is
             * diagnostic ONLY (default OFF): at the dispatcher entry, skip the transform when its
             * signed count is implausibly large. It does not repair the low-memory overwrite. */
            static int s_count_guard = -1;
            static int s_count_hits = 0;
            if (s_count_guard < 0) s_count_guard = getenv("TLS_MATRIX_COUNT_GUARD") ? 1 : 0;
            if (s_count_guard) {
                s32 count = (s32)ctx->gpr[6];
                if (count > 0x100000) {
                    s_count_hits++;
                    if (s_count_hits <= 20 || (s_count_hits % 1000) == 0) {
                        printf("[MatrixCountGuard] frame=%d hit=%d count=0x%08X desc=0x%08X out=0x%08X lr=0x%08X\n",
                               g_runner_current_frame, s_count_hits, (u32)count, ctx->gpr[5], ctx->gpr[3], ctx->lr);
                        fflush(stdout);
                    }
                    ctx->pc = ctx->lr;
                    return 1; // diagnostic: skip the transform with an invalid count
                }
            }
            return 0; // Run original code
        }

        // 0x8008CD1C (atn_Matrix_copy) / 0x8008CD50 (atn_Matrix_concat) - diagnostic slot-count guard, 27cn 70
        case 0x8008CD1C:
        case 0x8008CD50: {
            /* 27cn 70: the per-slot matrix-copy loop in atn_Model_updateMatrices (0x8009179C and
             * 0x80091820) reads its count from *(r29+0x14). With r29=0 that is low memory 0x14,
             * clobbered to 0x00020000 at f4437; at f4933 the loop copied matrices over TaskManager
             * 0x809ADCF0 and SequenceManager 0x80BB5CC0, which emptied the task list. This guard
             * (default OFF) acts only when lr names those two loops, and skips the concat/copy calls
             * when the matrix-set slot count is implausibly large. It does not repair r29 or the
             * low-memory overwrite. */
            static int s_slot_guard = -1;
            static int s_slot_hits = 0;
            if (s_slot_guard < 0) s_slot_guard = getenv("TLS_MATRIX_SLOT_GUARD") ? 1 : 0;
            if (s_slot_guard) {
                int in_loop = (ctx->lr == 0x800917C4u || ctx->lr == 0x800917D0u ||
                               ctx->lr == 0x80091840u || ctx->lr == 0x8009184Cu);
                if (in_loop) {
                    u32 mset = ctx->gpr[29];
                    u32 count = mem_read32(ctx, mset + 0x14u);
                    if ((s32)count > 0x10000) {
                        s_slot_hits++;
                        if (s_slot_hits <= 20 || (s_slot_hits % 1000) == 0) {
                            printf("[MatrixSlotGuard] frame=%d hit=%d pc=0x%08X mset=0x%08X count=0x%08X dst=0x%08X lr=0x%08X\n",
                                   g_runner_current_frame, s_slot_hits, address, mset, count, ctx->gpr[3], ctx->lr);
                            fflush(stdout);
                        }
                        ctx->pc = ctx->lr;
                        return 1; // diagnostic: skip the slot concat/copy with an invalid count
                    }
                }
            }
            return 0; // Run original code
        }

        // 0x8009A0F8 (TransformSkinningMatricesToBuffer)
        case 0x8009A0F8: {
            u32 dst = ctx->gpr[3];
            u32 lc = ctx->gpr[4];
            u32 cnt = ctx->gpr[6];
            if (dst < 0x80800000) {
                printf("[TLS 8009A0F8] BLOCKED CORRUPTING WRITE: dst=0x%08X lc=0x%08X cnt=%u (lr=0x%08X)\n",
                       dst, lc, cnt, ctx->lr);
                fflush(stdout);
                ctx->pc = ctx->lr;
                return 1; // Safely skip writing into code/static data
            }
            return 0; // Run original code
        }

        // 0x8009A2C0 (TransformSkinningMatricesToBufferPass2)
        case 0x8009A2C0: {
            u32 dst_ptr_addr = ctx->gpr[3];
            u32 dst = dst_ptr_addr ? mem_read32(ctx, dst_ptr_addr) : 0;
            u32 lc = ctx->gpr[4];
            u32 cnt = ctx->gpr[6];
            if (dst < 0x80800000) {
                printf("[TLS 8009A2C0] BLOCKED CORRUPTING WRITE: ptr=0x%08X dst=0x%08X lc=0x%08X cnt=%u (lr=0x%08X)\n",
                       dst_ptr_addr, dst, lc, cnt, ctx->lr);
                fflush(stdout);
                ctx->pc = ctx->lr;
                return 1; // Safely skip writing into code/static data
            }
            return 0; // Run original code
        }

        // 0x805ED460 (LC DMA: Locked Cache -> RAM)
        case 0x805ED460: {
            u32 dst = ctx->gpr[3];
            u32 src = ctx->gpr[4];
            u32 len = ctx->gpr[5];
            void* p_dst = resolve_guest_pointer(ctx, dst);
            void* p_src = resolve_guest_pointer(ctx, src);
            if (p_dst && p_src && len > 0) {
                memcpy(p_dst, p_src, len);
                /* Bypasses the store path, so the dirty bitmap would never name these pages: a
                 * guest-visible DMA is a guest-visible write (phase 2, dirty-page resync). A
                 * destination inside the locked-cache aperture decodes to no page and costs
                 * nothing. */
                tls_dirty_mark_range(dst, len);
            }
            ctx->pc = ctx->lr;
            return 1;
        }

        // 0x805ED500 (LC DMA: RAM -> Locked Cache)
        case 0x805ED500: {
            u32 dst = ctx->gpr[3];
            u32 src = ctx->gpr[4];
            u32 len = ctx->gpr[5];
            void* p_dst = resolve_guest_pointer(ctx, dst);
            void* p_src = resolve_guest_pointer(ctx, src);
            if (p_dst && p_src && len > 0) {
                memcpy(p_dst, p_src, len);
                /* Bypasses the store path, so the dirty bitmap would never name these pages: a
                 * guest-visible DMA is a guest-visible write (phase 2, dirty-page resync). A
                 * destination inside the locked-cache aperture decodes to no page and costs
                 * nothing. */
                tls_dirty_mark_range(dst, len);
            }
            ctx->pc = ctx->lr;
            return 1;
        }

        // 0x805ED400 (LC DMA block transfer: LC -> RAM)
        case 0x805ED400: {
            u32 dst = ctx->gpr[3];
            u32 src = ctx->gpr[4];
            u32 lines = ctx->gpr[5];
            u32 len = (lines == 0 ? 128 : lines) * 32;
            void* p_dst = resolve_guest_pointer(ctx, dst);
            void* p_src = resolve_guest_pointer(ctx, src);
            if (p_dst && p_src && len > 0) {
                memcpy(p_dst, p_src, len);
                /* Bypasses the store path, so the dirty bitmap would never name these pages: a
                 * guest-visible DMA is a guest-visible write (phase 2, dirty-page resync). A
                 * destination inside the locked-cache aperture decodes to no page and costs
                 * nothing. */
                tls_dirty_mark_range(dst, len);
            }
            ctx->pc = ctx->lr;
            return 1;
        }

        // 0x805ED430 (LC DMA block transfer: RAM -> LC)
        case 0x805ED430: {
            u32 dst = ctx->gpr[3];
            u32 src = ctx->gpr[4];
            u32 lines = ctx->gpr[5];
            u32 len = (lines == 0 ? 128 : lines) * 32;
            void* p_dst = resolve_guest_pointer(ctx, dst);
            void* p_src = resolve_guest_pointer(ctx, src);
            if (p_dst && p_src && len > 0) {
                memcpy(p_dst, p_src, len);
                /* Bypasses the store path, so the dirty bitmap would never name these pages: a
                 * guest-visible DMA is a guest-visible write (phase 2, dirty-page resync). A
                 * destination inside the locked-cache aperture decodes to no page and costs
                 * nothing. */
                tls_dirty_mark_range(dst, len);
            }
            ctx->pc = ctx->lr;
            return 1;
        }

        // 0x805ED5A0 (LC DMA Wait / Poll HID2)
        case 0x805ED5A0: {
            ctx->pc = ctx->lr;
            return 1;
        }

        // 0x804732DC (SceneChunk Update/Instantiate)
        case 0x804732DC: {
            static int s_chunk_calls = 0;
            u32 chunk = ctx->gpr[3];
            u8 st = chunk ? mem_read8(ctx, chunk + 4) : 0;
            u32 a0 = chunk ? mem_read32(ctx, chunk + 0xA0) : 0;
            u32 c4c = chunk ? mem_read32(ctx, chunk + 0x4C) : 0;
            u32 cnt64 = chunk ? mem_read32(ctx, chunk + 0x64) : 0;
            u32 arr90 = chunk ? mem_read32(ctx, chunk + 0x90) : 0;
            if (tls_draw_trace_enabled() && (++s_chunk_calls <= 20 || s_chunk_calls % 60 == 0)) {
                printf("[TLS 804732DC] SceneChunk #%d chunk=0x%08X st=%u a0=0x%X 4c=0x%X cnt=%u arr=0x%X (lr=0x%08X)\n",
                       s_chunk_calls, chunk, st, a0, c4c, cnt64, arr90, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // 0x80363C10 (GameTask Model Render Entry)
        case 0x80363C10: {
            static int s_gt_model_render = 0;
            if (tls_draw_trace_enabled() && (++s_gt_model_render <= 20 || s_gt_model_render % 100 == 0)) {
                printf("[TLS 80363C10] GameTask::ModelRender #%d obj=0x%08X (lr=0x%08X)\n",
                       s_gt_model_render, ctx->gpr[3], ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // 0x8009DA40 (atn_Model_drawMeshNode; record copy path; block entry) - reticle source trace, 27cn 68
        case 0x8009DA40: {
            static int s_from = -2, s_hits = 0;
            if (s_from == -2) { const char* e = getenv("TLS_RETICLE_SOURCE_TRACE"); s_from = e ? atoi(e) : -1; }
            if (s_from >= 0 && g_runner_current_frame >= s_from && s_hits < 40) {
                u32 r28 = ctx->gpr[28], r31 = ctx->gpr[31];
                u32 hud = mem_read32(ctx, 0x8087EFB4);
                u32 cnt = hud ? mem_read32(ctx, hud + 0x895C) : 0xFFFFFFFFu;
                if (hud && (cnt == 78u || r31 == 0u)) { // record 78 = 0x80D2D068 (HUD+0x8960+78*0x4C)
                    u32 mode = resolve_guest_pointer(ctx, r28) ? mem_read32(ctx, r28 + 4) : 0xFFFFFFFFu;
                    u32 m54 = resolve_guest_pointer(ctx, r28) ? mem_read32(ctx, r28 + 0x54) : 0xFFFFFFFFu;
                    u32 stack64 = ctx->gpr[1] ? mem_read32(ctx, ctx->gpr[1] + 0x64) : 0;
                    s_hits++;
                    printf("[ReticleSource] frame=%d hud=0x%08X cnt=%u r28=0x%08X mode=%u r28_54=0x%08X r31=0x%08X stack64=0x%08X r24=0x%08X r24_8=0x%08X r25=0x%08X r25_4=0x%08X\n",
                           g_runner_current_frame, hud, cnt, r28, mode, m54, r31, stack64,
                           ctx->gpr[24], ctx->gpr[24] ? mem_read32(ctx, ctx->gpr[24] + 8) : 0,
                           ctx->gpr[25], ctx->gpr[25] ? mem_read32(ctx, ctx->gpr[25] + 4) : 0);
                    fflush(stdout);
                }
            }
            return 0; // Run original code
        }

        // 0x800902C0 (radar_addBlipEntry) - diagnostic guard, see 27cn 66
        case 0x800902C0: {
            static int s_radar_guard_from = -2;
            static int s_radar_guard_hits = 0;
            if (s_radar_guard_from == -2) {
                const char* e = getenv("TLS_RADAR_GUARD");
                s_radar_guard_from = e ? atoi(e) : -1;
            }
            if (s_radar_guard_from >= 0 && g_runner_current_frame >= s_radar_guard_from) {
                s_radar_guard_hits++;
                if (s_radar_guard_hits <= 20 || (s_radar_guard_hits % 1000) == 0) {
                    printf("[RadarGuard] frame=%d hit=%d r3=0x%08X lr=0x%08X\n",
                           g_runner_current_frame, s_radar_guard_hits, ctx->gpr[3], ctx->lr);
                    fflush(stdout);
                }
                ctx->pc = ctx->lr;
                return 1; // guard: skip the stale radar model/node walk
            }
            return 0; // Run original code
        }

        // 0x8009DE60 (DrawMeshPacket)
        case 0x8009DE60: {
            static int s_draw_pkt = 0;
            /* Phase 6 (2026-12-26, session 48): the field stalls at event 403's start because this
             * function walks r26 = *(record+0x1C) as a 12-byte GXSetArray list and the list pointer
             * is zero for one reticle record at f4 437. The walk then reads from address 0 and never
             * sees the 0xFF terminator. TLS_RETICLE_ZERO_GUARD=1 is a gated diagnostic: return
             * immediately when the record is non-null and its list pointer is zero, so the event can
             * be followed past state 6. Default OFF; the guard only logs/skips that one condition. */
            static int s_zero_guard = -1;
            static int s_zero_guard_hits = 0;
            if (s_zero_guard < 0) s_zero_guard = getenv("TLS_RETICLE_ZERO_GUARD") ? 1 : 0;
            if (s_zero_guard) {
                u32 rec = ctx->gpr[3];
                u32 list = rec ? mem_read32(ctx, rec + 0x1Cu) : 0u;
                if (rec && list == 0u) {
                    s_zero_guard_hits++;
                    if (s_zero_guard_hits <= 20 || (s_zero_guard_hits % 1000) == 0) {
                        printf("[ReticleZeroGuard] frame=%d hit=%d rec=0x%08X r4=0x%08X r5=0x%08X lr=0x%08X\n",
                               g_runner_current_frame, s_zero_guard_hits, rec, ctx->gpr[4],
                               ctx->gpr[5], ctx->lr);
                        fflush(stdout);
                    }
                    ctx->pc = ctx->lr;
                    return 1; // guard: skip the zero-list walk
                }
            }
            if (tls_draw_trace_enabled() && (++s_draw_pkt <= 20 || s_draw_pkt % 100 == 0)) {
                printf("[TLS 8009DE60] DrawMeshPacket #%d pkt=0x%08X (lr=0x%08X)\n",
                       s_draw_pkt, ctx->gpr[3], ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // 0x80615560 (GXCopyTex) - trace the character-texture bake's destination, 27cn 70
        case 0x80615560: {
            /* Read-only trace (default OFF): the bake at tex_bakeCharacterTexture 0x800D7278 calls
             * GXCopyTex with lr=0x800D74D8. Log its destination pointer (r3) so the model memory
             * 0x91D8D550.. can be matched against the copy that zeros +0x38 / the node array. */
            static int s_trace_from = -2;
            static int s_trace_hits = 0;
            if (s_trace_from == -2) {
                const char* e = getenv("TLS_GXCOPYTEX_TRACE");
                s_trace_from = e ? atoi(e) : -1;
            }
            if (s_trace_from >= 0 && g_runner_current_frame >= s_trace_from &&
                ctx->lr >= 0x800D7278u && ctx->lr < 0x800D7760u) {
                s_trace_hits++;
                if (s_trace_hits <= 100) {
                    printf("[GXCopyTexBake] frame=%d hit=%d dest=0x%08X clear=%u lr=0x%08X\n",
                           g_runner_current_frame, s_trace_hits, ctx->gpr[3], ctx->gpr[4], ctx->lr);
                    fflush(stdout);
                }
            }
            return 0; // Run original code
        }

        // 0x80618030 (GXCallDisplayList)
        case 0x80618030: {
            static int s_gx_cdl = 0;
            static int s_gx_cdl_large = 0;
            u32 list = ctx->gpr[3];
            u32 size = ctx->gpr[4];
            if (size > 64) {
                if (tls_draw_trace_enabled() && (++s_gx_cdl_large <= 30 || s_gx_cdl_large % 50 == 0)) {
                    const u8* ptr = (const u8*)resolve_guest_pointer(ctx, list);
                    printf("[TLS GXCallDisplayList] LARGE DL #%d list=0x%08X size=%u (lr=0x%08X)",
                           s_gx_cdl_large, list, size, ctx->lr);
                    if (ptr) {
                        printf(" bytes: %02X %02X %02X %02X %02X %02X %02X %02X\n",
                               ptr[0], ptr[1], ptr[2], ptr[3], ptr[4], ptr[5], ptr[6], ptr[7]);
                    } else {
                        printf("\n");
                    }
                    fflush(stdout);
                }
            } else if (tls_draw_trace_enabled() && (++s_gx_cdl <= 10 || s_gx_cdl % 200 == 0)) {
                printf("[TLS GXCallDisplayList] #%d list=0x%08X size=%u (lr=0x%08X)\n",
                       s_gx_cdl, list, size, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // 0x8046E058 (SceneTask::Draw)
        case 0x8046E058: {
            static int s_scene_draws = 0;
            u32 scene = ctx->gpr[3];
            u32 r3ee0 = scene ? mem_read32(ctx, scene + 0x3EE0) : 0;
            u32 r3ee0_flags = r3ee0 ? mem_read32(ctx, r3ee0 + 0x38) : 0;
            u32 count48 = scene ? mem_read32(ctx, scene + 0x48) : 0;
            if (tls_draw_trace_enabled() && (++s_scene_draws <= 5 || s_scene_draws % 60 == 0)) {
                printf("[TLS SceneTask] Draw #%d scene=0x%08X 3ee0=0x%08X (flags=0x%08X) count48=%u (lr=0x%08X)\n",
                       s_scene_draws, scene, r3ee0, r3ee0_flags, count48, ctx->lr);
                if (s_scene_draws == 5 && scene && count48 > 0) {
                    for (u32 i = 0; i < 20 && i < count48; ++i) {
                        u32 elem = mem_read32(ctx, scene + 0x4C + i * 4);
                        u32 vtbl = elem ? mem_read32(ctx, elem) : 0;
                        u32 m_ptr = elem ? mem_read32(ctx, elem + 4) : 0;
                        u32 e4c = elem ? mem_read32(ctx, elem + 0x4C) : 0;
                        u32 e5c = elem ? mem_read32(ctx, elem + 0x5C) : 0;
                        const char* name = elem ? (const char*)resolve_guest_pointer(ctx, elem + 6) : "";
                        printf("    elem[%u]=0x%08X name='%s' vtbl=0x%08X 4c=%u 5c=0x%08X\n",
                               i, elem, name ? name : "", vtbl, e4c, e5c);
                    }
                }
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // 0x8036CC90 (GameTask::DrawScene)
        case 0x8036CC90: {
            static int s_cc90_calls = 0;
            u32 task = ctx->gpr[3];
            u32 r868 = task ? mem_read32(ctx, task + 0x868) : 0;
            u32 r56d4 = task ? mem_read32(ctx, task + 0x56d4) : 0;
            u32 f8a0 = mem_read32(ctx, 0x8087F8A0);
            u32 t48 = f8a0 ? mem_read32(ctx, f8a0 + 0x48) : 0;
            u32 t48_flags = t48 ? mem_read32(ctx, t48 + 0x38) : 0;
            if (tls_draw_trace_enabled() && (++s_cc90_calls <= 10 || s_cc90_calls % 60 == 0)) {
                printf("[TLS 8036CC90] DrawScene #%d task=0x%08X 868=%u 56d4=0x%08X t48=0x%08X flags=0x%08X (lr=0x%08X)\n",
                       s_cc90_calls, task, r868, r56d4, t48, t48_flags, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // 0x800E4278 (Scene/Model Render pass from GameTask)
        case 0x800E4278: {
            static int s_e4278_calls = 0;
            if (tls_draw_trace_enabled() && (++s_e4278_calls <= 10 || s_e4278_calls % 60 == 0)) {
                printf("[TLS 800E4278] Render call #%d r3=0x%08X r4=0x%08X (lr=0x%08X)\n",
                       s_e4278_calls, ctx->gpr[3], ctx->gpr[4], ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // SceneManager::Init (0x80487184)
        case 0x80487184: {
            static int s_sm_init_calls = 0;
            u32 sm = ctx->gpr[3];
            u32 t1 = sm ? mem_read32(ctx, sm + 0x1A7C) : 0;
            u32 t2 = sm ? mem_read32(ctx, sm + 0x1A80) : 0;
            u32 t3 = sm ? mem_read32(ctx, sm + 0x1AA8) : 0;
            u32 t4 = sm ? mem_read32(ctx, sm + 0x1A9C) : 0;
            u32 f1 = t1 ? mem_read32(ctx, t1 + 0x38) : 0;
            u32 f2 = t2 ? mem_read32(ctx, t2 + 0x38) : 0;
            u32 f3 = t3 ? mem_read32(ctx, t3 + 0x38) : 0;
            u32 f4 = t4 ? mem_read32(ctx, t4 + 0x38) : 0;
            if (tls_draw_trace_enabled() && (++s_sm_init_calls <= 20 || s_sm_init_calls % 60 == 0)) {
                printf("[TLS SceneManager::Init] #%d sm=0x%08X t1=0x%08X(f=0x%X) t2=0x%08X(f=0x%X) t3=0x%08X(f=0x%X) t4=0x%08X(f=0x%X)\n",
                       s_sm_init_calls, sm, t1, f1, t2, f2, t3, f3, t4, f4);
                fflush(stdout);
            }
            return 0; // Run original code
        }



        // SequenceManager::UnregisterTask (0x800C37E4)
        case 0x800C37E4: {
            u32 mgr = ctx->gpr[3];
            u32 task = ctx->gpr[4];
            u32 active_task = mgr ? mem_read32(ctx, mgr + 72) : 0;
            printf("[TLS SequenceManager] UnregisterTask mgr=0x%08X task=0x%08X (active=0x%08X, lr=0x%08X)\n",
                   mgr, task, active_task, ctx->lr);
            fflush(stdout);
            return 0; // Run original code
        }

        // CreateNewTitleTask (0x80531ED4)
        case 0x80531ED4: {
            printf("[TLS CreateNewTitleTask] Called! factory=0x%08X mgr=0x%08X (lr=0x%08X)\n",
                   ctx->gpr[3], ctx->gpr[4], ctx->lr);
            fflush(stdout);
            return 0; // Run original code
        }

        // OSFatal (0x805F03C0)
        case 0x805F03C0: {
            u32 fg = ctx->gpr[3];
            u32 bg = ctx->gpr[4];
            u32 msg_ptr = ctx->gpr[5];
            const char* msg = msg_ptr ? (const char*)resolve_guest_pointer(ctx, msg_ptr) : "<null>";
            printf("\n=============================================================\n");
            printf("[TLS OSFatal] FATAL ERROR TRIGGERED!\n");
            printf("  Message: %s\n", msg ? msg : "<null>");
            printf("  Caller LR: 0x%08X\n", ctx->lr);
            printf("=============================================================\n\n");
            fflush(stdout);
            ctx->pc = ctx->lr;
            return 1; // Do not hang in infinite loop
        }

        // SequenceManager::SetNextSequence (0x80572B70)
        case 0x80572B70: {
            /* The guest function ignores its r3: it reads the manager from r13-26368 and
             * stores a name->id lookup into manager->[80]. Print that manager (not the
             * caller's r3) plus the guest frame, so a handover can be placed on the
             * timeline - title mode 25 asks for 'Game' here at frame 1728 (5c.25). */
            const char* name = (const char*)resolve_guest_pointer(ctx, ctx->gpr[4]);
            extern int g_runner_current_frame;
            u32 mgr = mem_read32(ctx, ctx->gpr[13] - 26368u);
            printf("[TLS Sequence] SetNextSequence('%s') mgr=0x%08X frame=%d (lr=0x%08X)\n",
                   name ? name : "<null>", mgr, g_runner_current_frame, ctx->lr);
            fflush(stdout);
            return 0; // Run original code
        }

        // BootTask::Update (0x8010F720)
        case 0x8010F720: {
            static int s_boot_updates = 0;
            if (tls_draw_trace_enabled() && (++s_boot_updates <= 10 || s_boot_updates % 60 == 0)) {
                u32 timer_raw = mem_read32(ctx, ctx->gpr[3] + 0x94);
                float timer_val;
                memcpy(&timer_val, &timer_raw, 4);
                printf("[TLS BootTask] Update #%d task=0x%08X timer=%.2f (+4=0x%08X)\n",
                       s_boot_updates, ctx->gpr[3], timer_val, mem_read32(ctx, ctx->gpr[3] + 4));
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // StrapTask::Init (0x805A6370)
        case 0x805A6370: {
            printf("[TLS StrapTask] Init! task=0x%08X (lr=0x%08X)\n", ctx->gpr[3], ctx->lr);
            fflush(stdout);
            return 0;
        }

        // StrapTask::IsReady (0x805A6404)
        case 0x805A6404: {
            static int s_strap_ready_calls = 0;
            if (tls_draw_trace_enabled() && (++s_strap_ready_calls <= 5 || s_strap_ready_calls % 30 == 0)) {
                printf("[TLS StrapTask] IsReady #%d task=0x%08X (lr=0x%08X)\n",
                       s_strap_ready_calls, ctx->gpr[3], ctx->lr);
                fflush(stdout);
            }
            return 0;
        }

        // StrapTask::Update (0x805A646C)
        case 0x805A646C: {
            u32 task = ctx->gpr[3];
            static int s_strap_updates = 0;
            s_strap_updates++;
            if (task) {
                u32 st = mem_read32(ctx, task + 0x48);
                u32 timer = mem_read32(ctx, task + 0x50);
                if (st == 0 && timer >= 60) {
                    // Smoothly transition from strap screen into title screen after 1 second
                    mem_write32(ctx, task + 0x48, 2);
                    mem_write32(ctx, task + 0x4C, 0);
                    printf("[TLS StrapTask] Auto-advancing past strap screen into Title (timer=%u)\n", timer);
                    fflush(stdout);
                }
            }
            if (s_strap_updates <= 5 || s_strap_updates % 60 == 0) {
                u32 st = task ? mem_read32(ctx, task + 0x48) : 0;
                u32 timer = task ? mem_read32(ctx, task + 0x50) : 0;
                printf("[TLS StrapTask] Update #%d task=0x%08X st=%u timer=%u/600\n",
                       s_strap_updates, task, st, timer);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // NewTitleTask constructor (0x80531F48)
        case 0x80531F48: {
            printf("[TLS NewTitleTask] Constructor task=0x%08X arg4=0x%08X arg5=0x%08X (lr=0x%08X)\n",
                   ctx->gpr[3], ctx->gpr[4], ctx->gpr[5], ctx->lr);
            fflush(stdout);
            return 0;
        }

        // NewTitleTask::Init (0x805327B4)
        case 0x805327B4: {
            printf("[TLS NewTitleTask] Init! task=0x%08X (lr=0x%08X)\n", ctx->gpr[3], ctx->lr);
            fflush(stdout);
            return 0;
        }

        // NewTitleTask::IsReady (0x80532ABC)
        case 0x80532ABC: {
            static int s_title_ready_calls = 0;
            if (tls_draw_trace_enabled() && (++s_title_ready_calls <= 10 || s_title_ready_calls % 30 == 0)) {
                u32 task = ctx->gpr[3];
                u32 state = task ? mem_read32(ctx, task + 680) : 0;
                u32 req438 = task ? mem_read32(ctx, task + 0x438) : 0;
                u32 req43c = task ? mem_read32(ctx, task + 0x43C) : 0;
                u8 st43c = req43c ? mem_read8(ctx, req43c + 4) : 0;
                u32 req290_4 = task ? mem_read32(ctx, task + 0x294) : 0;
                u32 req290_8 = task ? mem_read32(ctx, task + 0x298) : 0;
                u8 st290 = req290_8 ? mem_read8(ctx, req290_8 + 4) : 0;
                u32 req29c_4 = task ? mem_read32(ctx, task + 0x2A0) : 0;
                u32 req29c_8 = task ? mem_read32(ctx, task + 0x2A4) : 0;
                u8 st29c = req29c_8 ? mem_read8(ctx, req29c_8 + 4) : 0;
                u32 c310c_mgr = mem_read32(ctx, 0x8087EE90);
                u32 t_cnt = c310c_mgr ? mem_read32(ctx, c310c_mgr + 0x394) : 0;
                printf("[TLS NewTitleTask] IsReady #%d task=0x%08X state=%u | 438=[%08X,%08X st=%u] 290=[%08X,%08X st=%u] 29c=[%08X,%08X st=%u] c310c_mgr=%08X cnt=%u\n",
                       s_title_ready_calls, task, state, req438, req43c, st43c,
                       req290_4, req290_8, st290, req29c_4, req29c_8, st29c, c310c_mgr, t_cnt);
                fflush(stdout);
            }
            return 0;
        }

        // fn_8009076C (Model::UpdateNodeMatrices)
        case 0x8009076C: {
            u32 model = ctx->gpr[3];
            if (!resolve_guest_pointer(ctx, model)) {
                ctx->pc = ctx->lr;
                return 1;
            }
            u32 hint = mem_read32(ctx, model + 0x50);
            u32 sub_m = model + hint * 0x18;
            u32 container = resolve_guest_pointer(ctx, sub_m) ? mem_read32(ctx, sub_m + 0x16C) : 0;
            if (!resolve_guest_pointer(ctx, container)) {
                ctx->pc = ctx->lr;
                return 1;
            }
            return 0; // Run original code
        }

        // fn_80091CFC (Model::FindBoneIndex)
        case 0x80091CFC: {
            u32 model = ctx->gpr[3];
            u32 name_ptr = ctx->gpr[4];
            const char* name = (const char*)resolve_guest_pointer(ctx, name_ptr);
            u32 container = resolve_guest_pointer(ctx, model) ? mem_read32(ctx, model + 0x16C) : 0;
            u32 count = resolve_guest_pointer(ctx, container) ? mem_read32(ctx, container + 0x44) : 0;
            static int s_fbi_calls = 0;
            if (++s_fbi_calls <= 20 || s_fbi_calls % 100 == 0 || count > 512) {
                printf("[TLS Model] FindBoneIndex #%d model=0x%08X name='%s' container=0x%08X count=%u (lr=0x%08X)\n",
                       s_fbi_calls, model, name ? name : "(null)", container, count, ctx->lr);
                fflush(stdout);
            }
            if (!resolve_guest_pointer(ctx, container) || count > 512) {
                ctx->gpr[3] = 0xFFFFFFFF; // bone not found (-1)
                ctx->pc = ctx->lr;
                return 1;
            }
            return 0; // Run original code
        }

        // fn_80092814 (Model::FindNodeIndexByName(model, name, index_hint))
        case 0x80092814: {
            u32 model = ctx->gpr[3];
            u32 name_ptr = ctx->gpr[4];
            u32 hint = ctx->gpr[5];
            const char* name = (const char*)resolve_guest_pointer(ctx, name_ptr);
            u32 sub_model = model + hint * 0x18;
            u32 container = resolve_guest_pointer(ctx, sub_model) ? mem_read32(ctx, sub_model + 0x16C) : 0;
            u32 count = resolve_guest_pointer(ctx, container) ? mem_read32(ctx, container + 0x44) : 0;
            static int s_814_calls = 0;
            if (++s_814_calls <= 20 || s_814_calls % 100 == 0 || count > 512) {
                printf("[TLS Model] FindNodeIndexByName #%d model=0x%08X name='%s' hint=%u container=0x%08X count=%u (lr=0x%08X)\n",
                       s_814_calls, model, name ? name : "(null)", hint, container, count, ctx->lr);
                fflush(stdout);
            }
            if (!resolve_guest_pointer(ctx, container) || count > 512) {
                ctx->gpr[3] = 0xFFFFFFFF; // node not found (-1)
                ctx->pc = ctx->lr;
                return 1;
            }
            return 0; // Run original code
        }

        // fn_800928B0 (Model::FindNodeIndexByHash(model, hash, index_hint))
        case 0x800928B0: {
            u32 model = ctx->gpr[3];
            u32 hash = ctx->gpr[4];
            u32 hint = ctx->gpr[5];
            u32 sub_model = model + hint * 0x18;
            u32 container = resolve_guest_pointer(ctx, sub_model) ? mem_read32(ctx, sub_model + 0x16C) : 0;
            u32 count = resolve_guest_pointer(ctx, container) ? mem_read32(ctx, container + 0x44) : 0;
            if (!resolve_guest_pointer(ctx, container) || count > 512) {
                ctx->gpr[3] = 0xFFFFFFFF; // node not found (-1)
                ctx->pc = ctx->lr;
                return 1;
            }
            return 0; // Run original code
        }

        // fn_80093F58 (Model::AddNode)
        case 0x80093F58: {
            return 0; // Run original code naturally
        }

        // fn_8009A584 / fn_8009A5A8 (Model::CalculateWorldMatrices)
        case 0x8009A584:
        case 0x8009A5A8: {
            u32 param_struct = ctx->gpr[3];
            u32 container = resolve_guest_pointer(ctx, param_struct) ? mem_read32(ctx, param_struct) : 0;
            u32 count = resolve_guest_pointer(ctx, container) ? mem_read32(ctx, container + 0x44) : 0;
            if (!resolve_guest_pointer(ctx, container) || count == 0 || count > 512) {
                // No nodes to calculate world matrices for; return safely
                ctx->pc = ctx->lr;
                return 1;
            }
            /* 27cn 66: a node-array slot can be overwritten by an event texture bake while the
             * model is still being updated. TLS_NODE_ZERO_GUARD=1 is a targeted diagnostic: skip
             * this model's world-matrix walk only when a 0 sits inside its node-pointer array. */
            static int s_node_zero_guard = -1;
            static int s_node_zero_hits = 0;
            if (s_node_zero_guard < 0) s_node_zero_guard = getenv("TLS_NODE_ZERO_GUARD") ? 1 : 0;
            if (s_node_zero_guard) {
                u32 array = resolve_guest_pointer(ctx, container) ? mem_read32(ctx, container + 0x48) : 0;
                int zero = 0;
                u32 zero_idx = 0;
                if (array && resolve_guest_pointer(ctx, array)) {
                    for (u32 i = 0; i < count; i++) {
                        if (mem_read32(ctx, array + 4u * i) == 0) { zero = 1; zero_idx = i; break; }
                    }
                }
                if (zero) {
                    s_node_zero_hits++;
                    if (s_node_zero_hits <= 20 || (s_node_zero_hits % 1000) == 0) {
                        printf("[NodeZeroGuard] frame=%d hit=%d model=0x%08X count=%u array=0x%08X firstZero=%u lr=0x%08X\n",
                               g_runner_current_frame, s_node_zero_hits, container, count, array,
                               zero_idx, ctx->lr);
                        fflush(stdout);
                    }
                    ctx->pc = ctx->lr;
                    return 1;
                }
            }
            return 0; // Run original code
        }

        // fn_8013655C (CharaTask readiness check)
        case 0x8013655C: {
            u32 task = ctx->gpr[3];
            static int s_655c_calls = 0;
            u32 st_ac = resolve_guest_pointer(ctx, task) ? mem_read32(ctx, task + 0xAC) : 0;
            if (tls_draw_trace_enabled() && (++s_655c_calls <= 20 || s_655c_calls % 60 == 0)) {
                u32 lh1 = task + 0x84;
                u32 lh2 = task + 0xA4;
                u32 req1 = resolve_guest_pointer(ctx, task) ? mem_read32(ctx, lh1 + 4) : 0;
                u32 req2 = resolve_guest_pointer(ctx, task) ? mem_read32(ctx, lh2 + 4) : 0;
                u8 st1 = resolve_guest_pointer(ctx, req1) ? mem_read8(ctx, req1 + 4) : 0xFF;
                u8 st2 = resolve_guest_pointer(ctx, req2) ? mem_read8(ctx, req2 + 4) : 0xFF;
                printf("[TLS CharaTask] 8013655C check #%d task=0x%08X (ac=%u, req1=0x%08X st=%u, req2=0x%08X st=%u) (lr=0x%08X)\n",
                       s_655c_calls, task, st_ac, req1, st1, req2, st2, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // fn_800E2DD4 (CharaTask::Init virtual method)
        case 0x800E2DD4: {
            u32 task = ctx->gpr[3];
            u32 f8a0 = mem_read32(ctx, 0x8087F8A0);
            u32 active_chara = f8a0 ? mem_read32(ctx, f8a0 + 0x48) : 0;
            static int s_e2dd4_calls = 0;
            if (++s_e2dd4_calls <= 20 || s_e2dd4_calls % 60 == 0 || task == active_chara) {
                printf("[TLS CharaTask] 800E2DD4 Init #%d task=0x%08X active=0x%08X (lr=0x%08X)\n",
                       s_e2dd4_calls, task, active_chara, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // fn_801EB078 (Spawn / Point of interest distributor)
        case 0x801EB078: {
            u32 obj = ctx->gpr[3];
            if (!resolve_guest_pointer(ctx, obj)) {
                static int s_bypassed_null_78 = 0;
                if (++s_bypassed_null_78 <= 5) {
                    printf("[TLS 801EB078] Bypassed NULL obj=0x%08X (lr=0x%08X)\n", obj, ctx->lr);
                    fflush(stdout);
                }
                ctx->pc = ctx->lr;
                return 1;
            }
            return 0; // Run original code
        }

        // fn_801EB188 (Subsystem element processor)
        case 0x801EB188: {
            u32 obj = ctx->gpr[3];
            if (!resolve_guest_pointer(ctx, obj)) {
                static int s_bypassed_null_188 = 0;
                if (++s_bypassed_null_188 <= 5) {
                    printf("[TLS 801EB188] Bypassed NULL obj=0x%08X (lr=0x%08X)\n", obj, ctx->lr);
                    fflush(stdout);
                }
                ctx->pc = ctx->lr;
                return 1;
            }
            return 0; // Run original code
        }

        // fn_803C0F48 (Scene camera / viewport setup)
        case 0x803C0F48: {
            u32 obj = ctx->gpr[3];
            u32 cam_id = ctx->gpr[4];
            u32 count = resolve_guest_pointer(ctx, obj) ? mem_read32(ctx, obj + 120) : 0;
            u32 arr = resolve_guest_pointer(ctx, obj) ? mem_read32(ctx, obj + 124) : 0;
            static int s_3c0f48_calls = 0;
            if (tls_draw_trace_enabled() && (++s_3c0f48_calls <= 20 || s_3c0f48_calls % 60 == 0)) {
                printf("[TLS 803C0F48] #%d obj=0x%08X cam_id=%u count=%u arr=0x%08X (lr=0x%08X)\n",
                       s_3c0f48_calls, obj, cam_id, count, arr, ctx->lr);
                fflush(stdout);
            }
            if (!resolve_guest_pointer(ctx, obj)) {
                ctx->pc = ctx->lr;
                return 1;
            }
            return 0; // Run original code
        }

        // fn_80367A40 (State 3 subsystem setup)
        // fn_801F683C (child[0] of child[9] Init method)
        case 0x801F683C: {
            u32 task = ctx->gpr[3];
            u32 r4 = task ? mem_read32(ctx, task + 72) : 0;
            if (resolve_guest_pointer(ctx, r4)) {
                u32 cur_flg = mem_read32(ctx, r4 + 56);
                if ((cur_flg & 2) == 0) {
                    // Mark background resource task ready (set bit 1)
                    mem_write32(ctx, r4 + 56, cur_flg | 2);
                }
            }
            u32 flg = r4 ? mem_read32(ctx, r4 + 56) : 0xFFFFFFFF;
            static int s_1f683c_calls = 0;
            if (tls_draw_trace_enabled() && (++s_1f683c_calls <= 10 || s_1f683c_calls % 60 == 0)) {
                printf("[TLS 801F683C] #%d task=0x%08X r4=0x%08X (flg=0x%08X) -> completed\n", s_1f683c_calls, task, r4, flg);
                fflush(stdout);
            }
            return 0; // Run original code which will now call 0x800D246C, set 0x4 on r4, and return 1!
        }

        // fn_803EC91C
        case 0x803EC91C: {
            u32 task = ctx->gpr[3];
            u32 st68 = task ? mem_read32(ctx, task + 0x68) : 0;
            static int s_c91c_calls = 0;
            if (tls_draw_trace_enabled() && (++s_c91c_calls <= 10 || s_c91c_calls % 30 == 0)) {
                printf("[TLS 803EC91C] #%d task=0x%08X st68=%u lr=0x%08X\n", s_c91c_calls, task, st68, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // fn_8044E1BC
        case 0x8044E1BC: {
            u32 arg = ctx->gpr[3];
            static int s_e1bc_calls = 0;
            if (tls_draw_trace_enabled() && (++s_e1bc_calls <= 5 || s_e1bc_calls % 30 == 0)) {
                u32 mgr = mem_read32(ctx, 0x8087F4F8);
                u32 cnt48 = mgr ? mem_read32(ctx, mgr + 0x48) : 0;
                u32 arr50 = mgr ? mem_read32(ctx, mgr + 0x50) : 0;
                printf("[TLS 8044E1BC] #%d arg=0x%08X mgr=0x%08X cnt48=%u (arr=0x%08X)\n", s_e1bc_calls, arg, mgr, cnt48, arr50);
                if (arr50) {
                    for (u32 g = 0; g < cnt48; g++) {
                        u32 grp = arr50 + g * 0x84;
                        u32 m_cnt = mem_read32(ctx, grp + 0x40);
                        for (u32 m = 0; m < m_cnt; m++) {
                            u32 mdl = mem_read32(ctx, grp + 0x44 + m * 4);
                            if (mdl) {
                                u32 f38 = mem_read32(ctx, mdl + 0x38);
                                if ((f38 & 2) == 0) {
                                    u32 name_p = mem_read32(ctx, mdl + 4);
                                    const char* name = name_p ? (const char*)resolve_guest_pointer(ctx, name_p) : "";
                                    u32 vt = mem_read32(ctx, mdl);
                                    u32 rdy = vt ? mem_read32(ctx, vt + 12) : 0;
                                    u32 p14 = mem_read32(ctx, mdl + 0x14);
                                    u32 p18 = mem_read32(ctx, mdl + 0x18);
                                    u32 p1c = mem_read32(ctx, mdl + 0x1C);
                                    printf("     grp[%u] mdl[%u]=0x%08X ('%s') NOT READY: f38=0x%X vt=0x%X(rdy=0x%X) p14=0x%X p18=0x%X p1c=0x%X\n",
                                           g, m, mdl, name ? name : "", f38, vt, rdy, p14, p18, p1c);
                                }
                            }
                        }
                    }
                }
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // fn_804095F0 (GimmickTask::IsReady)
        case 0x804095F0: {
            u32 task = ctx->gpr[3];
            u32 st68 = task ? mem_read32(ctx, task + 0x68) : 0;
            u32 req60 = task ? mem_read32(ctx, task + 0x60) : 0;
            u32 req64 = task ? mem_read32(ctx, task + 0x64) : 0;
            u8 st64 = req64 ? mem_read8(ctx, req64 + 4) : 0;
            u32 cnt19c = task ? mem_read32(ctx, task + 0x19C + 4) : 0;
            u32 task_e4 = task ? mem_read32(ctx, task + 0xE4) : 0;
            u32 flg_e4 = task_e4 ? mem_read32(ctx, task_e4 + 0x38) : 0;
            static int s_4095f0_calls = 0;
            if (tls_draw_trace_enabled() && (++s_4095f0_calls <= 10 || s_4095f0_calls % 30 == 0)) {
                printf("[TLS 804095F0 GimmickTask] IsReady #%d task=0x%08X st68=%u 64_st=%u 19c_cnt=%u e4=0x%08X (f38=0x%X) lr=0x%08X\n",
                       s_4095f0_calls, task, st68, st64, cnt19c, task_e4, flg_e4, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // fn_80219558 (Subsystem ID lookup)
        case 0x80219558: {
            static int s_219558_calls = 0;
            s_219558_calls++;
            if (ctx->lr == 0x80367D6C) {
                u32 node = ctx->gpr[26];
                u32 next = (node >= 0x80000000 && node < 0x82000000) ? mem_read32(ctx, node + 5292) : 0;
                if (s_219558_calls == 5) {
                    printf("[TLS 80219558] Memory around node 0x%08X + 5292:\n", node);
                    for (int off = 5260; off <= 5320; off += 4) {
                        u32 val = (node + off < 0x82000000) ? mem_read32(ctx, node + off) : 0;
                        printf("  +%d (0x%X): 0x%08X\n", off, off, val);
                    }
                    fflush(stdout);
                }
                if (s_219558_calls <= 25 || s_219558_calls % 100 == 0) {
                    printf("[TLS 80219558] #%d node=0x%08X id=%u next=0x%08X\n", s_219558_calls, node, ctx->gpr[3], next);
                    fflush(stdout);
                }
            } else if (s_219558_calls <= 5) {
                printf("[TLS 80219558] #%d id=%u (lr=0x%08X)\n", s_219558_calls, ctx->gpr[3], ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }


        case 0x80470528: {
            u32 ptr = ctx->gpr[3];
            if (resolve_guest_pointer(ctx, ptr) && (ptr & 3) == 0) {
                u32 obj = mem_read32(ctx, ptr);
                if (resolve_guest_pointer(ctx, obj) && (obj & 3) == 0) {
                    u32 ref = mem_read32(ctx, obj + 0x2C);
                    if (ref > 0) {
                        mem_write32(ctx, obj + 0x2C, ref - 1);
                    }
                }
                mem_write32(ctx, ptr, 0);
            }
            ctx->pc = ctx->lr;
            return 1;
        }

        // fn_803B8D3C (Async loader / task progress check)
        case 0x803B8D3C: {
            static int s_8d3c_calls = 0;
            u32 obj = ctx->gpr[3];
            u8 v340 = obj ? mem_read8(ctx, obj + 340) : 0xFF;
            u32 mgr = mem_read32(ctx, 0x8087EC48);
            u32 m348 = mgr ? mem_read32(ctx, mgr + 348) : 0;
            if (tls_draw_trace_enabled() && (++s_8d3c_calls <= 10 || s_8d3c_calls % 60 == 0)) {
                printf("[TLS 803B8D3C] #%d obj=0x%08X (v340=%u) mgr=0x%08X (m348=%u) (lr=0x%08X)\n",
                       s_8d3c_calls, obj, v340, mgr, m348, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // Task::Update for 0x80E93220 (0x800A2DE0)
        case 0x800A2DE0: {
            u32 obj = ctx->gpr[3];
            u32 state = obj ? mem_read32(ctx, obj + 348) : 0;
            static int s_2de0_calls = 0;
            if (++s_2de0_calls <= 5 || s_2de0_calls % 60 == 0 || state != 0) {
                printf("[TLS 800A2DE0] Update #%d obj=0x%08X state=+348=%u (lr=0x%08X)\n",
                       s_2de0_calls, obj, state, ctx->lr);
                fflush(stdout);
            }
            /* 5c.41: fn_800A2DE0 dispatches on mgr+348 through a 26-entry pointer
             * table at 0x807789D8 (`lwzx` then `bctr`). Only entry 1 is non-zero in
             * the static image, so the table is filled at run time - and 0x800A2E18
             * is mid-block, where a hook never fires (a probe only fires at a branch
             * target or a bl return address). Read the entry here instead, where the
             * state is already loaded and the dispatch is certain to follow. */
            if (tls_nand_probe_on()) {
                static u32 s_tab_dumped = 0;
                if (!s_tab_dumped && obj) {
                    s_tab_dumped = 1;
                    printf("[TLS StateTab] table@0x807789D8 (non-zero entries):\n");
                    for (u32 st = 0; st < 26; st++) {
                        u32 h = mem_read32(ctx, 0x807789D8 + st * 4);
                        if (h) printf("  state %2u -> 0x%08X\n", st, h);
                    }
                    printf("[TLS StateTab] current state=%u -> handler=0x%08X\n", state,
                           mem_read32(ctx, 0x807789D8 + (state < 26 ? state : 0) * 4));
                    fflush(stdout);
                }
            }
            return 0; // Run original code
        }

        // fn_80620220 (NANDPrivateOpen async wrapper) / fn_80620250 (its body)
        //
        // These used to answer for the guest: write 0 to gpr[6], enqueue gpr[8]
        // with result 0. That is fabricated *state*: it told the save loader that
        // the save file was opened successfully when nothing had been opened, so
        // the loader went on to read a file that does not exist and the title
        // ended up declaring the (absent) save data corrupt. The real body is not
        // an IOS call at all - it is SDK code that resolves the path and then
        // calls ISFS_OpenAsync/CreateFile, which land on our HLE'd IOS_* entries
        // further down this switch, where the honest answer already exists
        // ("no such file" for a fresh console). Run it.
        case 0x80620220:
        case 0x80620250: {
            if (tls_nand_probe_on()) {
                char msg[320];
                int n = snprintf(msg, sizeof(msg),
                                 "NANDPrivateOpen%s r3=0x%08X r4=0x%08X r5=%u r6=0x%08X r7=0x%08X r8=0x%08X r9=0x%08X",
                                 (address == 0x80620220u) ? "Async" : " (body)",
                                 ctx->gpr[3], ctx->gpr[4], ctx->gpr[5], ctx->gpr[6],
                                 ctx->gpr[7], ctx->gpr[8], ctx->gpr[9]);
                if (n > 0 && n < (int)sizeof(msg) - 8 && ctx->gpr[3] >= 0x80000000u &&
                    ctx->gpr[3] < 0x94000000u && resolve_guest_pointer(ctx, ctx->gpr[3])) {
                    char path[64];
                    u32 pa = ctx->gpr[3];
                    for (int i = 0; i < 63; i++) {
                        u8 c = mem_read8(ctx, pa + (u32)i);
                        path[i] = (char)c;
                        if (!c) break;
                    }
                    path[63] = 0;
                    snprintf(msg + n, sizeof(msg) - n, " path4='%s'", path);
                }
                tls_nand_probe_slot(msg);
            }
            return 0; // Run the guest's own NAND implementation
        }

        // fn_80620BD0 (NANDGetStatus, async)
        //
        // Same story: it used to write a fabricated 1346432-byte length into the
        // caller's status buffer and report success. The real function builds a
        // command block and issues an ISFS ioctl, which our IOS_* HLE answers.
        case 0x80620BD0: {
            if (tls_nand_probe_on()) {
                char msg[256];
                snprintf(msg, sizeof(msg),
                         "NANDGetStatus r3=0x%08X r4=0x%08X r5=0x%08X r6=0x%08X r7=0x%08X lr=0x%08X",
                         ctx->gpr[3], ctx->gpr[4], ctx->gpr[5], ctx->gpr[6], ctx->gpr[7], ctx->lr);
                tls_nand_probe_slot(msg);
            }
            return 0; // Run the guest's own implementation
        }

        // fn_800A4228(mgr, &status): the save manager's "is it finished?" query.
        //
        // The guest's own function is three instructions (handover 5c.38 D):
        //
        //     800A4228  lwz  r5, 0x15C(r3)   ; state
        //               lwz  r3, 0x168(r3)   ; status
        //               neg/or/srwi          ; return (state != 0)
        //               stw  r3, 0(r4)       ; *out = status
        //
        // This replacement answers it for the guest and *writes* 0 into mgr+0x15C.
        // That is a fabrication, and 5c.39 measured exactly what it hides: at the
        // title's query (lr=0x80534C58) the manager is genuinely BUSY - state 7,
        // status 0 - and its own run continues to status 11 (the open of the missing
        // /savedata.dat fails with NAND error -12 -> fn_800A4494 -> 11) before it
        // finishes. Forcing state 0 truncates that machine and sends the title down
        // fn_800A472C's length check instead, which is why message 12 is set.
        //
        // It was kept after measuring the alternative: with the guest's own function
        // the title waits, finishes with status 11, takes mode 9 and shows the MENU
        // with no dialog - and then NEW GAME fades to black and never reaches Game,
        // because the save *create* path needs a NAND the runner does not model yet.
        // Hardware does show this dialog on a fresh NAND (Dolphin run3: title ->
        // save dialog -> NEW GAME -> Chapter 1), so the fabricated answer's *visible*
        // effect coincides with hardware while its mechanism is a lie. Retire it only
        // together with the create/write half of the NAND (handover 5c.39 F).
        /* 5c.42 K: THE fn_800A4228 FABRICATION IS RETIRED.
         *
         * It used to answer for the guest - *out = 0 and mgr->state = 0, i.e. "the
         * save manager is idle and has no error" - regardless of what the manager
         * actually held. With the create path working (5c.42 G-J) the guest's own
         * three instructions are enough, and they are what runs now:
         *     *out = mgr+0x168 (status);  return (mgr+0x15C (state) != 0)
         * so the title waits for the real manager instead of a fabricated "idle".
         * Probe only, then let the guest code execute. */
        case 0x800A4228: {
            static int s_probe = -1, s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_SAVE_PROBE") ? 1 : 0;
            if (s_probe && s_n < 80) {
                u32 mgr = ctx->gpr[3];
                s_n++;
                printf("[TLS SaveCheck] 800A4228 state=%u status=%u lr=0x%08X (guest answer)\n",
                       mgr ? mem_read32(ctx, mgr + 0x15C) : 0,
                       mgr ? mem_read32(ctx, mgr + 0x168) : 0, ctx->lr);
                fflush(stdout);
            }
            return 0; // run the guest's own three instructions
        }

        /* fn_800A500C(mgr, result, op) is the save manager's single completion
         * handler: it stores `op` into mgr+0x15C (the state the title polls) and
         * `result` decides what goes into mgr+0x168 (0 -> "no error", otherwise
         * fn_800A4494(result)). Printing both arguments at every completion shows
         * what the manager actually learned from the NAND layer - in particular
         * whether the -6 our IOS_OpenAsync hands back for a missing file ever
         * reaches it (handover 5c.39). */
        case 0x800A500C: {
            static int s_500c_probe = -1, s_500c_n = 0;
            if (s_500c_probe < 0) s_500c_probe = getenv("TLS_SAVE_PROBE") ? 1 : 0;
            if (s_500c_probe && s_500c_n < 60) {
                s_500c_n++;
                printf("[TLS SaveCheck] 800A500C(mgr=0x%08X result=%d op=%u) lr=0x%08X\n",
                       ctx->gpr[3], (s32)ctx->gpr[4], ctx->gpr[5], ctx->lr);
                fflush(stdout);
            }
            return 0; // Run the guest's own state machine
        }

        // fn_800A472C (Save data status check)
        case 0x800A472C: {
            /* This used to answer for the guest: gpr[3]=1 plus a fabricated length of
             * 1348992 bytes. That is fabricated *state*, and it is why the title's
             * mode 5 (save check) always took the "data problem" branch to mode 9 and
             * then looped back to the title instead of offering NEW GAME (handover
             * 5c.10). The guest's own implementation is small and self-contained:
             *   800A472C  if (fn_8061EF90(mgr + 0x234) == 0) return 1;
             *             *out = fn_800A4494(mgr); return 0;
             * and the NAND/IOS layer underneath it is already HLE'd, so run it. */
            static int s_472c_probe = -1;
            if (s_472c_probe < 0) s_472c_probe = getenv("TLS_SAVE_PROBE") ? 1 : 0;
            if (s_472c_probe) {
                printf("[TLS SaveCheck] fn_800A472C running original (mgr=0x%08X out_len=0x%08X out_err=0x%08X lr=0x%08X)\n",
                       ctx->gpr[3], ctx->gpr[4], ctx->gpr[5], ctx->lr);
                fflush(stdout);
            }
            return 0; // Run the guest's own save-data check
        }

        // The two instructions that decide "no save data (offer to create)" vs
        // "the data is corrupted" in the title's mode-5 save check (handover 5c.34
        // item 2). Read from the DOL, both are *block entries* (a `bl` return address
        // and a branch target), which is what makes them probeable as replacements:
        //
        //   80534C78  bl  0x800A472C            ; save status check
        //   80534C7C  cmpwi r3, 0               ; <- probe A: 0 = "check passed"
        //   80534C80  bc  4,2, 0x80534CA8       ; nonzero -> mode 6 (error/create)
        //   80534CA8  ... bl 0x800A4E08 / 0x803B854C ; expected length
        //   80534CC0  lwz  r3, 120(r1)          ; <- probe B: out_len
        //   80534CC4  lwz  r0, 116(r1)          ;            expected
        //   80534CC8  cmplw r3, r0
        //   80534CCC  bc  12,2, 0x80534CF4      ; EQUAL -> mode 9 ("data is corrupted")
        //   80534CF4  mode 9 ;  80534CD0.. mode 6
        //
        // So the guest shows the corrupted dialog exactly when the two lengths are
        // EQUAL. With no save file at all our NAND layer answered success with length
        // 0 for a fd that was never opened, and the manager's cached status length is
        // also 0 - equal, hence "corrupted". The probe prints both values so the
        // decision is measured rather than argued about.
        case 0x80534C7C: {
            static int s_probe = -1;
            if (s_probe < 0) s_probe = getenv("TLS_SAVE_PROBE") ? 1 : 0;
            if (s_probe) {
                /* r3 here is fn_800A472C's *return*: 1 = the check passed (the caller then
                 * compares lengths), 0 = it failed (the caller takes mode 6). */
                printf("[TLS SaveCheck] 80534C7C fn_800A472C -> %d (%s)\n",
                       (s32)ctx->gpr[3],
                       ((s32)ctx->gpr[3] != 0) ? "check PASSED, compare lengths"
                                               : "check FAILED -> mode 6");
                fflush(stdout);
            }
            return 0;
        }
        /* The save-verdict chain, measured instead of argued (handover 5c.38).
         *
         * The title's mode-5 handler is a four-way decision and both old probes sat
         * *below* it, so "mode 6" was visible while the reason was not:
         *
         *   80534C54  bl   0x800A4228(mgr, &status)   ; flag = (mgr+348 != 0), status = mgr+360
         *   80534C58  <- probe A: flag.  NaN -> title does nothing at all
         *   80534C5C  bc   4,2, done                  ; flag != 0 -> no dialog
         *   80534C68  bc   4,2, 0x80534D04           ; status != 0 -> decide below
         *   (status == 0) -> 80534C78 fn_800A472C length check -> mode 6 / mode 9
         *   80534D04  <- probe B: status.  5 -> msg 12, 14 -> msg 21, other -> mode 9
         *   80534D34  bl   0x80364E7C(..., status+7) ; <- probe C sees the message id
         *   80534C9C  bl   0x80364E7C(..., 12)       ; the "check failed" message
         *
         * fn_800A4228 is three instructions: *out = mgr+360; return mgr+348 != 0, so a
         * console with no save file reaches the dialog only if the manager stored a
         * failure status - the question is which status, and which layer produced it. */
        /* fn_800D6BE0 is the routine whose inner block (0x800D6CF0) stamps
         * 00000000FFFFFFFF over the character-texture buffers. The block watch reported the
         * mid-function label, where r3..r6 are whatever the branch left; this is the real
         * ENTRY, so these are the arguments the routine was called with (handover 5c.45 E).
         * Probe only - the guest's own code still runs. */
        case 0x800D6BE0: {
            static int s_probe = -1, s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_TEXDECODE_PROBE") ? 1 : 0;
            if (s_probe && s_n < 200) {
                extern int g_runner_current_frame;
                if (g_runner_current_frame < tls_texprobe_from()) return 0;
                s_n++;
                printf("[TLS TexDecode] frame=%d dst=0x%08X src=0x%08X w=%u h=%u r7=0x%08X lr=0x%08X\n",
                       g_runner_current_frame, ctx->gpr[3], ctx->gpr[4],
                       ctx->gpr[5], ctx->gpr[6], ctx->gpr[7], ctx->lr);
                fflush(stdout);
            }
            return 0;
        }

        /* fn_800D6E48 is the game's software CMPR encoder: it asks 0x80615E00 for an RGBA8
         * (format 6) and a CMPR (format 14) texture of the same size, then converts one into
         * the other. The model's texture comes out fully transparent, so the question is
         * whether the RGBA8 source is empty or the encoder mistranslates it. These two probes
         * sit on the CALLER's bl-return addresses, where r3 is the returned texture pointer
         * (handover 5c.45 M). Probe only. */
        case 0x800D6E80: {
            static int s_probe = -1;
            if (s_probe < 0) s_probe = getenv("TLS_CMPR_PROBE") ? 1 : 0;
            if (s_probe) {
                extern int g_runner_current_frame;
                printf("[TLS Cmpr] frame=%d rgba8_tex=0x%08X (w=%u h=%u)\n",
                       g_runner_current_frame, ctx->gpr[3], ctx->gpr[26], ctx->gpr[27]);
                fflush(stdout);
            }
            return 0;
        }
        case 0x800D6E9C: {
            static int s_probe = -1;
            if (s_probe < 0) s_probe = getenv("TLS_CMPR_PROBE") ? 1 : 0;
            if (s_probe) {
                extern int g_runner_current_frame;
                printf("[TLS Cmpr] frame=%d cmpr_tex=0x%08X dst=0x%08X src=0x%08X\n",
                       g_runner_current_frame, ctx->gpr[3], ctx->gpr[24], ctx->gpr[25]);
                fflush(stdout);
            }
            return 0;
        }

        /* 0x800D6F70 is the branch target of the pixel copy/convert loop inside the texture
         * preparation routine (copy -> decode -> memset(source), handover 5c.45 R). Its
         * registers name the buffers of the pass that is running, which decides whether the
         * copy step ran before the decode that reads the cleared staging buffer. */
        case 0x800D6F70: {
            static int s_probe = -1, s_n2 = 0;
            if (s_probe < 0) s_probe = getenv("TLS_TEXPREP_PROBE") ? 1 : 0;
            if (s_probe && s_n2 < 400) {
                extern int g_runner_current_frame;
                if (g_runner_current_frame < tls_texprobe_from()) return 0;
                /* one line per distinct pass: this block is a loop body */
                static u32 l_src = 0, l_dst = 0, l_stg = 0, l_sz = 0;
                if (ctx->gpr[24] == l_src && ctx->gpr[29] == l_dst &&
                    ctx->gpr[28] == l_stg && ctx->gpr[30] == l_sz) return 0;
                l_src = ctx->gpr[24]; l_dst = ctx->gpr[29];
                l_stg = ctx->gpr[28]; l_sz = ctx->gpr[30];
                s_n2++;
                printf("[TLS TexPrep] frame=%d src=0x%08X dst=0x%08X staging=0x%08X size=0x%08X\n",
                       g_runner_current_frame, ctx->gpr[24], ctx->gpr[29],
                       ctx->gpr[28], ctx->gpr[30]);
                fflush(stdout);
            }
            return 0;
        }

        /* 0x800D7178 is the return address of the memset that ends one texture pass
         * (copy -> decode -> memset(source), handover 5c.45 R). Logging it with the staging
         * pointer orders the memset against the prep and decode probes *within* a frame, which
         * frame-granular instruments cannot do. */
        case 0x800D7178: {
            static int s_probe = -1, s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_TEXPREP_PROBE") ? 1 : 0;
            if (s_probe && s_n < 400) {
                extern int g_runner_current_frame;
                if (g_runner_current_frame < tls_texprobe_from()) return 0;
                s_n++;
                printf("[TLS TexClear] frame=%d staging=0x%08X size=0x%08X\n",
                       g_runner_current_frame, ctx->gpr[28], ctx->gpr[30]);
                fflush(stdout);
            }
            return 0;
        }

        /* 0x80570CFC is the GameLoadTask update - the task that owns the tutorial/loading
         * page and never finishes (handover 5c.46 M/N). Its own code returns early when
         * [task+0x00] == 0 while [task+0x14] != 0, so print the fields that gate it. */
        case 0x80570CFC: {
            static int s_probe = -1, s_n = 0;
            static u32 l_f[8] = {0,0,0,0,0,0,0,0};
            if (s_probe < 0) s_probe = getenv("TLS_LOADTASK_PROBE") ? 1 : 0;
            if (s_probe) {
                extern int g_runner_current_frame;
                /* the offsets the function itself tests: 0x00, 0x14, 0x18, 0x1c, 0x20,
                 * 0x24 (= the 36(r3) the code branches on), 0x28 (= 40(r3)), 0x2c */
                static const u32 offs[8] = {0x00,0x14,0x18,0x1c,0x20,0x24,0x28,0x2c};
                u32 f[8];
                for (int i = 0; i < 8; i++) {
                    u32 a = ctx->gpr[3] + offs[i];
                    u8* h = (u8*)resolve_guest_pointer(ctx, a);
                    f[i] = h ? *(u32*)h : 0xDEADBEEFu;
                }
                int changed = 0;
                for (int i = 0; i < 8; i++) if (f[i] != l_f[i]) changed = 1;
                if (changed && s_n < 80) {
                    for (int i = 0; i < 8; i++) l_f[i] = f[i];
                    s_n++;
                    /* the manager this task consults for the save check (r13-26456) and the
                     * two fields fn_800A4228 reads: +360 stored out, +348 returned */
                    u32 mgr = 0, f348 = 0, f360 = 0;
                    {
                        u8* gh = (u8*)resolve_guest_pointer(ctx, ctx->gpr[13] + (u32)(s32)(-26456));
                        if (gh) {
                            mgr = *(u32*)gh;
                            u8* mh = (u8*)resolve_guest_pointer(ctx, mgr);
                            if (mh) { f348 = *(u32*)(mh + 348); f360 = *(u32*)(mh + 360); }
                        }
                    }
                    /* r13-23336 gates 0x805EC060 (status 64 while zero) and so gates the whole
                     * load state machine; r13-26456 is the save manager. */
                    u32 flag_addr = ctx->gpr[13] + (u32)(s32)(-23336);
                    u32 flag = 0, status = 0;
                    {
                        u8* fh = (u8*)resolve_guest_pointer(ctx, flag_addr);
                        if (fh) flag = *(u32*)fh;
                        u8* sh = (u8*)resolve_guest_pointer(ctx, 0x80003174u);
                        if (sh) status = *(u8*)sh;
                    }
                    printf("[LoadTask] frame=%d r13=0x%08X flag(0x%08X)=0x%08X status174=%u mgr348=%u\n",
                           g_runner_current_frame, ctx->gpr[13], flag_addr, flag, status, f348);
                    fflush(stdout);
                }
            }
            return 0;
        }

        /* 0x80570E28 is where GameLoadTask calls fn_800A4228 (the save check) every frame;
         * a nonzero return sends it straight back to its idle path, which is what keeps the
         * tutorial/loading page from ever advancing (handover 5c.46 O). Print the manager and
         * the two fields that function reads: mgr+360 (the status it stores) and mgr+348 (the
         * flag it returns). */
        case 0x80570E28: {
            static int s_probe = -1, s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_LOADTASK_PROBE") ? 1 : 0;
            if (s_probe && s_n < 30) {
                extern int g_runner_current_frame;
                u32 mgr = ctx->gpr[3];
                u8* h = (u8*)resolve_guest_pointer(ctx, mgr);
                if (h) {
                    u32 f348 = *(u32*)(h + 348);
                    u32 f360 = *(u32*)(h + 360);
                    if (s_n < 12 || (g_runner_current_frame % 600) == 0) {
                        printf("[LoadSaveCheck] frame=%d mgr=0x%08X mgr+348=%u mgr+360=0x%08X\n",
                               g_runner_current_frame, mgr, f348, f360);
                        fflush(stdout);
                    }
                    s_n++;
                }
            }
            return 0;
        }

        /* The two threads the game creates at frame 170 (OSCreateThread: 0x808638F0 entry
         * 0x8071DBE0, 0x80879210 entry 0x80718C40). If their entries never fire, the game's
         * worker threads are never scheduled - which would explain a BSS flag that stays zero
         * forever (handover 5c.46 P/Q). */
        case 0x8071DBE0:
        case 0x80718C40: {
            static int s_probe = -1, s_hits = 0;
            if (s_probe < 0) s_probe = getenv("TLS_THREAD_PROBE") ? 1 : 0;
            if (s_probe && s_hits < 12) {
                extern int g_runner_current_frame;
                s_hits++;
                printf("[ThreadEntry] frame=%d pc=0x%08X r3=0x%08X\n",
                       g_runner_current_frame, address, ctx->gpr[3]);
                fflush(stdout);
            }
            return 0;
        }

        /* 0x8071D6E0 is the streaming manager's submit: allocate an operation, publish it as
         * manager+0x24, invoke its virtual start (5c.46 V). It has no direct xref, so the
         * caller is found here instead: print lr, i.e. who asks for the operation. */
        case 0x8071D6E0: {
            static int s_probe = -1, s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_SUBMIT_PROBE") ? 1 : 0;
            if (s_probe && s_n < 24) {
                extern int g_runner_current_frame;
                s_n++;
                printf("[Submit] frame=%d mgr=0x%08X lr=0x%08X\n",
                       g_runner_current_frame, ctx->gpr[3], ctx->lr);
                fflush(stdout);
            }
            return 0;
        }

        /* The job pool behind that submit (handover 5c.46 V/W). 0x8071D470 allocates an
         * operation object from one of three free lists (mgr+0x0, mgr+0xC, mgr+0x18),
         * 0x8071D714 publishes it at mgr+0x24 and invokes its virtual start, and
         * 0x8071D3F0 is the *completion* that returns a finished object to a free list
         * (mgr + idx*0xC + 4) and wakes the worker on mgr+0x2C. TLS_ASYNC_PROBE=1 names
         * the objects, their vtable and their start slot, so "no work after frame 376"
         * can be attributed to a producer instead of to the worker.
         * TLS_ASYNC_PROBE_FROM=<frame> suppresses the start-up burst, so a long run can
         * answer "does anything get posted later". */
        case 0x8071D3F0: { /* post a completed operation object back into the pool */
            static int s_probe = -1, s_n = 0;
            static u32 s_seen_vt[8] = {0};
            static int s_seen_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_ASYNC_PROBE") ? 1 : 0;
            if (s_probe && s_n < 64 && g_runner_current_frame >= tls_async_probe_from()) {
                extern int g_runner_current_frame;
                u32 mgr = ctx->gpr[3], obj = ctx->gpr[4], idx = ctx->gpr[5];
                u32 vt = obj ? mem_read32(ctx, obj) : 0;
                s_n++;
                printf("[AsyncPool] f=%d POST mgr=0x%08X obj=0x%08X idx=%u vptr=0x%08X "
                       "f10=0x%08X f14=0x%08X f18=0x%08X f1c=0x%08X f20=0x%08X f24=0x%08X "
                       "f28=0x%08X\n",
                       g_runner_current_frame, mgr, obj, idx, vt,
                       obj ? mem_read32(ctx, obj + 0x10) : 0,
                       obj ? mem_read32(ctx, obj + 0x14) : 0,
                       obj ? mem_read32(ctx, obj + 0x18) : 0,
                       obj ? mem_read32(ctx, obj + 0x1C) : 0,
                       obj ? mem_read32(ctx, obj + 0x20) : 0,
                       obj ? mem_read32(ctx, obj + 0x24) : 0,
                       obj ? mem_read32(ctx, obj + 0x28) : 0);
                int known = 0;
                for (int i = 0; i < s_seen_n; i++) if (s_seen_vt[i] == vt) known = 1;
                if (!known && vt && s_seen_n < 8) {
                    s_seen_vt[s_seen_n++] = vt;
                    printf("[AsyncPool]   vtable 0x%08X slots:", vt);
                    for (int i = 0; i < 8; i++) printf(" %02X=0x%08X", i * 4, mem_read32(ctx, vt + i * 4));
                    printf("\n");
                }
                fflush(stdout);
            }
            return 0;
        }
        case 0x8071D714: { /* submit: the allocated operation is now at mgr+0x24 (r29=mgr, r3=obj) */
            static int s_probe = -1, s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_ASYNC_PROBE") ? 1 : 0;
            if (s_probe && s_n < 64 && g_runner_current_frame >= tls_async_probe_from()) {
                extern int g_runner_current_frame;
                u32 mgr = ctx->gpr[29], obj = ctx->gpr[3];
                u32 vt = obj ? mem_read32(ctx, obj) : 0;
                s_n++;
                printf("[AsyncPool] f=%d SUBMIT mgr=0x%08X obj=0x%08X vptr=0x%08X "
                       "slot3=0x%08X slot4=0x%08X f10=0x%08X f14=0x%08X f18=0x%08X f1c=0x%08X "
                       "f20=0x%08X f24=0x%08X\n",
                       g_runner_current_frame, mgr, obj, vt,
                       vt ? mem_read32(ctx, vt + 0x0C) : 0,
                       vt ? mem_read32(ctx, vt + 0x10) : 0,
                       obj ? mem_read32(ctx, obj + 0x10) : 0,
                       obj ? mem_read32(ctx, obj + 0x14) : 0,
                       obj ? mem_read32(ctx, obj + 0x18) : 0,
                       obj ? mem_read32(ctx, obj + 0x1C) : 0,
                       obj ? mem_read32(ctx, obj + 0x20) : 0,
                       obj ? mem_read32(ctx, obj + 0x24) : 0);
                fflush(stdout);
            }
            return 0;
        }
        case 0x8071D5D0: { /* the wait's "is an object available?" peek, plus pool occupancy */
            static int s_probe = -1, s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_ASYNC_PROBE") ? 1 : 0;
            if (s_probe && s_n < 64 && g_runner_current_frame >= tls_async_probe_from()) {
                extern int g_runner_current_frame;
                u32 mgr = ctx->gpr[3];
                s_n++;
                printf("[AsyncPool] f=%d PEEK mgr=0x%08X heads=0x%08X/0x%08X/0x%08X sig=%u\n",
                       g_runner_current_frame, mgr,
                       mem_read32(ctx, mgr), mem_read32(ctx, mgr + 0x0C),
                       mem_read32(ctx, mgr + 0x18),
                       mem_read8(ctx, mgr + 0x28));
                fflush(stdout);
            }
            return 0;
        }

        /* 0x805F38A0 is the SDK's reset/return-to-menu path (OSReboot.c chunk: it calls
         * __OSStopPlayRecord, __OSUnRegisterStateEvent, __OSShutdownDevices, __OSHotReset
         * and ends in OSPanic). 5c.46 O claims GameLoadTask pumps it every frame when the
         * save check returns zero; this probe answers that directly, and any call would
         * also leave [TLS OSPanic] output behind. */
        case 0x805F38A0: {
            static int s_probe = -1;
            static u32 s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_RESET_PROBE") ? 1 : 0;
            if (s_probe) {
                extern int g_runner_current_frame;
                s_n++;
                if (s_n <= 8 || (s_n % 60) == 0) {
                    printf("[ResetProbe] f=%d #%u fn_805F38A0(r3=%u) lr=0x%08X\n",
                           g_runner_current_frame, s_n, ctx->gpr[3], ctx->lr);
                    fflush(stdout);
                }
            }
            return 0;
        }

        /* 0x80363DBC is the update half of the only task pair in the frame-4020 dump besides
         * GameLoadTask (same object 0x80B8DD10, drawn by 0x803646C4, which formats four
         * strings and draws four quads). Its first pass creates four event actions
         * (fn_801F3FF8) and stores them at +0x24..+0x30; the next pass only proceeds when
         * the actions report `(*(u32*)(h+0x38) & 2) == 2`, then sets +0x34 = 1. Measured
         * (5c.46 Z): handles 0/1/2 are ready from frame 201 and +0x34 = 1 from frame 202,
         * so this task is NOT what the frozen page waits on - the probe is kept because it
         * is the cheapest way to re-check that claim on a different frame. Print on change. */
        case 0x80363DBC: {
            static int s_probe = -1;
            static u32 s_last[12];
            static int s_have = 0, s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_PAGETASK_PROBE") ? 1 : 0;
            if (s_probe) {
                extern int g_runner_current_frame;
                u32 p = ctx->gpr[3];
                u32 v[12];
                v[0] = mem_read32(ctx, p + 0x00);
                v[1] = mem_read32(ctx, p + 0x18);
                v[2] = mem_read32(ctx, p + 0x1C);
                v[3] = mem_read32(ctx, p + 0x20);
                v[4] = mem_read32(ctx, p + 0x34);
                v[5] = mem_read32(ctx, p + 0x44);
                for (int i = 0; i < 4; i++) {
                    u32 h = mem_read32(ctx, p + 0x24 + (u32)i * 4);
                    v[6 + i] = h;
                    v[8 + i] = (h >= 0x80000000u && h < 0x82000000u)
                                   ? mem_read32(ctx, h + 0x38) : 0xDEADBEEFu;
                }
                int changed = !s_have;
                for (int i = 0; i < 12; i++) if (v[i] != s_last[i]) changed = 1;
                if ((changed && s_n < 120) || (g_runner_current_frame % 600) == 0) {
                    for (int i = 0; i < 12; i++) s_last[i] = v[i];
                    s_have = 1;
                    s_n++;
                    printf("[PageTask] f=%d p=0x%08X f0=%u f18=%u f1c=%u f20=%u f34=%u f44=0x%08X "
                           "h=%08X/%08X/%08X/%08X st=x%X,x%X,x%X,x%X (ready012=%d)\n",
                           g_runner_current_frame, p, v[0], v[1], v[2], v[3], v[4], v[5],
                           v[6], v[7], v[8], v[9], v[8], v[9], v[10], v[11],
                           (((v[8] & 2) == 2) + ((v[9] & 2) == 2) + ((v[10] & 2) == 2)));
                    fflush(stdout);
                }
            }
            return 0;
        }

        case 0x80534C58: {
            static int s_probe = -1;
            if (s_probe < 0) s_probe = getenv("TLS_SAVE_PROBE") ? 1 : 0;
            if (s_probe) {
                printf("[TLS SaveCheck] 80534C58 fn_800A4228 -> flag=%d (%s)\n",
                       (s32)ctx->gpr[3],
                       ((s32)ctx->gpr[3] != 0) ? "mgr says OK -> no dialog at all"
                                               : "mgr says not-OK -> status decides");
                fflush(stdout);
            }
            return 0;
        }
        case 0x80534D04: {
            static int s_probe = -1;
            if (s_probe < 0) s_probe = getenv("TLS_SAVE_PROBE") ? 1 : 0;
            if (s_probe) {
                s32 st = (s32)ctx->gpr[0];
                printf("[TLS SaveCheck] 80534D04 mgr status=%d -> %s\n", st,
                       (st == 5)  ? "mode 6, msg 12" :
                       (st == 14) ? "mode 6, msg 21" : "mode 9");
                fflush(stdout);
            }
            return 0;
        }
        /* fn_80364E7C(owner, id): the message setter the save dialogs go through.
         * Prints the id it is asked for, so "which text is on screen" stops being a
         * guess: 12 is the id both failure paths above use. */
        case 0x80364E7C: {
            static int s_probe = -1, s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_SAVE_PROBE") ? 1 : 0;
            if (s_probe && s_n < 24) {
                s_n++;
                printf("[TLS SaveCheck] SetMessage id=%d owner=0x%08X lr=0x%08X\n",
                       (s32)ctx->gpr[4], ctx->gpr[3], ctx->lr);
                fflush(stdout);
            }
            return 0;
        }

        /* fn_800A4494(err) is the NAND-error -> status/message-index mapper: 0 means
         * "no error" and everything else becomes one of the statuses the title turns
         * into a dialog (5 -> msg 12, 14 -> msg 21, other -> mode 9). Printing the code
         * it is handed names the layer that failed instead of leaving "the save is
         * corrupted" as the only visible fact (handover 5c.38). */
        case 0x800A4494: {
            static int s_probe = -1, s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_SAVE_PROBE") ? 1 : 0;
            if (s_probe && s_n < 40) {
                s_n++;
                printf("[TLS SaveCheck] err->status(%d) call#%d lr=0x%08X\n",
                       (s32)ctx->gpr[4], s_n, ctx->lr);
                fflush(stdout);
            }
            return 0;
        }

        case 0x80534CC0: {
            static int s_probe = -1;
            if (s_probe < 0) s_probe = getenv("TLS_SAVE_PROBE") ? 1 : 0;
            if (s_probe) {
                u32 sp = ctx->gpr[1];
                u32 len = mem_read32(ctx, sp + 120);
                u32 want = mem_read32(ctx, sp + 116);
                printf("[TLS SaveCheck] 80534CC0 out_len=%u expected=%u -> %s\n", len, want,
                       (len == want) ? "MODE 9 (\"data is corrupted\")" : "MODE 6 (error/create)");
                fflush(stdout);
            }
            return 0;
        }

        // fn_803B8270 (FinishAsync / set v340=0)
        case 0x803B8270: {
            u32 obj = ctx->gpr[3];
            printf("[TLS 803B8270] FinishAsync! obj=0x%08X (lr=0x%08X)\n", obj, ctx->lr);
            fflush(stdout);
            return 0; // Run original code
        }

        // fn_800CB538 (handle-busy predicate, gate B of title mode 25)
        case 0x800CB538: {
            if (tls_mode25_probe_on() && g_m25_task && ctx->gpr[3] == g_m25_task + 0x284u) {
                u32 slot  = ctx->gpr[3];
                u32 tgt   = mem_read32(ctx, slot);
                u32 inner = (tgt >= 0x80000000u && tgt < 0x83000000u) ? mem_read32(ctx, tgt + 4) : 0;
                u32 i108  = (inner >= 0x80000000u && inner < 0x83000000u) ? mem_read32(ctx, inner + 108) : 0;
                u32 i112  = (inner >= 0x80000000u && inner < 0x83000000u) ? mem_read32(ctx, inner + 112) : 0;
                u32 key[3] = { tgt, i108, i112 };
                static u32 s_key[3] = { 0xFFFFFFFFu, 0, 0 };
                g_m25_cb_n++;
                if (key[0] != s_key[0] || key[1] != s_key[1] || key[2] != s_key[2]) {
                    extern int g_runner_current_frame;
                    printf("[TLS Mode25] gateB fn_800CB538 #%u frame=%d slot=0x%08X tgt=0x%08X "
                           "inner=0x%08X i108=0x%08X i112=0x%08X\n",
                           g_m25_cb_n, g_runner_current_frame, slot, tgt, inner, i108, i112);
                    fflush(stdout);
                    memcpy(s_key, key, sizeof(s_key));
                }
            }
            return 0; // run the guest's own predicate
        }

        // fn_80572B70 is hooked above as SequenceManager::SetNextSequence; the
        // mode-25 handover shows up there as SetNextSequence('Game').

        // fn_80533BE0 (TitleTask::SetMode)
        case 0x80533BE0: {
            u32 old_mode = mem_read32(ctx, ctx->gpr[3] + 0x2AC);
            u32 new_mode = ctx->gpr[4];
            printf("[TLS TitleMode] SetMode: new_mode=%u (old=%u) lr=0x%08X\n",
                   new_mode, old_mode, ctx->lr);
            fflush(stdout);
            return 0; // Run original code
        }

        // NewTitleTask::Update (0x80534074)
        case 0x80534074: {
            u32 task = ctx->gpr[3];
            u32 mode = task ? mem_read32(ctx, task + 0x2AC) : 0;
            static int s_upd_log = 0;
            static int s_after_press = 0;
            static u32 s_last_mode = 0xFFFFFFFFu;
            bool pad_edge = (s_ctrl_state.core_trig | s_ctrl_state.cl_trig) != 0;
            if (pad_edge) s_after_press = 12;
            if (mode != s_last_mode) {
                // The title advances 1->2->4->5->9 but never draws a menu layout, so the
                // question is which guest functions run at the transition. Dump the recent
                // dispatch ring right at the flip instead of at end of run.
                {
                    extern int g_runner_current_frame;
                    printf("[TLS NewTitleTask] MODE TRANSITION %u -> %u (frame %d, task=0x%08X)\n",
                           s_last_mode, mode, g_runner_current_frame, task);
                }
                tls_auto_accept_on_mode((int)mode);
                if (mode >= 2) {
                    tls_dump_recent_calls();
                }
                fflush(stdout);
                s_last_mode = mode;
            }
            if (++s_upd_log <= 10 || s_upd_log % 60 == 0 || pad_edge || s_after_press > 0) {
                // The press-start state machine either observes the button edge and moves a
                // state field, or it never sees it. Log the edge together with the candidate
                // state words for a short window after each press so the difference shows.
                printf("[TLS NewTitleTask] Update #%d task=0x%08X mode=%u trig=0x%04X/0x%04X "
                       "f48=0x%08X f2a8=0x%08X f2ac=0x%08X f2b0=0x%08X%s\n",
                       s_upd_log, task, mode, s_ctrl_state.core_trig, s_ctrl_state.cl_trig,
                       task ? mem_read32(ctx, task + 0x48) : 0,
                       task ? mem_read32(ctx, task + 0x2A8) : 0,
                       mode,
                       task ? mem_read32(ctx, task + 0x2B0) : 0,
                       pad_edge ? "   <== PAD EDGE" : "");
                fflush(stdout);
                if (!pad_edge && s_after_press > 0) s_after_press--;
            }
            /* Mode 1 -> 2 is gated by two things (0x80534264..0x805342A4):
             *   1. caller action 4, which the action map sends to real bit 11
             *      (classic-controller A, 0x0010) - see tools/decode_input_maps.py
             *   2. a float compare between *(*(task+72)+160) (150.0, the fade target)
             *      and *(*(task+72)+256) (0.0 until the first accepted press, which
             *      stores 150.0 there). The DOL's `cror eq,gt,eq` turns that into
             *      CR0[EQ] = (f256 >= f160), `mfcr r0` copies CR, `extrwi. r0,r0,1,2`
             *      extracts CR0[EQ], and `beq` takes the "not armed yet" branch when it
             *      is 0. So the gate opens on the press *after* the one that arms it -
             *      print both values so the state is never a guess. TLS_TITLE_GATE=1. */
            {
                static int s_gate = -1;
                if (s_gate < 0) s_gate = getenv("TLS_TITLE_GATE") ? 1 : 0;
                if (s_gate && mode == 1) {
                    extern int g_runner_current_frame;
                    u32 pad_global = ctx->gpr[13] - 26280u;
                    u32 pad = resolve_guest_pointer(ctx, pad_global) ? mem_read32(ctx, pad_global) : 0;
                    u32 trig = (pad && resolve_guest_pointer(ctx, pad + 15400)) ? mem_read32(ctx, pad + 15400) : 0;
                    u32 holder = task ? mem_read32(ctx, task + 72) : 0;
                    u32 f160 = 0, f256 = 0;
                    f32 a = 0.0f, b = 0.0f;
                    if (holder && resolve_guest_pointer(ctx, holder)) {
                        f160 = mem_read32(ctx, holder + 160);
                        f256 = mem_read32(ctx, holder + 256);
                        memcpy(&a, &f160, 4);
                        memcpy(&b, &f256, 4);
                    }
                    printf("[TLS TitleGate] frame=%d mode=1 realbit11(A)=%d trigger=0x%08X "
                           "f160=%.4f f256=%.4f gate_open=%d hold=0x%04X\n",
                           g_runner_current_frame, (trig >> 11) & 1, trig, a, b, (b >= a),
                           s_ctrl_state.core_hold);
                    fflush(stdout);
                }
            }
            /* Mode-25 gate dump (TLS_MODE25_PROBE=1): the two operands that decide
             * whether the title ever requests the "Game" sequence are
             *   gate A  *(task+0x2C8) != 0 && *(*(task+0x2C8)+76) >= 60
             *   gate B  fn_800CB538(task+0x284) == 0
             * Print both sides verbatim (and the objects' own progress fields) so
             * "waiting for 60" is a measurement instead of a reading of the branch. */
            if (tls_mode25_probe_on() && task && mode == 25) {
                extern int g_runner_current_frame;
                g_m25_task = task;
                u32 obj   = mem_read32(ctx, task + 0x2C8);
                u32 valid = (obj >= 0x80000000u && obj < 0x83000000u) ? 1u : 0u;
                u32 ctr   = valid ? mem_read32(ctx, obj + 76) : 0xDEADBEEFu;
                u32 o84   = valid ? mem_read32(ctx, obj + 84) : 0;
                u32 o92   = valid ? mem_read32(ctx, obj + 92) : 0;
                u32 o108  = valid ? mem_read32(ctx, obj + 108) : 0;
                u32 o112  = valid ? mem_read32(ctx, obj + 112) : 0;
                u32 o116  = valid ? mem_read32(ctx, obj + 116) : 0;
                u32 h284  = mem_read32(ctx, task + 0x284);
                u32 inner = (h284 >= 0x80000000u && h284 < 0x83000000u) ? mem_read32(ctx, h284 + 4) : 0;
                u32 i108  = (inner >= 0x80000000u && inner < 0x83000000u) ? mem_read32(ctx, inner + 108) : 0;
                u32 i112  = (inner >= 0x80000000u && inner < 0x83000000u) ? mem_read32(ctx, inner + 112) : 0;
                u32 h270  = mem_read32(ctx, task + 0x270);
                u32 f2b4  = mem_read32(ctx, task + 0x2B4);
                u32 f2c0  = mem_read32(ctx, task + 0x2C0);
                u32 f2c4  = mem_read32(ctx, task + 0x2C4);
                u32 key[5] = { obj, ctr, h284, inner, f2b4 };
                static u32 s_key[5] = { 0xFFFFFFFFu, 0, 0, 0, 0 };
                static int s_n = 0;
                int changed = (key[0] != s_key[0] || key[1] != s_key[1] ||
                               key[2] != s_key[2] || key[3] != s_key[3] || key[4] != s_key[4]);
                s_n++;
                if (changed || (s_n % 120) == 0 || !g_m25_seen) {
                    printf("[TLS Mode25] frame=%d #%d gateA obj=0x%08X valid=%u ctr76=%u(>=60:%d) "
                           "o84=%u o92=0x%08X o108=0x%08X o112=0x%08X o116=0x%08X | "
                           "gateB slot=0x%08X inner=0x%08X i108=0x%08X i112=0x%08X cb_calls=%u | "
                           "f2b4=%u f2c0=0x%08X f2c4=0x%08X h270=0x%08X\n",
                           g_runner_current_frame, s_n, obj, valid, ctr, (ctr >= 60),
                           o84, o92, o108, o112, o116,
                           h284, inner, i108, i112, g_m25_cb_n,
                           f2b4, f2c0, f2c4, h270);
                    fflush(stdout);
                    memcpy(s_key, key, sizeof(s_key));
                }
                g_m25_seen = 1;
            }
            return 0; // Run original code naturally!
        }

        case 0x8005DD60: {
            printf("[TLS fn_8005DD60] Called! lr=0x%08X eeb0_before=0x%08X\n", ctx->lr, mem_read32(ctx, 0x8087EEB0));
            fflush(stdout);
            return 0; // Run naturally
        }

        case 0x8047A4C8: {
            printf("[TLS fn_8047A4C8] Called! lr=0x%08X\n", ctx->lr);
            fflush(stdout);
            return 0; // Run naturally
        }

        // LayoutTask::Draw (0x801F4514)
        case 0x801F4514: {
            u32 obj = ctx->gpr[3];
            u32 f_fc = obj ? mem_read32(ctx, obj + 0xFC) : 0;
            /* EXPERIMENT, not a fix: `+0xFC` bit 30 is set on all six layout tasks whose
             * subtrees draw at the page frame and clear on the one whose four panes never
             * submit (0x81359B80, values 0x6C.../0x6F.../0x6E.../0xEC... vs 0x2C000000). Setting
             * it here answers the one question that matters - do those four panes draw when the
             * bit is on, i.e. are the page's missing crest/body-text elements sitting behind it -
             * or do they merely draw nothing? Default off; it mutates guest state by design and
             * must never ship as anything but a diagnostic (5c.46 AB). */
            {
                static int s_force = -1;
                if (s_force < 0) s_force = getenv("TLS_FORCE_LAYOUT_BIT") ? 1 : 0;
                if (s_force && obj && !(f_fc & 0x40000000u)) {
                    extern int g_runner_current_frame;
                    mem_write32(ctx, obj + 0xFC, f_fc | 0x40000000u);
                    static int s_force_reports = 0;
                    if (s_force_reports++ < 32) {
                        printf("[ForceLayoutBit] f=%d obj=0x%08X 0x%08X -> 0x%08X\n",
                               g_runner_current_frame, obj, f_fc, f_fc | 0x40000000u);
                        fflush(stdout);
                    }
                    f_fc |= 0x40000000u;
                }
            }
            u32 f_38 = obj ? mem_read32(ctx, obj + 0x38) : 0;
            u32 vt48 = obj ? mem_read32(ctx, obj + 0x48) : 0;
            u32 cnt48 = obj ? mem_read32(ctx, obj + 0x48 + 4) : 0;
            u32 arr48 = obj ? mem_read32(ctx, obj + 0x48 + 0xC) : 0;
            float f_100, f_104, f_a0;
            u32 u100 = obj ? mem_read32(ctx, obj + 0x100) : 0;
            u32 u104 = obj ? mem_read32(ctx, obj + 0x104) : 0;
            u32 ua0 = obj ? mem_read32(ctx, obj + 0xA0) : 0;
            memcpy(&f_100, &u100, 4); memcpy(&f_104, &u104, 4); memcpy(&f_a0, &ua0, 4);
            static int s_layout_draws = 0;
            s_layout_draws++;
            /* Test the 5c.27 s9.4 lead's foundation: do DRAWN LayoutTasks generally carry a
             * self-pointer at +4, or is +4 just uninitialised residue? If drawn tasks show a
             * variety of +4 values (including 2), then +4 is not the discriminator and the
             * whole "slot 1's +4 == 2 means unlinked" reading should be dropped. */
            if (tls_scene_sm_probe_on() && s_layout_draws <= 24) {
                printf("[TLS SceneSM] DRAW obj=0x%08X p4=0x%08X (self-8=0x%08X) p0=0x%08X\n",
                       obj, obj ? mem_read32(ctx, obj + 4) : 0, obj - 8u, obj ? mem_read32(ctx, obj) : 0);
                fflush(stdout);
            }
            if (obj == 0x8114EAE0 || s_layout_draws <= 5 || s_layout_draws % 60 == 0) {
                printf("[TLS LayoutTask::Draw] #%d obj=0x%08X fc=0x%08X (b1=%u,b4=%u) f38=0x%08X f100=%.2f f104=%.2f fa0=%.2f cnt48=%u\n",
                       s_layout_draws, obj, f_fc, (f_fc >> 30) & 1, (f_fc >> 27) & 1, f_38, f_100, f_104, f_a0, cnt48);
                if (arr48 && cnt48 > 0) {
                    for (u32 i = 0; i < cnt48; i++) {
                        u32 ch = mem_read32(ctx, arr48 + i * 4);
                        u32 cvt = ch ? mem_read32(ctx, ch) : 0;
                        u32 m14 = cvt ? mem_read32(ctx, cvt + 0x14) : 0;
                        u32 m18 = cvt ? mem_read32(ctx, cvt + 0x18) : 0;
                        u32 ch_f10 = ch ? mem_read32(ctx, ch + 0x10) : 0;
                        u32 ch_f184 = ch ? mem_read32(ctx, ch + 0x184) : 0;
                        printf("   ch[%u]=0x%08X (vt=0x%08X m14=0x%08X m18=0x%08X f10=0x%08X f184=0x%08X)\n",
                               i, ch, cvt, m14, m18, ch_f10, ch_f184);
                    }
                }
                fflush(stdout);
            }
            /* TLS_PAGE_CAPTURE window: the page half is only ~1 frame in 2, so dump the
             * layout tree for a few frames after the capture fired and pick the page one.
             * This is what answers "are the missing elements absent from the tree, or
             * present and skipped": a pane that exists here but never submits a quad is a
             * draw-side skip; no pane at all means the page's script never created it. */
            {
                extern int g_tls_page_capture_frame;
                extern int g_runner_current_frame;
                static int s_pcd_draws = 0;
                if (g_tls_page_capture_frame >= 0 &&
                    g_runner_current_frame >= g_tls_page_capture_frame &&
                    g_runner_current_frame <= g_tls_page_capture_frame + 4 &&
                    s_pcd_draws < 400) {
                    s_pcd_draws++;
                    printf("[PageTree] f=%d #%d obj=0x%08X fc=0x%08X f38=0x%08X cnt48=%u arr48=0x%08X "
                           "f40=0x%08X f44=0x%08X f48=0x%08X f4c=0x%08X f50=0x%08X\n",
                           g_runner_current_frame, s_pcd_draws, obj, f_fc, f_38, cnt48, arr48,
                           obj ? mem_read32(ctx, obj + 0x40) : 0,
                           obj ? mem_read32(ctx, obj + 0x44) : 0,
                           obj ? mem_read32(ctx, obj + 0x48) : 0,
                           obj ? mem_read32(ctx, obj + 0x4C) : 0,
                           obj ? mem_read32(ctx, obj + 0x50) : 0);
                    /* The dispatch words, read LIVE (see tls_dump_live_table): the container's
                     * vptr first, then every distinct pane type table in this tree. */
                    {
                        static u32 s_pcd_tables[12];
                        static int s_pcd_ntables = 0;
                        tls_dump_live_table(ctx, obj ? mem_read32(ctx, obj + 0x48) : 0,
                                            s_pcd_tables, &s_pcd_ntables, "container");
                        if (arr48 && cnt48 > 0 && cnt48 < 128) {
                            for (u32 i = 0; i < cnt48; i++) {
                                u32 ch = mem_read32(ctx, arr48 + i * 4);
                                tls_dump_live_table(ctx, ch ? mem_read32(ctx, ch) : 0,
                                                    s_pcd_tables, &s_pcd_ntables, "pane");
                            }
                        }
                    }
                    /* Raw head of the task around +0xF0..+0x11F. `+0xFC` is what fn_801F4514
                     * bit-tests before it draws the subtree, and for the six tasks that DO
                     * draw it reads as printable ASCII ("l922", "o060") while the one that is
                     * skipped reads 0x2C000000 - which cannot both be a flag word. One hexdump
                     * decides whether that field is a flag or a label buffer. */
                    if (obj) {
                        for (u32 off = 0xF0; off < 0x120; off += 16) {
                            printf("[PageTree]    obj+%03X %08X %08X %08X %08X\n", off,
                                   mem_read32(ctx, obj + off + 0),
                                   mem_read32(ctx, obj + off + 4),
                                   mem_read32(ctx, obj + off + 8),
                                   mem_read32(ctx, obj + off + 12));
                        }
                    }
                    if (arr48 && cnt48 > 0 && cnt48 < 128) {
                        for (u32 i = 0; i < cnt48; i++) {
                            u32 ch = mem_read32(ctx, arr48 + i * 4);
                            printf("[PageTree]    ch[%u]=0x%08X vt=0x%08X vis=0x%08X tex=0x%08X "
                                   "f10=0x%08X f18=0x%08X f184=0x%08X f1c=0x%08X\n",
                                   i, ch, ch ? mem_read32(ctx, ch) : 0,
                                   ch ? mem_read32(ctx, ch + 0x10) : 0,
                                   ch ? mem_read32(ctx, ch + 0x14) : 0,
                                   ch ? mem_read32(ctx, ch + 0x18) : 0,
                                   ch ? mem_read32(ctx, ch + 0x1C) : 0,
                                   ch ? mem_read32(ctx, ch + 0x184) : 0,
                                   ch ? mem_read32(ctx, ch + 0x20) : 0);
                            /* Raw head of the pane, so the class layout can be read off the
                             * object instead of guessed from one field at a time. Four words
                             * per line, +0x00..+0x7F. */
                            if (ch) {
                                for (u32 off = 0; off < 0x80; off += 16) {
                                    printf("[PageTree]      +%02X %08X %08X %08X %08X\n", off,
                                           mem_read32(ctx, ch + off + 0),
                                           mem_read32(ctx, ch + off + 4),
                                           mem_read32(ctx, ch + off + 8),
                                           mem_read32(ctx, ch + off + 12));
                                }
                            }
                        }
                    }
                    fflush(stdout);
                }
            }

            return 0; // Run naturally
        }

        /* Which panes DRAW. fn_801EF894 (the layout container's draw) walks the child array it
         * holds at +0x0C and calls each child's slot +0x14:
         *
         *   lwz r3,0xc(r28); lwzx r3,r3,r31; lwz r12,0(r3); lwz r12,0x14(r12); bctrl
         *
         * The slot targets come from the LIVE type tables (tls_dump_live_table), not the ELF:
         *   type table 0x80782B68 (image panes) +0x14 -> 0x801F2A88
         *   type table 0x80782D80 (type-0 panes)  +0x14 -> 0x801F9E6C
         *   type tables 0x80782BD0 / 0x80782AA0 / 0x80782DB8 share the base 0x801ED90C
         * Logging r3 here lists the panes that actually submit. Set-difference against the
         * [PageTree] pane addresses: what never appears is a pane whose draw is skipped - which
         * is the state the page's missing crest / body text would be in (5c.46 AB). */
        case 0x801F2A88:
        case 0x801F9E6C:
        case 0x801ED90C: {
            extern int g_tls_page_capture_frame;
            extern int g_runner_current_frame;
            static int s_pd_n = 0;
            if (g_tls_page_capture_frame >= 0 &&
                g_runner_current_frame >= g_tls_page_capture_frame &&
                g_runner_current_frame <= g_tls_page_capture_frame + 4 &&
                s_pd_n < 600) {
                s_pd_n++;
                printf("[PaneDraw] f=%d slot=0x%08X pane=0x%08X\n",
                       g_runner_current_frame, address, ctx->gpr[3]);
                fflush(stdout);
            }
            return 0;
        }

        /* The container's two draw entry points, from the LIVE container table
         * (vptr 0x80782A80: +0x0C = 0x801EF894, +0x10 = 0x801EF944). fn_801F4514 calls these
         * only when the task's own bit test on +0xFC passes, so a container that never appears
         * here is a task whose whole subtree is skipped - which is what the page's four
         * non-drawing panes (task 0x81359B80) need in order to be explained (5c.46 AB). */
        case 0x801EF894:
        case 0x801EF944: {
            extern int g_tls_page_capture_frame;
            extern int g_runner_current_frame;
            static int s_cd_n = 0;
            if (g_tls_page_capture_frame >= 0 &&
                g_runner_current_frame >= g_tls_page_capture_frame &&
                g_runner_current_frame <= g_tls_page_capture_frame + 4 &&
                s_cd_n < 200) {
                s_cd_n++;
                printf("[ContainerDraw] f=%d entry=0x%08X container=0x%08X n=%u arr=0x%08X\n",
                       g_runner_current_frame, address, ctx->gpr[3],
                       ctx->gpr[3] ? mem_read32(ctx, ctx->gpr[3] + 4) : 0,
                       ctx->gpr[3] ? mem_read32(ctx, ctx->gpr[3] + 0x0C) : 0);
                fflush(stdout);
            }
            return 0;
        }

        /* LayoutTask construction: fn_801F3FF8(owner, name, arg) allocates 0x110 bytes and calls
         * the real constructor fn_801F407C(obj, owner, name, arg), which sets the task vptr and
         * initialises the container at +0x48. Logging the new object with its owner and name is
         * how the page's hidden content layout (0x81359B80, [task+0xFC] bit 30 clear) can be
         * traced to whoever creates it - the one question 5c.46 AD leaves open. */
        case 0x801F3FF8:
        case 0x801F407C: {
            static int s_probe = -1;
            static u32 s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_LAYOUT_CREATE_PROBE") ? 1 : 0;
            /* Log the CONSTRUCTOR only when TLS_LAYOUT_CTOR_ONLY is set: the factory is called far
             * too often to leave room for the one line that names a new object (r3 at the
             * constructor IS the object, so this is how 0x81359B80 gets a parent and a name). */
            static int s_ctor_only = -1;
            if (s_ctor_only < 0) s_ctor_only = getenv("TLS_LAYOUT_CTOR_ONLY") ? 1 : 0;
            /* TLS_LAYOUT_CREATE_FROM=<frame>: the factory is called hundreds of times before the
             * page exists, so a start frame is the only way to see the call that builds the page's
             * hidden layout (store watch: 0x81359B80 is constructed at frame 1656 by 0x801F40AC). */
            static int s_from = -1;
            if (s_from < 0) {
                const char* e = getenv("TLS_LAYOUT_CREATE_FROM");
                s_from = e ? atoi(e) : 0;
                if (s_from < 0) s_from = 0;
            }
            if (s_probe && s_n < 90 && !(s_ctor_only && address != 0x801F407Cu) &&
                g_runner_current_frame >= s_from) {
                extern int g_runner_current_frame;
                char s4[72], s5[72];
                for (int slot = 0; slot < 2; slot++) {
                    u32 p = (slot == 0) ? ctx->gpr[4] : ctx->gpr[5];
                    char* out = (slot == 0) ? s4 : s5;
                    int k = 0;
                    const char* sp = (p >= 0x80600000u && p < 0x80800000u)
                                         ? (const char*)resolve_guest_pointer(ctx, p) : NULL;
                    if (sp) {
                        for (; k < 71 && sp[k]; k++) {
                            unsigned char ch = (unsigned char)sp[k];
                            out[k] = (ch >= 32 && ch < 127) ? (char)ch : '.';
                        }
                    }
                    out[k] = 0;
                }
                s_n++;
                printf("[LayoutCreate] f=%d pc=0x%08X r3=0x%08X r4=0x%08X'%s' r5=0x%08X'%s' r6=0x%08X lr=0x%08X\n",
                       g_runner_current_frame, address, ctx->gpr[3], ctx->gpr[4], s4,
                       ctx->gpr[5], s5, ctx->gpr[6], ctx->lr);
                fflush(stdout);
            }
            return 0;
        }

        /* The call sites that receive a layout back from fn_801F3FF8 (taken from the
         * TLS_LAYOUT_CREATE_PROBE lr column: the page's script task creates four layouts at
         * frame 0 from lr 0x80363E10/38/54/70). A `bl` RETURN is a dispatch point, so r3 here
         * is the freshly built LayoutTask - which is how the four .d2a files can be matched to
         * the seven tasks that draw, and how the hidden node (0x81359B80, never seen at the
         * factory) can be placed in that tree. */
        case 0x80363E10:
        case 0x80363E38:
        case 0x80363E54:
        case 0x80363E70:
        /* The HUD/UI loader's single return site (lr 0x801F65DC): it builds a whole batch of
         * layouts in one frame, including the page's hidden content node (vptr store for
         * 0x81359B80 lands at frame 1656), so logging r3 here lists the objects in creation
         * order and lets that node be matched to the name the factory logged beside it. */
        case 0x801F65DC: {
            static int s_probe = -1;
            static u32 s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_LAYOUT_CREATE_PROBE") ? 1 : 0;
            if (s_probe && s_n < 60) {
                extern int g_runner_current_frame;
                u32 obj = ctx->gpr[3];
                s_n++;
                printf("[LayoutRet] f=%d caller=0x%08X obj=0x%08X fc=0x%08X cnt48=%u\n",
                       g_runner_current_frame, address, obj,
                       obj ? mem_read32(ctx, obj + 0xFC) : 0,
                       obj ? mem_read32(ctx, obj + 0x4C) : 0);
                fflush(stdout);
            }
            return 0;
        }

        /* fn_805BB658's THIRD per-mode layout, at lr=0x805BBCF8 (5c.46 AP-L). One page-table row
         * builds TWO layouts at 0x805BB774 (the row's `col 2` d2a, e.g. tt001_10.d2a) and a THIRD
         * at 0x805BBCF4 whose name is assembled at runtime from the strings at 0x80763F39
         * (`database/tutorial/%s`) - that one is stored at class+(mode-1)*0x4C+0x4B4 and its
         * `fc` bit 3 is cleared immediately, the same "hidden until shown" idiom fn_803D164C uses.
         * The pane builder is fn_801FFA04(text,len,container,...), fed from this layout's stream
         * (+0xF0 -> +0xF4 file -> file+0x50 len / file+0x54 text), so printing the stream and its
         * text answers the only question left for the page's content: is the script there at
         * creation, and does a later activation ever build panes from it? */
        case 0x805BBCF8: {
            static int s_probe = -1;
            static u32 s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_PAGE_CONTENT_PROBE") ? 1 : 0;
            if (s_probe && s_n < 12) {
                extern int g_runner_current_frame;
                u32 obj = ctx->gpr[3];
                u32 cls = ctx->gpr[15];
                u32 slot = ctx->gpr[26];
                u32 st = obj + 0xF0;
                u32 file = obj ? mem_read32(ctx, st + 4) : 0;
                u32 len = file ? mem_read32(ctx, file + 0x50) : 0;
                u32 text = file ? mem_read32(ctx, file + 0x54) : 0;
                s_n++;
                printf("[PageContent] f=%d obj=0x%08X fc=0x%08X f38=0x%08X cnt48=%u arr48=0x%08X "
                       "class=0x%08X slot=0x%08X\n",
                       g_runner_current_frame, obj,
                       obj ? mem_read32(ctx, obj + 0xFC) : 0,
                       obj ? mem_read32(ctx, obj + 0x38) : 0,
                       obj ? mem_read32(ctx, obj + 0x4C) : 0,
                       obj ? mem_read32(ctx, obj + 0x54) : 0, cls, slot);
                printf("[PageContent] f=%d stream=0x%08X vt=0x%08X file=0x%08X len=%u text=0x%08X "
                       "slot4b0=0x%08X slot4b4=0x%08X slot478=0x%08X fc478=0x%08X\n",
                       g_runner_current_frame, st, mem_read32(ctx, st), file, len, text,
                       slot ? mem_read32(ctx, slot + 0x4B0) : 0,
                       slot ? mem_read32(ctx, slot + 0x4B4) : 0,
                       slot ? mem_read32(ctx, slot + 0x478) : 0,
                       (slot && mem_read32(ctx, slot + 0x478))
                           ? mem_read32(ctx, mem_read32(ctx, slot + 0x478) + 0xFC) : 0);
                if (text && len && len < 0x8000) {
                    const char* p = (const char*)resolve_guest_pointer(ctx, text);
                    if (p) {
                        char buf[513];
                        u32 k;
                        for (k = 0; k < 512 && k < len; k++) {
                            unsigned char ch = (unsigned char)p[k];
                            buf[k] = (ch == '\n' || ch == '\r' || (ch >= 32 && ch < 127))
                                         ? (char)ch : '.';
                        }
                        buf[k] = 0;
                        printf("[PageContent] script: %s\n", buf);
                    }
                }
                fflush(stdout);
            }
            return 0;
        }

        /* The HUD updater fn_803D2A6C (5c.46 AP-L): this is the method that reads the manager's
         * +0x3EC layout every frame and sets panes by name (`base_point`, `damage`, `damageSub`
         * live at 0x80751742/0x80751821/0x80751828 in the ORIGINAL DOL). If it runs while the
         * tutorial page is up and its +0x3EC is the page's content node, the node is a live HUD
         * widget and the page's content is somewhere else; if it never runs there, +0x3EC is only
         * touched at creation and the page's content is the better reading. */
        case 0x803D2A6C: {
            static int s_hud = -1;
            static int s_hud_from = -1;
            static u32 s_hud_n = 0;
            extern int g_runner_current_frame;
            if (s_hud < 0) s_hud = getenv("TLS_HUDUPD_PROBE") ? 1 : 0;
            if (s_hud_from < 0) { const char* e = getenv("TLS_HUDUPD_FROM"); s_hud_from = e ? atoi(e) : 0; }
            if (s_hud && s_hud_n < 12 && g_runner_current_frame >= s_hud_from) {
                u32 mgr = ctx->gpr[3];
                u32 node = mgr ? mem_read32(ctx, mgr + 0x3EC) : 0;
                s_hud_n++;
                printf("[HudUpd] f=%d mgr=0x%08X node0x3ec=0x%08X(38=0x%08X fc=0x%08X cnt=%u)\n",
                       g_runner_current_frame, mgr, node,
                       node ? mem_read32(ctx, node + 0x38) : 0,
                       node ? mem_read32(ctx, node + 0xFC) : 0,
                       node ? mem_read32(ctx, node + 0x4C) : 0);
                fflush(stdout);
            }
            return 0;
        }

        /* The mode value that selects the page-start branch. fn_805BB658 does
         *   bl fn_8005B3CC ; bl fn_80684600 ; subi r0,r3,1 ; cmplwi r0,3 ; bgt tail
         * The mode check is at 0x805BB748 (the `subi` right after the bl) and that is the only
         * place a per-line mode is visible. 0x805BBC50/0x805BBC54 - the addresses earlier rounds
         * probed - sit 0x500 bytes further into the function, inside the row branch, and read one
         * COLUMN, not the mode; their "returned 0 (branch SKIPPED)" text was a mislabel, because
         * reaching them at all proves the branch was taken (5c.46 AP). */
        case 0x805BB748: {
            static int s_probe = -1;
            static u32 s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_PAGE_MODE_PROBE") ? 1 : 0;
            if (s_probe) {
                extern int g_runner_current_frame;
                u32 obj = ctx->gpr[1] + 0xB4u;
                u32 cls = ctx->gpr[15];
                s32 mode = (s32)ctx->gpr[3];
                u32 limit = mem_read32(ctx, obj + 0x8);
                u32 cursor = mem_read32(ctx, obj + 0xC);
                const char* t = (const char*)resolve_guest_pointer(ctx, obj + 0x10);
                char clean[80]; int k = 0;
                if (t) for (; k < 79 && t[k]; k++) { unsigned char ch = (unsigned char)t[k];
                         clean[k] = (ch >= 32 && ch < 127) ? (char)ch : '.'; }
                clean[k] = 0;
                u32 slot = 0, layout = 0;
                if (mode >= 1 && mode <= 4 && cls) {
                    slot = cls + (u32)(mode - 1) * 0x4Cu;
                    layout = mem_read32(ctx, slot + 0x478);
                }
                if (s_n < 80) { s_n++;
                    printf("[PageLine] f=%d mode=%d token='%s' cursor=%u limit=%u slot48=0x%08X layout478=0x%08X\n",
                           g_runner_current_frame, mode, clean, cursor, limit, slot, layout);
                    fflush(stdout);
                }
            }
            return 0;
        }

        case 0x805BBC50:   /* a column read inside the row branch: r3 = the column's token */
        case 0x805BBC54: { /* the same column parsed by fn_80684600 */
            static int s_probe = -1;
            static s32 s_last = -12345;
            static u32 s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_PAGE_MODE_PROBE") ? 1 : 0;
            if (s_probe) {
                extern int g_runner_current_frame;
                s32 mode = (s32)ctx->gpr[3];
                if (address == 0x805BBC50u) {
                    const char* s = ctx->gpr[3] ? (const char*)resolve_guest_pointer(ctx, ctx->gpr[3]) : NULL;
                    char clean[64]; int k = 0;
                    if (s) for (; k < 63 && s[k]; k++) { unsigned char ch = (unsigned char)s[k];
                             clean[k] = (ch >= 32 && ch < 127) ? (char)ch : '.'; }
                    clean[k] = 0;
                    /* The parse split: fn_8005B3CC(obj) takes a stack struct at r1+0xb4, reads the
                     * text at *(obj+4) with length *(obj+0xC) and copies the token between '"' pairs
                     * into obj+0x10. An empty token therefore means either the TEXT is empty (a load
                     * defect) or it has no quoted token (a parse/data defect). Print both. */
                    u32 obj = ctx->gpr[1] + 0xB4u;
                    u32 textp = mem_read32(ctx, obj + 4);
                    u32 limit = mem_read32(ctx, obj + 0x8);   /* fn_8005B3CC compares the cursor against this */
                    u32 textn = mem_read32(ctx, obj + 0xC);   /* the cursor itself */
                    char head[64]; int hk = 0;
                    const char* tb = (textp && limit) ? (const char*)resolve_guest_pointer(ctx, textp) : NULL;
                    if (tb) for (; hk < 63 && hk < (int)limit && tb[hk]; hk++) {
                        unsigned char ch = (unsigned char)tb[hk];
                        head[hk] = (ch >= 32 && ch < 127) ? (char)ch : '.';
                    }
                    head[hk] = 0;
                    /* The reader's buffer comes from the page stream at class+0x5a4: the virtual
                     * at [class+0x5a4] slot 0x8 is handed *(file+0x54) and *(file+0x50). Print the
                     * stream's file object and those two fields, so "cursor already at the end"
                     * can be told apart from "size == cursor at construction" without guessing
                     * (5c.46 AO/AP). */
                    u32 stream = ctx->gpr[15] ? ctx->gpr[15] + 0x5A4u : 0;
                    u32 fileobj = stream ? mem_read32(ctx, stream + 4) : 0;
                    if (s_n < 20) { s_n++;
                        printf("[PageRow] f=%d column token at 0x%08X = '%s'\n",
                               g_runner_current_frame, ctx->gpr[3], s ? clean : "(null)");
                        printf("[PageRow] f=%d   reader text=0x%08X limit=%u cursor=%u head='%s'\n",
                               g_runner_current_frame, textp, limit, textn, tb ? head : "(unmapped)");
                        if (fileobj) {
                            printf("[PageRow] f=%d   stream=0x%08X file=0x%08X state=%u size48=%u f50=%u f54=0x%08X\n",
                                   g_runner_current_frame, stream, fileobj,
                                   mem_read8(ctx, fileobj + 4), mem_read32(ctx, fileobj + 0x48),
                                   mem_read32(ctx, fileobj + 0x50), mem_read32(ctx, fileobj + 0x54));
                        } else {
                            printf("[PageRow] f=%d   stream=0x%08X file=0 (no page stream)\n",
                                   g_runner_current_frame, stream);
                        }
                        /* The whole reader buffer, so the page table's own format (header row,
                         * quoted page names, CR/LF) is recorded instead of guessed from 63 bytes. */
                        if (tb) {
                            u32 total = limit < 360u ? limit : 360u;
                            u32 off = 0;
                            while (off < total) {
                                char row[128]; int rn = 0;
                                u32 off0 = off;
                                u32 end = off + 110u; if (end > total) end = total;
                                for (; off < end; off++) {
                                    unsigned char ch = (unsigned char)tb[off];
                                    row[rn++] = (ch == 0x0D) ? '|' : (ch == 0x0A) ? '/' :
                                                ((ch >= 32 && ch < 127) ? (char)ch : '.');
                                }
                                row[rn] = 0;
                                printf("[PageRow] f=%d   buf[%3u] '%s'\n",
                                       g_runner_current_frame, off0, row);
                            }
                        }
                        fflush(stdout); }
                } else if (mode != s_last) {
                    s_last = mode;
                    printf("[PageRow] f=%d column atoi = %d\n", g_runner_current_frame, mode);
                    fflush(stdout);
                }
            }
            return 0;
        }

        /* The page start's per-row layout creation: 0x805BB764 `bl fn_8005B3CC` returns the
         * "d2a" column in r3, so the block at 0x805BB768 (`mr r4,r3`) is the last moment the
         * name is still a plain pointer. Printing it here, together with the row slot and the
         * layout the factory returned at 0x805BB778, is the whole per-mode build in one line. */
        case 0x805BB768:
        case 0x805BB778:
        case 0x805BB780: {
            static int s_probe = -1;
            static u32 s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_PAGE_ROW_PROBE") ? 1 : 0;
            if (s_probe) {
                extern int g_runner_current_frame;
                u32 obj = ctx->gpr[1] + 0xB4u;
                u32 tok = mem_read32(ctx, obj + 0x10);
                u32 slot = ctx->gpr[26];
                if (s_n < 40) { s_n++;
                    if (address == 0x805BB768u) {
                        printf("[PageRowBuild] f=%d name ptr=0x%08X bytes=%08X '%s' slot=0x%08X modeIdx=%d\n",
                               g_runner_current_frame, ctx->gpr[3],
                               mem_read32(ctx, ctx->gpr[3]), (const char*)resolve_guest_pointer(ctx, ctx->gpr[3]),
                               slot, slot && ctx->gpr[15] ? (s32)((slot - ctx->gpr[15]) / 0x4C) + 1 : 0);
                    } else {
                        /* 0x805BB778 runs before the `stw r3,0x478(r26)` that follows it, so the
                         * slot still reads 0 there; 0x805BB780 runs after the store and is the one
                         * that sees the real layout. Use gpr[3] (the factory's return) for the
                         * fields either way. */
                        u32 layout = ctx->gpr[3];
                        u32 cnt = layout ? mem_read32(ctx, layout + 0x4C) : 0;
                        u32 arr = layout ? mem_read32(ctx, layout + 0x54) : 0;
                        printf("[PageRowBuild] f=%d pc=0x%08X layout=0x%08X slot478=0x%08X fc=0x%08X vptr=0x%08X cnt48=%u arr48=0x%08X\n",
                               g_runner_current_frame, address, layout,
                               slot ? mem_read32(ctx, slot + 0x478) : 0,
                               layout ? mem_read32(ctx, layout + 0xFC) : 0,
                               layout ? mem_read32(ctx, layout) : 0, cnt, arr);
                        /* layout+0x48 is a container object: +4 is its count and +0xC its array
                         * (the same shape the draw probe reads). Scan it for the content node. */
                        if (layout) {
                            u32 found = 0, i = 0;
                            for (; i < cnt && i < 24u; i++) {
                                if (mem_read32(ctx, arr + i * 4u) == 0x81359B80u) { found = 1; break; }
                            }
                            printf("[PageRowBuild] f=%d   children cnt=%u arr=0x%08X content0x81359B80=%s\n",
                                   g_runner_current_frame, cnt, arr, found ? "YES" : "no");
                        }
                    }
                    fflush(stdout);
                }
            }
            /* 5c.46 AP-L: the page start's mode-row build is NOT the show point - measured, the
             * per-mode hide pass (.L_805BA2D4) runs 10 frames later (f=3658) and would undo it.
             * The show belongs to the page ENTER verb fn_805BA358 (f=3659), which is where the
             * page says "these layouts are now on screen". */
            return 0;
        }

        /* The instruction right after the page reader's virtual "attach text" call
         * (0x805BB6E8 bctrl -> 0x805BB6EC). Two things are open here: what the object looks
         * like the instant the call returns, and whether the vtable slot the call went through
         * holds a real function at all. Both are printed once, with the caller's ctr, so a
         * "the reader was handed an already-positioned cursor" finding cannot be an artifact of
         * something else scribbling on the stack object later (5c.46 AP). */
        case 0x805BB6EC: {
            static int s_probe = -1;
            if (s_probe < 0) s_probe = getenv("TLS_PAGE_VT_PROBE") ? 1 : 0;
            if (s_probe) {
                extern int g_runner_current_frame;
                u32 obj = ctx->gpr[1] + 0xB4u;
                u32 c = ctx->ctr;
                printf("[PageVt] f=%d target=0x%08X  obj+4=0x%08X obj+8=%u obj+0xC=%u\n",
                       g_runner_current_frame, c,
                       mem_read32(ctx, obj + 4), mem_read32(ctx, obj + 8), mem_read32(ctx, obj + 0xC));
                printf("[PageVt] f=%d vtable 0x807772D0[0..7] = %08X %08X %08X %08X %08X %08X %08X %08X\n",
                       g_runner_current_frame,
                       mem_read32(ctx, 0x807772D0), mem_read32(ctx, 0x807772D4),
                       mem_read32(ctx, 0x807772D8), mem_read32(ctx, 0x807772DC),
                       mem_read32(ctx, 0x807772E0), mem_read32(ctx, 0x807772E4),
                       mem_read32(ctx, 0x807772E8), mem_read32(ctx, 0x807772EC));
                printf("[PageVt] f=%d vtable 0x807772B0[0..7] = %08X %08X %08X %08X %08X %08X %08X %08X\n",
                       g_runner_current_frame,
                       mem_read32(ctx, 0x807772B0), mem_read32(ctx, 0x807772B4),
                       mem_read32(ctx, 0x807772B8), mem_read32(ctx, 0x807772BC),
                       mem_read32(ctx, 0x807772C0), mem_read32(ctx, 0x807772C4),
                       mem_read32(ctx, 0x807772C8), mem_read32(ctx, 0x807772CC));
                fflush(stdout);
            }
            return 0;
        }

        /* The tutorial page's per-frame update (the only caller of the page start fn_805BB658).
         * Tracing the page stream's file object here, printing only on change, answers "when was
         * the page table consumed" WITHOUT the global store watch, whose per-store hook shifts
         * the title hand-over frame and so invalidates the run (5c.46 AO/AP: both store-watch
         * runs handed over at 1042 and 727 instead of 1647). */
        case 0x805BA16C: {
            static int s_probe = -1;
            static u32 s_file = 0xFFFFFFFFu, s_c48 = 0, s_c50 = 0, s_c54 = 0, s_req = 0xFFFFFFFFu;
            if (s_probe < 0) s_probe = getenv("TLS_PAGE_STREAM_PROBE") ? 1 : 0;
            if (s_probe) {
                extern int g_runner_current_frame;
                u32 cls = ctx->gpr[3];
                u32 stream = cls ? cls + 0x5A4u : 0;
                u32 file = stream ? mem_read32(ctx, stream + 4) : 0;
                u32 req = cls ? mem_read32(ctx, cls + 0x5ACu) : 0;
                u32 c48 = file ? mem_read32(ctx, file + 0x48) : 0;
                u32 c50 = file ? mem_read32(ctx, file + 0x50) : 0;
                u32 c54 = file ? mem_read32(ctx, file + 0x54) : 0;
                u32 state = file ? mem_read8(ctx, file + 4) : 0;
                if (file != s_file || c48 != s_c48 || c50 != s_c50 || c54 != s_c54 || req != s_req) {
                    s_file = file; s_c48 = c48; s_c50 = c50; s_c54 = c54; s_req = req;
                    printf("[PageStream] f=%d cls=0x%08X req=%u file=0x%08X state=%u size48=%u f50=%u f54=0x%08X\n",
                           g_runner_current_frame, cls, req, file, state, c48, c50, c54);
                    fflush(stdout);
                }
            }
            return 0;
        }

        /* .L_805BA2D4, inside fn_805BA16C (the page's own update): this is the per-mode hide pass
         * that deactivates each mode layout (fn_800D246C(layout,0)), sets [layout+0x38] |= 4 and
         * clears [layout+0xFC] bit 3. That is the page saying "nothing of mine is showing", so the
         * content node's draw bit that the page start set is taken back down here (5c.46 AP-L). */
        case 0x805BA2D4: {
            tls_page_content_set(ctx, 0, "page hide pass");
            return 0;
        }

        /* fn_801F42A8 is the layout SHOW call (its 0x801F4334 slot ORs bit 30 of [layout+0xFC];
         * the write history of the page's content node shows it being shown at frame 1696 and
         * hidden again at 2020 by the camp UI, then never shown). Logging every call with its
         * layout and caller turns "what should show 0x81359B80" into "which caller never fires"
         * - the smallest form of the question (5c.46 AG). */
        case 0x801F42A8: {
            static int s_probe = -1;
            static u32 s_n = 0;
            if (s_probe < 0) s_probe = getenv("TLS_LAYOUT_SHOW_PROBE") ? 1 : 0;
            /* TLS_LAYOUT_SHOW_FROM=<frame>: registration-time shows flood the log in the first
             * 200 frames, so a start frame is the only way to see the per-page shows that happen
             * after the camp UI hides the content node (frame 2020). */
            static int s_from = -1;
            if (s_from < 0) {
                const char* e = getenv("TLS_LAYOUT_SHOW_FROM");
                s_from = e ? atoi(e) : 0;
                if (s_from < 0) s_from = 0;
            }
            if (s_probe && s_n < 400 && g_runner_current_frame >= s_from) {
                extern int g_runner_current_frame;
                u32 lay = ctx->gpr[3];
                s_n++;
                printf("[LayoutShow] f=%d layout=0x%08X r4=%u fc=0x%08X lr=0x%08X\n",
                       g_runner_current_frame, lay, ctx->gpr[4],
                       lay ? mem_read32(ctx, lay + 0xFC) : 0, ctx->lr);
                fflush(stdout);
            }
            return 0;
        }

        // fn_8005E3E4 (2D UI quad submission)
        case 0x8005E3E4:
        case 0x8005E40C: {
            u32 eeb0 = mem_read32(ctx, 0x8087EEB0);
            static int s_e3e4_cnt = 0;
            if (++s_e3e4_cnt <= 15) {
                float m[3][4];
                for (int r = 0; r < 3; r++) {
                    for (int c = 0; c < 4; c++) {
                        u32 val = mem_read32(ctx, eeb0 + 0xA4 + (r * 4 + c) * 4);
                        memcpy(&m[r][c], &val, 4);
                    }
                }
                double df1 = ctx->fpr[1];
                double df2 = ctx->fpr[2];
                double df3 = ctx->fpr[3];
                double df4 = ctx->fpr[4];
                printf("[TLS 8005E40C #%d] f1=%.2f f2=%.2f f3=%.2f f4=%.2f (lr=0x%08X)\n",
                       s_e3e4_cnt, df1, df2, df3, df4, ctx->lr);
                printf("   mtx0: [%.4f, %.4f, %.4f, %.4f]\n", m[0][0], m[0][1], m[0][2], m[0][3]);
                printf("   mtx1: [%.4f, %.4f, %.4f, %.4f]\n", m[1][0], m[1][1], m[1][2], m[1][3]);
                printf("   mtx2: [%.4f, %.4f, %.4f, %.4f]\n", m[2][0], m[2][1], m[2][2], m[2][3]);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // fn_800656C8 (UI Quad Draw to WGPIPE)
        case 0x800656C8: {
            static int s_656c8_cnt = 0;
            u32 pkt = ctx->gpr[3];
            if (++s_656c8_cnt <= 10) {
                u32 f4 = pkt ? mem_read32(ctx, pkt + 4) : 0;
                u32 vbuf = pkt ? mem_read32(ctx, pkt + 8) : 0;
                printf("[TLS 800656C8 #%d] pkt=0x%08X f4=%u vbuf=0x%08X (lr=0x%08X)\n",
                       s_656c8_cnt, pkt, f4, vbuf, ctx->lr);
                if (vbuf) {
                    for (int vi = 0; vi < 4; vi++) {
                        u32 ux = mem_read32(ctx, vbuf + vi * 24);
                        u32 uy = mem_read32(ctx, vbuf + vi * 24 + 4);
                        u32 ucol = mem_read32(ctx, vbuf + vi * 24 + 12);
                        u32 uu = mem_read32(ctx, vbuf + vi * 24 + 16);
                        u32 uv = mem_read32(ctx, vbuf + vi * 24 + 20);
                        float fx, fy, fu, fv;
                        memcpy(&fx, &ux, 4); memcpy(&fy, &uy, 4);
                        memcpy(&fu, &uu, 4); memcpy(&fv, &uv, 4);
                        printf("     v[%d]: pos=(%.3f, %.3f) col=0x%08X uv=(%.3f, %.3f)\n",
                               vi, fx, fy, ucol, fu, fv);
                    }
                }
                fflush(stdout);
            }
            return 0;
        }

        // fn_801ED928 (pane transform / world position calculation)
        case 0x801ED928: {
            u32 pane = ctx->gpr[3];
            static int s_ed9_cnt = 0;
            if (++s_ed9_cnt <= 15) {
                float p48, p4c, p50, pdc, pe0, pe4, pe8, pf8;
                u32 u48 = pane ? mem_read32(ctx, pane + 0x48) : 0;
                u32 u4c = pane ? mem_read32(ctx, pane + 0x4C) : 0;
                u32 u50 = pane ? mem_read32(ctx, pane + 0x50) : 0;
                u32 udc = pane ? mem_read32(ctx, pane + 0xDC) : 0;
                u32 ue0 = pane ? mem_read32(ctx, pane + 0xE0) : 0;
                u32 ue4 = pane ? mem_read32(ctx, pane + 0xE4) : 0;
                u32 ue8 = pane ? mem_read32(ctx, pane + 0xE8) : 0;
                u32 uf8 = pane ? mem_read32(ctx, pane + 0xF8) : 0;
                u32 parent = pane ? mem_read32(ctx, pane + 0x100) : 0;
                memcpy(&p48, &u48, 4); memcpy(&p4c, &u4c, 4); memcpy(&p50, &u50, 4);
                memcpy(&pdc, &udc, 4); memcpy(&pe0, &ue0, 4); memcpy(&pe4, &ue4, 4);
                memcpy(&pe8, &ue8, 4); memcpy(&pf8, &uf8, 4);
                printf("[TLS 801ED928 #%d] pane=0x%08X pos=(%.2f, %.2f, %.2f) sz=(%.2f, %.2f) parent=0x%08X (lr=0x%08X)\n",
                       s_ed9_cnt, pane, p48, p4c, p50, pe4, pe8, parent, ctx->lr);
                if (s_ed9_cnt <= 2) {
                    printf("[Pane 0x%08X Dump]:\n", pane);
                    for (int i = 0; i < 0x120; i += 16) {
                        printf("  +%02X: %08X %08X %08X %08X\n", i,
                               mem_read32(ctx, pane + i), mem_read32(ctx, pane + i + 4),
                               mem_read32(ctx, pane + i + 8), mem_read32(ctx, pane + i + 12));
                    }
                }
                fflush(stdout);
            }
            return 0; // Run naturally
        }

        // fn_801EDC78 (pane animation visibility check)
        case 0x801EDC78: {
            return 0; // Run naturally
        }

        // fn_800D59B8 (resource pending check)
        case 0x800D59B8: {
            if (ctx->lr >= 0x801F9F00 && ctx->lr <= 0x801FA020) {
                ctx->gpr[3] = 0; // Resource ready!
                ctx->pc = ctx->lr;
                return 1;
            }
            return 0; // Run naturally
        }

        // fn_801F9FB0 (pane draw callback)
        case 0x801F9FB0: {
            return 0; // Run naturally
        }

        // GXSetCopyClear (0x80615190)
        case 0x80615190: {
            u32 color_ptr = ctx->gpr[3];
            u32 z = ctx->gpr[4];
            u8 r = color_ptr ? mem_read8(ctx, color_ptr + 0) : 0;
            u8 g = color_ptr ? mem_read8(ctx, color_ptr + 1) : 0;
            u8 b = color_ptr ? mem_read8(ctx, color_ptr + 2) : 0;
            u8 a = color_ptr ? mem_read8(ctx, color_ptr + 3) : 0;
            if (ctx->lr == 0x800719AC || ctx->lr == 0x806119DC || r != 0 || g != 0 || b != 0) {
                gx_pipeline_set_clear_color(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
            }
            return 0; // Run original code
        }

        // GXSetTexCopyDst (0x80614D30) -- the guest's OWN declaration of an EFB-copy
        // destination. The writer derives the destination size from BP 0x4D (the pitch
        // this function computes into 0x238(GXData)), so the two can only be compared if
        // the declaration is printed next to the copy. This is the independent half of
        // the 320x224-written / 80x56-sampled mismatch measured at frame 4000
        // (handover 5c.37 D): if this prints 320x224 as well, the writer is faithful to
        // the guest and the 80x56 sampler is a different resource at the same address;
        // if it prints 80x56, the pitch decode is what is wrong.
        case 0x80614D30: {
            extern int g_runner_current_frame;
            static int s_from = -1, s_lines = 0;
            if (s_from < 0) {
                const char* f = getenv("TLS_COPYDST_PROBE");
                s_from = f ? atoi(f) : -1;
            }
            if (s_from >= 0 && g_runner_current_frame >= s_from && s_lines < 200) {
                u32 w = ctx->gpr[3] & 0xFFFFu, h = ctx->gpr[4] & 0xFFFFu;
                u32 fmt = ctx->gpr[5] & 0xFFu, mip = ctx->gpr[6] & 0xFFu;
                s_lines++;
                printf("[TLS CopyDst] frame=%d declared=%ux%u fmt=0x%02X (id=%u half=%u) mip=%u lr=0x%08X\n",
                       g_runner_current_frame, w, h, fmt, fmt & 0x0Fu, (fmt >> 5) & 1u, mip, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run the guest's own GXSetTexCopyDst
        }

        // NewTitleTask::Draw (0x805363F8)
        case 0x805363F8: {
            static int s_title_draws = 0;
            u32 task = ctx->gpr[3];
            u32 mode = task ? mem_read32(ctx, task + 0x2AC) : 0;
            u32 eeb0 = mem_read32(ctx, 0x8087EEB0);
            u32 l48 = task ? mem_read32(ctx, task + 0x48) : 0;
            u32 l4c = task ? mem_read32(ctx, task + 0x4C) : 0;
            u32 l50 = task ? mem_read32(ctx, task + 0x50) : 0;
            u32 l5c = task ? mem_read32(ctx, task + 0x5C) : 0;
            u32 l60 = task ? mem_read32(ctx, task + 0x60) : 0;
            if (tls_draw_trace_enabled() && (++s_title_draws <= 5 || s_title_draws % 30 == 0)) {
                printf("[TLS NewTitleTask] Draw #%d task=0x%08X mode=%u eeb0=0x%08X (c18=0x%08X, s1c=0x%08X, p14=0x%08X)\n",
                       s_title_draws, task, mode, eeb0,
                       task ? mem_read32(ctx, task + 0x18) : 0,
                       task ? mem_read32(ctx, task + 0x1C) : 0,
                       task ? mem_read32(ctx, task + 0x14) : 0);
                if (task) {
                    u32 cur_child = mem_read32(ctx, task + 0x18);
                    int c_idx = 0;
                    while (cur_child && c_idx < 10) {
                        u32 c_vt = mem_read32(ctx, cur_child);
                        u32 c_f38 = mem_read32(ctx, cur_child + 0x38);
                        u32 c_m14 = c_vt ? mem_read32(ctx, c_vt + 0x14) : 0;
                        u32 cu100 = mem_read32(ctx, cur_child + 0x100);
                        u32 cu104 = mem_read32(ctx, cur_child + 0x104);
                        u32 cua0 = mem_read32(ctx, cur_child + 0xA0);
                        float cf100, cf104, cfa0;
                        memcpy(&cf100, &cu100, 4); memcpy(&cf104, &cu104, 4); memcpy(&cfa0, &cua0, 4);
                        printf("     child[%d]=0x%08X (vt=0x%08X f38=0x%08X f100=%.2f f104=%.2f fa0=%.2f)\n",
                               c_idx, cur_child, c_vt, c_f38, cf100, cf104, cfa0);
                        cur_child = mem_read32(ctx, cur_child + 0x1C);
                        c_idx++;
                    }
                }
                if (l5c) {
                    u32 u100 = mem_read32(ctx, l5c + 0x100);
                    u32 u104 = mem_read32(ctx, l5c + 0x104);
                    u32 ua0 = mem_read32(ctx, l5c + 0xa0);
                    float f100, f104, fa0;
                    memcpy(&f100, &u100, 4); memcpy(&f104, &u104, 4); memcpy(&fa0, &ua0, 4);
                    printf("   l5c (0x%08X): vt=0x%08X f38=0x%08X fc=0x%08X f100=%.2f f104=%.2f fa0=%.2f\n",
                           l5c, mem_read32(ctx, l5c), mem_read32(ctx, l5c + 0x38), mem_read32(ctx, l5c + 0xFC), f100, f104, fa0);
                }
                if (l60) {
                    u32 u100 = mem_read32(ctx, l60 + 0x100);
                    u32 u104 = mem_read32(ctx, l60 + 0x104);
                    u32 ua0 = mem_read32(ctx, l60 + 0xa0);
                    float f100, f104, fa0;
                    memcpy(&f100, &u100, 4); memcpy(&f104, &u104, 4); memcpy(&fa0, &ua0, 4);
                    printf("   l60 (0x%08X): vt=0x%08X f38=0x%08X fc=0x%08X f100=%.2f f104=%.2f fa0=%.2f\n",
                           l60, mem_read32(ctx, l60), mem_read32(ctx, l60 + 0x38), mem_read32(ctx, l60 + 0xFC), f100, f104, fa0);
                }
                fflush(stdout);
            }
            return 0;
        }

        // Sub-checks called by NewTitleTask::IsReady and GameTask::Init
        case 0x800D3FA4: {
            u32 task = ctx->gpr[3];
            u32 child = task ? mem_read32(ctx, task + 0x18) : 0;
            static int s_d3fa4_calls = 0;
            if (tls_draw_trace_enabled() && (++s_d3fa4_calls <= 20 || s_d3fa4_calls % 60 == 0)) {
                printf("[TLS 800D3FA4] #%d task=0x%08X child=0x%08X lr=0x%08X\n",
                       s_d3fa4_calls, task, child, ctx->lr);
                if (child) {
                    u32 f38 = mem_read32(ctx, child + 0x38);
                    u32 c18 = mem_read32(ctx, child + 0x18);
                    u32 c1c = mem_read32(ctx, child + 0x1C);
                    printf("     child: f38=0x%X (bit30=%u) c18=0x%08X c1c=0x%08X\n",
                           f38, (f38 >> 1) & 1, c18, c1c);
                    if (c1c) {
                        u32 sib_f38 = mem_read32(ctx, c1c + 0x38);
                        u32 sib_18 = mem_read32(ctx, c1c + 0x18);
                        u32 sib_1c = mem_read32(ctx, c1c + 0x1C);
                        u32 vt = mem_read32(ctx, c1c);
                        u32 fn_init = vt ? mem_read32(ctx, vt + 8) : 0;
                        u32 fn_ready = vt ? mem_read32(ctx, vt + 12) : 0;
                        u32 fn_update = vt ? mem_read32(ctx, vt + 16) : 0;
                        printf("     sibling1 (0x%08X): f38=0x%X (bit30=%u) 18=0x%08X 1c=0x%08X vt=0x%08X (init=0x%08X rdy=0x%08X upd=0x%08X)\n",
                               c1c, sib_f38, (sib_f38 >> 1) & 1, sib_18, sib_1c, vt, fn_init, fn_ready, fn_update);
                    }
                }
                fflush(stdout);
            }
            return 0; // Run original code
        }
        case 0x800C310C: {
            static int s_c310c_calls = 0;
            if (tls_draw_trace_enabled() && (++s_c310c_calls <= 10 || s_c310c_calls % 60 == 0)) {
                u32 mgr = mem_read32(ctx, 0x8087EE90);
                u32 p4 = mgr ? mem_read32(ctx, mgr + 4) : 0;
                u32 cnt394 = mgr ? mem_read32(ctx, mgr + 0x394) : 0;
                u32 cnt3a0 = mgr ? mem_read32(ctx, mgr + 0x3A0) : 0;
                u32 cnt400 = mgr ? mem_read32(ctx, mgr + 0x400) : 0;
                u32 cnt404 = mgr ? mem_read32(ctx, mgr + 0x404) : 0;
                printf("[TLS 800C310C] #%d mgr=0x%08X (p4=0x%08X) cnt394=%u cnt3a0=%u 400=%u 404=%u lr=0x%08X\n",
                       s_c310c_calls, mgr, p4, cnt394, cnt3a0, cnt400, cnt404, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code naturally
        }


        // 0x8049DEE4 (Title Map Task / titlle_white.map IsReady)
        case 0x8049DEE4: {
            u32 task = ctx->gpr[3];
            u32 req = task ? mem_read32(ctx, task + 0x58 + 4) : 0;
            u8 st = req ? mem_read8(ctx, req + 4) : 0;
            static int s_49dee4_calls = 0;
            if (tls_draw_trace_enabled() && (++s_49dee4_calls <= 20 || s_49dee4_calls % 60 == 0)) {
                printf("[TLS 8049DEE4] #%d task=0x%08X req=0x%08X status=%u (lr=0x%08X)\n",
                       s_49dee4_calls, task, req, st, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // DVD stream read completion callback (0x8046BBE0)
        case 0x8046BBE0: {
            u32 fi_addr = ctx->gpr[4];
            u32 target = fi_addr ? mem_read32(ctx, fi_addr + 0x2C) : 0;
            if (target != 0x807C6F60 && target != 0x800000E4 && resolve_guest_pointer(ctx, target)) {
                mem_write32(ctx, target, 2);
            }
            ctx->pc = ctx->lr;
            return 1;
        }


        // fn_800EF3EC (camera mode resource loading & initialization)
        case 0x800EF3EC: {
            printf("[TLS Camera] fn_800EF3EC called! cam_obj=0x%08X (lr=0x%08X)\n", ctx->gpr[3], ctx->lr);
            fflush(stdout);
            return 0; // Run original code
        }

        // GXDrawDone (0x806140C0)
        case 0x806140C0: {
            mem_write8(ctx, 0x808800A8, 1);
            /* The guest uses this as "the GX FIFO has been consumed": fn_800D7278 issues an
             * EFB copy, calls GXDrawDone, then reads the copied image (handover 5c.46
             * AP-W8). Servicing the queued copies here is what makes that read valid. */
            { extern void gfx_flush_gx_now(void); gfx_flush_gx_now(); }
            static int s_drawdone_cnt = 0;
            if (tls_draw_trace_enabled() && (++s_drawdone_cnt <= 20 || s_drawdone_cnt % 60 == 0)) {
                printf("[TLS GX] GXDrawDone #%d completed (LR=0x%08X)\n", s_drawdone_cnt, ctx->lr);
                fflush(stdout);
            }
            ctx->pc = ctx->lr;
            return 1;
        }

        // fn_80536CAC (Title BGM & layout startup)
        case 0x80536CAC: {
            printf("[TLS TitleSub] 80536CAC called! task=0x%08X (lr=0x%08X)\n", ctx->gpr[3], ctx->lr);
            fflush(stdout);
            return 0; // Run original code
        }

        // fn_8004AE84 (sound stream open)
        case 0x8004AE84: {
            printf("[TLS TitleSub] 8004AE84 called! task=0x%08X (lr=0x%08X)\n", ctx->gpr[3], ctx->lr);
            fflush(stdout);
            return 0; // Run original code
        }

        // fn_8049D68C (create child task)
        case 0x8049D68C: {
            printf("[TLS TitleSub] 8049D68C called! parent=0x%08X desc=0x%08X (lr=0x%08X)\n", ctx->gpr[3], ctx->gpr[4], ctx->lr);
            fflush(stdout);
            return 0; // Run original code
        }

        // fn_8004B0E4 (sound stream ready check)
        case 0x8004B0E4: {
            if (ctx->lr >= 0x80532000 && ctx->lr <= 0x80537000) {
                printf("[TLS TitleSub] 8004B0E4 arg3=0x%08X (lr=0x%08X) -> ret 0 (ready)\n", ctx->gpr[3], ctx->lr);
                fflush(stdout);
            }
            ctx->gpr[3] = 0; // ready
            ctx->pc = ctx->lr;
            return 1;
        }

        // 0x8004424C (Strap/Scene task state check)
        case 0x8004424C: {
            u32 obj = ctx->gpr[3];
            u32 state = obj ? mem_read32(ctx, obj + 644) : 0;
            static int s_calls_4424c = 0;
            if (tls_draw_trace_enabled() && (++s_calls_4424c <= 10 || s_calls_4424c % 60 == 0)) {
                printf("[TLS 4424C] #%d obj=0x%08X state=+644=%u (lr=0x%08X)\n", s_calls_4424c, obj, state, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // atn::LH_Scene notify ready (0x804780AC)
        case 0x804780AC: {
            static int s_scene_ready_calls = 0;
            if (tls_draw_trace_enabled() && (++s_scene_ready_calls <= 20 || s_scene_ready_calls % 60 == 0)) {
                u32 req = ctx->gpr[3];
                u8 st = req ? mem_read8(ctx, req + 4) : 0;
                printf("[TLS SceneReady] #%d req=0x%08X status=%u (lr=0x%08X)\n",
                       s_scene_ready_calls, req, st, ctx->lr);
                fflush(stdout);
            }
            return 0; // Run original code
        }

        // GXCopyDisp(void* dest, u8 clear)
        case 0x80615420: {
            u32 dest = ctx->gpr[3];
            u8 clear = (u8)ctx->gpr[4];
            uint32_t prim_cnt = gx_pipeline_get_primitive_count();
            uint32_t vtx_cnt = gx_pipeline_get_vertex_count();
            if (prim_cnt > 0 || vtx_cnt > 0) {
                static uint32_t s_last_gx_log = 0;
                static uint32_t s_gx_fctr = 0;
                if (++s_gx_fctr - s_last_gx_log >= 60) {
                    printf("[TLS GXCopyDisp] Frame %u: Captured %u primitives, %u vertices\n", s_gx_fctr, prim_cnt, vtx_cnt);
                    s_last_gx_log = s_gx_fctr;
                }
            }
            return 0; // Run original GXCopyDisp code naturally
        }

        default:
            return 0; // Fall through to recompiled PowerPC code
    }
}
