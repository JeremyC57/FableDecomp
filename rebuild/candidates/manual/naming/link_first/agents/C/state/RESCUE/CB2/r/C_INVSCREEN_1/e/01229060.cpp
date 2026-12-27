// `dynamic atexit destructor for 'CTCInventoryItem::MostRecentInventoryItemDef'' -- releases the cached definition at exit
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01229060, 40 bytes. Name: FableWin.pdb 0x0400EE60, Ego_r.pdb 0x0101BAD0 (tc_inventory_item.obj); registered by the
//   initializer 0x0121AE30, which the same definition writes.
// Data: the private static CTCInventoryItem::MostRecentInventoryItemDef (0x013B8C18); CacheDef 0x005D94B0 stores the CThingBaseDef in 0x013B8C14 and the CInventoryItemDef in
//   0x013B8C18.
// Shape: the inline ~CDefPointer in place: release the pointee, call its slot 1 (Delete) at a count of zero, clear the pointer.
// Classes: engine/CDefPointer.h, engine/CTCInventoryItem.h. The size option at the end of the file is for the compiler's copy of ~CDefPointer that nothing
//   refers to; the two functions of the static come out the same with and without it.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CACHEDEF
#define FABLE_RETAIL_INVENTORY_ITEM_CACHE_STORAGE_PASS33
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_IN_STATIC
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
#include "engine/CInventoryItemDef.h"
#include "engine/CTCInventoryItem.h"

CDefPointer<const CInventoryItemDef> CTCInventoryItem::MostRecentInventoryItemDef;

#pragma optimize("s", on)
