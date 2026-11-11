/* =============================================================================================
 * 5c.46 AP-FD: THE GUEST INDIRECT CALL - the port's ONE door from transliterated guest code into
 * guest code that has no native body.
 *
 * WHY THIS EXISTS, MEASURED. `town_updateInteractionPoints` (`src/game_town.c`, 828 PPC bytes,
 * 0.032 % of the accepted timeline, READY in AP-FC's graph, on the boot path at layer 3) is the
 * first body in the queue that is not a leaf: seven times it reads a VTABLE POINTER out of its own
 * object (`lwz r12, 0x38(r28)`), reads a FUNCTION POINTER out of that table (`lwz r12, 0x18(r12)`),
 * loads it into CTR and executes `bctrl`. The retail text says the same thing at the same
 * addresses (`0x80083B28` / `0x80083B34` / `0x80083B3C`), so this is not a decompilation artefact:
 * **the function's whole meaning is seven calls through guest function pointers.**
 *
 * The code layer had no way to express that. Every body landed so far (AP-FA's five paired-single
 * functions, AP-FB's seven integer/pointer leaves) is a LEAF. A `bctrl` to a guest address cannot
 * be a C call to a name, and it cannot be silently skipped either - a skipped call turns
 * "the guest asked a virtual method whether the id is in its range" into "the answer is 0", which
 * compiles, links, runs, and is wrong.
 *
 * WHAT THE MODEL IS, AND WHAT IT IS NOT.
 *   - It is NOT a re-entry into guest code. The port has no interpreter and will not get one; the
 *     destination of the native port is native bodies for all 15 499 `asm` functions.
 *   - It IS a resolved call: `tls_guest_call(addr, r3, r4)` looks `addr` up in a BINDING TABLE of
 *     native functions, exactly as the runner's own dispatcher maps a guest pc to a chunk. A
 *     binding is what a body becomes when it is transliterated, so this is the seam where the
 *     queue's next 155 independent bodies plug in - and the seam item (d) needs, because AP-FC
 *     measured that the boot leaves the static call graph after 198 functions precisely because
 *     threads, callbacks and dispatch tables are POINTERS (7 281 900 indirect calls / 1 723
 *     (site,target) pairs in the project's own census).
 *   - An address with NO binding is a **named fatal** through `tls_platform_halt()`, the same
 *     decision the layer already takes for `OSLoadContext`'s `rfi` and for an enabled FP exception.
 *     The alternative - return 0 - is the failure mode this header exists to prevent: it would make
 *     every unported virtual method answer "not in range" and the guest would walk past all seven
 *     regions and return normally. A halt names the address; a 0 says nothing.
 *   - A RESOLVER can be installed for a case that wants different behaviour (the proof's recording
 *     stub; a boot's "log and continue"). It is checked only after the binding table, so a real
 *     binding can never be shadowed by a test hook.
 *
 * THE REGISTER CONTRACT, STATED SO IT IS NOT DISCOVERED LATER. A guest call takes (r3, r4) and
 * returns r3; every other GPR is VOLATILE across it (the PPC EABI's caller-saved set), including
 * r4. A transliterated body that calls `tls_guest_call` therefore cannot know r4's value after the
 * call, and the retail code never relies on it: at `0x80083B3C` the second vtable call passes
 * whatever the first callee left in r4, and the only call that needs r4 sets it first
 * (`or r4, r29, r29` at `0x80083B78`). The port passes r4 through unchanged, which is one of the
 * values the hardware could have produced and is unobservable in this body. It is a MODELLED
 * ASSUMPTION, named here, and it is the same class as the layer's absent CR model: a thing the
 * guest cannot observe that the port therefore does not reconstruct.
 * ============================================================================================= */
#ifndef TLS_GUEST_CALL_H
#define TLS_GUEST_CALL_H

#include "tls_port_types.h"

/* A transliterated guest function's native form. FIVE argument registers, widened in AP-FG from
 * AP-FD's two: `fn_80082CAC` (`src/game_dungeon.c`) calls two vtable slots with
 * `(r3, r4, r5, r6, r7) = (self + 0x138, byte total, 0x20, 0, arena name)`, and AP-FD's own note said
 * the shape to use for that is "a wider typedef rather than a reinterpreted one". r3..r10 are the
 * PPC EABI's caller-saved argument set; r3..r7 is the widest shape anything in the queue reads, so
 * five is where it stops. A binding that ignores the tail simply takes fewer arguments. */
typedef u32 (*tls_guest_call_fn)(u32 r3, u32 r4, u32 r5, u32 r6, u32 r7);

/* The fallback for an address with no binding. Returning a value means "the port decided"; the
 * resolver is where a boot harness logs what it cannot yet do. */
typedef u32 (*tls_guest_resolver)(u32 addr, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7);

/* 32 bindings: more than the 15 call sites the current queue contains, and small enough that a
 * linear scan costs nothing next to the guest work it stands for. Full table -> bind reports 0. */
#define TLS_GUEST_CALL_BINDINGS 32

/* Unbind everything, clear the counters and the resolver. Called by the tests before a case. */
void tls_guest_call_reset(void);

/* Bind `addr` to `fn`. Returns 1 on success, 0 if the table is full or the arguments are zero. */
int tls_guest_call_bind(u32 addr, tls_guest_call_fn fn);

/* Install (or clear, with NULL) the fallback used when an address has no binding. */
void tls_guest_call_set_resolver(tls_guest_resolver resolver);

/* Perform the guest call. Returns the callee's r3. If the address is unbound and no resolver is
 * installed, `tls_platform_halt()` is called with a message naming the address - i.e. the default
 * behaviour of an unported call is a STOP, never a 0.
 *
 * `tls_guest_call` is the (r3, r4) form every AP-FD body uses and passes ZEROS for r5..r7;
 * `tls_guest_call5` is the full form `fn_80082CAC` needs. Both funnel into one dispatch, so a
 * binding is looked up exactly once and the counters see every call. */
u32 tls_guest_call(u32 addr, u32 r3, u32 r4);
u32 tls_guest_call5(u32 addr, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7);

/* The counters the proof reads: calls attempted, and calls that found neither a binding nor a
 * resolver (the second is only non-zero if a resolver returned instead of halting). */
u32 tls_guest_call_count(void);
u32 tls_guest_call_unbound(void);

#endif /* TLS_GUEST_CALL_H */
