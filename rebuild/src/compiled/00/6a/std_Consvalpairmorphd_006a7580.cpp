
// _Cons_val forwarding thunk: MSVC folded this pair-construction helper
// into a tail call to an identical-shape helper (linker/codegen ICF-style
// fold of two _Cons_val<...> instantiations with the same layout).
// Bytes: mov ecx,[esp+4] ; call target ; ret 4
//
// The thunk itself is __stdcall taking one pointer argument (so the
// compiler loads that argument from the stack and cleans up 4 bytes on
// return), and it forwards that same pointer as the ecx ("this") argument
// of the real callee, which is __fastcall.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006a7580 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??RCThingFilter_IsThingAbleToBeEngagedInCombat@@QBE_NABVCThing@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_TARGET_FILTER_ENGAGED_PASS33
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#include "engine/NCreatureMode.h"
#include "engine/CThingFilter_IsThingAbleToBeEngagedInCombat.h"

bool CThingFilter_IsThingAbleToBeEngagedInCombat::operator()(const CThing& thing) const
{
    return NCreatureMode::IsAbleToBeEngagedInCombat(thing);
}
