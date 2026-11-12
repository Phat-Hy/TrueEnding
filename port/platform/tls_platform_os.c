/* =============================================================================================
 * 5c.46 AP-EZ: the OS platform layer - 23 `OS*` symbols, plus the two `__*` alarm/mutex helpers
 * that live in the same excluded units.
 *
 * PROVENANCE (AP-EZ's census, printed as an identity): of these 25, 10 have a C body in an
 * excluded unit (`src/OSAlarm.c` x6, `src/OSContext.c` x2, `src/OSError.c` x3 -> 11 with
 * `__OSCancelThreadAlarms`), 6 are asm bodies in the excluded `src/OSContext.c`, and 8 are asm
 * bodies removed from COMPILED units (`src/OSInterrupt.c` x3, `src/OSTime.c` x1, `src/OSMemory.c`
 * x3, `src/OSMutex.c` x1). So 24 of the 25 are TRANSCRIPTIONS of a body that is on disk, not
 * reimplementations, and the only ones with no body anywhere are `__cntlzw`/`__fabs` and the eight
 * PPC shims. The header's five model parts are what each transcription had to decide.
 * ============================================================================================= */
#include "tls_platform.h"
#include "tls_platform_boot.h"   /* the clock RATE is a boot-info fact (0x800000F8 / 4) */

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
/* NO <string.h> AND NO <windows.h> HERE, and the reason is a constraint of the project's own include set: every unit
 * that includes `revolution/os.h` transitively includes `include/types.h`, which declares
 *     void* memcpy(void* dest, const void* src, u32 count);
 *     void* memset(void* dest, int val, u32 count);
 * with a u32 count, and MinGW's <string.h> declares them with size_t - the two cannot both be in one
 * translation unit. The three one-liners below are the whole of what this layer needed. */
static int tls_streq(const char* a, const char* b) {
    while (*a && *a == *b) { ++a; ++b; }
    return *a == *b;
}
static void tls_memzero(void* p, unsigned n) {
    unsigned char* b = (unsigned char*)p;
    while (n--) *b++ = 0;
}
static void tls_memcopy(void* dst, const void* src, unsigned n) {
    unsigned char* d = (unsigned char*)dst;
    const unsigned char* s = (const unsigned char*)src;
    while (n--) *d++ = *s++;
}

/* the ring of helpers is used below; silence the unused warnings for the pair the OS file does not
 * need (the test uses them through its own copies). */
void tls_platform_zero(void* p, unsigned n) { tls_memzero(p, n); }
void tls_platform_copy(void* dst, const void* src, unsigned n) { tls_memcopy(dst, src, n); }


/* =============================================================================================
 * PART 2 - INTERRUPTS. `src/OSInterrupt.c`:
 *     OSDisableInterrupts:  mfmsr r3 ; rlwinm r4,r3,0,17,15 ; mtmsr r4 ; extrwi r3,r3,1,16 ; blr
 *     OSEnableInterrupts:   mfmsr r3 ; ori    r4,r3,0x8000 ; mtmsr r4 ; extrwi r3,r3,1,16 ; blr
 *     OSRestoreInterrupts:  mfmsr r5 ; rlwinm r4,r5,0,17,15 ; mtmsr r4 ; rlwimi r4,r3,16,15,15 ;
 *                           mtmsr r4 ; extrwi r3,r5,1,16 ; blr
 * All three RETURN the previous EE bit, and `rlwinm r4,r3,0,17,15` clears bit 15 (0x8000) - mask
 * bits 17..15 wrapping, i.e. everything except bit 16 in MSR numbering = 0x8000 in register
 * numbering. The model is therefore the modelled MSR and nothing else; there is no host interrupt
 * to disable, and nothing is ever delivered (part 1), so the flag is a RECORD of guest intent.
 * ============================================================================================= */
BOOL tls_platform_interrupts_enabled(void) { return (tls_platform_msr() & 0x8000u) ? TRUE : FALSE; }

int tls_platform_interrupt_depth(void) { return tls_platform_interrupts_enabled() ? 0 : 1; }

BOOL OSDisableInterrupts(void) {
    u32 msr = tls_platform_msr();
    tls_platform_set_msr(msr & ~0x8000u);
    return (msr & 0x8000u) ? TRUE : FALSE;
}

