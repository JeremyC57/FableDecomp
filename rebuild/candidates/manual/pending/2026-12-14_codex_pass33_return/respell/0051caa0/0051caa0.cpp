// Leaf: ??$fill@PAVCNavigationLayerUpdate@CNavigationAreaUpdate@@V12@@std@@YIXPAVCNavigationLayerUpdate@CNavigationAreaUpdate@@0ABV12@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#include "engine/CNavigationAreaUpdate.h"
typedef CNavigationAreaUpdate::CNavigationLayerUpdate Layer;

template void __fastcall std::fill(Layer*, Layer*, const Layer&);
