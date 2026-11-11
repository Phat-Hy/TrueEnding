/* =============================================================================================
 * 5c.46 AP-EZ: the platform layer's smoke test - run, not asserted.
 *
 * The habit this follows is AP-EY's `build/be_test2.c`: a contract is verified by compiling and
 * RUNNING vectors, because "it links" and "it looks right" are available to a wrong implementation
 * too. Four things make this test worth more than a syntax check:
 *
 *  1. IT MAPS MEM1 AT ITS GUEST ADDRESS, AND IT PUTS THE OBJECTS THERE. `tls_platform.h` part 4
 *     says the layer keeps the guest's OS state at 0x800000D4/0x800000D8/0x800030D8 and reads
 *     `__OSErrorTable` at 0x807CB2B0 and `WaitingQueue_807D1030` at 0x807D1030. That has a
 *     consequence the first draft of this test measured the hard way: an `OSContext` on the host
 *     STACK cannot round-trip through those words, because the layer stores a guest u32 pointer
 *     there and a host stack address is 64 bits wide. So every guest object here lives in MEM1 at a
 *     fixed guest address, which is also true of the real tree (`&thread->context`).
 *  2. IT CHECKS THE TWO THINGS THE LAYER MUST NOT DO. There is no PPC exception model:
 *     `OSLoadContext` (`rfi`) and `PPCHalt` must reach `tls_platform_halt` with a NAMED reason, and
 *     the test proves it with a halt handler that longjmps instead of exiting.
 *  3. IT CHECKS THE INTRINSIC DEFECT THIS SESSION FOUND. `f32 f(f32 v) { return __fabs(v); }` is the
 *     decompiled shape of all three `__fabs` call sites; without a declaration gcc reads the double
 *     return out of EAX as an integer. The vector is the shape, not the helper.
 *  4. IT READS THE GUEST ADDRESSES BACK. A layer that had quietly used host globals would pass
 *     every value check; the checks that matter read 0x800000D4 / 0x800000C0 / 0x807CB2B0 /
 *     0x807D1030 directly.
 *
 * The guest one-liners this test does NOT link from the tree (`OSGetCurrentThread`,
 * `OSInitThreadQueue`, `OSWakeupThread`, `OSSleepThread`, `__OSPromoteThread`,
 * `__OSGetEffectivePriority`, `__OSGetSystemTime`) are stubs below, so the test runs without the 990
 * objects. They mirror `src/OSThread.c` / `src/OSTime.c`; the LAYER links against the tree.
 * ============================================================================================= */
#include "tls_platform.h"

#include <stdio.h>
#include <setjmp.h>

/* NO <string.h>: include/types.h declares memcpy/memset with a u32 count in this include set
 * (see tls_platform_os.c), so the port's own helpers stand in for them. */
static int tls_has(const char* hay, const char* needle) {
    const char* h;
    for (h = hay; *h; ++h) {
        const char* a = h;
        const char* b = needle;
        while (*a && *b && *a == *b) { ++a; ++b; }
        if (*b == 0) return 1;
    }
    return 0;
}

/* ---------------------------------------------------------------------------------------------
 * the guest one-liners, transcribed (see the header comment)
 * ------------------------------------------------------------------------------------------- */
/* 0x800000E4 is a GUEST POINTER WORD: 4 bytes, not 8 (tls_platform.h). */
#define TLS_TEST_CURRENT_THREAD_ADDR 0x800000E4u
#define TLS_TEST_CURRENT_THREAD ((OSThread*)tls_guest_ptr(tls_guest_ld32(TLS_TEST_CURRENT_THREAD_ADDR)))

void OSInitThreadQueue(OSThreadQueue* queue) { queue->head = queue->tail = NULL; }
OSThread* OSGetCurrentThread(void) { return TLS_TEST_CURRENT_THREAD; }
void __OSPromoteThread(OSThread* thread, OSPriority priority) { (void)thread; (void)priority; }
void OSSleepThread(OSThreadQueue* queue) { (void)queue; }
void OSWakeupThread(OSThreadQueue* queue) { queue->head = queue->tail = NULL; }
/* src/OSThread.c:157 walks the thread's mutex queue to compute a donated priority. It is
 * UNREACHABLE in this test - OSUnlockMutex only calls it when priority < base, and this test's
 * thread has priority == base - so the stand-in returns the static priority and says so. */
