// CAnimateThing::RemoveAllAnimsWithTypeFlags @ 0x0070d900
// Forwards the arg pointer to a member on the sublist at this+0x58 and this+0x64.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   real member -> __fastcall: ecx=this, arg pushed on stack (matches retail 0x7118c0)
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0070d900 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?RemoveAllAnimsWithTypeFlags@CAnimateThing@@QAEXK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMATETHING_TYPE_FLAGS_PASS33
#include "engine/CAnimateThing.h"

void CAnimateThing::RemoveAllAnimsWithTypeFlags(unsigned long flags)
{
    CurrentAnim.CombinationAnims.remove_if(CAnimSet::CHasTypeFlags(flags));
    DelayedAnim.CombinationAnims.remove_if(CAnimSet::CHasTypeFlags(flags));
}
