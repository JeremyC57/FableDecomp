// std::pair<long, CIntelligentPointer<CThing>> * std::__copy_backward<std::pair<long, CIntelligentPointer<CThing>> *, std::pair<long, CIntelligentPointer<CThing>> *, int>(std::pair<long, CIntelligentPointer<CThing>> *, std::pair<long, CIntelligentPointer<CThing>> *, std::pair<long, CIntelligentPointer
// Leaf: ??$__copy_backward@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@PAU12@H@std@@YIPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A2EB0, length 80 bytes.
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
template std::pair<long, CIntelligentPointer<CThing> >* __fastcall std::__copy_backward(std::pair<long, CIntelligentPointer<CThing> >*, std::pair<long, CIntelligentPointer<CThing> >*, std::pair<long, CIntelligentPointer<CThing> >*, std::random_access_iterator_tag const&, int*);
