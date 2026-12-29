// NCreatureMode::CModeDragonHover::FrameUpdate() -- while the target lives: turn the dragon's head (at the target when
// head turning is on, else 50 units ahead of the body) and, when not busy with an action and within 14 units of the
// target on the ground plane, drift back by 0.04 of the forward vector
// Leaf: ?FrameUpdate@CModeDragonHover@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008DB460, 0x1BB bytes (padded to 448), plain `ret`.
// Name: FableWin.pdb ?FrameUpdate@CModeDragonHover@NCreatureMode@@UAEXXZ.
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
#define FABLE_RETAIL_JACKDRAGON_HOVER_PASS27
#define FABLE_RETAIL_NCREATUREMODE_CMODEDRAGONHOVER_VIRTUALS
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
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
#include "engine/NCreatureMode_CModeDragonHover.h"

void NCreatureMode::CModeDragonHover::FrameUpdate()
{
    CModeBase::FrameUpdate();
    if (PTarget.Get() == 0 || PTarget.Get()->IsDead())
        return;
    CTCLook* look;
    if (ParentThing.GetTC(TCI_LOOK, &look)) {
        if (UseHeadTurning) {
            look->LookAtPos(PTarget.Get()->GetPos(), 10);
        } else {
            C3DVector ahead = ParentThing.GetPhysicsTC()->GetFacingVector() * 50.0f;
            C3DVector position = ParentThing.GetPos() + ahead;
            look->LookAtPos(position, 10);
        }
    }
    if (static_cast<CThingCreatureBase&>(ParentThing).IsPerformingAnyAction())
        return;
    CThing& me = ParentThing;
    CThing* target = PTarget.Get();
    C3DVector delta = target->GetPos() - me.GetPos();
    if (delta.GetMagnitude2D() < 14.0f) {
        C3DVector back = ParentThing.GetPhysicsTC()->GetFacingVector() * 0.04f;
        C3DVector destination = ParentThing.GetPos() - back;
        ParentThing.GetPhysicsTC()->SetPosition(destination);
    }
}
