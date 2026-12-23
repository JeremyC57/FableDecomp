// std::list<CIntelligentPointer<const CThing> >::insert(iterator, const T&) -- STLport 4.6 _list.h: create a node and link it before the position
// Leaf: ?insert@?$list@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CIntelligentPointer@$$CBVCThing@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@2@U32@ABV?$CIntelligentPointer@$$CBVCThing@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655F8B (size-optimised TU). Callee: _M_create_node 0x00655C13. Caller: push_back 0x0065617D of the same list.
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"

typedef std::list<CIntelligentPointer<const CThing> > EnemyList;
template EnemyList::iterator EnemyList::insert(EnemyList::iterator, const CIntelligentPointer<const CThing>&);
