// CTCLifeTimer::CTCLifeTimer(CThing& thing) -- no time set; the thing is updated in every frame
// Leaf: ??0CTCLifeTimer@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E5970, 50 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, CThing::SetForceFrameUpdate 0x004C7C60.
// Class table: 0x012706A4.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#include "engine/CThing.h"
#include "engine/CTCLifeTimer.h"

CTCLifeTimer::CTCLifeTimer(CThing& thing)
    : CTCBase(thing), FramesLeft(-1), FadeOutBeforeKill(false), PerformOnDie(true)
{
    ParentThing->SetForceFrameUpdate(true);
}
