// NTCScriptedControl::CActionFollowCreature::OnCleanup() -- the old physics comes back at the present position, sneaking ends, pushing and avoiding are as before
// Leaf: ?OnCleanup@CActionFollowCreature@NTCScriptedControl@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007158F0, 372 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Slot 5 of the class table 0x0128D838.
// Callees: CThing::AddTC 0x004C9D60, SetAsSneaking 0x00713D50, CTCCreatureNavigation::SetPThingToNotAvoid 0x006CBE30.
// Class table in the object: 0x0125C818 (CTCParamsPhysicsBase), the parameters on the stack.
#define FABLE_RETAIL_GROUP_ACTION_NAVIGATION
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCPARAMSPHYSICSBASE_INLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CTCBASE_REGISTRY_LOOKUP
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CRightHandedSet.h"
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCParamsPhysicsBase.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/NTCScriptedControl_CActionFollowCreature.h"

namespace NTCScriptedControl {
void CActionFollowCreature::OnCleanup()
{
    if (PTCOldPhysics) {
        C3DVector old_position = GetParentThing().GetPhysicsTC()->GetPosition();
        CRightHandedSet old_rhs = GetParentThing().GetPhysicsTC()->GetRHSet();
        CTCParamsPhysicsBase tc_params(old_position, old_rhs);
        GetParentThing().AddTC(PTCOldPhysics->GetClassTypeName(), true, &tc_params);
        delete PTCOldPhysics;
        PTCOldPhysics = 0;
    }
    if (Sneaking)
        SetAsSneaking(false);
    if (!AvoidDynamicObstacles)
        GetParentThing().GetPhysicsTC()->SetAsPushableByHero(PreviousPushableByHero);
    CTCCreatureNavigation* ptc_navigation;
    if (GetParentThing().GetTC(&ptc_navigation))
        ptc_navigation->SetPThingToNotAvoid(0);
}
}
