// CTCInventoryItem::IsAugmentation(long defIndex) -- static: cache the defs for defIndex, then report whether the cached thing def has a CAugmentationDef sub-definition
// Leaf: ?IsAugmentation@CTCInventoryItem@@SI_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D9870, 64 bytes, static `__fastcall` (defIndex in ecx straight on to CacheDef), `ret`.
// Identity (proven): FableWin.pdb ?IsAugmentation@CTCInventoryItem@@SI_NJ@Z; its GetSubDef callee 0x0042B248 builds the sub-def class name
//   "CAugmentationDef" (the GetSubDef<CAugmentationDef> instantiation); reloc_bindings ?IsAugmentation@CTCInventoryItem@@SI_NJ@Z.
// Callees: CTCInventoryItem::CacheDef(long) 0x005D94B0, CDefClassBase::GetSubDef<CAugmentationDef>(CDefPointer<const CAugmentationDef>*) const
//   0x0042B248 on the cached thing def (global 0x013B8C14), the sub-def's virtual slot 1 on the last release.
// Shape (family K002, representative 0x005D97F0): the landed CTCInventoryItem::GetContextSensitiveType 0x005D9B90 with a bool
//   result: the out slot is the `push ecx` word zeroed after its address is pushed, the result parked in bl across the
//   CDefPointer release (null-tested `dec [ecx+4] ; jne`);
//   PLAN3 N2 family (c) def-side port: the def side (the local CDefPointer / CDefPointeeBase / CDefClassBase / CThingDef models and the
//   same-TU stand-in GetSubDef body with its made-up FindDef callee) is now the shared headers of the landed 0x005D9B90: engine/CTCInventoryItem.h
//   (FableWin / Ego_r MostRecentThingDef 0x013B8C14, private static CacheDef), engine/CAugmentationDef.h and the shared no-inline GetSubDef body, whose
//   pick-any copy is the home's; the cached thing def was the stand-in s_CachedThingDef.
#define FABLE_RETAIL_CAUGMENTATIONDEF
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAUGMENTATIONDEF_SIZE_BODY
#define FABLE_RETAIL_CTCINVENTORYITEM_ISAUGMENTATION
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CACHEDEF
#define FABLE_RETAIL_CTCINVENTORYITEM_PDEF
#define FABLE_RETAIL_INVENTORY_CONTEXT_CACHE_PASS30
#define FABLE_RETAIL_CCONTEXTSENSITIVEITEMDEF_CLASS
#include "fable_string.h"
#include "engine/CContextSensitiveItemDef.h"   // EContextSensitiveType, which engine/CTCInventoryItem.h names (as 0x005D9B90)
#include "engine/CAugmentationDef.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CDefClassBase_GetSubDef.h"

bool FABLE_FASTCALL CTCInventoryItem::IsAugmentation(long def_index)
{
    if (CacheDef(def_index)) {
        CDefPointer<const CAugmentationDef> psub_def;
        return MostRecentThingDef->GetSubDef(&psub_def);
    }
    return false;
}
