// void std::swap<std::pair<long, CIntelligentPointer<CThing>>>(std::pair<long, CIntelligentPointer<CThing>> &, std::pair<long, CIntelligentPointer<CThing>> &)
// Leaf: ??$swap@U?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@@std@@YIXAAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@0@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A2D40, length 114 bytes (+ int3 padding), `ret`.
// Callees: CBaseIntelligentPointer constructor 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90, destructor 0x00A01C10.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"

class CThing;
typedef std::pair<long, CIntelligentPointer<CThing> > CThingEntry;
template void __fastcall std::swap(std::pair<long, CIntelligentPointer<CThing> > &, std::pair<long, CIntelligentPointer<CThing> > &);
