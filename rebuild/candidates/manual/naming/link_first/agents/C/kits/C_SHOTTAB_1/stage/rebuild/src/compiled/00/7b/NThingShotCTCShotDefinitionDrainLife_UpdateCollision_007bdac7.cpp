// NThingShot::CTCShotDefinitionDrainLife::UpdateCollision(bool& killed_me) -- a shot that hits its living target heals it and ends; a dead target ends it too; any
//   other hit is forgotten
// Leaf: ?UpdateCollision@CTCShotDefinitionDrainLife@NThingShot@@MAEXAA_N@Z
// Retail: Fable.exe 0x007BDAC7, 159 bytes. Slot 37 of the class table 0x012403F4 (CTCShotDefinitionDrainLife).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionBase::UpdateCollision 0x007BFE30, CBaseIntelligentPointer::GetPItem 0x00A01B50, IS_THING_ALIVE 0x00436380, IS_THING_ALIVE
//   0x004CC340, CThing::Kill 0x004C9B80, IS_THING_ALIVE 0x0040DCE0.
// The thing hit is held twice: IS_THING_ALIVE takes the address of the second local, the comparison keeps the first in a register.
// Slot 59 of the thing hit is CThingPhysical::ModifyHealth(float, bool).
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
