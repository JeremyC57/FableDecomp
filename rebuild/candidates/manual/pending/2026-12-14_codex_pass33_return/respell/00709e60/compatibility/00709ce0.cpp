#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@IU12@@std@@YIPAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@0@PAU10@IABU10@ABU__false_type@0@@Z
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
template MeshEntry* __fastcall __uninitialized_fill_n(MeshEntry*,unsigned,const MeshEntry&,const __false_type&);
}
