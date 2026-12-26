// NEntityEvents::CEventFiredShot::CEventFiredShot(CThing&) -- the event starts at world frame 0 and its PTarget intelligent pointer is pointed at the argument
// Leaf: ??0CEventFiredShot@NEntityEvents@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BFE20, 52 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity: NEntityEvents::CEventFiredShot::CEventFiredShot(CThing&) -- proven; evidence: it stores vtable 0x0127F2C0 whose RTTI is
//   .?AVCEventFiredShot@NEntityEvents@@ : CEventBase@NEntityEvents; FableWin.pdb name set holds ??0CEventFiredShot@NEntityEvents@@QAE@AAVCThing@@@Z;
//   Ego_r.pdb NEntityEvents::CEventFiredShot is 16 bytes with CIntelligentPointer<CThing> PTarget at +8. Family G038 (8 event
//   constructors that differ in the class, its vtable and the member).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10, CBaseIntelligentPointer::SetPItem(CBaseObject*)
//   0x00A01B90. Vtables: CEventFiredShot 0x0127F2C0, CIntelligentPointer<CThing> 0x01238C6C.
// Shape: CEventBase's inline constructor stores WorldFrame = 0; its own vtable store is dead (overwritten by the class
//   vtable), so WorldFrame lands before the class vptr. The member's inline (T*) constructor runs the out-of-line base
//   constructor, stores its own vtable, then SetPItem.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
#include "engine/CThing.h"
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CEVENTFIREDSHOT_CANONICAL_BASE
#include "engine/NEntityEvents_CEventFiredShot.h"
namespace NEntityEvents {
CEventFiredShot::CEventFiredShot(CThing& thing)
    : PTarget(&thing)
{
}
}
