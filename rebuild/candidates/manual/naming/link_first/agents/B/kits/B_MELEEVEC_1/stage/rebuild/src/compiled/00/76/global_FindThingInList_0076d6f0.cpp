// std::find over std::list<CIntelligentPointer<const CThing> >::iterator, value const CThing* -- STLport 4.6 _algo.h: forwards to __find with the iterator category
// Leaf: ??$find@U?$_List_iterator@V?$CIntelligentPointer@$$CBVCThing@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@PBVCThing@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@$$CBVCThing@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@0@U10@0ABQBVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0076D6F0, 39 bytes, __fastcall: hidden result in ecx, the value reference in edx, the iterators on the stack. Callee: std::__find 0x0076D5D0.
// Caller: CTCEnemy::RemoveEnemyThing 0x0076CC00.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_INPUT_NOINLINE_FORWARDER
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"

typedef std::list<CIntelligentPointer<const CThing> >::iterator EnemyIterator;
template EnemyIterator __fastcall std::find<EnemyIterator, const CThing*>(EnemyIterator, EnemyIterator, const CThing* const&);
