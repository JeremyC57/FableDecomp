// std::list<CIntelligentPointer<CThingObject> >::push_back(const CIntelligentPointer<CThingObject>&) -- STLport 4.6: insert(end(), x)
// Leaf: ?push_back@?$list@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingObject@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00660505, 26 bytes.
// Callee: insert 0x0065FCEF, with the iterator copied into its argument slot. Unit in size mode with a frame pointer.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThingObject;
typedef CIntelligentPointer<CThingObject> TItem;
typedef std::list<TItem> TItemList;
extern template TItemList::iterator TItemList::insert(TItemList::iterator, const TItem&);   // 0x0065FCEF, called
#ifdef _MSC_VER
#pragma optimize("s", on)
#pragma optimize("y", off)
#endif
template void TItemList::push_back(const TItem&);
