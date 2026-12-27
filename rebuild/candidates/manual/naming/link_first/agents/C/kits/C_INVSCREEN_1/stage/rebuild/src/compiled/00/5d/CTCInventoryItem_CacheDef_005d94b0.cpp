// CTCInventoryItem::CacheDef(long defIndex) -- static: make the def cache hold defIndex: true at once when it already does; else fetch the thing def from the game definition manager and its CInventoryItemDef sub-def, and when both exist store the index and both counted pointers in the cache and return true (false otherwise)
// Leaf: ?CacheDef@CTCInventoryItem@@CI_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005D94B0, 270 bytes, private static `__fastcall` (defIndex in ecx), `ret`.
// Identity (proven): Ego_r.pdb ?CacheDef@CTCInventoryItem@@CI_NJ@Z (private static __fastcall bool(long)); its callers are
//   the static CTCInventoryItem getters of this TU (IsWeapon 0x005D97F0, GetContextSensitiveType 0x005D9B90, ...), all
//   of which pass their def index straight through in ecx, and ClearCachedDefs 0x005D9320 empties the same three globals.
// Callees: CGameDefinitionManager::Get() 0x0044C6B0 (static __fastcall, Ego_r.pdb ?Get@CGameDefinitionManager@@SIAAV1@XZ),
//   CDefinitionManager::GetDef<CThingBaseDef>(long, CDefPointer<const CThingBaseDef>*) const 0x0042AF3C,
//   CDefClassBase::GetSubDef<CInventoryItemDef>(CDefPointer<const CInventoryItemDef>*) const 0x005BADE1 (both Ego_r.pdb
//   template spellings), the pointee's virtual Delete (slot 1) on the last release.
// Globals: CTCInventoryItem's static def cache -- 0x013B8BC8 the cached def index, 0x013B8C14 the cached thing def,
//   0x013B8C18 the cached inventory-item def (descriptive member names, as the landed ClearCachedDefs binds them; data
//   symbols are not in the PDB name sets).
// Shape: the two out-pointer locals share the one `push ecx` frame word: the shared GetDef / GetSubDef bodies are visible and stay out of
//   line, so VC keeps the thing def in edi once read and reuses the word for the sub-def. The cache stores are the CDefPointer assignment
//   (null-safe release, then add-ref) with the pointee releasing itself (RELEASE_SELFDELETING_POINTEE).
// ED2 2026-12-23: on the shared headers (was: local stand-in classes and stand-in template bodies).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CINVENTORYITEMDEF_STATGETTYPENAME
#define FABLE_RETAIL_CINVENTORYITEMDEF_TYPENAME_INLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CACHEDEF
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CINVENTORYITEMDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CINVENTORYITEMDEF_RELEASE_SIZE_BODY
#define FABLE_RETAIL_INVENTORY_ITEM_CACHE_STORAGE_PASS33
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
#include "engine/CInventoryItemDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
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