BOOL OSEnableInterrupts(void) {
    u32 msr = tls_platform_msr();
    tls_platform_set_msr(msr | 0x8000u);
    return (msr & 0x8000u) ? TRUE : FALSE;
}

BOOL OSRestoreInterrupts(BOOL level) {
    u32 msr = tls_platform_msr();
    if (level) tls_platform_set_msr(msr | 0x8000u);
    else       tls_platform_set_msr(msr & ~0x8000u);
    return (msr & 0x8000u) ? TRUE : FALSE;
}

/* =============================================================================================
 * PART 3 - TIME. `src/OSTime.c`:
 *     OSGetTime: loop: mftbu r3 ; mftb r4 ; mftbu r5 ; cmpw r3,r5 ; bne loop ; blr
 * i.e. a coherent 64-bit read of the timebase, high word in r3 and low in r4. The model returns
 * the tick count and lets C's 64-bit return carry it. `__OSGetSystemTime` is C in the same file
 * and already compiled: OSGetTime() + *(OSTime*)0x800030D8, so the bias comes from the guest's own
 * word at MEM1+0x30D8 (part 4).
 * ============================================================================================= */
static enum tls_platform_time_source s_time_source = TLS_TIME_REAL;
static u32  s_timebase_hz;                 /* 0 = DERIVE from the boot info block */
static u64  s_virtual_ticks;
/* 5c.46 AP-GI: HOW FAR A READ OF THE VIRTUAL CLOCK MOVES IT. 0 = it does not (the behaviour every
 * landed body has seen since AP-EZ, bit for bit). A case sets it when a body's observable IS the
 * difference between two reads: `main` stores six reads and subtracts each from the next, so with a
 * still clock all six deltas are 0 BY CONSTRUCTION and the operand order of `subfc`/`subfe` is not
 * observable at all - the case set would be comparing a constant with itself. The step is an INPUT
 * of the case, the same class as the arena pair and the four boot parameters. */
static u32  s_virtual_step;

void tls_platform_set_time(enum tls_platform_time_source src, u32 hz) {
    s_time_source = src;
    if (hz) s_timebase_hz = hz;
}

/* The rate has three sources, in order: a PINNED value (`tls_platform_set_time(src, hz)` with a
 * non-zero hz); the GUEST'S OWN boot info (`OS_BUS_CLOCK / 4` at 0x800000F8, which the port's boot
 * harness writes and which is what the decompiled `OS_TIMER_CLOCK` macro divides by); and the
 * runner's 60 000 000 advance rate as the last resort before MEM1 exists. The 243 MHz / 60 750 000
 * pair is the retail Wi value the runner also writes (`recomp/host_runner.c`), and the 1.25 %
 * difference from 60 000 000 is real: the runner advances `cpu->timebase` by 1 000 000 per 1/60 s
 * frame, which is a SCHEDULE, while the guest's own arithmetic divides ticks by OS_TIMER_CLOCK. */
u32 tls_platform_timebase_hz(void) {
    u32 hz;
    if (s_timebase_hz) return s_timebase_hz;
    hz = tls_boot_timebase_hz();
    return hz ? hz : TLS_PLATFORM_DEFAULT_TIMEBASE_HZ;
}

void tls_platform_advance(u64 ticks) { s_virtual_ticks += ticks; }

void tls_platform_set_virtual_time(u64 ticks) { s_virtual_ticks = ticks; }

/* AP-GI: the case drives the clock's RATE, so a body's own differences of two reads are inputs. */
void tls_platform_set_virtual_time_step(u32 step) { s_virtual_step = step; }

OSTime tls_platform_raw_time(void) {
    u64 ns, whole, part;
    u32 hz;
    if (s_time_source == TLS_TIME_VIRTUAL) {
        if (s_virtual_step) s_virtual_ticks += (u64)s_virtual_step;
        return (OSTime)s_virtual_ticks;
    }
    ns = tls_host_monotonic_ns();
    if (ns == 0u) return 0;
    whole = ns / 1000000000ull;
    part  = ns % 1000000000ull;
    /* tls_platform_timebase_hz(), NOT the raw field: the field is 0 until it is pinned, and
     * multiplying by it would make a real clock read 0 forever - which is exactly what the first
     * run of this change did, and the smoke test's monotonic vector caught it. */
    hz = tls_platform_timebase_hz();
    return (OSTime)(whole * (u64)hz + (part * (u64)hz) / 1000000000ull);
}

