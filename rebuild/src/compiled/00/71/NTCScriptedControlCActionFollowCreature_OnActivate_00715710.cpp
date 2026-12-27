// NTCScriptedControl::CActionFollowCreature::OnActivate() -- frees the creature to move, gives it the physics of a navigator, sneaks when the target sneaks, and lets
//   nobody push it
// Leaf: ?OnActivate@CActionFollowCreature@NTCScriptedControl@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00715710, 468 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Slot 2 of the class table 0x0128D838.
// Callees: NCreatureMode::IsAbleToMove 0x0085F3E0, NCreatureMode::RemoveMovementBlockingModes 0x0085F600, CTCBase::Clone 0x00686FA0, CThing::AddTC 0x004C9D60,
//   SetAsSneaking 0x00713D50.
// Class table in the object: 0x0125C818 (CTCParamsPhysicsBase), the parameters on the stack.
#define FABLE_RETAIL_CTCSTEALTH_STATTYPE
#define FABLE_RETAIL_CTCSTEALTH_SNEAKTOGGLE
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
#include "engine/CTCStealth.h"
#include "engine/NTCScriptedControl_CActionFollowCreature.h"

namespace NCreatureMode {
bool FABLE_FASTCALL IsAbleToMove(const CThing& thing);                 // 0x0085F3E0
void FABLE_FASTCALL RemoveMovementBlockingModes(CThing& thing);        // 0x0085F600
}

namespace NTCScriptedControl {
void CActionFollowCreature::OnActivate()
{
    CTCScriptedControl::CActionBase::OnActivate();
    if (!NCreatureMode::IsAbleToMove(GetParentThing()))
        NCreatureMode::RemoveMovementBlockingModes(GetParentThing());
    PTCOldPhysics = 0;
    CTCPhysicsBase* ptc_physics = GetParentThing().GetPhysicsTC();
    if (ptc_physics->GetClassTypeName() != "CTCPhysicsNavigator") {
        PTCOldPhysics = ptc_physics->Clone();
        C3DVector old_position = ptc_physics->GetPosition();
        CRightHandedSet old_rhs = ptc_physics->GetRHSet();
        CTCParamsPhysicsBase tc_params(old_position, old_rhs);
        GetParentThing().AddTC("CTCPhysicsNavigator", true, &tc_params);
    }
    const CTCStealth* ptc_stealth;
    if (PTargetThing.IsAlive() && PTargetThing.GetPThing()->PeekTC(&ptc_stealth) && ptc_stealth->IsSneaking())
        SetAsSneaking(true);
    if (!AvoidDynamicObstacles) {
        PreviousPushableByHero = GetParentThing().GetPhysicsTC()->IsPushableByHero();
        GetParentThing().GetPhysicsTC()->SetAsPushableByHero(false);
    }
}
}
