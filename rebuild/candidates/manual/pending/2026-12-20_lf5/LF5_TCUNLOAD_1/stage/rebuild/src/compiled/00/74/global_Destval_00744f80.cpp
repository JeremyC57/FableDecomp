// CTCPerceiveThing::OnLevelUnload() -- forget what was perceived, then the base component's level-unload
// Leaf: ?OnLevelUnload@CTCPerceiveThing@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00744F80, 16 bytes: `call 0x00744DB0` (ResetPerceptionVariables), then the tail jump to CTCBase::OnLevelUnload
//   0x00686900 (the qualified base call).
// Name evidence: Ego_r.pdb 0x00757B30 + FableWin.pdb 0x0258BA50 ?OnLevelUnload@CTCPerceiveThing@@UAEXXZ; retail symbol map tier P1 (vt, cdx: the
//   retail RTTI vftable of CTCPerceiveThing, the CTCBase OnLevelUnload slot 15). Was the made-up `?Dest_val@@YIXPAX@Z` (3 definers: group-1 collision).
// Class: engine/CTCPerceiveThing.h (AWARENESS declares the override, RADII ResetPerceptionVariables 0x00744DB0); defines as the landed 0x00744ED0
//   OnCreate row, minus the GetDef machinery it needs.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CTCPERCEIVETHING_RADII
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCPerceiveThing.h"

void CTCPerceiveThing::OnLevelUnload()
{
    ResetPerceptionVariables();
    CTCBase::OnLevelUnload();
}