OSTime OSGetTime(void) { return tls_platform_raw_time(); }

/* =============================================================================================
 * PART 4 - THE GUEST'S STATE AT THE GUEST'S ADDRESSES (src/OSContext.c, src/OSTime.c).
 * These are the same §8 fixed-address model the 350-symbol data layer already requires.
 * `tls_platform_require_mem1()` is the guard that makes an unmapped MEM1 a NAMED failure instead
 * of a segmentation fault, because the whole point of part 4 is that the layer must not be run
 * before the regions are mapped.
 * ============================================================================================= */
static int s_mem1_warned;
static int tls_platform_mem1_mapped(void) {
    return tls_host_guest_committed((u32)TLS_GUEST_MEM1_BASE);
}

void tls_platform_require_mem1(const char* who) {
    if (s_mem1_warned) return;
    if (!tls_platform_mem1_mapped()) {
        s_mem1_warned = 1;
        fprintf(stderr, "[TLS PLATFORM] %s: MEM1 is not mapped at 0x80000000 - the platform layer's "
                        "guest-address model (tls_platform.h part 4) requires it\n", who);
        fflush(stderr);
    }
}

/* ---- the boot parameters the CW linker script supplied (zero = unset, never invented) ------ */
static u32 s_stack_addr;
static u32 s_stack_end;
static u32 s_sda_base;
static u32 s_sda2_base;
static u32 s_guest_r1;

void tls_platform_set_guest_stack(u32 addr, u32 end) {
    s_stack_addr = addr;
    s_stack_end = end;
    if (s_guest_r1 == 0u) s_guest_r1 = addr;
}
u32 tls_platform_guest_stack_addr(void) { return s_stack_addr; }
u32 tls_platform_guest_stack_end(void) { return s_stack_end; }
void tls_platform_set_guest_sda(u32 sda_base, u32 sda2_base) {
    s_sda_base = sda_base;
    s_sda2_base = sda2_base;
}
u32 tls_platform_guest_r1(void) { return s_guest_r1; }
u32 tls_platform_guest_r2(void) { return s_sda2_base; }
u32 tls_platform_guest_r13(void) { return s_sda_base; }

/* =============================================================================================
 * PART 1 - HALT, AND THE ONE POLICY SWITCH. `tls_platform.h` states why OSPanic keeps the SDK's
 * halt by default and what the runner does instead.
 * ============================================================================================= */
static void (*s_halt)(const char* why);
static int s_panic_returns = -1;

/* AP-GA: THE TREE DEFINES THE HOST RUNTIME'S OWN NAMES, SO `exit()` HERE IS NOT THE HOST'S EXIT.
 * `src/init_user.c:28` contains a guest body `void exit(int status)` (retail: walk the guest's
 * `_dtors` chain, then `PPCHalt`), and the 990 transformed units define the symbol `exit` in the
 * image. In the three harnesses that has never mattered - they link `port/platform` only - but in a
 * NATIVE link the CRT's own `exit()` call resolves to the GUEST body: measured, `main`'s return
 * path ran `exit` -> `_dtors[0]` (0x8072D440, uninitialised guest memory) -> `call *%rax` ->
 * access violation. So the process ends through the platform's OWN termination, which no guest unit
 * can define. The same class covers `abort`, `memcpy`, `memset`, `malloc`, `free`, `puts`, `strlen`
 * (all 8 are DEFINED by the tree in build/native.exe) - see trap (GGGG) in the AP-GA record. */
#if defined(_WIN32)
__declspec(dllimport) void __stdcall ExitProcess(unsigned int uExitCode);
#define TLS_PLATFORM_EXIT(code) ExitProcess((unsigned int)(code))
#else
#define TLS_PLATFORM_EXIT(code) exit(code)
#endif

