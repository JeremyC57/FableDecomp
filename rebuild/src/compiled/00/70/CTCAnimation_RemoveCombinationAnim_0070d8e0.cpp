// Byte-exact reconstruction of CAnimateThing::RemoveCombinationAnim @ 0x0070d8e0
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Subobject list type whose AddChild(CCountedPointer*) lives at 0x711860.
//   Implicit member => VC7.1 __fastcall: this in ecx, arg pushed on stack.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0070d8e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?RemoveCombinationAnim@CAnimateThing@@QAEXPBVCAnimSet@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_REMOVE_PREDICATES_PASS33
#include "engine/CAnimateThing.h"

void CAnimateThing::RemoveCombinationAnim(const CAnimSet* anim)
{
    CurrentAnim.CombinationAnims.remove_if(CPointersEquivalent<const CAnimSet>(anim));
    DelayedAnim.CombinationAnims.remove_if(CPointersEquivalent<const CAnimSet>(anim));
}
