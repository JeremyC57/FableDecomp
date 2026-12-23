// std::find over std::list<CIntelligentPointer<const CThing> >::const_iterator, value const CThing* -- STLport 4.6 _algo.h: forwards to __find with the iterator category
// Leaf: ??$find@U?$_List_iterator@V?$CIntelligentPointer@$$CBVCThing@@@@U?$_Const_traits@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@PBVCThing@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@$$CBVCThing@@@@U?$_Const_traits@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@0@U10@0ABQBVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0076D850, 31 bytes, __fastcall: hidden result in ecx, the value reference in edx, the iterators on the stack; no code refers to it.
// Callee: std::__find 0x0076D760 over the same const_iterator (landed name); the iterator has no user copy constructor (the non-const twin is 0x0076D6F0),
//   so both iterators are pushed straight from their slots. FableWin.pdb's CTCEnemy unit has find over this list's const_iterator with const CThing*.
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

typedef std::list<CIntelligentPointer<const CThing> >::const_iterator EnemyConstIterator;
template EnemyConstIterator __fastcall std::find<EnemyConstIterator, const CThing*>(EnemyConstIterator, EnemyConstIterator, const CThing* const&);
