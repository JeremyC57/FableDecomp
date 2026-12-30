from pre import SD,AI
from b3 import *
from b16 import NAMES
JD='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
'''+AI+'''#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON
%s#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_JackDragon.h"
'''
wr('00950c30','''// CAIStateGroup_JackDragon::StartFlying(CThingCreatureBase& creature, std::vector<C3DVector>& route, C3DVector& previous_pos, CCountedPointer<CCreatureActionBase> action) -- when the own creature has a mode manager, adds a new
//   CModeDragonFlying (speed 10) over the route and idles one tick
// Leaf: ?StartFlying@CAIStateGroup_JackDragon@@AAEXAAVCThingCreatureBase@@AAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@AAVC3DVector@@V?$CCountedPointer@VCCreatureActionBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00950C30, 192 bytes (+ int3 padding).
// Callees:
'''+NAMES+''',
//   CAIStateGroupBase::AIAction_DoNothing 0x0097E200, operator delete 0x00BFE9BC.
// Classes: the shared headers.
'''+JD%'''#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
'''+'''#include "engine/NCreatureMode_CModeDragonFlying.h"

void CAIStateGroup_JackDragon::StartFlying(CThingCreatureBase& creature, std::vector<C3DVector>& route, C3DVector& previous_pos, CCountedPointer<CCreatureActionBase> action)
{
    CTCCreatureModeManager* modes;
    if (PBrain->GetCreature().GetTC(&modes)) {
        modes->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeDragonFlying(creature, route, previous_pos, 10.0f, action)));
        AIAction_DoNothing();
    }
}''')
wr('0094feb0','''// CAIStateGroup_JackDragon::StayIdleAndTurnToFace(float time, const C3DVector& facing) -- idles for the given seconds and turns the dragon a tenth of the way to the facing each tick; ends the group when the enemy is gone or dead or the
//   group is stopping
// Leaf: ?StayIdleAndTurnToFace@CAIStateGroup_JackDragon@@AAEXMABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0094FEB0, 311 bytes.
// Callees: CAIStateGroupBase::GetWorld 0x008FCFC0, CWorld::GetFrame 0x0049D870, AIAction_DoNothing 0x0097E200, the physics component's GetRHSet and SetRHSet (virtual), CRightHandedSet::Interpolate 0x00A23190,
//   CBaseIntelligentPointer::GetPItem 0x00A01B50, CAIStateGroupBase::IsStopping 0x008FD010 and Terminate 0x008FCF40.
// Classes: the shared headers.
'''+JD%'''#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_JACKDRAGON_HOVER_PASS27
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CRIGHTHANDEDSET_INTERPOLATE
#define FABLE_RETAIL_CWORLD
'''+'''#include "engine/CRightHandedSet.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"

void CAIStateGroup_JackDragon::StayIdleAndTurnToFace(float time, const C3DVector& facing)
{
    long start = GetWorld().GetFrame();
    CRightHandedSet rh_set;
    rh_set.SetForward(facing);
    rh_set.SetUp(C3DVector(0.0f, 0.0f, 1.0f));
    long frames;
    do {
        AIAction_DoNothing();
        rh_set = PBrain->GetCreature().GetPhysicsTC()->GetRHSet().Interpolate(rh_set, 0.1f);
        PBrain->GetCreature().GetPhysicsTC()->SetRHSet(rh_set);
        if (!PEnemy.Get() || PEnemy->IsDead() || IsStopping()) {
            Terminate();
            return;
        }
        frames = GetWorld().GetFrame() - start;
    } while ((float)frames / CMainGameComponent::GetConstantFPS() < time);
}''')
