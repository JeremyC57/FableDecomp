// 007379d0 std::find<CBaseIntelligentPointer*>
// Layout: CBaseIntelligentPointer is two dwords; GetPItem at00a01b50 is a landed symbol.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007379d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??$__find@PAV?$CIntelligentPointer@$$CBVCThing@@@@V1@@std@@YIPAV?$CIntelligentPointer@$$CBVCThing@@@@PAV1@0ABV1@ABUrandom_access_iterator_tag@0@@Z
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/targeting_algorithms.h"
class CThing;
typedef CIntelligentPointer<const CThing> ThingPointer;
namespace std {
template ThingPointer* FABLE_FASTCALL __find(ThingPointer*, ThingPointer*, const ThingPointer&, const random_access_iterator_tag&);
}
