// CTCTargetingBase::SetPScriptOverrideInterestingThing(CThing* thing) -- unless it is the parent itself, wraps the thing in a temporary intelligent pointer and stores its item in PScriptOverrideInterestingThing
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F5890, length 80 bytes (ret 4).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, CBaseIntelligentPointer::SetPItem(CBaseObject*)
// @ 0x00A01B90 (twice), CBaseIntelligentPointer::GetPItem() const @ 0x00A01B50, ~CBaseIntelligentPointer @ 0x00A01C10.
// Vtable 0x01238C6C = CIntelligentPointer<CThing> (the temporary's own vtable, stored after the base constructor).
// Ego_r.pdb CTCTargetingBase: ParentThing +0x04 (CTCBase), PScriptOverrideInterestingThing +0x15 (byte-packed).
// Shape: the landed SetTargetedThing 0x004DDAB4 pattern (`CIntelligentPointer<const CThing> pointer(thing);
// member.SetPItem(pointer.GetPItem());`) but in a speed TU, so the pointer's converting constructor is INLINE here
// (base constructor, vtable store, SetPItem) in the `sub esp,8` frame; it has no destructor of its own, so the base
// destructor is called directly. The early-out compares the parent with the argument (`cmp eax,edi ; je`).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
class CThing;
class CBaseObject;

#include "engine/CThing.h"
#pragma pack(push, 1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"


class CTCTargetingBase { public:
    void*         __vftable;                 // +0x00
    CThing*       ParentThing;               // +0x04
    unsigned char _pad_0x08[4];              // CTCBase flags
    bool          ScriptOverrideIgnoreEverything;            // +0x0c
    CIntelligentPointer<CThing> PNearestInterestingThing;            // +0x0d
    CIntelligentPointer<CThing> PScriptOverrideInterestingThing;     // +0x15
    void SetPScriptOverrideInterestingThing(CThing* thing);
};
#pragma pack(pop)

void CTCTargetingBase::SetPScriptOverrideInterestingThing(CThing* thing)
{
    if (ParentThing != thing) {
        CIntelligentPointer<CThing> pointer(thing);
        PScriptOverrideInterestingThing.SetPItem(pointer.GetPItem());
    }
}