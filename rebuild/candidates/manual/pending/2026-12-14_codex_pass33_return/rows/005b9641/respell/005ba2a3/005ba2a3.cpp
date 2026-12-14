// Leaf: ??$__find_if@PAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@VCIsMeshAndMorphInfoWithIndex@@@std@@YIPAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@0@PAU10@0VCIsMeshAndMorphInfoWithIndex@@ABUrandom_access_iterator_tag@0@@Z
// Flags: /Gr /Os
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CLOTHING_MESH_LOOKUP_PASS33
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "stlport/fable_algorithm.h"

template std::pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet>* __fastcall std::__find_if(std::pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet>*, std::pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet>*, CIsMeshAndMorphInfoWithIndex, const std::random_access_iterator_tag&);
