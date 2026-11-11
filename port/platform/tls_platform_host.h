#ifndef TLS_PLATFORM_HOST_H
#define TLS_PLATFORM_HOST_H

/* 5c.46 AP-EZ: the host API, isolated so that exactly ONE file in the platform layer includes a
 * host header. See tls_platform_host.c for why that matters (include/types.h owns memcpy/memset
 * with a u32 count, <windows.h> owns SetTimer, and neither can share a translation unit with the
 * SDK include set). Included FIRST by tls_platform.h, before revolution/os.h, so the host types
 * are seen by a clean preprocessor state. */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void* tls_host_map_guest(uint32_t addr, uint64_t size);
int   tls_host_guest_committed(uint32_t addr);
uint64_t tls_host_monotonic_ns(void);

#ifdef __cplusplus
}
#endif

#endif /* TLS_PLATFORM_HOST_H */
