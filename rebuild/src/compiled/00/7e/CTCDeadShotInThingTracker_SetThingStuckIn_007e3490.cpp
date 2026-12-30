// CTCDeadShotInThingTracker::SetThingStuckIn(const CThing& thing) -- point PThingStuckIn at the thing (through an intelligent-pointer temporary) and set HasThingStuckIn
// Leaf: ?SetThingStuckIn@CTCDeadShotInThingTracker@@QAEXABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E3490, length 75 bytes.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, ::SetPItem @ 0x00A01B90 (x2),
// ::GetPItem @ 0x00A01B50, ::~CBaseIntelligentPointer @ 0x00A01C10. Vtable 0x01237F1C = CIntelligentPointer<const CThing>.
// PDB CTCDeadShotInThingTracker (0x18 bytes): PThingStuckIn (CIntelligentPointer<const CThing>) +0x0c,
// HasThingStuckIn +0x14. Signature from egor_signatures.tsv (`?SetThingStuckIn@CTCDeadShotInThingTracker@@QAEXABVCThing@@@Z`).
// Shape: `PThingStuckIn = &thing;` goes through a CIntelligentPointer<const CThing> temporary on the stack (SetPItem(other.GetPItem())),
//   destroyed through the out-of-line base destructor; the flag is stored after that (statement order).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
#include "engine/CTCDeadShotInThingTracker.h"

void CTCDeadShotInThingTracker::SetThingStuckIn(const CThing& thing)
{
    PThingStuckIn = &thing;
    HasThingStuckIn = true;
}
