// CThingObject::WorldUpdate() -- after the game object's update: counts the die-off time down (not while the object is carried or is a shot), kills the object when
//   its health or its time is gone, else updates its weapon trails and its shot definition
// Leaf: ?WorldUpdate@CThingObject@@UAE_NXZ
// Retail: Fable.exe 0x00704150, 215 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CThingGameObject::WorldUpdate 0x00838BA0, CThingObject::WorldUpdateWeaponTrails 0x007034D0, NThingShot::CTCShotDefinitionBase::Update 0x007C21A0,
//   CThing::Kill 0x004C9B80.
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