static void tls_platform_default_halt(const char* why) {
    fprintf(stderr, "[TLS PLATFORM] HALT: %s\n", why ? why : "(no reason given)");
    fflush(stderr);
    TLS_PLATFORM_EXIT(4);
}

void tls_platform_set_halt(void (*fn)(const char* why)) { s_halt = fn; }

void tls_platform_halt(const char* why) {
    if (s_halt) s_halt(why);
    tls_platform_default_halt(why);
}

int tls_platform_panic_returns(void) {
    if (s_panic_returns < 0) {
        const char* v = getenv("TLS_PLATFORM_PANIC");
        s_panic_returns = (v && tls_streq(v, "return")) ? 1 : 0;
    }
    return s_panic_returns;
}

/* =============================================================================================
 * OSReport / OSPanic / OSSetErrorHandler - transcribed from src/OSError.c.
 *
 * `OSErrorHandler __OSErrorTable[OS_ERROR_MAX];` is DATA, and this layer does NOT define it: it is
 * placed at its image address (0x807CB2B0, 0x44 bytes = 17 entries, cross-checked against
 * `build/symbols.map`) by `tools/port_defsym.py --map`, exactly like `__GXData`. So OSSetErrorHandler
 * writes the guest's own table at the guest's own address, which is what OSThread.c reads.
 * The one addition is the `[TLS OSReport] `/`[TLS OSPanic] ` prefix, which the accepted runner
 * prints too (recomp/replacements.c) - it makes the port's console line-for-line greppable against
 * the reference log.
 * ============================================================================================= */
extern OSErrorHandler __OSErrorTable[OS_ERROR_MAX];

void OSReport(const char* msg, ...) {
    va_list args;
    printf("[TLS OSReport] ");
    va_start(args, msg);
    vprintf(msg, args);
    va_end(args);
    fflush(stdout);
}

void OSPanic(const char* file, s32 line, const char* msg, ...) {
    va_list args;
    u32 i;
    u32* sp;

    OSDisableInterrupts();
    printf("[TLS OSPanic] ");
    va_start(args, msg);
    vprintf(msg, args);
    va_end(args);
    printf(" in \"%s\" on line %d.\n", file ? file : "<unknown>", (int)line);
    printf("[TLS OSPanic] \nAddress:      Back Chain    LR Save\n");
    tls_platform_require_mem1("OSPanic back chain");
    for (i = 0, sp = (u32*)(uintptr_t)OSGetStackPointer();
         sp != NULL && sp != (u32*)(uintptr_t)0xFFFFFFFFu && i++ < 16;
         sp = (u32*)(uintptr_t)*sp) {
        printf("[TLS OSPanic] 0x%08x:   0x%08x    0x%08x\n",
               (unsigned)(uintptr_t)sp, (unsigned)*sp, (unsigned)*(sp + 1));
    }
    fflush(stdout);
    if (tls_platform_panic_returns()) return;
    PPCHalt();
}

OSErrorHandler OSSetErrorHandler(OSError error, OSErrorHandler handler) {
    OSErrorHandler prevHandler;
    BOOL enabled;

    tls_platform_require_mem1("OSSetErrorHandler");
    enabled = OSDisableInterrupts();
    prevHandler = __OSErrorTable[error];
    __OSErrorTable[error] = handler;

    if (error == OS_ERROR_FPE) {
        OSThread* thread;
        u32 msr;
        u32 fpscr;

        msr = PPCMfmsr();
        PPCMtmsr(msr | 0x2000u);
        fpscr = PPCMffpscr();

        if (handler != NULL) {
            for (thread = (OSThread*)tls_guest_ptr(tls_guest_ld32(TLS_GUEST_OS_ACTIVE_THREAD_QUEUE));
                 thread != NULL; thread = thread->linkActive.next) {
                thread->context.srr1 |= 0x0900u;
                if ((thread->context.state & 1u) == 0u) {
                    int i;
                    thread->context.state |= 1u;
                    for (i = 0; i < 32; ++i) {
                        *((u32*)&thread->context.fpr[i] + 1) = (u32)-1;
                        *(u32*)&thread->context.fpr[i] = (u32)-1;
                        *((u32*)&thread->context.psf[i] + 1) = (u32)-1;
                        *(u32*)&thread->context.psf[i] = (u32)-1;
                    }
                    thread->context.fpscr = 4;
                }
                thread->context.fpscr |= (__OSFpscrEnableBits & 0xF8u);
                thread->context.fpscr &= 0x6005F8FFu;
            }
            fpscr |= (__OSFpscrEnableBits & 0xF8u);
            msr |= 0x0900u;
        } else {
            for (thread = (OSThread*)tls_guest_ptr(tls_guest_ld32(TLS_GUEST_OS_ACTIVE_THREAD_QUEUE));
                 thread != NULL; thread = thread->linkActive.next) {
                thread->context.srr1 &= ~0x0900u;
                thread->context.fpscr &= ~0xF8u;
                thread->context.fpscr &= 0x6005F8FFu;
            }
            fpscr &= ~0xF8u;
            msr &= ~0x0900u;
        }

        PPCMtfpscr(fpscr & 0x6005F8FFu);
        PPCMtmsr(msr);
    }

    OSRestoreInterrupts(enabled);
    return prevHandler;
}

