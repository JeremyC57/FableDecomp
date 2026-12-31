// std::list<CIntelligentPointer<CThingTrackNode> >::insert(iterator, const CIntelligentPointer<CThingTrackNode>&) -- STLport 4.6: make the node and link it before the position
// Leaf: ?insert@?$list@V?$CIntelligentPointer@VCThingTrackNode@@@@V?$allocator@V?$CIntelligentPointer@VCThingTrackNode@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CIntelligentPointer@VCThingTrackNode@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingTrackNode@@@@@std@@@2@U32@ABV?$CIntelligentPointer@VCThingTrackNode@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006605D5, 37 bytes.
// Callee: _M_create_node 0x0065FE17. Caller: push_back 0x00660FC9 of the same list. Unit in size mode.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThingTrackNode;
typedef CIntelligentPointer<CThingTrackNode> TItem;
typedef std::list<TItem> TItemList;
extern template std::_List_node<TItem>* TItemList::_M_create_node(const TItem&);   // 0x0065FE17, called
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template TItemList::iterator TItemList::insert(TItemList::iterator, const TItem&);
