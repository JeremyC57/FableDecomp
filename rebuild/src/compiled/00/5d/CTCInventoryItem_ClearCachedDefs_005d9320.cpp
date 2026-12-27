// CTCInventoryItem::ClearCachedDefs() -- forget the static def cache: zero the cached def index and release both cached def pointers (the thing def and its inventory-item def)
// Leaf: ?ClearCachedDefs@CTCInventoryItem@@SIXXZ
// Retail: Fable.exe @ 0x005D9320, 96 bytes (+16 int3), `ret`. Ego_r.pdb `?ClearCachedDefs@CTCInventoryItem@@SIXXZ` (static
// __fastcall, no arguments).
// Globals: the CacheDef(long) @ 0x005D94B0 cache -- 0x013B8BC8 the cached def index, 0x013B8C14 the cached thing def
// (CDefPointer, filled by CDefinitionManager::GetDef), 0x013B8C18 the cached CInventoryItemDef (its sub-def; read by every
// static CTCInventoryItem getter: GetInventoryCategory +0x3C, GetDescription +0x34, ...).
// Body: MostRecentDefIndexCached = 0; then each def pointer `if (Object) Object->Release(); Object = 0;`.
// Shape: speed TU (16-byte aligned, int3 padding); a zero register (esi) for the three stores; each release is the pointee's
// out-of-line-shaped Release() over two inline ref-count accessors (`mov edx,[eax+4] ; mov ecx,eax ; add eax,4 ; dec edx ;
// cmp edx,esi ; mov [eax],edx ; jne` then slot 1) -- the wave-18 DecRef()/GetRefCount() form; each global's zero store is
// scheduled after the next global's load.
// Names: FableWin.pdb private statics MostRecentDefIndexCached / MostRecentThingDef (engine/CTCInventoryItem.h); the cached
// CInventoryItemDef pointer keeps the spelling that the landed getters bind.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CACHEDEF
#define FABLE_RETAIL_CTCINVENTORYITEM_CLEARCACHEDDEFS
#define FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CDEFPOINTER_CINVENTORYITEMDEF_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_INVENTORY_ITEM_CACHE_STORAGE_PASS33
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
#include "engine/CInventoryItemDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCInventoryItem.h"

void __fastcall CTCInventoryItem::ClearCachedDefs()
{
    MostRecentDefIndexCached = 0;
    MostRecentThingDef.Reset(0);
    MostRecentInventoryItemDef.Reset(0);
}
