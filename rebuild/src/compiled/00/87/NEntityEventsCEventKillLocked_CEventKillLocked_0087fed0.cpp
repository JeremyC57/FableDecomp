// NEntityEvents::CEventKillLocked::CEventKillLocked(const CThing*) -- the event starts at world frame 0 and its PKiller intelligent pointer is pointed at the argument
// Leaf: ??0CEventKillLocked@NEntityEvents@@QAE@PBVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0087FED0, 52 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity: NEntityEvents::CEventKillLocked::CEventKillLocked(const CThing*) -- proven; evidence: it stores vtable 0x01277CA8 whose RTTI is
//   .?AVCEventKillLocked@NEntityEvents@@ : CEventBase@NEntityEvents; FableWin.pdb name set holds ??0CEventKillLocked@NEntityEvents@@QAE@PBVCThing@@@Z;
//   Ego_r.pdb NEntityEvents::CEventKillLocked is 16 bytes with CIntelligentPointer<const CThing> PKiller at +8. Family G038 (8 event
//   constructors that differ in the class, its vtable and the member).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10, CBaseIntelligentPointer::SetPItem(CBaseObject*)
//   0x00A01B90. Vtables: CEventKillLocked 0x01277CA8, CIntelligentPointer<const CThing> 0x01237F1C.
// Shape: CEventBase's inline constructor stores WorldFrame = 0; its own vtable store is dead (overwritten by the class
//   vtable), so WorldFrame lands before the class vptr. The member's inline (T*) constructor runs the out-of-line base
//   constructor, stores its own vtable, then SetPItem.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
#include "engine/CThing.h"
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CEVENTKILLLOCKED_CANONICAL_BASE
#include "engine/NEntityEvents_CEventKillLocked.h"
namespace NEntityEvents {
CEventKillLocked::CEventKillLocked(const CThing* thing)
    : PKiller(thing)
{
}
}
