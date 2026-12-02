// Leaf: ?OnDeactivate@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@UAEXXZ
#define FABLE_RETAIL_ICICLE_ASSAULT_PASS30
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CSNOWTROLLDEF
#define FABLE_RETAIL_ICICLE_COPY_CTOR_DECL_PASS30
#define FABLE_RETAIL_ICICLE_ASSAULT_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_HERO_APPEARANCE_UPDATE_PASS30
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NCreatureMode_CModeIceTrollGroundSmashIcicleAssault.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCTrapBase.h"
#include "engine/ThingAlive.h"

namespace NCreatureMode {
void CModeIceTrollGroundSmashIcicleAssault::OnDeactivate() {
    CModeStandBase::OnDeactivate();
    if (GetParentThing().GetType() == CThingAICreature::StatGetType())
        static_cast<CThingAICreature&>(GetParentThing()).SuspendAI(false, 0);
    std::vector<CIcicleData>::iterator it = Icicles.begin();
    CTCTrapBase* trap;
    while (it != Icicles.end()) {
        if (IS_THING_ALIVE(it->PTrap)) {
            it->PTrap->GetTC(&trap);
            trap->SetTrapType(TRAP_TYPE_TRIGGER_AND_DIE);
            trap->ManualReset();
        }
        Icicles.erase(it);
    }
}
}