/* =============================================================================================
 * CONTEXT - transcribed from src/OSContext.c. `OSGetCurrentContext` and `OSInitContext` there are
 * the same three guest words and the same field writes; `OSSetCurrentContext` and `OSSaveContext`
 * are asm and their every store is reproduced below.
 * ============================================================================================= */
/* THE THREE GUEST WORDS ARE 4 BYTES EACH (see tls_platform.h). `*(OSContext**)0x800000D8` is the
 * shape the decompiled OS uses and it is WRONG on x86-64: it takes 0x800000DC with it. */
static OSContext* tls_current_context(void) {
    return (OSContext*)tls_guest_ptr(tls_guest_ld32(TLS_GUEST_OS_CURRENT_CONTEXT));
}
static OSContext* tls_fpu_context(void) {
    return (OSContext*)tls_guest_ptr(tls_guest_ld32(TLS_GUEST_OS_FPU_CONTEXT));
}

/* `static inline void ClearContext(OSContext*)` in src/OSContext.c */
static void ClearContext(OSContext* context) {
    context->mode = 0;
    context->state = 0;
    if (context == tls_fpu_context()) {
        tls_guest_st32(TLS_GUEST_OS_FPU_CONTEXT, 0u);
    }
}

void OSClearContext(OSContext* context) { ClearContext(context); }

OSContext* OSGetCurrentContext(void) {
    tls_platform_require_mem1("OSGetCurrentContext");
    return tls_current_context();
}

/* asm void OSSetCurrentContext(register OSContext* context) - every store of the asm, in order. */
void OSSetCurrentContext(OSContext* context) {
    OSContext* fpu;
    u32 msr;
    u32 srr1;

    tls_platform_require_mem1("OSSetCurrentContext");
    tls_guest_st32(TLS_GUEST_OS_CURRENT_CONTEXT, (u32)(uintptr_t)context);
    tls_guest_st32(TLS_GUEST_OS_CURRENT_CONTEXT_MIRROR, (u32)(uintptr_t)context & ~3u);
    fpu = tls_fpu_context();
    msr = PPCMfmsr();
    if (fpu == context) {
        /* the FPU context belongs to this thread: FP available, and MSR[RI] set */
        srr1 = context->srr1 | 0x2000u;
        context->srr1 = srr1;
        PPCMtmsr(msr | 0x2u);
    } else {
        srr1 = context->srr1 & ~0x2000u;
        context->srr1 = srr1;
        PPCMtmsr((msr & ~0x2000u) | 0x2u);
    }
}

/* asm void OSInitContext(register OSContext* context, register void* pc, register void* sp) */
void OSInitContext(OSContext* context, void* pc, void* sp) {
    context->srr0 = (u32)(uintptr_t)pc;
    context->gpr[1] = (u32)(uintptr_t)sp;
    context->srr1 = 0x9032u;
    context->cr = 0;
    context->xer = 0;
    context->gpr[2] = tls_platform_guest_r2();
    context->gpr[13] = tls_platform_guest_r13();
    context->ctr = 0;
    context->gpr[3] = 0;   /* the asm zeroes 0x0C..0x7C via one `li r0,0` and 30 stores */
    {
        int i;
        for (i = 3; i <= 31; ++i) context->gpr[i] = 0;
        for (i = 0; i < 8; ++i) context->gqr[i] = 0;
    }
    OSClearContext(context);
}

