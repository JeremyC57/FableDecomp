// NEntityEvents::CEventTriggered::CEventTriggered(CThing&) -- the event starts at world frame 0 and its TriggeredBy intelligent pointer is pointed at the argument
// Leaf: ??0CEventTriggered@NEntityEvents@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083CF20, 52 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity: NEntityEvents::CEventTriggered::CEventTriggered(CThing&) -- proven; evidence: it stores vtable 0x01273014 whose RTTI is
//   .?AVCEventTriggered@NEntityEvents@@ : CEventBase@NEntityEvents; FableWin.pdb name set holds ??0CEventTriggered@NEntityEvents@@QAE@AAVCThing@@@Z;
//   Ego_r.pdb NEntityEvents::CEventTriggered is 16 bytes with CIntelligentPointer<CThing> TriggeredBy at +8. Family G038 (8 event
//   constructors that differ in the class, its vtable and the member).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10, CBaseIntelligentPointer::SetPItem(CBaseObject*)
//   0x00A01B90. Vtables: CEventTriggered 0x01273014, CIntelligentPointer<CThing> 0x01238C6C.
// Shape: CEventBase's inline constructor stores WorldFrame = 0; its own vtable store is dead (overwritten by the class
//   vtable), so WorldFrame lands before the class vptr. The member's inline (T*) constructor runs the out-of-line base
//   constructor, stores its own vtable, then SetPItem.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
#include "engine/CThing.h"
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CEVENTTRIGGERED_CANONICAL_BASE
#include "engine/NEntityEvents_CEventTriggered.h"
namespace NEntityEvents {
CEventTriggered::CEventTriggered(CThing& thing)
    : TriggeredBy(&thing)
{
}
}
