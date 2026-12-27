// CTCDeadShotInThingTracker::CTCDeadShotInThingTracker(CThing& thing) -- nothing stuck in anything yet
// Leaf: ??0CTCDeadShotInThingTracker@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E3450, 56 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x0127040C (retail RTTI .?AVCTCDeadShotInThingTracker@@).
// Calls: CTCBase::CTCBase(CThing&) 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, SetPItem 0x00A01B90.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_VT_CTCDEADSHOTINTHINGTRACKER
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCDeadShotInThingTracker.h"

CTCDeadShotInThingTracker::CTCDeadShotInThingTracker(CThing& thing)
    : CTCBase(thing)
    , PThingStuckIn(0)
    , HasThingStuckIn(false)
{
}
