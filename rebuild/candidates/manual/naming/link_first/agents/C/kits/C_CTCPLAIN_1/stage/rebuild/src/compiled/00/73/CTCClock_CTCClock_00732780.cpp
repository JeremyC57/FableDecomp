// CTCClock::CTCClock(CThing& thing) -- the component base, no definition yet, last update at zero
// Leaf: ??0CTCClock@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00732780, 33 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800.
// Class table: 0x01267044.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_VT_CTCCLOCK
#include "engine/CTCClock.h"

CTCClock::CTCClock(CThing& thing)
    : CTCBase(thing), LastTimeUpdated(0.0f)
{
}
