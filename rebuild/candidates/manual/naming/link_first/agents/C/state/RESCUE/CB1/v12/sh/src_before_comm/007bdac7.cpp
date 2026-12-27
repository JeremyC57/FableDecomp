// Leaf: ?UpdateCollision@CTCShotDefinitionDrainLife@NThingShot@@MAEXAA_N@Z
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_C3DVECTOR
#include "engine/NThingShot_CTCShotDefinitionDrainLife.h"
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#pragma optimize("s", on)

template <class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);

void NThingShot::CTCShotDefinitionDrainLife::UpdateCollision(bool& killed_me)
{
    CTCShotDefinitionBase::UpdateCollision(killed_me);
    const CThing* target = GetPTargetThing();
    CThing* hit = GetPBestCollisionThing();
    CThing* hit_thing = hit;
    if (!IS_THING_ALIVE(target)) {
        if (IS_THING_ALIVE(PSoulEffect))
            PSoulEffect->Kill(true);
        killed_me = true;
    } else if (hit == target) {
        if (IS_THING_ALIVE(hit_thing) && (hit->GetTypeFlags() & 2))
            static_cast<CThingPhysical*>(hit)->ModifyHealth(AmountToHeal, true);
        if (IS_THING_ALIVE(PSoulEffect))
            PSoulEffect->Kill(true);
        killed_me = true;
    } else {
        SetBestCollisionType(COLLIDE_TYPE_NONE);
        killed_me = false;
    }
}
