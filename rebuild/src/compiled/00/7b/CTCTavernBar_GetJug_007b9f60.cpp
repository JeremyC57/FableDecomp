// CTCTavernBar::GetJug(long slot) -- the jug of the slot as an intelligent pointer, a null one past the end
// Leaf: ?GetJug@CTCTavernBar@@QAE?AV?$CIntelligentPointer@VCThingObject@@@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B9F60, 94 bytes (`ret 8`: the hidden result and the slot).
// Callees: CBaseIntelligentPointer's constructor 0x00A01B10, SetPItem 0x00A01B90, GetPItem 0x00A01B50. Class table 0x0125A858 (CIntelligentPointer<CThingObject>).
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTAVERNBAR_JUGS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "stlport/fable_containers.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCTavernBar.h"

CIntelligentPointer<CThingObject> CTCTavernBar::GetJug(long slot)
{
    if ((unsigned long)slot >= Jugs.size())
        return CIntelligentPointer<CThingObject>(0);
    return Jugs[slot];
}
#ifdef _MSC_VER
#pragma optimize("s", on)   // for the deleting destructor of the pointer that VC7.1 writes at the end of the unit: its home 0x0065D7BA is size code
#endif
