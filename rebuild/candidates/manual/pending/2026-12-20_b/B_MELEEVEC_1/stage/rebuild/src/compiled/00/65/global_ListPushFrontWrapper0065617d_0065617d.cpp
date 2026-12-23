// std::list<CIntelligentPointer<const CThing> >::push_back(const T&) -- STLport 4.6 _list.h: insert(end(), x)
// Leaf: ?push_back@?$list@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@$$CBVCThing@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065617D (size-optimised TU). Callee: insert 0x00655F8B. Caller: CTCEnemy::AddEnemyThing 0x0076D1B0 (EnemyThings).
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"

template void std::list<CIntelligentPointer<const CThing> >::push_back(const CIntelligentPointer<const CThing>&);
