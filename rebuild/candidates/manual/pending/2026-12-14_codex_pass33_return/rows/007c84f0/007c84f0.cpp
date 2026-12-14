// Leaf: ??$find@PAPAVCThingGameObject@@PAV1@@std@@YIPAPAVCThingGameObject@@PAPAV1@0ABQAV1@@Z
// Flags: /O2 /Oy /W3 /Gr
// Inferred: CTCHitOnCollision::OnCollision uses this STLport search on its
// CThingGameObject* history. This wrapper calls the same 007C8130 specialization.
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
class CThingGameObject;
template CThingGameObject** std::find<CThingGameObject**,CThingGameObject*>(
    CThingGameObject**, CThingGameObject**, CThingGameObject* const&);
