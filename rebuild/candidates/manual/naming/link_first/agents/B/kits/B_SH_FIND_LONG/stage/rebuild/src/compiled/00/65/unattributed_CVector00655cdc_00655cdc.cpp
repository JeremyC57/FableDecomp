// std::find(first, last, value) over std::list<CIntelligentPointer<const CThing> > -- STLport 4.6 _algobase.h: forwards to __find with the iterator category
// Leaf: ??$find@U?$_List_iterator@V?$CIntelligentPointer@$$CBVCThing@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@PAVCThing@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@$$CBVCThing@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@0@U10@0ABQAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655CDC, 40 bytes. Callee: __find(.., input_iterator_tag) 0x0065575F. Hidden result in ecx, the value reference in edx.
// Callers: CDrawPerceivers::RemovePerceivingThing 0x0064639C and AddPerceivingThing 0x0064A2DB.
// B_SH_FIND_LONG (2026-12-22): the body is the shared stlport/fable_algorithm.h one (it was modelled as a range constructor). Bytes unchanged.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_INPUT_NOINLINE_FORWARDER
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#pragma optimize("s", on)
typedef std::list<CIntelligentPointer<const CThing> >::iterator TIter_00655cdc;
template TIter_00655cdc __fastcall std::find<TIter_00655cdc, CThing*>(TIter_00655cdc, TIter_00655cdc, CThing* const&);
