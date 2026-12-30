// std::__destroy_aux(pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>* first, last, const __false_type&) -- STLport 4.6: destroys every element of the range
// Leaf: ??$__destroy_aux@PAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@@std@@YIXPAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@0@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BC29E, 29 bytes, `__fastcall`, `ret 4`; size-optimised TU.
// Callers: vector<pair<CMeshInfo, CEngineTextureMorphSet> >::_M_insert_overflow 0x00709D60 and __uninitialized_fill_n 0x00709CE0 of the same element.
// Callees: the scalar deleting destructor of the pair 0x005BC277 (flag 0).
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CLOTHING_MESH_LOOKUP_PASS33
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
typedef std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> Element;
template void __fastcall std::__destroy_aux<Element*>(Element*, Element*, const std::__false_type&);
