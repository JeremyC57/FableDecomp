// Leaf: ?OnCleanup@CActionMoveTo@NTCScriptedControl@@UAEXXZ
#define FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CACTIONMOVETO_ONACTIVATE
#define FABLE_RETAIL_CTCPARAMSPHYSICSBASE_INLINE_CTOR
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CTCBASE_REGISTRY_LOOKUP
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_CLEANUPALLACTIONS
#define FABLE_RETAIL_CTCCARRYABLE_ISCARRIED
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CRightHandedSet.h"
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCParamsPhysicsBase.h"
#include "engine/CTCCarryable.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/NTCScriptedControl_CActionMoveTo.h"
void NTCScriptedControl::CActionMoveTo::OnCleanup()
{
    if (GotActionPointIndex && PTargetThing.IsAlive()) {
        CTCSingleUserActionPoints* ptc_single_user_action_points;
        PTargetThing.GetPThing()->GetTC(&ptc_single_user_action_points);
        ptc_single_user_action_points->SetActionPointAsFree(ActionPointIndex);
    }
    if (PTCOldPhysics) {
        CTCPhysicsBase* ptc_physics = GetParentThing().GetPhysicsTC();
        C3DVector old_position = ptc_physics->GetPosition();
        CRightHandedSet old_rhs = ptc_physics->GetRHSet();
        CTCParamsPhysicsBase tc_params(old_position, old_rhs);
        GetParentThing().AddTC(PTCOldPhysics->GetClassTypeName(), true, &tc_params);
        delete PTCOldPhysics;
        PTCOldPhysics = 0;
    }
    if (!AvoidDynamicObstacles) {
        CThing* creature = &GetParentThing();
        if (creature && !creature->IsDead())
            creature->GetPhysicsTC()->SetAsPushableByHero(PreviousPushableByHero);
    }
    CTCCreatureNavigation* ptc_navigator;
    if (GetParentThing().GetTC(&ptc_navigator))
        ptc_navigator->InterruptNavigation();
}
