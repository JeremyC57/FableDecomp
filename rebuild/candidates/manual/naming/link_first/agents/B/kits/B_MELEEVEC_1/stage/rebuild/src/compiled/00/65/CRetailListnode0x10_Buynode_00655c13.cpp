// std::list<CIntelligentPointer<const CThing> >::_M_create_node(const T&) -- STLport 4.6 _list.h: allocate a node (16 bytes) and copy-construct the value at +8
// Leaf: ?_M_create_node@?$list@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@IAEPAU?$_List_node@V?$CIntelligentPointer@$$CBVCThing@@@@@2@ABV?$CIntelligentPointer@$$CBVCThing@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655C13, 33 bytes, thiscall `ret 4` (size-optimised TU). Callees: malloc 0x00BFEA0E, CIntelligentPointer's copy constructor 0x00654D58.
// Element: the list is CTCEnemy::EnemyThings (push_back 0x0065617D, called by CTCEnemy::AddEnemyThing 0x0076D1B0).
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"

namespace std {
template _List_node<CIntelligentPointer<const CThing> >* list<CIntelligentPointer<const CThing> >::_M_create_node(const CIntelligentPointer<const CThing>&);
}
