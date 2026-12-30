// std::__destroy_aux(CNavigationLayerUpdate* first, CNavigationLayerUpdate* last, const __false_type&) -- destroy a range of CNavigationLayerUpdate (switchable blockages through their own __destroy_aux, then both blocks)
// Leaf: ??$__destroy_aux@PAVCNavigationLayerUpdate@CNavigationAreaUpdate@@@std@@YIXPAVCNavigationLayerUpdate@CNavigationAreaUpdate@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0051CD80, length 76 bytes, `ret 4`.
// Callers: CWorldMap::ActivateNavMap 0x0050AF10 (landed), 0x00509A20, and the vector helpers 0x0051D0A0..0x0051D800.
// Form: as row 0x0047C800 (the same template function, other types), shared headers.
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CNAVIGATIONAREAUPDATE_QUEST_DESCS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CNavigationAreaUpdate.h"
template void __fastcall std::__destroy_aux<CNavigationAreaUpdate::CNavigationLayerUpdate*>(CNavigationAreaUpdate::CNavigationLayerUpdate*, CNavigationAreaUpdate::CNavigationLayerUpdate*, const std::__false_type&);
