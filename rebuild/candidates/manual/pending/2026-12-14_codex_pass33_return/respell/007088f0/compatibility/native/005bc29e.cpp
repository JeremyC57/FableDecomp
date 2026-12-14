// Leaf: ??$__destroy_aux@PAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@@std@@YIXPAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@0@0ABU__false_type@0@@Z
// Flags: /Gr /Os
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "engine/CEngineTextureMorph.h"
namespace std {
typedef pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet> MeshEntry;
template void __fastcall __destroy_aux(MeshEntry*,MeshEntry*,const __false_type&);
}
