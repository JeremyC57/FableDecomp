// std::__median<CIntelligentPointer<const CThing>, bool (__fastcall*)(CIntelligentPointer<const CThing>, CIntelligentPointer<const CThing>)> -- STLport
//   4.6: the middle one of three pointers under the comparator, which takes them by value.
// Leaf: ??$__median@V?$CIntelligentPointer@$$CBVCThing@@@@P6I_NV1@0@Z@std@@YIABV?$CIntelligentPointer@$$CBVCThing@@@@ABV1@00P6I_NV1@1@Z@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009263F0. Name: STLport's own (the PDBs do not list the instance).
// Callees: the members of CBaseIntelligentPointer: constructor 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90, destructor 0x00A01C10.
// Form: explicit instantiation of the shared stlport/fable_containers.h template, the element from engine/CIntelligentPointer.h.
// Flags: /O2 /Oy /Gr
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
typedef CIntelligentPointer<const CThing> TThingPointer;
typedef bool (__fastcall* TThingCompare)(TThingPointer, TThingPointer);
template const TThingPointer& __fastcall std::__median(const TThingPointer&, const TThingPointer&, const TThingPointer&, TThingCompare);
