// NTCScriptedControl::CActionFollowCreature::CActionFollowCreature(CThing& target, float follow_range, bool avoid_dynamic_obstacles)
// Leaf: ??0CActionFollowCreature@NTCScriptedControl@@QAE@AAVCThing@@M_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00905180, length 80 bytes (`ret 0Ch`).
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0, CThing::GetScriptThing @ 0x004C7E50 (by-value CScriptThing
// through the hidden result pointer, constructed straight into PTargetThing at +0x0c).
// Class table 0x0128D838 (rtti-vtables.tsv). Shape: the expanded CActionBase constructor's null pointer at +4 and two false flags at +8/+9 share
// one zero register (ebx) and the class table store sinks below them to just before the GetScriptThing call; PTCOldPhysics (+0x18), Sneaking
// (+0x1c), AddedStealthTC (+0x24) and Running (+0x27) use the same register, the two arguments land at +0x20 and +0x25, and
// PreviousPushableByHero (+0x26) stays uninitialised.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionFollowCreature.h"

NTCScriptedControl::CActionFollowCreature::CActionFollowCreature(CThing& target, float follow_range, bool avoid_dynamic_obstacles)
    : PTargetThing(target.GetScriptThing())
    , PTCOldPhysics(0)
    , Sneaking(false)
    , FollowRange(follow_range)
    , AddedStealthTC(false)
    , AvoidDynamicObstacles(avoid_dynamic_obstacles)
    , Running(false)
{
}
