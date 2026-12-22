// Leaf: ??$__uninitialized_copy@
// Flags: /Gr
#define FABLE_RETAIL_CCATEGORY_COPY_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
typedef NInventory::CCategory TElement;
#pragma optimize("s", on)
template TElement* std::__uninitialized_copy<TElement*,TElement*>(TElement*, TElement*, TElement*, const std::__false_type&);
