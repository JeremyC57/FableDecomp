// NEntityEvents::CEventHeroHasBeenSpottedStealing::CEventHeroHasBeenSpottedStealing(CThing* target, CThing* spotter) -- a spotted-stealing event: the target and the spotter; the event starts at world frame 0 and both intelligent pointers are pointed at the arguments
// Leaf: ??0CEventHeroHasBeenSpottedStealing@NEntityEvents@@QAE@PAVCThing@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AB8D0, 80 bytes (+ int3 padding), thiscall, `ret 8`.
// Identity (proven): NEntityEvents::CEventHeroHasBeenSpottedStealing::CEventHeroHasBeenSpottedStealing(CThing*, CThing*); evidence: it stores vtable 0x012781E0 whose RTTI is
//   .?AVCEventHeroHasBeenSpottedStealing@NEntityEvents@@ : CEventBase@NEntityEvents; Ego_r.pdb ??0CEventHeroHasBeenSpottedStealing@NEntityEvents@@QAE@PAVCThing@@0@Z; Ego_r.pdb NEntityEvents::CEventHeroHasBeenSpottedStealing is 24 bytes
//   with CIntelligentPointer<CThing> PTarget +0x08 and PSpotter +0x10, set from the first and second argument; callers: CGameScriptInterface::SendEntityEvent 0x008957C0.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10 (Ego_r.pdb ??0CBaseIntelligentPointer@@QAE@XZ),
//   CBaseIntelligentPointer::SetPItem(CBaseObject*) 0x00A01B90 (each twice). Vtables: CEventHeroHasBeenSpottedStealing 0x012781E0,
//   CIntelligentPointer<CThing> 0x01238C6C (one slot: its deleting destructor).
// Shape: the agent951 G038 model (0x0084B080): CEventBase's inline constructor stores WorldFrame = 0 (its vptr store is dead);
//   each member's inline (T*) constructor runs the out-of-line base constructor, stores its own vtable, then SetPItem.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
#include "engine/CThing.h"
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CEVENTHEROHASBEENSPOTTEDSTEALING_CANONICAL_BASE
#include "engine/NEntityEvents_CEventHeroHasBeenSpottedStealing.h"
namespace NEntityEvents {
CEventHeroHasBeenSpottedStealing::CEventHeroHasBeenSpottedStealing(CThing* target, CThing* spotter)
    : PTarget(target), PSpotter(spotter)
{
}
}
