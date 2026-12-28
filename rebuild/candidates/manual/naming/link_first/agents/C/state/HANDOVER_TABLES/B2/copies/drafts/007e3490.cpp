// CTCDeadShotInThingTracker::SetThingStuckIn(const CThing& thing) -- point PThingStuckIn at the thing (through an intelligent-pointer temporary) and set HasThingStuckIn
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E3490, length 75 bytes.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, ::SetPItem @ 0x00A01B90 (x2),
// ::GetPItem @ 0x00A01B50, ::~CBaseIntelligentPointer @ 0x00A01C10. Vtable 0x01237F1C = CIntelligentPointer<const CThing>.
// PDB CTCDeadShotInThingTracker (0x18 bytes): PThingStuckIn (CIntelligentPointer<const CThing>) +0x0c,
// HasThingStuckIn +0x14. Signature from egor_signatures.tsv (`?SetThingStuckIn@CTCDeadShotInThingTracker@@QAEXABVCThing@@@Z`).
// Shape: an 8-byte stack temporary built by the inline CIntelligentPointer<const CThing>(item) constructor (base ctor, its
// vtable, SetPItem(item)), assigned through the inline operator= (SetPItem(other.GetPItem())), destroyed
// through the out-of-line base destructor (the derived destructor is implicit: no vtable store); the
// flag store comes after the temporary dies (statement order).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
class CBaseObject;
class CThing;                                              // a CBaseObject (single inheritance, same address)

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"


class CTCDeadShotInThingTracker { public:
    virtual void v00();
    unsigned char       _base[0x8];                         // CTCBase: ParentThing +4, flags +8/+9
    CIntelligentPointer<const CThing> PThingStuckIn;                      // +0x0c CIntelligentPointer<const CThing>
    bool                HasThingStuckIn;                    // +0x14
    void SetThingStuckIn(const CThing& thing);
};

void CTCDeadShotInThingTracker::SetThingStuckIn(const CThing& thing)
{
    PThingStuckIn = CIntelligentPointer<const CThing>(&thing);
    HasThingStuckIn = true;
}