/* asm bool OSSaveContext(register OSContext* context).
 * A RECORD, NOT A SWAP (part 1): the asm saves r13..r31, the seven GQRs, CR, LR, MSR, CTR, XER,
 * r1 and r2 and returns 0; the port has no guest register file, so this records the parts that
 * exist in the model (r1, r2, MSR, and gpr[3] = 1 as the asm leaves it) and leaves the rest as the
 * caller had them, which is what "0 means unsaved" already means. Returning 0 is the honest half:
 * nothing was switched out. */
BOOL OSSaveContext(OSContext* context) {
    int i;
    for (i = 13; i <= 31; ++i) context->gpr[i] = 0;
    for (i = 0; i < 8; ++i) context->gqr[i] = 0;
    context->cr = 0;
    context->lr = 0;
    context->srr0 = 0;
    context->srr1 = PPCMfmsr();
    context->ctr = 0;
    context->xer = 0;
    context->gpr[1] = tls_platform_guest_r1();
    context->gpr[2] = tls_platform_guest_r2();
    context->gpr[3] = 1;
    return FALSE;
}

/* asm void OSLoadContext(register OSContext* context) - `rfi`. NOT IMPLEMENTABLE (part 1): the
 * instruction returns from an exception by restoring SRR0/SRR1 and every GPR, and there is no
 * exception frame and no guest register file to restore. A named fatal beats a stub that returns
 * into a call the guest believes it has left. */
void OSLoadContext(OSContext* context) {
    (void)context;
    tls_platform_halt("OSLoadContext (rfi): the port has no PPC exception/context-switch model");
}

/* asm u32 OSGetStackPointer(void) { mr r3, r1; blr } - the modelled guest r1, which is a BOOT
 * PARAMETER (the pair of CW linker-script symbols `_stack_addr`/`_stack_end` that Phase 1 item (d)
 * owes). Zero until tls_platform_set_guest_stack() is called, and every consumer checks. */
u32 OSGetStackPointer(void) { return tls_platform_guest_r1(); }

/* asm void OSDumpContext(register OSContext* context) - the same fields, in the same order, with
 * the port's own text. The image's format blob is the 0x1CC-byte `lbl_8079C4C0` in the excluded
 * src/OSContext.c; using it would add a guest DATA dependency to a path no run enters (it is only
 * reached from __OSUnhandledException), so the fields are printed directly and this comment is the
 * whole difference. */
void OSDumpContext(OSContext* context) {
    int i;
    if (!context) return;
    OSReport("---------------- Context 0x%08x ----------------\n", (unsigned)(uintptr_t)context);
    for (i = 0; i < 16; ++i) {
        OSReport("r%-2d  = 0x%08x (%14d)  r%-2d  = 0x%08x (%14d)\n",
                 i, context->gpr[i], (int)context->gpr[i],
                 i + 16, context->gpr[i + 16], (int)context->gpr[i + 16]);
    }
    OSReport("LR   = 0x%08x                   CR   = 0x%08x\n", context->lr, context->cr);
    OSReport("SRR0 = 0x%08x                   SRR1 = 0x%08x\n", context->srr0, context->srr1);
    OSReport("\nGQRs----------\n");
    for (i = 0; i < 4; ++i) {
        OSReport("gqr%d = 0x%08x \t gqr%d = 0x%08x\n", i, context->gqr[i], i + 4, context->gqr[i + 4]);
    }
    if (context->state & 1) {
        OSReport("\n\nFPRs----------\n");
        for (i = 0; i < 32; i += 2) {
            OSReport("fr%d \t= %d \t fr%d \t= %d\n", i,
                     (int)(s32)context->fpr[i], i + 1, (int)(s32)context->fpr[i + 1]);
        }
        OSReport("\n\nPSFs----------\n");
        for (i = 0; i < 32; i += 2) {
            OSReport("ps%d \t= 0x%x \t ps%d \t= 0x%x\n", i,
                     (unsigned)(u32)context->psf[i], i + 1, (unsigned)(u32)context->psf[i + 1]);
        }
    }
    OSReport("\nAddress:      Back Chain    LR Save\n");
    {
        u32* sp = (u32*)(uintptr_t)context->gpr[1];
        int n;
        for (n = 0; sp != NULL && sp != (u32*)(uintptr_t)0xFFFFFFFFu && n < 16; ++n) {
            OSReport("0x%08x:   0x%08x    0x%08x\n",
                     (unsigned)(uintptr_t)sp, (unsigned)*sp, (unsigned)*(sp + 1));
            sp = (u32*)(uintptr_t)*sp;
        }
    }
}

