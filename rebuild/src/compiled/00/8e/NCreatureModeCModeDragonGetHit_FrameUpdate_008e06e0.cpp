// NCreatureMode::CModeDragonGetHit::FrameUpdate() -- base update, then count the get-hit timer down and at zero snap the dragon out of it at its target
// Leaf: ?FrameUpdate@CModeDragonGetHit@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E06E0, 76 bytes (+ int3 padding), `ret`; vtable 0x012683E4 slot 3.
// Name: FableWin.pdb ?FrameUpdate@CModeDragonGetHit@NCreatureMode@@UAEXXZ.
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
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_SNAPDRAGONOUTOF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_SNAPDRAGONOUTOF_CONSTRUCTORS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SnapDragonOutOf.h"
#include "engine/NCreatureMode_CModeDragonGetHit.h"

void NCreatureMode::CModeDragonGetHit::FrameUpdate()
{
    CModeBase::FrameUpdate();
    if (--Timer <= 0) {
        CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(ParentThing);
        creature.SetCurrentAction(CCreatureAction_SnapDragonOutOf(creature, *PTarget.Get()));
    }
}
