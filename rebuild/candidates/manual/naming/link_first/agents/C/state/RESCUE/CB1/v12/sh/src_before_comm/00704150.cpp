// Leaf: ?WorldUpdate@CThingObject@@UAE_NXZ
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_WORLDUPDATE
#define FABLE_RETAIL_CTHINGOBJECT_WORLDUPDATE
#define FABLE_RETAIL_CTCCARRYABLE_ISCARRIED
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingObject.h"
#include "engine/CTCCarryable.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"

bool CThingObject::WorldUpdate()
{
    if (CThingGameObject::WorldUpdate())
        return true;
    bool dies_off = DiesOff;
    if (dies_off) {
        const CTCCarryable* carryable;
        if (!(PeekTC(TCI_CARRYABLE, &carryable) && carryable->IsCarried()) && !HasTC(TCI_SHOT_DEFINITION))
            --DieOffTimer;
    }
    if (!(Health <= 0.0f) && (!dies_off || DieOffTimer > 0)) {
        WorldUpdateWeaponTrails();
        NThingShot::CTCShotDefinitionBase* shot;
        if (GetTC(TCI_SHOT_DEFINITION, &shot))
            shot->Update();
        return false;
    }
    Kill(true);
    return true;
}
