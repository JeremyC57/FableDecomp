// CTCPerceiveThing::SetAsIndirectlyAwareOfPerceivedThing() -- when a thing is perceived but not in the line of sight, what is known of it is brought up to date.
// Leaf: ?SetAsIndirectlyAwareOfPerceivedThing@CTCPerceiveThing@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007449E0. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (of PerceivedThing, +0x0C), the private SetLastAwareInfo 0x00744730, as a jump.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#include "engine/CTCPerceiveThing.h"

void CTCPerceiveThing::SetAsIndirectlyAwareOfPerceivedThing()
{
    if (!PerceivedThing.Get())
        return;
    if (LineOfSight)
        return;
    SetLastAwareInfo();
}
