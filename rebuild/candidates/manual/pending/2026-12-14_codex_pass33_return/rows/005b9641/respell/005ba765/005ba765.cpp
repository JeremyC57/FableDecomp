// Leaf: ??$find_if@PAVCMeshInfo@NGraphicAppearance@@VCIsMeshInfoWithIndex@@@std@@YIPAVCMeshInfo@NGraphicAppearance@@PAV12@0VCIsMeshInfoWithIndex@@@Z
// Flags: /Gr /Os
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CLOTHING_MESH_LOOKUP_PASS33
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "stlport/fable_algorithm.h"

template NGraphicAppearance::CMeshInfo* __fastcall std::find_if(NGraphicAppearance::CMeshInfo*, NGraphicAppearance::CMeshInfo*, CIsMeshInfoWithIndex);
