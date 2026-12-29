// NMaths::GetRootsNumerically<CCotMethod>(float range_start, float range_end, const CCotMethod& func, long num_roots, long num_asymptotes) -- bracket and refine projectile angle roots
// Leaf: ??$GetRootsNumerically@VCCotMethod@?A0x142e7368@@@NMaths@@YI?AV?$vector@MV?$allocator@M@std@@@std@@MMABVCCotMethod@?A0x142e7368@@JJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0087AFF0; identity FableWin.pdb ??$GetRootsNumerically@VCCotMethod@?A0x0bcf170b@@@NMaths@@... (anonymous-namespace class, Leaf matched by prefix).
// Match lever: GetValue returns its double expression through an explicit (float) cast; the implicit return conversion left the
//   scaled angle consumed early (fxch/fdivp st(1)) where retail keeps it on the x87 stack and pops it after the add (fld st(1) / fdivp st(2) / faddp st(2) / fstp st(0)).
//   The function object is the one of engine/NCameraModes_CProjectileWeaponParams.h, the template that of engine/NMaths_GetRootsNumerically.h;
//   TWO_PI comes from engine/GFTwoPi_Flee.h (the shared pick-any definition of 0x0124F2B8, value visible).
// Flags: /Gr
// Template text (re-port, audit 2026-11-20, with row 0x008185B0): NMaths::GetRootsNumerically<F> is now the Ego_d-shaped text of that
//   row (line table 32..168 and block-scoped locals; evidence and the measurements in its header), so that every instance of the
//   template is compiled from one text. Byte-neutral here: this row is RELOCATION_MATCH with the old and the new template text.
// Inferred: in the template, the do-loop's first value is `func.GetValue(r_start)` (not `mod_range_start`; the same value, Ego_d's line
//   54 is 21 bytes either way) -- fitted by row 0x008185B0, carried here with the rest of the text.
#include "stlport/fable_containers.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_CREATURE_NAV_FLEE_COVER_PASS30
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#define FABLE_RETAIL_PROJECTILE_ROOT_METHODS_ONLY
#include "engine/GFTwoPi_Flee.h"
#include "engine/NCameraModes_CProjectileWeaponParams.h"

template std::vector<float> __fastcall NMaths::GetRootsNumerically<CCotMethod>(float, float, const CCotMethod&, long, long);