/* =============================================================================================
 * ALARMS - transcribed from src/OSAlarm.c, which is C except DecrementerExceptionHandler.
 * PART 1 APPLIES: InsertAlarm orders the queue and SetTimer programs the modelled decrementer, and
 * NOTHING EVER FIRES. The periodic/thread paths are transcribed as far as the queue; the delivery
 * callback is not, because there is no exception to deliver it from.
 * ============================================================================================= */
static struct {
    OSAlarm* head;
    OSAlarm* tail;
} s_alarm_queue;

static inline void tls_alarm_set_timer(OSAlarm* alarm) {
    OSTime delta = alarm->fire - __OSGetSystemTime();
    if (delta < 0) {
        PPCMtdec(0);
    } else if (delta < 0x80000000LL) {
        PPCMtdec((u32)delta);
    } else {
        PPCMtdec(0x7FFFFFFF);
    }
}

void OSCreateAlarm(OSAlarm* alarm) {
    alarm->handler = NULL;
    alarm->tag = 0;
}

static void InsertAlarm(OSAlarm* alarm, OSTime fire, OSAlarmHandler handler) {
    OSAlarm* next;
    OSAlarm* prev;

    if (alarm->period > 0) {
        OSTime time = __OSGetSystemTime();
        fire = alarm->start;
        if (alarm->start < time) {
            fire += (time - alarm->start) / alarm->period * alarm->period + alarm->period;
        }
    }

    alarm->handler = handler;
    alarm->fire = fire;

    for (next = s_alarm_queue.head; next; next = next->next) {
        if (next->fire <= fire) {
            continue;
        }
        alarm->prev = next->prev;
        next->prev = alarm;
        alarm->next = next;
        if (alarm->prev) {
            alarm->prev->next = alarm;
        } else {
            s_alarm_queue.head = alarm;
            tls_alarm_set_timer(alarm);
        }
        return;
    }

    alarm->next = NULL;
    prev = s_alarm_queue.tail;
    s_alarm_queue.tail = alarm;
    alarm->prev = prev;
    if (prev) {
        prev->next = alarm;
    } else {
        s_alarm_queue.head = s_alarm_queue.tail = alarm;
        tls_alarm_set_timer(alarm);
    }
}

void OSSetAlarm(OSAlarm* alarm, OSTime tick, OSAlarmHandler handler) {
    BOOL enabled = OSDisableInterrupts();
    alarm->period = 0;
    InsertAlarm(alarm, __OSGetSystemTime() + tick, handler);
    OSRestoreInterrupts(enabled);
}

void OSCancelAlarm(OSAlarm* alarm) {
    OSAlarm* next;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if (alarm->handler == NULL) {
        OSRestoreInterrupts(enabled);
        return;
    }

    next = alarm->next;
    if (next == NULL) {
        s_alarm_queue.tail = alarm->prev;
    } else {
        next->prev = alarm->prev;
    }

    if (alarm->prev) {
        alarm->prev->next = next;
    } else {
        s_alarm_queue.head = next;
        if (next) {
            tls_alarm_set_timer(next);
        }
    }

    alarm->handler = NULL;
    OSRestoreInterrupts(enabled);
}

void* OSGetAlarmUserData(const OSAlarm* alarm) { return alarm->userData; }

void OSSetAlarmUserData(OSAlarm* alarm, void* userData) {
    alarm->userData = userData;
    alarm->tag = 0xFFFFFFFFu;
}

