/* =============================================================================================
 * 5c.46 AP-EZ: THE HOST API - the only file in the platform layer that includes a host header.
 *
 * This split is not cosmetic. `include/types.h` (reached by every unit through
 * `revolution/os.h`) declares
 *     void* memcpy(void* dest, const void* src, u32 count);
 *     void* memset(void* dest, int val, u32 count);
 * and `<windows.h>` pulls in MinGW's `<string.h>`, which declares the same two with a `size_t`
 * count: the two cannot share a translation unit, and `<windows.h>` also owns the identifier
 * `SetTimer`, which is a function in `src/OSAlarm.c`. So the host calls live here, behind three
 * plain functions, and every other file in the layer stays host-header-free.
 *
 * WHAT IS HERE: the guest-address mapping the §8 model requires (VirtualAlloc at 0x80000000, which
 * `build/guest_map_test.c` measured as working on Win64), a query for whether a region is
 * committed, and a monotonic host clock for `OSGetTime`.
 * ============================================================================================= */
#include "tls_platform_host.h"

#if defined(_WIN32)
#  include <windows.h>
#else
#  include <time.h>
#  include <sys/mman.h>
#endif

/* Map a guest region at its REAL address. This is the assumption the whole data layer rests on
 * (`tools/port_defsym.py`: 350 symbols placed at their image addresses), so it is one function with
 * one comment rather than a call spelled out in three places. */
void* tls_host_map_guest(u32 addr, u64 size) {
#if defined(_WIN32)
    return VirtualAlloc((void*)(uintptr_t)addr, (SIZE_T)size, MEM_RESERVE | MEM_COMMIT,
                        PAGE_READWRITE);
#else
    void* p = mmap((void*)(uintptr_t)addr, (size_t)size, PROT_READ | PROT_WRITE,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    return (p == MAP_FAILED) ? 0 : p;
#endif
}

int tls_host_guest_committed(u32 addr) {
#if defined(_WIN32)
    MEMORY_BASIC_INFORMATION mbi;
    if (VirtualQuery((const void*)(uintptr_t)addr, &mbi, sizeof(mbi)) == 0) return 0;
    return (mbi.State == MEM_COMMIT) ? 1 : 0;
#else
    (void)addr;
    return 1;
#endif
}

u64 tls_host_monotonic_ns(void) {
#if defined(_WIN32)
    static LARGE_INTEGER freq;
    static LARGE_INTEGER base;
    static int ready;
    LARGE_INTEGER now;
    u64 delta;
    if (!ready) {
        QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&base);
        ready = 1;
    }
    QueryPerformanceCounter(&now);
    delta = (u64)(now.QuadPart - base.QuadPart);
    return (delta / (u64)freq.QuadPart) * 1000000000ull +
           ((delta % (u64)freq.QuadPart) * 1000000000ull) / (u64)freq.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (u64)ts.tv_sec * 1000000000ull + (u64)ts.tv_nsec;
#endif
}
