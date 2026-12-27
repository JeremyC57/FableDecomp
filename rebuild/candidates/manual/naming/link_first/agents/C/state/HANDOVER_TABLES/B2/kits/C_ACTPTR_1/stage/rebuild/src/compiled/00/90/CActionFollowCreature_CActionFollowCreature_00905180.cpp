// NTCScriptedControl::CActionFollowCreature::CActionFollowCreature(CThing& target, float follow_range, bool avoid_dynamic_obstacles) -- a scripted action: the script thing of the target, the range, no old physics, not sneaking and not running
// Leaf: ??0CActionFollowCreature@NTCScriptedControl@@QAE@AAVCThing@@M_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00905180, 72 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0, CThing::GetScriptThing 0x004C7E50.
// Class table: 0x0128D838.
// Unit: the file also has 0x009054A0, as in Fable.exe.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionFollowCreature.h"

namespace NTCScriptedControl {
CActionFollowCreature::CActionFollowCreature(CThing& target, float follow_range, bool avoid_dynamic_obstacles)
    : PTargetThing(target.GetScriptThing())
    , PTCOldPhysics(0)
    , Sneaking(false)
    , FollowRange(follow_range)
    , AddedStealthTC(false)
    , AvoidDynamicObstacles(avoid_dynamic_obstacles)
    , Running(false)
{
}
}
