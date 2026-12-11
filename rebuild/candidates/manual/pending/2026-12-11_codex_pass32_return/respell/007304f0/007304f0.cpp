// Leaf: ??$random_shuffle@PAPAVCThingMarker@@@std@@YIXPAPAVCThingMarker@@0@Z
// The iterators into shuffled_markers in tc_dummy_villager.obj are CThingMarker**.
// Flags: /Gr
#define FABLE_RETAIL_STLP_RANDOM_SHUFFLE_2ARG
#define FABLE_RETAIL_STLP_RANDOM_SHUFFLE_2ARG_BODY
#include "stlport/fable_containers.h"

class CThingMarker;
template void __fastcall std::random_shuffle(CThingMarker** first, CThingMarker** last);
