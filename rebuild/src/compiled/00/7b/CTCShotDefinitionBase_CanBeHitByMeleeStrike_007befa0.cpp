// NThingShot::CTCShotDefinitionBase::CanBeHitByMeleeStrike() const -- whether melee strikes can hit this shot: the shot def's IsHittableByMelee.
// Leaf: ?CanBeHitByMeleeStrike@CTCShotDefinitionBase@NThingShot@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007BEFA0, 10 bytes: `mov ecx,[ecx+38h] ; mov al,[ecx+81h] ; ret`.
// Name evidence: Ego_r.pdb 0x007BDE80 + FableWin.pdb 0x02703400 (debug\tc_shot_definition_base.obj) ?CanBeHitByMeleeStrike@CTCShotDefinitionBase@NThingShot@@QBE_NXZ;
//   Ego_r donor order CanBeHitByMeleeStrike / GetInitialVelocity / GetPWeapon = retail 0x007BEFA0 / 0x007BEFB0 / 0x007BEFF0.
//   PShotDef +0x38 -> CThingShotDef::IsHittableByMelee +0x81. Was a stand-in on a made-up CTCShotDefinitionBase view.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_CANBEHITBYMELEESTRIKE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/CThingShotDef.h"

bool NThingShot::CTCShotDefinitionBase::CanBeHitByMeleeStrike() const
{
    return PShotDef->IsHittableByMelee;
}
