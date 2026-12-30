// CAIStateGroup_JackDragon::StayIdleAndTurnToFace(float time, const C3DVector& facing) -- idles for the given seconds and turns the dragon a tenth of the way to the facing each tick; ends the group when the enemy is gone or dead or the
//   group is stopping
// Leaf: ?StayIdleAndTurnToFace@CAIStateGroup_JackDragon@@AAEXMABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0094FEB0, 311 bytes.
// Callees: CAIStateGroupBase::GetWorld 0x008FCFC0, CWorld::GetFrame 0x0049D870, AIAction_DoNothing 0x0097E200, the physics component's GetRHSet and SetRHSet (virtual), CRightHandedSet::Interpolate 0x00A23190,
//   CBaseIntelligentPointer::GetPItem 0x00A01B50, CAIStateGroupBase::IsStopping 0x008FD010 and Terminate 0x008FCF40.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_JACKDRAGON_HOVER_PASS27
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CRIGHTHANDEDSET_INTERPOLATE
#define FABLE_RETAIL_CWORLD
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_JackDragon.h"
#include "engine/CRightHandedSet.h"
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
}
