// NCreatureMode::CModeHitByEpicSpell::OnActivate() -- base activation, then suspend the parent creature's AI
// Leaf: ?OnActivate@CModeHitByEpicSpell@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D6A80 (virtual, `ret`): CModeStandBase::OnActivate 0x008621A0 (qualified), then, when the parent thing's CClass type
//   (+0x10) is 1, CThingAICreature::SuspendAI 0x00833A10 (true, this). Slot 5 of the class table 0x01268498; the pair of the landed OnDeactivate 0x008D6AA0.
// Name: Ego_r.pdb 00817e00 + FableWin.pdb 0286b0a0
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/NCreatureMode_CModeHitByEpicSpell.h"

namespace NCreatureMode {
void CModeHitByEpicSpell::OnActivate()
{
    CModeStandBase::OnActivate();
    if (ParentThing.GetType() == 1)
        ((CThingAICreature&)ParentThing).SuspendAI(true, this);
}
}
