/* =============================================================================================
 * 5c.46 AP-EZ (2): the guest one-liners the PLATFORM TESTS borrow, so that both `platform_test.c`
 * (the layer's own contract) and `boot_test.c` (the image + the data layer) can run WITHOUT the 990
 * compiled objects. Every one is a transcription of a body that already compiles in the tree
 * (`src/OSThread.c`, `src/OSTime.c`), and the LAYER links against the tree, never against this file.
 *
 * This file is NOT a layer unit: `tools/port_platform.py` keeps it out of the object set that is
 * linked against the tree, because three of these names are defined there.
 * ============================================================================================= */
#include "tls_platform.h"

/* 0x800000E4 is a GUEST POINTER WORD: 4 bytes, not 8 (tls_platform.h). */
#define TLS_TEST_CURRENT_THREAD_ADDR 0x800000E4u
#define TLS_TEST_CURRENT_THREAD ((OSThread*)tls_guest_ptr(tls_guest_ld32(TLS_TEST_CURRENT_THREAD_ADDR)))

/* ---------------------------------------------------------------------------------------------
/* 0x800000E4 is a GUEST POINTER WORD: 4 bytes, not 8 (tls_platform.h). */
#define TLS_TEST_CURRENT_THREAD_ADDR 0x800000E4u
#define TLS_TEST_CURRENT_THREAD ((OSThread*)tls_guest_ptr(tls_guest_ld32(TLS_TEST_CURRENT_THREAD_ADDR)))

/* ---------------------------------------------------------------------------------------------
 * AP-FK: THE THREE ACCESSORS `fn_800D6898` BORROWS from `src/GXTexture.c` (lines 69/94/109). The
 * PORT links the tree's own bodies - `nm build/port_be/GXTexture.o` lists all three as `T` - but a
 * TEST harness has no 990 objects, so these are the same expressions on the same guest words,
 * transcribed from the tree's transformed copies (`tls_beptr_ld` for the guest pointer, `tls_be32_ld`
 * for the key's 24 bits, a raw byte for the flag). They live here for the same reason the four
 * OSThread/OSTime shims below do, and this file is still kept OUT of the object set the real port
 * links against the tree - three of these names are defined there.
 * ------------------------------------------------------------------------------------------- */
void *fn_80616400(const void *obj) { return tls_beptr_ld((const char *)obj + 0x14); }
u32   fn_806163B0(const void *p)   { return (tls_be32_ld((const u8 *)p + 0xc) & 0x00FFFFFFu) << 5; }
u32   fn_80616430(const void *obj) { return *(const u8 *)((const char *)obj + 0x1f) & 1u; }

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
 * 5c.46 AP-FG: the arena pair, for the two harnesses that do NOT link the 990 objects.
 *
 * `src/OSArena.c` compiles in the tree and defines all twelve of these; the platform link uses
 * those. `build/code_check/probe.exe` and `build/code_test.exe` do not link the tree, and
 * `fn_80082CAC` calls four of them, so they are transcribed here - the same rule as the five
 * thread/time bodies above: "a transcription of a body that already compiles in the tree".
 *
 * The GUEST layout matters: the tree's versions hold `void*` (8 bytes on the host) and these hold a
 * `u32` guest address, which is exactly the distinction `port/code/dungeon.c`'s header draws for
 * `__register_global_object`'s 12-vs-24-byte `DestructorChain`. Here the value is an ADDRESS that
 * the caller narrows, so a u32 is the right width and the two agree on every value.
 * ------------------------------------------------------------------------------------------- */
static u32 s_stub_mem1_lo = 0xFFFFFFFFu, s_stub_mem1_hi = 0u;
static u32 s_stub_mem2_lo = 0xFFFFFFFFu, s_stub_mem2_hi = 0u;

void* OSGetMEM1ArenaHi(void) { return (void*)(uintptr_t)s_stub_mem1_hi; }
void* OSGetMEM1ArenaLo(void) { return (void*)(uintptr_t)s_stub_mem1_lo; }
void* OSGetMEM2ArenaHi(void) { return (void*)(uintptr_t)s_stub_mem2_hi; }
void* OSGetMEM2ArenaLo(void) { return (void*)(uintptr_t)s_stub_mem2_lo; }
void  OSSetMEM1ArenaHi(void* addr) { s_stub_mem1_hi = (u32)(uintptr_t)addr; }
void  OSSetMEM1ArenaLo(void* addr) { s_stub_mem1_lo = (u32)(uintptr_t)addr; }
void  OSSetMEM2ArenaHi(void* addr) { s_stub_mem2_hi = (u32)(uintptr_t)addr; }
void  OSSetMEM2ArenaLo(void* addr) { s_stub_mem2_lo = (u32)(uintptr_t)addr; }


/* ---------------------------------------------------------------------------------------------
 * 5c.46 AP-FW: `fn_805ED460` - the tree's own COMPILED body (`src/OSCache.c:248`), borrowed by the
 * focus pipeline exactly as AP-FK borrows GXTexture.c's three accessors and AP-FQ borrows
 * `atn_LH_Texture_destructAndFree`. The PORT links the tree's copy; this transcription exists so the
 * two harnesses, which have no 990 objects, can run the same call. It is a transcription of the
 * tree's C and calls the port's own `fn_805ED400` - the DMA's two SPR writes and, on THIS side, no
 * copy (trap (PP)).
 * ------------------------------------------------------------------------------------------- */
u32 fn_805ED460(void* dest, void* src, u32 nBytes) {
    u32 blocks = (nBytes + 31u) >> 5;
    u32 count = (blocks + 127u) >> 7;
    /* THE RETURN IS THE WHOLE CONTRACT (AP-FQ's trap (HHH)): the caller hands this value straight to
     * `fn_805ED5A0` as the queue length to wait for, so it is transcribed exactly - `(blocks+127)>>7`,
     * one per 128-block run. THE SPR WRITES ARE NOT REPEATED HERE: `fn_805ED400` owns them, and only
     * the code harness links it; `platform_test.exe`/`boot_test.exe` link THIS file and nothing from
     * `port/code`, so calling it would be an undefined reference (measured - that is how this comment
     * got written). Nothing in either of those harnesses observes DMA_U/DMA_L, and nothing anywhere
     * observes the (unmodelled) transfer. */
    (void)dest;
    (void)src;
    (void)blocks;
    return count;
}
