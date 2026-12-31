// std::list<CIntelligentPointer<CThingTrackNode> >::push_back(const CIntelligentPointer<CThingTrackNode>&) -- STLport 4.6: insert(end(), x)
// Leaf: ?push_back@?$list@V?$CIntelligentPointer@VCThingTrackNode@@@@V?$allocator@V?$CIntelligentPointer@VCThingTrackNode@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingTrackNode@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00660FC9, 164 bytes.
// Callee: insert 0x006605D5, with the iterator copied into its argument slot. Unit in size mode with a frame pointer.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThingTrackNode;
typedef CIntelligentPointer<CThingTrackNode> TItem;
typedef std::list<TItem> TItemList;
extern template TItemList::iterator TItemList::insert(TItemList::iterator, const TItem&);   // 0x006605D5, called
#ifdef _MSC_VER
#pragma optimize("s", on)
#pragma optimize("y", off)
#endif
template void TItemList::push_back(const TItem&);
