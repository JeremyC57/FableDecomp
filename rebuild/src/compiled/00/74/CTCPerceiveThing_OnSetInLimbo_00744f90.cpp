// CTCPerceiveThing::OnSetInLimbo(bool) -- forgets what was perceived, then the base
// Leaf: ?OnSetInLimbo@CTCPerceiveThing@@UAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00744F90, 24 bytes, thiscall; slot 16 of the class table 0x012688CC.
// Name: Ego_r.pdb and FableWin.pdb. The row was called AddCombinationBlend, with an animation state as argument.
// Callees: ResetPerceptionVariables @ 0x00744DB0, CTCBase::OnSetInLimbo @ 0x00686910.
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_HEARING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CTCPerceiveThing.h"

void CTCPerceiveThing::OnSetInLimbo(bool in_limbo)
{
    ResetPerceptionVariables();
    CTCBase::OnSetInLimbo(in_limbo);
}
