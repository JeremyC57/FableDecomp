// CCreatureActionBase::GetPercentageComplete() const -- the part of the action that is over: (FramesRunning - StartFrame - delay) / (TotalTime -
//   StartFrame - delay), the delay from the virtual GetAnimDelayTime (slot 6) both times.
// Leaf: ?GetPercentageComplete@CCreatureActionBase@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006925E0, length 57 bytes (+ int3 padding). Name: Ego_r.pdb and FableWin.pdb.
// Layout: TotalTime +0x10, FramesRunning +0x1C, StartFrame +0x48.
// Shape: an 8-byte frame for the two integers, `fild ; fidiv`, `ret`.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_DRAGON_SWOOP_PASS29
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/CCreatureActionBase.h"
float CCreatureActionBase::GetPercentageComplete() const
{
    long denominator = TotalTime - StartFrame - GetAnimDelayTime();
    long numerator = FramesRunning - StartFrame - GetAnimDelayTime();
    return (float)numerator / (float)denominator;
}