OSPriority __OSGetEffectivePriority(OSThread* thread) { return thread->base; }
OSTime __OSGetSystemTime(void) {
    return OSGetTime() + *(OSTime*)(uintptr_t)TLS_GUEST_OS_START_TIME;
}

/* ---------------------------------------------------------------------------------------------
 * harness
 * ------------------------------------------------------------------------------------------- */
static int s_pass, s_fail;
static void check(const char* what, int cond) {
    if (cond) { ++s_pass; }
    else { ++s_fail; printf("  FAIL  %s\n", what); }
}
static void check_eq(const char* what, unsigned long long got, unsigned long long want) {
    if (got == want) { ++s_pass; }
    else { ++s_fail; printf("  FAIL  %s: got 0x%llx want 0x%llx\n", what, got, want); }
}

static jmp_buf s_halt_jmp;
static char   s_halt_reason[160];
static int    s_halt_count;
static void test_halt(const char* why) {
    unsigned i = 0;
    ++s_halt_count;
    if (why) {
        while (why[i] && i < sizeof(s_halt_reason) - 1) { s_halt_reason[i] = why[i]; ++i; }
    }
    s_halt_reason[i] = 0;
    longjmp(s_halt_jmp, 1);
}

/* the decompiled shape of all three __fabs call sites (game_manager.c:155/256, game_player_magic.c:84) */
static f32 decompiled_fabs_shape(f32 val) { return __fabs(val); }

/* ---- every guest object lives in MEM1 at a fixed guest address (see note 1) ----------------- */
#define ADDR_CTX     0x80100000u
#define ADDR_MUTEX   0x80100400u
#define ADDR_THREAD  0x80100800u
#define ADDR_ALARM   0x80101000u
#define ADDR_STACK   0x80400000u
#define ADDR_STACK_LIMIT 0x80300000u

#define CTX    ((OSContext*)(uintptr_t)ADDR_CTX)
#define MUTEX  ((OSMutex*)(uintptr_t)ADDR_MUTEX)
#define THREAD ((OSThread*)(uintptr_t)ADDR_THREAD)
#define A1     ((OSAlarm*)(uintptr_t)(ADDR_ALARM + 0x000))
#define A2     ((OSAlarm*)(uintptr_t)(ADDR_ALARM + 0x100))
#define A3     ((OSAlarm*)(uintptr_t)(ADDR_ALARM + 0x200))

static void noop_alarm_handler(OSAlarm* alarm, OSContext* context) {
    (void)alarm; (void)context;
}

