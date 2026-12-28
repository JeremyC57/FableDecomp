#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_INVENTORYCATEGORY_MEMBER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_ITEMQUERIES
#define FABLE_RETAIL_CCATEGORY_UPDATEITEMSTATSFORTHING
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_CALLED_PASS23
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryItem.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CCategory.h"
#include "stlport/fable_algorithm.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
void NInventory::CTCInventoryBase::UpdateItemStatsForThing(const CThing& thing)
{
CTCInventoryItem* item=0;
if(thing.UsingComponents.test(0x1A)){typedef CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<ETCInterfaceType,CTCBase*> > M;
ETCInterfaceType type=(ETCInterfaceType)0x1A; const M* map=&thing.Components; M::const_iterator it=map->LowerBound(type); item=(CTCInventoryItem*)((it==map->end()||(ETCInterfaceType)0x1A<it->first)?map->end():it)->second;}
long ident = item->GetInventoryCategory();
 std::find_if(Categories.begin(), Categories.end(), CIsInventoryCategory(ident))->UpdateItemStatsForThing(thing);
}
