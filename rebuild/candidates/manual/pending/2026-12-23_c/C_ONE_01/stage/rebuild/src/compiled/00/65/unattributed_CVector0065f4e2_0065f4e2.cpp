// std::find(first, last, value) over std::list<CIntelligentPointer<CThingAICreature> > -- STLport 4.6 _algobase.h: forwards to __find with the iterator category
// Leaf: ??$find@U?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@PBVCThing@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@0@U10@0ABQBVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F4E2, 40 bytes. Callee: __find(.., input_iterator_tag) 0x0065E6B8. Hidden result in ecx, the value reference in edx.
// Caller: CTCVillage::RemoveVillageMember 0x0065B6DD, over VillagePeople (0x0065B70B).
// Body: the shared stlport/fable_algorithm.h one (it was modelled as a range constructor before). Bytes unchanged.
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
class CThingAICreature;
#pragma optimize("y", off)
#pragma optimize("s", on)
typedef std::list<CIntelligentPointer<CThingAICreature> >::iterator TIter;
template TIter __fastcall std::find<TIter, const CThing*>(TIter, TIter, const CThing* const&);
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

#ifdef _MSC_VER
#pragma optimize("y", on)                                // copies of inline helpers without a frame, as Fable.exe has them
#endif
