// NCreatureMode::CModeDragonLanded::FrameUpdate() -- while the target lives and the dragon has a look component (0x43): unless the target is within 12.5 units on the ground plane and almost straight down -Y from it (normalised direction . (0,-1,0) > 0.96), turn the head at the target when head turning is on; otherwise look 50 units ahead of the body
// Leaf: ?FrameUpdate@CModeDragonLanded@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008DB240, 543 bytes (`ret`).
// Name: FableWin.pdb ?FrameUpdate@CModeDragonLanded@NCreatureMode@@UAEXXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_MODE_DRAGON_LANDED_PASS33
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_ORIGINAL_SUM_PASS23
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_CLOOKDEF
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CRightHandedSet.h"
#include "engine/CAnimSet.h"
#include "engine/CAnimateThing.h"
#include "engine/CTCLook.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NCreatureMode_CModeDragonLanded.h"

void NCreatureMode::CModeDragonLanded::FrameUpdate()
{
    CModeBase::FrameUpdate();
    if (PTarget.Get() == 0 || PTarget.Get()->IsDead())
        return;
    CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(ParentThing);
    CTCLook* look;
    if (!creature.GetTC(TCI_LOOK, &look))
        return;
    bool facing = false;
    CThing* target = PTarget.Get();
    C3DVector delta = target->GetPos() - creature.GetPos();
    C3DVector direction = delta;
    direction.Normalise();
    if (delta.GetMagnitude2D() < 12.5f && direction.Dot(C3DVector(0.0f, -1.0f, 0.0f)) > 0.96f)
        facing = true;
    if (UseHeadTurning && !facing) {
        look->LookAtPos(PTarget.Get()->GetPos(), 10);
    } else {
        C3DVector ahead = ParentThing.GetPhysicsTC()->GetFacingVector() * 50.0f;
        C3DVector position = ParentThing.GetPos() + ahead;
        look->LookAtPos(position, 10);
    }
}
