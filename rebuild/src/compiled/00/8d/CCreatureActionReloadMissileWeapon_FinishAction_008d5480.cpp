// CCreatureAction_ReloadMissileWeapon::FinishAction() -- take the live ammo thing out of the creature's carry slots, kill it, clear the pointer and mark the weapon in the primary slot loaded; then the base FinishAction
// Leaf: ?FinishAction@CCreatureAction_ReloadMissileWeapon@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D5480, 283 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: CBaseIntelligentPointer GetPItem 0x00A01B50 / constructor 0x00A01B10 / SetPItem 0x00A01B90 / destructor 0x00A01C10, CVectorMap::LowerBound
//   0x0040F020 (the expanded lookups), CTCCarrying::RemoveThing 0x006A19B0 and GetThingInPrimarySlot 0x006A1440, CThing::Kill 0x004C9B80,
//   CTCWeapon::SetProjectileWeaponLoaded 0x005DAC50, CCreatureActionBase::FinishAction 0x00694430.
// Model: engine/CCreatureAction_ReloadMissileWeapon.h with the shared component headers; no class of its own.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCCARRYING_REMOVETHING
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_SETLOADED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33   // ??_G of CIntelligentPointer<CThingObject> 0x0065D7BA is a size copy
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_VT_CCREATUREACTION_RELOADMISSILEWEAPON
#include "engine/CThing.h"
#include "engine/CThingObject.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CCreatureAction_ReloadMissileWeapon.h"
#include "engine/ThingAlive.h"

void CCreatureAction_ReloadMissileWeapon::FinishAction()
{
    CTCCarrying* carrying;
    if (IS_THING_ALIVE(PAmmo) && PCreature->GetTC(TCI_CARRYING, &carrying)) {
        carrying->RemoveThing(*PAmmo.Get());
        PAmmo->Kill(true);
        PAmmo = 0;
        CThing* weapon = carrying->GetThingInPrimarySlot();
        if (weapon && !weapon->IsDead() && weapon->HasTC(TCI_WEAPON))
            ((CTCWeapon*)&weapon->GetTC(TCI_WEAPON))->SetProjectileWeaponLoaded(true, 0);
    }
    CCreatureActionBase::FinishAction();
}
