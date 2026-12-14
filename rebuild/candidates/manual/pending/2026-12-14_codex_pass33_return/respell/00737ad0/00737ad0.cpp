// Flags: /O2 /Oy /W3 /Gr
// Leaf: ??$remove_copy@PAV?$CIntelligentPointer@$$CBVCThing@@@@PAV1@V1@@std@@YIPAV?$CIntelligentPointer@$$CBVCThing@@@@PAV1@00ABV1@@Z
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
template ThingPointer* FABLE_FASTCALL remove_copy(ThingPointer*, ThingPointer*, ThingPointer*, const ThingPointer&);
}
