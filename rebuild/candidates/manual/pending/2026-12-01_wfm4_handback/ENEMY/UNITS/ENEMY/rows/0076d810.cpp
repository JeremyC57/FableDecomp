// std::find_if over CTCEnemy's const list of CIntelligentPointer<const CThing>, with the CIsIntelligentPointerToThing predicate
// Leaf: ??$find_if@U?$_List_iterator@V?$CIntelligentPointer@$$CBVCThing@@@@U?$_Const_traits@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@VCIsIntelligentPointerToThing@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@$$CBVCThing@@@@U?$_Const_traits@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@0@U10@0VCIsIntelligentPointerToThing@@@Z
// Retail: Fable.exe 0x0076D810, 51 bytes, `ret 0Ch`: the STLport 4.6 find_if(first, last, pred) with the input-iterator __find_if
// expanded into it. Its only call site is CTCEnemy::IsEnemyOf 0x0076CCE0 (+0x2E), `std::find_if(AllyThings.begin(), AllyThings.end(),
// CIsIntelligentPointerToThing(thing))` on the const member list, so the iterator is the list's const_iterator (_Const_traits) and the
// predicate is the by-value one-reference CIsIntelligentPointerToThing. FableWin.pdb names the same instance in its own STL:
// 0x02607A60 ??$find_if@V?$_List_const_iterator@...CIntelligentPointer@$$CBVCThing...@std@@VCIsIntelligentPointerToThing@@@std@@YI...
// (const iterator, CIsIntelligentPointerToThing, __fastcall), with the predicate's ctor 0x02607270 and operator() 0x02607FA0.
// The opt-ins are the subset of CTCEnemy::IsEnemyOf's (the retail TU that instantiates it) these headers need; find_if is spelled
// FABLE_FASTCALL in stlport/fable_algorithm.h, so no /Gr is needed. IsEnemyOf's /Gr object emits this COMDAT byte-equal too.
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIsIntelligentPointerToThing.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"

namespace std {
template list<CIntelligentPointer<const CThing> >::const_iterator FABLE_FASTCALL
find_if(list<CIntelligentPointer<const CThing> >::const_iterator, list<CIntelligentPointer<const CThing> >::const_iterator,
        CIsIntelligentPointerToThing);
}