int main(void) {
    static int marker_a;
    OSTime t0, t1, base;

    printf("=== platform layer smoke test (AP-EZ) ===\n");

    /* ---- part 4: the memory model the layer consumes ---------------------------------------- */
    if (!tls_host_map_guest((u32)TLS_GUEST_MEM1_BASE, (u64)TLS_GUEST_MEM1_SIZE)) {
        printf("  FAIL  MEM1 could not be mapped at 0x80000000 - the layer's model requires it\n");
        return 2;
    }
    ++s_pass;
    printf("  ok    MEM1 mapped at 0x80000000 (64 MiB)\n");
    check_eq("__OSErrorTable is at its image address",
             (unsigned long long)(uintptr_t)&__OSErrorTable[0], 0x807CB2B0ull);
    check_eq("WaitingQueue_807D1030 is at its image address",
             (unsigned long long)(uintptr_t)&WaitingQueue_807D1030[0], 0x807D1030ull);

    /* ---- part 5: the SPR model starts at zero and round-trips ------------------------------- */
    check_eq("HID2 starts at 0", (unsigned long long)tls_platform_hid2(), 0);
    PPCMthid2(0x00000004u);
    check_eq("HID2 round-trips", (unsigned long long)PPCMfhid2(), 0x00000004ull);
    check_eq("L2CR starts at 0", (unsigned long long)tls_platform_l2cr(), 0);
    PPCMtl2cr(0x80000000u);
    check_eq("L2CR round-trips", (unsigned long long)PPCMfl2cr(), 0x80000000ull);
    check_eq("HID0 starts at 0", (unsigned long long)PPCMfhid0(), 0);
    check_eq("MSR starts at 0", (unsigned long long)PPCMfmsr(), 0);
    PPCMtmsr(0x00009032u);
    check_eq("MSR round-trips", (unsigned long long)PPCMfmsr(), 0x00009032ull);

    /* ---- part 2: interrupts are a real MSR[EE] and return the PREVIOUS level ---------------- */
    PPCMtmsr(0x00008000u);                       /* EE set */
    check_eq("interrupts enabled", (unsigned long long)tls_platform_interrupts_enabled(), 1);
    check_eq("first OSDisableInterrupts returns 1", (unsigned long long)OSDisableInterrupts(), 1);
    check_eq("EE is now clear", (unsigned long long)tls_platform_interrupts_enabled(), 0);
    check_eq("nested OSDisableInterrupts returns 0", (unsigned long long)OSDisableInterrupts(), 0);
    check_eq("OSRestoreInterrupts(0) returns 0 (still disabled)", (unsigned long long)OSRestoreInterrupts(0), 0);
    check_eq("OSRestoreInterrupts(1) returns 0 (was disabled)", (unsigned long long)OSRestoreInterrupts(1), 0);
    check_eq("EE is set again", (unsigned long long)tls_platform_interrupts_enabled(), 1);
    check_eq("OSEnableInterrupts on an enabled MSR returns 1", (unsigned long long)OSEnableInterrupts(), 1);
    check_eq("OSDisableInterrupts after that returns 1", (unsigned long long)OSDisableInterrupts(), 1);
    OSRestoreInterrupts(1);

    /* ---- part 3: time. virtual is exact, real is monotonic ---------------------------------- */
    tls_platform_set_time(TLS_TIME_VIRTUAL, 0u);
    tls_platform_set_virtual_time(0u);
    check_eq("timebase hz is the runner's 60 MHz", (unsigned long long)tls_platform_timebase_hz(), 60000000ull);
    tls_platform_advance(1000000u);
    check_eq("virtual OSGetTime == 1 frame at 60 MHz", (unsigned long long)OSGetTime(), 1000000ull);
    tls_platform_advance(1000000u);
    check_eq("virtual OSGetTime advances by 1e6", (unsigned long long)OSGetTime(), 2000000ull);
    tls_platform_set_time(TLS_TIME_REAL, 0u);
    t0 = OSGetTime();
    { volatile int spin = 0; while (spin < 2000000) ++spin; }
    t1 = OSGetTime();
    check("real OSGetTime is monotonic and non-zero", t1 >= t0 && t1 > 0);

    /* ---- the intrinsics, including the defect this session found ---------------------------- */
    check_eq("__cntlzw(0) == 32", (unsigned long long)__cntlzw(0u), 32);
    check_eq("__cntlzw(1) == 31", (unsigned long long)__cntlzw(1u), 31);
    check_eq("__cntlzw(0x80000000) == 0", (unsigned long long)__cntlzw(0x80000000u), 0);
    check_eq("__cntlzw(0x00010000) == 15", (unsigned long long)__cntlzw(0x00010000u), 15);
    check_eq("__cntlzw(0xFFFFFFFF) == 0", (unsigned long long)__cntlzw(0xFFFFFFFFu), 0);
    check_eq("__fabs(-3.5) == 3.5", (unsigned long long)(s64)__fabs(-3.5), 3ull);
    check_eq("decompiled __fabs shape: f(-3.5f) == 3.5f",
             (unsigned long long)(s64)decompiled_fabs_shape(-3.5f), 3ull);
    check_eq("decompiled __fabs shape: f(-0.25f) * 4 == 1",
             (unsigned long long)(s64)(decompiled_fabs_shape(-0.25f) * 4.0f), 1ull);
    check("decompiled __fabs shape keeps the sign OUT", decompiled_fabs_shape(-7.0f) > 0.0f);

    /* ---- part 4: the context model (src/OSContext.c, transcribed) --------------------------- */
    tls_platform_set_guest_stack(ADDR_STACK, ADDR_STACK_LIMIT);
    check_eq("OSGetStackPointer is the boot parameter", (unsigned long long)OSGetStackPointer(), ADDR_STACK);
    tls_platform_zero(CTX, (unsigned)sizeof(OSContext));
    *(u32*)CTX = 0xCCCCCCCCu;                    /* a sentinel the init must clear */
    OSInitContext(CTX, (void*)(uintptr_t)0x80004000u, (void*)(uintptr_t)ADDR_STACK);
    check_eq("OSInitContext sets srr0", (unsigned long long)CTX->srr0, 0x80004000ull);
    check_eq("OSInitContext sets gpr[1]", (unsigned long long)CTX->gpr[1], ADDR_STACK);
    check_eq("OSInitContext sets srr1 = 0x9032", (unsigned long long)CTX->srr1, 0x9032ull);
    check_eq("OSInitContext clears cr", (unsigned long long)CTX->cr, 0);
    check_eq("OSInitContext clears gpr[31]", (unsigned long long)CTX->gpr[31], 0);
    check_eq("OSInitContext clears mode|state",
             (unsigned long long)((u32)CTX->mode | (u32)CTX->state), 0);
    check("OSGetCurrentContext is NULL before anything sets it", OSGetCurrentContext() == NULL);
    OSSetCurrentContext(CTX);
    check_eq("OSSetCurrentContext writes 0x800000D4",
             (unsigned long long)tls_guest_ld32(TLS_GUEST_OS_CURRENT_CONTEXT), ADDR_CTX);
    check_eq("OSSetCurrentContext writes the &~3 mirror at 0x800000C0",
             (unsigned long long)tls_guest_ld32(TLS_GUEST_OS_CURRENT_CONTEXT_MIRROR),
             (unsigned long long)(ADDR_CTX & ~3u));
    check_eq("FP bit CLEARED when 0x800000D8 is not this context",
             (unsigned long long)(CTX->srr1 & 0x2000u), 0);
    tls_guest_st32(TLS_GUEST_OS_FPU_CONTEXT, ADDR_CTX);
    OSSetCurrentContext(CTX);
    check_eq("FP bit SET when 0x800000D8 is this context",
             (unsigned long long)(CTX->srr1 & 0x2000u), 0x2000ull);
    /* THE ASM IS ASYMMETRIC AND THE TEST FOLLOWS IT, not the other way round: the FP-AVAILABLE
     * branch puts 0x2000 into srr1 and only raises MSR[RI] (0x2), because the actual MSR[FP] enable
     * happens on the exception return; the FP-UNAVAILABLE branch CLEARS MSR[FP] as well. */
    check_eq("FP-available branch raises MSR[RI] = 0x2",
             (unsigned long long)(tls_platform_msr() & 0x2u), 0x2ull);
    check_eq("FP-available branch does NOT touch MSR[FP] (it goes to srr1)",
             (unsigned long long)(tls_platform_msr() & 0x2000u), 0);
    PPCMtmsr(0x00002000u);                       /* FP set, so the other branch has something to clear */
    *(u32*)(uintptr_t)TLS_GUEST_OS_FPU_CONTEXT = 0;
    OSSetCurrentContext(CTX);
    check_eq("FP-UNAVAILABLE branch CLEARS MSR[FP]",
             (unsigned long long)(tls_platform_msr() & 0x2000u), 0);
    check_eq("FP-UNAVAILABLE branch also clears srr1's FP bit",
             (unsigned long long)(CTX->srr1 & 0x2000u), 0);
    check_eq("FP-UNAVAILABLE branch raises MSR[RI]",
             (unsigned long long)(tls_platform_msr() & 0x2u), 0x2ull);
    tls_guest_st32(TLS_GUEST_OS_FPU_CONTEXT, ADDR_CTX);
    PPCMtmsr(0);
    OSSetCurrentContext(CTX);
    OSClearContext(CTX);
    check_eq("OSClearContext clears mode|state",
             (unsigned long long)((u32)CTX->mode | (u32)CTX->state), 0);
    check_eq("OSClearContext clears 0x800000D8 when it holds this context",
             (unsigned long long)tls_guest_ld32(TLS_GUEST_OS_FPU_CONTEXT), 0);

    /* ---- the two deliberate fatals --------------------------------------------------------- */
    tls_platform_set_halt(test_halt);
    if (setjmp(s_halt_jmp) == 0) {
        OSLoadContext(CTX);
        check("OSLoadContext halts", 0);
    } else {
        check("OSLoadContext halts with a NAMED reason (rfi)", tls_has(s_halt_reason, "rfi"));
    }
    if (setjmp(s_halt_jmp) == 0) {
        PPCHalt();
        check("PPCHalt halts", 0);
    } else {
        check("PPCHalt halts with a NAMED reason", tls_has(s_halt_reason, "PPCHalt"));
    }
    tls_platform_set_halt(NULL);

    /* ---- the error table: DATA in the guest at 0x807CB2B0, written by the transcribed body --- */
    {
        OSErrorHandler first = (OSErrorHandler)(uintptr_t)0x1111;
        OSErrorHandler second = (OSErrorHandler)(uintptr_t)0x2222;
        OSErrorHandler prev;
        prev = OSSetErrorHandler(3, first);
        check_eq("OSSetErrorHandler returns the previous (NULL) handler",
                 (unsigned long long)(uintptr_t)prev, 0);
        check_eq("the guest table at 0x807CB2B0 holds the new handler",
                 (unsigned long long)(uintptr_t)__OSErrorTable[3], 0x1111ull);
        prev = OSSetErrorHandler(3, second);
        check_eq("OSSetErrorHandler returns the previous handler",
                 (unsigned long long)(uintptr_t)prev, 0x1111ull);
        check_eq("the guest table now holds the second handler",
                 (unsigned long long)(uintptr_t)__OSErrorTable[3], 0x2222ull);
        OSSetErrorHandler(3, NULL);
    }

    /* ---- the alarm queue: ordered, cancellable, and NEVER fired (part 1) -------------------- */
    tls_platform_set_time(TLS_TIME_VIRTUAL, 0u);
    tls_platform_set_virtual_time(0u);
    base = OSGetTime();                          /* 0, and the bias word at 0x800030D8 is 0 */
    check_eq("the virtual clock is reset for the alarm test", (unsigned long long)base, 0);
    OSCreateAlarm(A1);
    OSCreateAlarm(A2);
    OSCreateAlarm(A3);
    check_eq("OSCreateAlarm leaves handler NULL", (unsigned long long)(uintptr_t)A1->handler, 0);
    check_eq("OSCreateAlarm leaves tag 0", (unsigned long long)A1->tag, 0);
    OSSetAlarm(A1, 300, noop_alarm_handler);
    OSSetAlarm(A2, 100, noop_alarm_handler);
    OSSetAlarm(A3, 200, noop_alarm_handler);
    check_eq("3 alarms queued", (unsigned long long)tls_platform_alarm_count(), 3);
    check_eq("head fire == 100", (unsigned long long)A2->fire, 100);
    check_eq("middle fire == 200", (unsigned long long)A3->fire, 200);
    check_eq("tail fire == 300", (unsigned long long)A1->fire, 300);
    check("queue is ordered head..tail by fire",
          tls_platform_alarm_head() == A2 && A2->next == A3 && A3->next == A1);
    check("queue is double-linked",
          tls_platform_alarm_tail() == A1 && A1->prev == A3 && A3->prev == A2 && A2->prev == NULL);
    check_eq("SetTimer programmed the decrementer with the head's delta (100 - 0)",
             (unsigned long long)tls_platform_decrementer(), 100);
    OSSetAlarmUserData(A1, &marker_a);
    check_eq("OSGetAlarmUserData round-trips",
             (unsigned long long)(uintptr_t)OSGetAlarmUserData(A1), (unsigned long long)(uintptr_t)&marker_a);
    check_eq("OSSetAlarmUserData marks tag 0xFFFFFFFF", (unsigned long long)A1->tag, 0xFFFFFFFFull);
    OSCancelAlarm(A3);
    check_eq("cancel leaves 2", (unsigned long long)tls_platform_alarm_count(), 2);
    check("cancel relinks head.next to tail", A2->next == A1 && A1->prev == A2);
    check_eq("head fire is still 100", (unsigned long long)tls_platform_alarm_head()->fire, 100);
    {
        OSThread* t = THREAD;
        tls_platform_zero(t, (unsigned)sizeof(OSThread));
        A1->userData = t;                        /* tag is already 0xFFFFFFFF */
        __OSCancelThreadAlarms(t);
        check_eq("__OSCancelThreadAlarms cancels the tagged, matching alarm",
                 (unsigned long long)tls_platform_alarm_count(), 1);
        check("the survivor is A2", tls_platform_alarm_head() == A2);
    }
    OSCancelAlarm(A2);
    check_eq("queue empty", (unsigned long long)tls_platform_alarm_count(), 0);
    check("head and tail are NULL",
          tls_platform_alarm_head() == NULL && tls_platform_alarm_tail() == NULL);

    /* ---- mutexes: real owner/count/queue, transcribed from src/OSMemory.c ------------------- */
    {
        OSThread* t = THREAD;
        OSMutex* m = MUTEX;
        tls_platform_zero(t, (unsigned)sizeof(OSThread));
        t->priority = 10;
        t->base = 10;
        tls_guest_st32(TLS_TEST_CURRENT_THREAD_ADDR, (u32)(uintptr_t)t);
        tls_platform_zero(m, (unsigned)sizeof(OSMutex));
        *(u32*)m = 0xCCCCCCCCu;
        OSInitMutex(m);
        check("OSInitMutex clears the queue", m->queue.head == NULL && m->queue.tail == NULL);
        check("OSInitMutex clears owner and count", m->thread == NULL && m->count == 0);
        OSLockMutex(m);
        check_eq("lock sets count 1", (unsigned long long)m->count, 1);
        check("lock sets the owner", m->thread == t);
        check("lock queues the mutex on the thread",
              t->queueMutex.head == m && t->queueMutex.tail == m);
        check("the first mutex's links are NULL", m->link.next == NULL && m->link.prev == NULL);
        OSLockMutex(m);
        check_eq("recursive lock counts 2", (unsigned long long)m->count, 2);
        OSUnlockMutex(m);
        check_eq("unlock leaves count 1", (unsigned long long)m->count, 1);
        OSUnlockMutex(m);
        check_eq("final unlock clears the count", (unsigned long long)m->count, 0);
        check("final unlock clears the owner", m->thread == NULL);
        check("final unlock unqueues the mutex",
              t->queueMutex.head == NULL && t->queueMutex.tail == NULL);
        OSLockMutex(m);
        OSLockMutex(m);
        __OSUnlockAllMutex(t);
        check_eq("__OSUnlockAllMutex clears the count", (unsigned long long)m->count, 0);
        check("__OSUnlockAllMutex clears the owner", m->thread == NULL);
        check("__OSUnlockAllMutex empties the thread's mutex queue",
              t->queueMutex.head == NULL && t->queueMutex.tail == NULL);
    }

    /* ---- the DVD waiting queue: four self-linked heads at 0x807D1030 ------------------------ */
    __DVDClearWaitingQueue();
    {
        u32* q = WaitingQueue_807D1030;
        int i, ok = 1;
        for (i = 0; i < 4; ++i) {
            if (q[i * 2] != (u32)(uintptr_t)(q + i * 2)) ok = 0;
            if (q[i * 2 + 1] != (u32)(uintptr_t)(q + i * 2)) ok = 0;
        }
        check("__DVDClearWaitingQueue self-links all four priority heads", ok);
    }

    printf("\n=== %d passed, %d failed ===\n", s_pass, s_fail);
    return s_fail == 0 ? 0 : 1;
}
