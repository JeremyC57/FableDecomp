// NEntityEvents::CEventChildHurtGoToMother::CEventChildHurtGoToMother(const CThing*) -- the event starts at world frame 0 and its PChild intelligent pointer is pointed at the argument
// Leaf: ??0CEventChildHurtGoToMother@NEntityEvents@@QAE@PBVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009156C0, 52 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity: NEntityEvents::CEventChildHurtGoToMother::CEventChildHurtGoToMother(const CThing*) -- proven; evidence: it stores vtable 0x0128FA80 whose RTTI is
//   .?AVCEventChildHurtGoToMother@NEntityEvents@@ : CEventBase@NEntityEvents; FableWin.pdb name set holds ??0CEventChildHurtGoToMother@NEntityEvents@@QAE@PBVCThing@@@Z;
//   Ego_r.pdb NEntityEvents::CEventChildHurtGoToMother is 16 bytes with CIntelligentPointer<const CThing> PChild at +8. Family G038 (8 event
//   constructors that differ in the class, its vtable and the member).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10, CBaseIntelligentPointer::SetPItem(CBaseObject*)
//   0x00A01B90. Vtables: CEventChildHurtGoToMother 0x0128FA80, CIntelligentPointer<const CThing> 0x01237F1C.
// Shape: CEventBase's inline constructor stores WorldFrame = 0; its own vtable store is dead (overwritten by the class
//   vtable), so WorldFrame lands before the class vptr. The member's inline (T*) constructor runs the out-of-line base
//   constructor, stores its own vtable, then SetPItem.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
#include "engine/CThing.h"
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/NEntityEvents_CEventChildHurtGoToMother.h"
namespace NEntityEvents {
CEventChildHurtGoToMother::CEventChildHurtGoToMother(const CThing* thing)
    : PChild(thing)
{
}
}
