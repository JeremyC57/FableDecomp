// Leaf: ??1CEngineInternalPrimitiveMorphInfo@@QAE@XZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_ENGINE_MORPH_INFO_DESTRUCTION
#include "rebuild_abi.h"
#include "engine/CEngineTextureDecal.h"
namespace std {
template<> vector<pair<pair<long,long>,CEngineTextureDecal> >::~vector();
}
#include "engine/CEngineInternalPrimitiveMorphInfo.h"

CEngineInternalPrimitiveMorphInfo::~CEngineInternalPrimitiveMorphInfo() {}
