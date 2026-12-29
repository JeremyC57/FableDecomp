// CTCInventoryWeapons::GetActiveProjectileWeaponDamage() -- the damage of the projectile fired by the hero's active ranged weapon (its weapon def's projectile def), or 0 when no living ranged weapon is active
// Leaf: ?GetActiveProjectileWeaponDamage@CTCInventoryWeapons@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C3180, length 186 bytes (float in st0). Frame-pointer size TU: optimize("s", on).
// Callees: IS_THING_ALIVE<CIntelligentPointer<CThing>> @ 0x004CC340 (`__fastcall`, by reference), CBaseIntelligentPointer::GetPItem
// @ 0x00A01B50, CDefClassBase::GetSubDef<CWeaponDef>(CDefPointer<const CWeaponDef>*) const @ 0x0042B1A6, CTCBase::GetDefinitionManager()
// const @ 0x006869D0, CDefinitionManager::GetPDefFromGlobalIndex(long) const @ 0x009AD9E0 (a CDefPointer<const CDefClassBase> by value through the
// hidden pointer), the defs' virtual slot 1 on release.
// Layout: retail CTCInventoryWeapons PActiveRangedWeapon +0x141 (engine/CTCInventoryWeapons.h); CThing::PBaseDef +0x70; CWeaponDef::Shot +0xA0 and
// CThingShotDef::HitThingDamage +0x54 (Ego_r.pdb members).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY   // 0x00485033, 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CWEAPONDEF_SIZE_BODY   // the copy of GetSubDef<CWeaponDef> is its home 0x0042B1A6
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_THINGPTR_SPEED_OWNER
#include "fable_string.h"
#include "engine/CWeaponDef.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CThingShotDef.h"
#include "engine/CTCInventoryWeapons.h"
#include "engine/CGameDefinitionManager.h"

#pragma optimize("s", on)
float CTCInventoryWeapons::GetActiveProjectileWeaponDamage() const
{
    float damage = 0.0f;
    if (IS_THING_ALIVE(PActiveRangedWeapon)) {
        CDefPointer<const CWeaponDef> weapon_def;
        PActiveRangedWeapon->GetPBaseDef()->GetSubDef(&weapon_def);
        CDefPointer<const CThingShotDef> shot_def(GetDefinitionManager().GetPDefFromGlobalIndex(weapon_def->Shot));
        damage = shot_def->HitThingDamage;
    }
    return damage;
}
