// CCreatureAction_HeroLoadRangedWeapon::Initialise() -- the hero's skill sets the speed at which the ranged weapon is loaded
// Leaf: ?Initialise@CCreatureAction_HeroLoadRangedWeapon@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0078B410, 493 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: CCreatureActionBase::Initialise 0x00694D10, CTCCarrying::GetThingInPrimarySlot 0x006A1440, CDefClassBase::GetSubDef<CWeaponDef> 0x0042B1A6,
//   CHeroAbilityStatWeight::GetParameter 0x00851BD0, CThing::AddTC 0x004C9D60, CTCHaste::UpdateActionSpeedMultiplier 0x00800020.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEROCOMBATDEF
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CCREATUREACTION_HEROLOADRANGEDWEAPON_CLASS
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CWEAPONDEF_RELOADSPEEDRANGE
#define FABLE_RETAIL_CTCHASTE
#define FABLE_RETAIL_CTCHASTE_SETACTIONSPEEDMULTIPLIER_FORCEINLINE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingObject.h"
#include "engine/CThingBaseDef.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_HeroLoadRangedWeapon.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCCarrying.h"
#include "engine/CHeroCombatDef.h"
#include "engine/EWeaponClass.h"
#include "engine/CWeaponDef.h"
#include "engine/CTCHaste.h"

void CCreatureAction_HeroLoadRangedWeapon::Initialise()
{
    CCreatureActionBase::Initialise();
    const CTCHeroExperience* ptc_experience;
    if (static_cast<const CThing&>(*PCreature.Get()).PeekTC(&ptc_experience)) {
        const CTCCarrying* ptc_carrying;
        if (static_cast<const CThing&>(*PCreature.Get()).PeekTC(TCI_CARRYING, &ptc_carrying)) {
            CDefPointer<const CThingBaseDef> pdef = ptc_carrying->GetThingInPrimarySlot()->GetPBaseDef();
            CDefPointer<const CHeroCombatDef> phero_combat_def = PCreature->GetPHeroCombatDef();
            CDefPointer<const CWeaponDef> pweapon_def;
            if (!phero_combat_def.IsNull() && pdef->GetSubDef(&pweapon_def)) {
                float parameter = phero_combat_def->RangedWeaponReloadSpeedWeighting.GetParameter(*ptc_experience);
                float multiplier = (pweapon_def->ReloadSpeedRange.HighValue - pweapon_def->ReloadSpeedRange.LowValue) * parameter + pweapon_def->ReloadSpeedRange.LowValue;
                CTCHaste* ptc_haste;
                if (!PCreature->GetTC(&ptc_haste))
                    ptc_haste = static_cast<CTCHaste*>(PCreature->AddTC("CTCHaste", false, 0));
                ptc_haste->SetActionSpeedMultiplier(this, multiplier);
            }
        }
    }
}
