// Leaf: ?FrameUpdate@CTCCoopSpirit@@UAEXXZ
#define FABLE_RETAIL_CTCCOOPSPIRIT_DEF
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCCOOPSPIRIT_INTERFACE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CThingPhysical.h"
#include "engine/CTCCoopSpirit.h"

void CTCCoopSpirit::FrameUpdate()
{
    if (!(PParticleEmitter.Get() && !PParticleEmitter.Get()->IsDead()))
        SetAppearanceParticle(PCoopSpiritDef->DefaultParticle.GetString());
    UpdateMovement();
    UpdateLocalJostling();
    UpdateHeightAboveGround();
    if (ParentThing && static_cast<CThingPhysical*>(ParentThing)->GetHealth() <= 0.0f)
        ParentThing->Kill(true);
    UpdateScore();
}