void __OSCancelThreadAlarms(OSThread* thread) {
    BOOL enabled;
    OSAlarm* alarm;
    OSAlarm* next;

    enabled = OSDisableInterrupts();
    alarm = s_alarm_queue.head;
    next = alarm ? alarm->next : NULL;
    while (alarm) {
        if (alarm->tag == 0xFFFFFFFFu && alarm->userData == thread) {
            OSCancelAlarm(alarm);
        }
        alarm = next;
        next = next ? next->next : NULL;
    }
    OSRestoreInterrupts(enabled);
}

OSAlarm* tls_platform_alarm_head(void) { return s_alarm_queue.head; }
OSAlarm* tls_platform_alarm_tail(void) { return s_alarm_queue.tail; }
int tls_platform_alarm_count(void) {
    OSAlarm* a;
    int n = 0;
    for (a = s_alarm_queue.head; a; a = a->next) ++n;
    return n;
}

/* =============================================================================================
 * MUTEXES - transcribed from src/OSMemory.c (the three bodies are there, as asm) and
 * src/OSMutex.c (__OSUnlockAllMutex). These are REAL mutexes: they keep the guest's own owner /
 * count / queue fields and hand the FIFO to OSWakeupThread, so the shape is the SDK's. Whether a
 * guest thread ever blocks is the thread layer's question (`src/OSThread.c`, which compiles), not
 * this layer's.
 * ============================================================================================= */
void OSInitMutex(OSMutex* mutex) {
    OSInitThreadQueue(&mutex->queue);
    mutex->thread = NULL;
    mutex->count = 0;
}

void OSLockMutex(OSMutex* mutex) {
    BOOL enabled;
    OSThread* currentThread;
    OSMutex* owner;

    enabled = OSDisableInterrupts();
    currentThread = OSGetCurrentThread();
    for (;;) {
        owner = mutex->thread;
        if (owner == NULL) {
            mutex->thread = currentThread;
            ++mutex->count;
            if (currentThread->queueMutex.tail == NULL) {
                currentThread->queueMutex.head = mutex;
            } else {
                currentThread->queueMutex.tail->link.next = mutex;
            }
            mutex->link.prev = currentThread->queueMutex.tail;
            mutex->link.next = NULL;
            currentThread->queueMutex.tail = mutex;
            break;
        } else if (owner == currentThread) {
            ++mutex->count;
            break;
        } else {
            currentThread->mutex = mutex;
            __OSPromoteThread(mutex->thread, currentThread->priority);
            OSSleepThread(&mutex->queue);
            currentThread->mutex = NULL;
        }
    }
    OSRestoreInterrupts(enabled);
}

void OSUnlockMutex(OSMutex* mutex) {
    BOOL enabled;
    OSThread* currentThread;
    OSMutex* next;
    OSMutex* prev;

    enabled = OSDisableInterrupts();
    currentThread = OSGetCurrentThread();
    if (mutex->thread == currentThread) {
        if (--mutex->count == 0) {
            next = mutex->link.next;
            prev = mutex->link.prev;
            if (next == NULL) {
                currentThread->queueMutex.tail = prev;
            } else {
                next->link.prev = prev;
            }
            if (prev == NULL) {
                currentThread->queueMutex.head = next;
            } else {
                prev->link.next = next;
            }
            mutex->thread = NULL;
            if (currentThread->priority < currentThread->base) {
                currentThread->priority = __OSGetEffectivePriority(currentThread);
            }
            OSWakeupThread(&mutex->queue);
        }
    }
    OSRestoreInterrupts(enabled);
}

/* asm void __OSUnlockAllMutex(register OSThread* thread) - every store of the asm, in order. */
void __OSUnlockAllMutex(OSThread* thread) {
    OSMutex* mutex;
    while ((mutex = thread->queueMutex.head) != NULL) {
        if (mutex->link.next == NULL) {
            thread->queueMutex.tail = NULL;
        } else {
            mutex->link.next->link.prev = NULL;
        }
        thread->queueMutex.head = mutex->link.next;
        mutex->count = 0;
        mutex->thread = NULL;
        OSWakeupThread(&mutex->queue);
    }
}
