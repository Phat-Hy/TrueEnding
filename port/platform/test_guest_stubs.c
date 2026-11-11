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

