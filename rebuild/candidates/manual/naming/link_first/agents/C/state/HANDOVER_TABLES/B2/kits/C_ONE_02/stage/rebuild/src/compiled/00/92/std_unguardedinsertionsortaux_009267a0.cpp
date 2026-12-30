// std::__unguarded_insertion_sort_aux of CIntelligentPointer<const CThing>
// Leaf: ??$__unguarded_insertion_sort_aux@PAV?$CIntelligentPointer@$$CBVCThing@@@@V1@P6I_NV1@0@Z@std@@YIXPAV?$CIntelligentPointer@$$CBVCThing@@@@00P6I_NV1@1@Z@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009267A0, length 72 bytes (padded to 80).
// Body: the shared template (stlport/fable_containers.h); element type of the callers in the same instantiation
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
class CThing;
#include "engine/CIntelligentPointer.h"
typedef CIntelligentPointer<const CThing> SElement;
typedef bool (__fastcall* SCompare)(CIntelligentPointer<const CThing>, CIntelligentPointer<const CThing>);
template void __fastcall std::__unguarded_insertion_sort_aux(SElement*, SElement*, SElement*, SCompare);
