// std::list<CIntelligentPointer<CThingMarker> >::_M_create_node(const CIntelligentPointer<CThingMarker>&) -- STLport 4.6: allocate the 16-byte node and copy-construct the value at +8
// Leaf: ?_M_create_node@?$list@V?$CIntelligentPointer@VCThingMarker@@@@V?$allocator@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@std@@IAEPAU?$_List_node@V?$CIntelligentPointer@VCThingMarker@@@@@2@ABV?$CIntelligentPointer@VCThingMarker@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065F41F, 195 bytes.
// Callees: malloc 0x00BFEA0E, the copy constructor 0x0065D83E. Caller: insert 0x0065FDF2 of the same list. Unit in size mode.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThingMarker;
typedef CIntelligentPointer<CThingMarker> TItem;
typedef std::list<TItem> TItemList;
extern template CIntelligentPointer<CThingMarker>::CIntelligentPointer(const CIntelligentPointer<CThingMarker>&);   // 0x0065D83E, called
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template std::_List_node<TItem>* TItemList::_M_create_node(const TItem&);
