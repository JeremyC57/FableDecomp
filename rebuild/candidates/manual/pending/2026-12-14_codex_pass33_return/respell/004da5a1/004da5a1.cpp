// Leaf: ??$__destroy_aux@PAV?$CIntelligentPointer@$$CBVCThing@@@@@std@@YIXPAV?$CIntelligentPointer@$$CBVCThing@@@@0ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"

template void __fastcall std::__destroy_aux(CIntelligentPointer<const CThing>*,
    CIntelligentPointer<const CThing>*, const std::__false_type&);
