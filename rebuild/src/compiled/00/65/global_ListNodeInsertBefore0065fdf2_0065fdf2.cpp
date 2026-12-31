// std::list<CIntelligentPointer<CThingMarker> >::insert(iterator, const CIntelligentPointer<CThingMarker>&) -- STLport 4.6: make the node and link it before the position
// Leaf: ?insert@?$list@V?$CIntelligentPointer@VCThingMarker@@@@V?$allocator@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CIntelligentPointer@VCThingMarker@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@2@U32@ABV?$CIntelligentPointer@VCThingMarker@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065FDF2, 37 bytes.
// Callee: _M_create_node 0x0065F41F. Caller: push_back 0x006605BB of the same list. Unit in size mode.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThingMarker;
typedef CIntelligentPointer<CThingMarker> TItem;
typedef std::list<TItem> TItemList;
extern template std::_List_node<TItem>* TItemList::_M_create_node(const TItem&);   // 0x0065F41F, called
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template TItemList::iterator TItemList::insert(TItemList::iterator, const TItem&);
