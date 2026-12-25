// CTCHeroCentreDoorMarker::~CTCHeroCentreDoorMarker() -- kill the door marker's live particle and clear the particle pointer, then destroy both intelligent pointers and the CTCBase part
// Leaf: ??1CTCHeroCentreDoorMarker@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077F5C0, length 141 bytes (+3 int3 padding). Vtable 0x0126B044.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three times: the inline IsThingAlive pair, then Kill), CThing::Kill(bool)
// @ 0x004C9B80, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 / SetPItem @ 0x00A01B90 / ~CBaseIntelligentPointer
// @ 0x00A01C10, CTCBase::~CTCBase @ 0x00686830.
// Shape: `PParticle = CIntelligentPointer<CThing>(0);` builds a frame temporary (out-of-line base ctor, the CIntelligentPointer<CThing>
// vtable 0x01238C6C, SetPItem(0)), assigns it through the inline operator= (GetPItem, SetPItem) and destroys it (CIntelligentPointer has NO
// user dtor: an empty inline one would store the vtable before each base-dtor call); then the members PHeroCentre and PParticle are destroyed in reverse order.
// Layout (packed, Ego_r.pdb CTCHeroCentreDoorMarker 0x28): Radius +0x0c, DoorType +0x10, HeroInsideRadius +0x14,
// PParticle +0x15, PHeroCentre +0x1d (CIntelligentPointer<CThing>: vptr + item); CThing dead bit = bit 0 of +0x91.
// Class: engine/CTCHeroCentreDoorMarker.h, which declares every virtual function: the object now carries the whole class table 0x0126B044.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CTCHeroCentreDoorMarker.h"

CTCHeroCentreDoorMarker::~CTCHeroCentreDoorMarker()
{
    if (IS_THING_ALIVE(PParticle)) {
        PParticle->Kill(true);
        PParticle = CIntelligentPointer<CThing>(0);
    }
}
