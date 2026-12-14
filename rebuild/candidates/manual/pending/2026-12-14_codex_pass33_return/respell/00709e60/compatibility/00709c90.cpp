#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
// Leaf: ??$__uninitialized_copy@PAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@PAU12@@std@@YIPAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@0@PAU10@00ABU__false_type@0@@Z
// Flags: /O2 /Oy /Gr
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_STLP_VECTOR_C
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "engine/CEngineTextureMorph.h"
namespace std {
typedef pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet> MeshEntry;
typedef vector<MeshEntry> Meshes;
template<> vector<CEngineTextureMorph>::vector(const vector<CEngineTextureMorph>&);
template MeshEntry* __fastcall __uninitialized_copy(MeshEntry*,MeshEntry*,MeshEntry*,const __false_type&);
}
