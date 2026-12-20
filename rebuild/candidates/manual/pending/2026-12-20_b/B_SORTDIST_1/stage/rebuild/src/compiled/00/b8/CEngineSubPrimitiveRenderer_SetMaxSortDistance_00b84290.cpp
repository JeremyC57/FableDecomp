// CEngineSubPrimitiveRenderer::SetMaxSortDistance @ 0x00b84290
// Leaf: ?SetMaxSortDistance@CEngineSubPrimitiveRenderer@@QAEXM@Z
// Name (B_SORTDIST_1, link-first group 2): Ego_r.pdb / FableWin.pdb ?SetMaxSortDistance@CEngineSubPrimitiveRenderer@@QAEXM@Z, the member its
//   caller 0x00B33B50 binds (header opt-in FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_SETMAXSORTDISTANCE_DECL); the row was a __fastcall free
//   function with the renderer as its first argument (same registers and `ret 4`).
// Body: engine/CEngineSubPrimitiveRenderer.h's inline (FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_CTOR): MaxSortDistance = distance,
//   SortDistanceMultiplier = 2^30 / distance. The constructor row 0x00B84470 emits the same inline as a pick-any COMDAT (comdat_cmp
//   IDENTICAL to this row's), so this row is the home of an inline body (rule-3 home change form (b)): the scaffolding helper below emits it
//   as this row's pick-any COMDAT. The 2^30 numerator is the float pool constant 0x012A3A20 (`__real@4e800000`; the landed row named it
//   g_sortDistanceNumerator).
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_ADD
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_CTOR
#include "engine/CEngineSubPrimitiveRenderer.h"

namespace {   // Fidelity: scaffolding, not retail (emits the inline member as this row's COMDAT; the address-of form of the rule-3 home change)
typedef void (CEngineSubPrimitiveRenderer::*SetMaxSortDistancePtr)(float);
template<SetMaxSortDistancePtr F> struct CAddressOfSetMaxSortDistance { static SetMaxSortDistancePtr Get() { return F; } };
template struct CAddressOfSetMaxSortDistance<&CEngineSubPrimitiveRenderer::SetMaxSortDistance>;
}
