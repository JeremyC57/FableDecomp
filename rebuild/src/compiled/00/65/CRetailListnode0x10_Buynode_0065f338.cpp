// std::list<CIntelligentPointer<CThingObject> >::_M_create_node(const CIntelligentPointer<CThingObject>&) -- STLport 4.6: allocate the 16-byte node and copy-construct the value at +8
// Leaf: ?_M_create_node@?$list@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@IAEPAU?$_List_node@V?$CIntelligentPointer@VCThingObject@@@@@2@ABV?$CIntelligentPointer@VCThingObject@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065F338, 33 bytes.
// Callees: malloc 0x00BFEA0E, the copy constructor 0x0065D795. Caller: insert 0x0065FCEF of the same list. Unit in size mode.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThingObject;
typedef CIntelligentPointer<CThingObject> TItem;
typedef std::list<TItem> TItemList;
extern template CIntelligentPointer<CThingObject>::CIntelligentPointer(const CIntelligentPointer<CThingObject>&);   // 0x0065D795, called
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template std::_List_node<TItem>* TItemList::_M_create_node(const TItem&);
