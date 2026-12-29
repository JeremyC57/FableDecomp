// CTCTargetingBase::SetPScriptOverrideInterestingThing(CThing* thing) -- unless it is the parent itself, wraps the thing in a temporary intelligent pointer and stores its item in PScriptOverrideInterestingThing
// Leaf: ?SetPScriptOverrideInterestingThing@CTCTargetingBase@@QAEXPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F5890, length 80 bytes (ret 4).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, CBaseIntelligentPointer::SetPItem(CBaseObject*)
// @ 0x00A01B90 (twice), CBaseIntelligentPointer::GetPItem() const @ 0x00A01B50, ~CBaseIntelligentPointer @ 0x00A01C10.
// Vtable 0x01238C6C = CIntelligentPointer<CThing> (the temporary's own vtable, stored after the base constructor).
// Ego_r.pdb CTCTargetingBase: ParentThing +0x04 (CTCBase), PScriptOverrideInterestingThing +0x15 (byte-packed).
// Shape: the assignment of a CThing* builds a temporary CIntelligentPointer<CThing> (base constructor, class table 0x01238C6C, SetPItem),
//   the inline operator= copies it (GetPItem, SetPItem) and the temporary is destroyed by the base destructor
//   The early-out compares the parent with the argument (`cmp eax,edi ; je`).
// The class and its members come from the shared header.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CTCTargetingBase.h"

void CTCTargetingBase::SetPScriptOverrideInterestingThing(CThing* thing)
{
    if (ParentThing != thing)
        PScriptOverrideInterestingThing = thing;
}
