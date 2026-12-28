// CThingAICreature::InitCreaturePosition() -- let the brain place the creature
// Leaf: ?InitCreaturePosition@CThingAICreature@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006D5AC0, tail jump.
// Name: Ego_r.pdb and FableWin.pdb (thing_creature_ai.obj). Called by CTCVillage::OnHeroSlept 0x0065935E.
// Callee: CAIBrain::InitCreaturePosition 0x0088BBB0 on PBrain (+0x1A8).
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_INITCREATUREPOSITION
#define FABLE_RETAIL_CAIBRAIN_INITCREATUREPOSITION
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE_DEBUGRENDER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIBrain.h"

void CThingAICreature::InitCreaturePosition()
{
    PBrain->InitCreaturePosition();
}
