// std::sort over the pairs of CVectorMap<long, CIntelligentPointer<CThing> > -- STLport 4.6: __introsort_loop, then the final insertion sort
// Leaf: ??$sort@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@std@@YIXPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@0V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A3F20, 82 bytes, __fastcall.
// Name: STLport 4.6; descriptive, no PDB lists it: the PDB builds use another STL. CTCCarrying::OnCreate 0x006A2540 and CTCBoastingPodium::OnCreate 0x00813B70 sort their maps with it.
// Callees: __introsort_loop 0x006A3E00, __final_insertion_sort 0x006A3D30.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#include "engine/CBaseObject.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"
class CThing;
template void __fastcall std::sort<std::pair<long, CIntelligentPointer<CThing> >*, CKeyPairCompareLess<long, CIntelligentPointer<CThing> > >(std::pair<long, CIntelligentPointer<CThing> >*, std::pair<long, CIntelligentPointer<CThing> >*, CKeyPairCompareLess<long, CIntelligentPointer<CThing> >);
