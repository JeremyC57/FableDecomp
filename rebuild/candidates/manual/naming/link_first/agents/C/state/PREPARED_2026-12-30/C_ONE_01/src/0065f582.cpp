// std::find(first, last, value) over std::list<CIntelligentPointer<CThingTrackNode> > -- STLport 4.6 _algobase.h: forwards to __find with the iterator category
// Leaf: ??$find@U?$_List_iterator@V?$CIntelligentPointer@VCThingTrackNode@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingTrackNode@@@@@std@@@std@@PBVCThing@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@VCThingTrackNode@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingTrackNode@@@@@std@@@0@U10@0ABQBVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F582, 40 bytes. Callee: __find(.., input_iterator_tag) 0x0065E78C. Hidden result in ecx, the value reference in edx.
// Caller: CTCVillage::RemoveVillageMember 0x0065B6DD, over VillagePatrols (0x0065B7F8).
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
class CThingTrackNode;
#pragma optimize("y", off)
#pragma optimize("s", on)
typedef std::list<CIntelligentPointer<CThingTrackNode> >::iterator TIter;
template TIter __fastcall std::find<TIter, const CThing*>(TIter, TIter, const CThing* const&);
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
