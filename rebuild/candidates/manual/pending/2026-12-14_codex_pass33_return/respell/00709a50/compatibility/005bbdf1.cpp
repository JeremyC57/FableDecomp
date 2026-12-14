#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
// Leaf: ??0?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@QAE@ABV01@@Z
// Flags: /O2 /Oy /Gr /Os
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_STLP_VECTOR_C
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "engine/CEngineTextureMorph.h"
namespace std {
typedef pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet> MeshEntry;
typedef vector<MeshEntry> Meshes;
template vector<CEngineTextureMorph>::vector(const vector<CEngineTextureMorph>&);
}
