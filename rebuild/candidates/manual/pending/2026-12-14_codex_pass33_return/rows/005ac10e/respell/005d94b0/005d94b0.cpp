// Cache the most recently resolved item and thing definitions for the requested global index.
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_INVENTORY_ITEM_CACHE_STORAGE_PASS33
// Flags: /O2 /Oy /W3
// Leaf: ?CacheDef@CTCInventoryItem@@CI_NJ@Z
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
#define FABLE_RETAIL_CTCINVENTORYITEM_CACHEDEF
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CInventoryItemDef.h"
#include "engine/CGameDefinitionManager.h"
#define FABLE_RETAIL_INVENTORY_ITEM_SUBDEF_SIZE_PASS33
#include "engine/CTCInventoryItem.h"

bool __fastcall CTCInventoryItem::CacheDef(long defIndex)
{
    if (defIndex > 0 && defIndex == MostRecentDefIndexCached)
        return true;
    CDefPointer<const CThingBaseDef> thingDef;
    if (CGameDefinitionManager::Get().GetDef(defIndex, &thingDef)) {
        CDefPointer<const CInventoryItemDef> itemDef;
        if (thingDef->GetSubDef(&itemDef)) {
            MostRecentDefIndexCached = defIndex;
            MostRecentThingDef = thingDef;
            MostRecentInventoryItemDef = itemDef;
            return true;
        }
    }
    return false;
}