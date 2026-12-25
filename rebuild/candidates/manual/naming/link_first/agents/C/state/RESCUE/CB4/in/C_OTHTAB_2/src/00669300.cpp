// NEntityEvents::CEventDied::CEventDied(CThing* killedBy, CThing* deadBody) -- a death event: who killed the creature and its dead body; the event starts at world frame 0 and both intelligent pointers are pointed at the arguments
// Leaf: ??0CEventDied@NEntityEvents@@QAE@PAVCThing@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00669300, 80 bytes (+ int3 padding), thiscall, `ret 8`.
// Identity (proven): NEntityEvents::CEventDied::CEventDied(CThing*, CThing*); evidence: it stores vtable 0x0125AAF4 whose RTTI is
//   .?AVCEventDied@NEntityEvents@@ : CEventBase@NEntityEvents; Ego_r.pdb ??0CEventDied@NEntityEvents@@QAE@PAVCThing@@0@Z; Ego_r.pdb NEntityEvents::CEventDied is 24 bytes
//   with CIntelligentPointer<CThing> PKilledBy +0x08 and PDeadBody +0x10, set from the first and second argument; callers: CThingCreatureBase::OnDie 0x00663F50, CTCDivineWrath::FrameUpdate 0x0078FD60 (x2) and its CTCUnholyPower counterpart 0x00795300 (x2).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10 (Ego_r.pdb ??0CBaseIntelligentPointer@@QAE@XZ),
//   CBaseIntelligentPointer::SetPItem(CBaseObject*) 0x00A01B90 (each twice). Vtables: CEventDied 0x0125AAF4,
//   CIntelligentPointer<CThing> 0x01238C6C (one slot: its deleting destructor).
// Shape: the agent951 G038 model (0x0084B080): CEventBase's inline constructor stores WorldFrame = 0 (its vptr store is dead);
//   each member's inline (T*) constructor runs the out-of-line base constructor, stores its own vtable, then SetPItem.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
#include "engine/CThing.h"
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CEVENTDIED_CANONICAL_BASE
#include "engine/NEntityEvents_CEventDied.h"
namespace NEntityEvents {
CEventDied::CEventDied(CThing* killedBy, CThing* deadBody)
    : PKilledBy(killedBy), PDeadBody(deadBody)
{
}
}
