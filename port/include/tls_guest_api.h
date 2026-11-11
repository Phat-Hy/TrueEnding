#ifndef TLS_GUEST_API_H
#define TLS_GUEST_API_H

/* =============================================================================================
 * 5c.46 AP-FA: DECISION (c) - THE GUEST FUNCTION PROTOTYPES, IN ONE PLACE.
 *
 * The problem, measured. `tools/port_split.py` removed every PowerPC `asm` body from a compiled
 * unit and left a DECLARATION behind, generated from nothing but the name - so the tree holds
 *   `extern void PSVECMag(void);`             in 231 units,
 *   `extern f32  PSVECMag(const void *v);`   in 1 unit (`game_scene.c`, hand-fixed),
 * and 990/990 compiles because each unit's declaration agrees with its own (absent) call sites.
 * That is the `__fabs` shape (AP-EZ lesson (lll)): a signature the compiler cannot check, which
 * compiles and produces wrong codegen the moment a body exists. Here the census is sharper than
 * `__fabs` and worth writing down exactly, because it decides how the header must be used:
 *
 *   symbol            (void) declarations   correct declarations   CALL SITES
 *   PSVECDotProduct        112                    0                1  - `PSVECDotProduct();`
 *   PSVECSquareMag         222                    1                1  - `PSVECSquareMag(v)` (correct)
 *   PSVECMag               231                    1                1  - `PSVECMag(v)`       (correct)
 *   PSMTXMultVec           322                    1                1  - `PSMTXMultVec(m, v, v)` (correct)
 *   PSMTXQuat                9                    0                1  - `PSMTXQuat();`
 *
 * (Measured by `python tools/port_code_proto.py`, which is the tool that must keep this table
 * honest: it parses THESE prototypes and censuses the tree against them.)
 *
 * So the `(void)` declarations are INERT (that unit never calls the symbol) and the three call
 * sites that exist all sit in units that already carry the correct prototype - which is why the
 * link is exact with no declaration rewritten. Two call sites CANNOT be made correct by any
 * transform, because the decompiled body passes NO ARGUMENTS (`game_stage_bgm.c:1338`'s
 * `vec3_dot()` and `game_quest_reward.c:108`): those are decompilation defects in a wrapper, they
 * are REFUSED and named by `tools/port_code_proto.py`, and inventing arguments for them would be
 * a guess wearing a repair's clothes.
 *
 * WHY A FORCE-INCLUDE IS NOT THE MECHANISM FOR THESE FIVE, stated because it is the obvious idea
 * and it FAILS MEASURED: force-including `f32 PSVECMag(const void *)` into the tree is a
 * redefinition error in all 230 units that declare `(void)` (C11 6.7p4), so the 990/990 would
 * break on 230 files before any of the port ran. The header below is therefore force-included into
 * the PORT'S OWN units (`tools/port_platform.py` adds `-include tls_guest_api.h` for
 * `port/code/`), which is where the `__fabs` lesson actually applies - new code with no visible
 * prototype - and the TREE'S side is CHECKED rather than edited: `tools/port_code_proto.py`
 * classifies every declaration and every call site of every implemented symbol and prints
 *     implemented = compatible call sites + refused call sites + declaration-only units
 * with the refusals named. That is the (c) decision: ONE canonical signature, a check that the
 * tree agrees where it matters, and a named refusal where the tree cannot.
 * ============================================================================================= */

#include "tls_port_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- guest DATA the transliterated bodies read (placed by tools/port_defsym.py; the values come
 * from the RETAIL image, so a read must go through the big-endian accessor - `tls_bef32_ld`). */
extern f32 lbl_80888550;   /* 1.0  - PSMTXQuat's `lfs f1`   (0x3F800000 in orig/main.dol) */
extern f32 lbl_80888578;   /* 0.5  - PSVECMag's `lfs f4`    (0x3F000000) */
extern f32 lbl_8088857C;   /* 3.0  - PSVECMag's `lfs f3`    (0x40400000) */

/* ---- vec.c (GEKKO paired-single vector math; body: src/vec.c's `asm` block) ----------------- */
f32  PSVECDotProduct(const void *a, const void *b);
f32  PSVECSquareMag(const void *v);
f32  PSVECMag(const void *v);

/* ---- mtx.c --------------------------------------------------------------------------------- */
void PSMTXMultVec(const void *m, const void *src, void *dst);
void PSMTXQuat(void *m, const void *q);

#ifdef __cplusplus
}
#endif

#endif /* TLS_GUEST_API_H */
