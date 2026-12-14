// Leaf: ?push_back@?$vector@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@V?$allocator@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@@2@@std@@QAEXABU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@2@@Z
// Flags: /Gr
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_STLP_VECTOR_C
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "engine/CEngineTextureMorph.h"
namespace std {
typedef pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> MeshEntry;
typedef vector<MeshEntry> Meshes;
template<> vector<CEngineTextureMorph>::vector(const vector<CEngineTextureMorph>&);
template<> void Meshes::_M_insert_overflow(MeshEntry*, const MeshEntry&, const __false_type&, unsigned, bool);
template void Meshes::push_back(const MeshEntry&);
}
