// NEntityEvents::CEventTalkedTo::CEventTalkedTo(CThing&) -- the event starts at world frame 0 and its TalkedToBy intelligent pointer is pointed at the argument
// Leaf: ??0CEventTalkedTo@NEntityEvents@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084AF90, 52 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity: NEntityEvents::CEventTalkedTo::CEventTalkedTo(CThing&) -- proven; evidence: it stores vtable 0x01274228 whose RTTI is
//   .?AVCEventTalkedTo@NEntityEvents@@ : CEventBase@NEntityEvents; FableWin.pdb name set holds ??0CEventTalkedTo@NEntityEvents@@QAE@AAVCThing@@@Z;
//   Ego_r.pdb NEntityEvents::CEventTalkedTo is 16 bytes with CIntelligentPointer<CThing> TalkedToBy at +8. Family G038 (8 event
//   constructors that differ in the class, its vtable and the member).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10, CBaseIntelligentPointer::SetPItem(CBaseObject*)
//   0x00A01B90. Vtables: CEventTalkedTo 0x01274228, CIntelligentPointer<CThing> 0x01238C6C.
// Shape: CEventBase's inline constructor stores WorldFrame = 0; its own vtable store is dead (overwritten by the class
//   vtable), so WorldFrame lands before the class vptr. The member's inline (T*) constructor runs the out-of-line base
//   constructor, stores its own vtable, then SetPItem.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
#include "engine/CThing.h"
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/NEntityEvents_CEventTalkedTo.h"
namespace NEntityEvents {
CEventTalkedTo::CEventTalkedTo(CThing& thing)
    : TalkedToBy(&thing)
{
}
}
