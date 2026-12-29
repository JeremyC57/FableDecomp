// NCreatureMode::CModeDragonRearUp::FrameUpdate() -- base update; while the dragon is not busy count the rear-up timer down, and at zero set it performing the "rear up out of" action
// Leaf: ?FrameUpdate@CModeDragonRearUp@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E0730, 75 bytes (+ int3 padding), `ret`; vtable 0x01268420 slot 3.
// Name: FableWin.pdb ?FrameUpdate@CModeDragonRearUp@NCreatureMode@@UAEXXZ.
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
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CCREATUREACTION_DRAGONREARUPOUTOF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_DRAGONREARUPOUTOF_CONSTRUCTORS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_DragonRearUpOutOf.h"
#include "engine/NCreatureMode_CModeDragonRearUp.h"

void NCreatureMode::CModeDragonRearUp::FrameUpdate()
{
    CModeBase::FrameUpdate();
    CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(ParentThing);
    if (!creature.IsPerformingAnyAction())
        --Timer;
    if (Timer <= 0)
        creature.SetCurrentAction(CCreatureAction_DragonRearUpOutOf(creature));
}
