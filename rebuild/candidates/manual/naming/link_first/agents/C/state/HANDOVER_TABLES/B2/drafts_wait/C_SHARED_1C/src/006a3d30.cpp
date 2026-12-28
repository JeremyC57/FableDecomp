// std::__final_insertion_sort over the pairs of CVectorMap<long, CIntelligentPointer<CThing> > -- STLport 4.6: the last pass of sort: insertion sort of the first 16 elements, the others one by one without a lower bound
// Leaf: ??$__final_insertion_sort@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@std@@YIXPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@0V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A3D30, 80 bytes, __fastcall.
// Name: STLport 4.6; descriptive, no PDB lists it: the PDB builds use another STL. It belongs to std::sort of these pairs 0x006A3F20; CTCCarrying::OnCreate 0x006A2540 and CTCBoastingPodium::OnCreate 0x00813B70 sort their maps with that.
// Callees: __insertion_sort 0x006A3B90, __unguarded_insertion_sort_aux 0x006A32B0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_FINAL_INSERTION_SORT_BODY
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"
typedef std::pair<long, CIntelligentPointer<CThing> > TElement;
typedef CKeyPairCompareLess<long, CIntelligentPointer<CThing> > TCompare;
template void __fastcall std::__final_insertion_sort(TElement*, TElement*, TCompare);
