// std::list<CIntelligentPointer<CThingTrackNode> >::_M_create_node(const CIntelligentPointer<CThingTrackNode>&) -- STLport 4.6: allocate the 16-byte node and copy-construct the value at +8
// Leaf: ?_M_create_node@?$list@V?$CIntelligentPointer@VCThingTrackNode@@@@V?$allocator@V?$CIntelligentPointer@VCThingTrackNode@@@@@std@@@std@@IAEPAU?$_List_node@V?$CIntelligentPointer@VCThingTrackNode@@@@@2@ABV?$CIntelligentPointer@VCThingTrackNode@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065FE17, 33 bytes.
// Callees: malloc 0x00BFEA0E, the copy constructor 0x0065E65F. Caller: insert 0x006605D5 of the same list. Unit in size mode.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThingTrackNode;
typedef CIntelligentPointer<CThingTrackNode> TItem;
typedef std::list<TItem> TItemList;
extern template CIntelligentPointer<CThingTrackNode>::CIntelligentPointer(const CIntelligentPointer<CThingTrackNode>&);   // 0x0065E65F, called
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template std::_List_node<TItem>* TItemList::_M_create_node(const TItem&);
