// void std::sort<std::pair<long, CIntelligentPointer<CThing>> *, CKeyPairCompareLess<long, CIntelligentPointer<CThing>>>(std::pair<long, CIntelligentPointer<CThing>> *, std::pair<long, CIntelligentPointer<CThing>> *, CKeyPairCompareLess<long, CIntelligentPointer<CThing>>)
// Leaf: ??$sort@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@std@@YIXPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@0V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A3F20, oracle length 82 bytes.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"

class CThing;
typedef std::pair<long, CIntelligentPointer<CThing> > CThingEntry;
template void __fastcall std::sort(std::pair<long, CIntelligentPointer<CThing> >*, std::pair<long, CIntelligentPointer<CThing> >*, CKeyPairCompareLess<long, CIntelligentPointer<CThing> >);
