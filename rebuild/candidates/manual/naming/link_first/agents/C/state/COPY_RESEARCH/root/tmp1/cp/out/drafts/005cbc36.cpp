// 005cbc36 CTCInventoryWeapons::OnItemAdded
// Leaf: ?OnItemAdded@CTCInventoryWeapons@@MAEXJ_N0@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Flags: /O1 /Oy-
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
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // and the copy of GetDef<CThingBaseDef> its home 0x0042AF3C
#define FABLE_RETAIL_INVENTORY_WEAPONS_LIFETIME_PASS33
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_DAMAGE
#define FABLE_RETAIL_CTCWEAPON_ISPROJECTILEWEAPONCLASS
#include "fable_string.h"
#include "engine/CWeaponDef.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCInventoryWeapons.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCWeapon.h"

template <class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);   // 0x004CC340 for CIntelligentPointer
void CTCInventoryWeapons::OnItemAdded(long item_def_index, bool a, bool b)
{
    NInventory::CTCInventoryBase::OnItemAdded(item_def_index, a, b);
    CDefPointer<const CThingBaseDef> thing_def;
    GetDefinitionManager().GetDef(item_def_index, &thing_def);
    CDefPointer<const CWeaponDef> weapon_def;
    if (thing_def->GetSubDef(&weapon_def)) {
        if (CTCWeapon::IsMeleeWeaponClass(weapon_def->Class) && !IS_THING_ALIVE(PActiveMeleeWeapon))
            SetThingAsActiveWeapon(item_def_index, 0);
        else if (CTCWeapon::IsProjectileWeaponClass(weapon_def->Class) && !IS_THING_ALIVE(PActiveRangedWeapon))
            SetThingAsActiveWeapon(item_def_index, 0);
        RefreshSheathedWeapons();
    }
}
