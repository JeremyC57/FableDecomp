// Leaf: ??$__find_if@PAVCMeshInfo@NGraphicAppearance@@VCIsMeshInfoWithIndex@@@std@@YIPAVCMeshInfo@NGraphicAppearance@@PAV12@0VCIsMeshInfoWithIndex@@ABUrandom_access_iterator_tag@0@@Z
// Flags: /Gr /Os
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CLOTHING_MESH_LOOKUP_PASS33
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "stlport/fable_algorithm.h"

template NGraphicAppearance::CMeshInfo* __fastcall std::__find_if(NGraphicAppearance::CMeshInfo*, NGraphicAppearance::CMeshInfo*, CIsMeshInfoWithIndex, const std::random_access_iterator_tag&);
