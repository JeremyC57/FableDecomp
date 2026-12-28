// std::pair<long, CIntelligentPointer<CThing>> * std::__unguarded_partition<std::pair<long, CIntelligentPointer<CThing>> *, std::pair<long, CIntelligentPointer<CThing>>, CKeyPairCompareLess<long, CIntelligentPointer<CThing>>>(std::pair<long, CIntelligentPointer<CThing>> *, std::pair<long, CIntelligent
// Leaf: ??$__unguarded_partition@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@U12@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@std@@YIPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@PAU10@0U10@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A3440, length 80 bytes, `ret 10h`.
// Callees: std::swap of the pair 0x006A2D40 (iter_swap is expanded and calls it), the destructor of CBaseIntelligentPointer 0x00A01C10 (the pivot passed by value).
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"

class CThing;
typedef std::pair<long, CIntelligentPointer<CThing> > CThingEntry;
template std::pair<long, CIntelligentPointer<CThing> >* __fastcall std::__unguarded_partition(std::pair<long, CIntelligentPointer<CThing> >*, std::pair<long, CIntelligentPointer<CThing> >*, std::pair<long, CIntelligentPointer<CThing> >, CKeyPairCompareLess<long, CIntelligentPointer<CThing> >);
