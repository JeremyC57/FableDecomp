#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_INVENTORY_ITEM_CACHE_STORAGE_PASS33
// Flags: /O2 /Oy /W3
// Leaf: ?IsWeapon@CTCInventoryItem@@SI_NJ@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD   // NF349: GetDef<T> copies = retail (the re-reading SetDynamicCast, owner 0x0066C340; as 0x0066B370)
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // NF349: GetDef<CThingBaseDef> pick-any copy = size-mode owner 0x0042AF3C (scaffolding, not retail)
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CINVENTORYITEMDEF
#define FABLE_RETAIL_CINVENTORYITEMDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
#define FABLE_RETAIL_CTCINVENTORYITEM_GETMAXNUMBEROFITEMS
#define FABLE_RETAIL_CTCINVENTORYITEM_CACHEDEF
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CInventoryItemDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCInventoryItem.h"

#include "engine/CWeaponDef.h"
#pragma optimize("s",on)
template<> inline bool CDefClassBase::GetSubDef<CWeaponDef>(CDefPointer<const CWeaponDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CWeaponDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}

#pragma optimize("",on)
bool __fastcall CTCInventoryItem::IsWeapon(long defIndex)
{
    if (CacheDef(defIndex)) {
        CDefPointer<const CWeaponDef> definition;
        return MostRecentThingDef->GetSubDef(&definition);
    }
    return false;
}
