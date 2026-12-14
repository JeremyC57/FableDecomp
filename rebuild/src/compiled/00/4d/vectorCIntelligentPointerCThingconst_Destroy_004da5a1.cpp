//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   vector<CIntelligentPointer<CThing const> >::_Destroy
//   Range-destroy: for each 8-byte element in [first,last), call virtual slot 0 with arg 0.
//   Compiled __fastcall: ecx = first, edx = last, plus one (ignored) stack arg (ret 4).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004da5a1 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
