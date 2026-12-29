// NCreatureMode::CModeBriarRoseConcentrate::FrameUpdate() -- base update; unless she was hit, count the concentration timer down and, at zero, start the drain-life "concentrate out of" action on a live target; when hit (or the action is refused) remove creature mode 0x3f
// Leaf: ?FrameUpdate@CModeBriarRoseConcentrate@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E8760, 203 bytes (+ int3 padding), `ret`; vtable 0x01268548 slot 3.
// Name: FableWin.pdb ?FrameUpdate@CModeBriarRoseConcentrate@NCreatureMode@@UAEXXZ.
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
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CMODEBRIARROSECONCENTRATE_FINDHITEVENT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_BriarRoseConcentrateOutof.h"
#include "engine/NCreatureMode_CModeBriarRoseConcentrate.h"
#include "engine/NCreatureMode.h"

void NCreatureMode::CModeBriarRoseConcentrate::FrameUpdate()
{
    CModeBase::FrameUpdate();
    if (!FindHitEvent()) {
        if (Imposter)
            return;
        if (--Timer > 0)
            return;
        if (PTarget.Get() != 0 && !PTarget.Get()->IsDead()) {
            CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(ParentThing);
            bool started = creature.SetCurrentAction(CCreatureAction_BriarRoseConcentrateOutof(creature, *PTarget.Get()));
            if (started)
                return;
        }
    }
    CTCCreatureModeManager* modes;
    if (ParentThing.GetTC(TCI_ENTITY_MODE_MANAGER, &modes))
        modes->RemoveMode(MODE_BRIAR_ROSE_CONCENTRATE);
}
