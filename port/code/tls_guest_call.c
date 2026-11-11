/* =============================================================================================
 * 5c.46 AP-FD: the guest indirect call. The model and the decisions are in
 * `port/include/tls_guest_call.h`; this is the dispatch, and it is deliberately small enough to
 * audit in one screen.
 * ============================================================================================= */
#include "tls_guest_call.h"
#include "tls_platform.h"

typedef struct {
    u32 addr;
    tls_guest_call_fn fn;
} tls_guest_binding;

static tls_guest_binding s_binding[TLS_GUEST_CALL_BINDINGS];
static int   s_nbinding;
static tls_guest_resolver s_resolver;
static u32   s_calls;
static u32   s_unbound;

/* The halt message. `tls_platform_halt` takes a `const char*` and does not return, so a static
 * buffer is enough - and formatting it by hand keeps the layer free of stdio (the platform layer's
 * `OSReport` owns printing, and a halt may happen before OSReport is usable). */
static char s_msg[64];

static char* put_hex32(char* p, u32 v) {
    static const char hex[] = "0123456789ABCDEF";
    int shift;
    *p++ = '0';
    *p++ = 'x';
    for (shift = 28; shift >= 0; shift -= 4)
        *p++ = hex[(v >> shift) & 0xFu];
    return p;
}

static const char* unbound_message(u32 addr) {
    static const char head[] = "guest call to an UNBOUND address ";
    char* p = s_msg;
    int i;
    for (i = 0; i < (int)sizeof(head) - 1; ++i)
        *p++ = head[i];
    p = put_hex32(p, addr);
    *p = '\0';
    return s_msg;
}

void tls_guest_call_reset(void) {
    int i;
    for (i = 0; i < TLS_GUEST_CALL_BINDINGS; ++i) {
        s_binding[i].addr = 0u;
        s_binding[i].fn = (tls_guest_call_fn)0;
    }
    s_nbinding = 0;
    s_resolver = (tls_guest_resolver)0;
    s_calls = 0u;
    s_unbound = 0u;
}

int tls_guest_call_bind(u32 addr, tls_guest_call_fn fn) {
    int i;
    if (addr == 0u || fn == (tls_guest_call_fn)0)
        return 0;
    for (i = 0; i < s_nbinding; ++i) {
        if (s_binding[i].addr == addr) {
            s_binding[i].fn = fn;      /* re-bind: the last binding wins, and it is not a new slot */
            return 1;
        }
    }
    if (s_nbinding >= TLS_GUEST_CALL_BINDINGS)
        return 0;
    s_binding[s_nbinding].addr = addr;
    s_binding[s_nbinding].fn = fn;
    ++s_nbinding;
    return 1;
}

void tls_guest_call_set_resolver(tls_guest_resolver resolver) {
    s_resolver = resolver;
}

u32 tls_guest_call5(u32 addr, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    int i;
    ++s_calls;
    for (i = 0; i < s_nbinding; ++i) {
        if (s_binding[i].addr == addr)
            return s_binding[i].fn(r3, r4, r5, r6, r7);
    }
    if (s_resolver != (tls_guest_resolver)0)
        return s_resolver(addr, r3, r4, r5, r6, r7);
    ++s_unbound;
    tls_platform_halt(unbound_message(addr));
    return 0u;                          /* unreachable: tls_platform_halt is noreturn */
}

/* AP-FG: the (r3, r4) form, unchanged for every AP-FD caller, with the three registers that body
 * never sets passed as zero. One dispatch, one counter, so a mixed body cannot double-count. */
u32 tls_guest_call(u32 addr, u32 r3, u32 r4) {
    return tls_guest_call5(addr, r3, r4, 0u, 0u, 0u);
}

u32 tls_guest_call_count(void) { return s_calls; }
u32 tls_guest_call_unbound(void) { return s_unbound; }
