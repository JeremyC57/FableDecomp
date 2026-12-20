// std::vector<std::pair<std::pair<long,long>,CEngineTextureDecal> >::~vector() -- STLport 4.6: destroy each element (each decal's
//   OverlaidBlends block at +0x10 of the 28-byte element is freed), then free the buffer
// Leaf: ??1?$vector@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@V?$allocator@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BAA1D0, 58 bytes, thiscall. free 0x00BFEA14.
// Identity: FableWin.pdb name (one set = proven). Its binder CEngineInternalPrimitiveMorphInfo::~CEngineInternalPrimitiveMorphInfo
//   0x00BAA2B0 declares the destructor (explicit specialization declaration) and calls it out of line.
// Shape: the shared engine headers under the binder's opt-ins, without FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL (retail expands
//   __destroy_aux in this body), explicitly instantiated: pick-any, comdat_cmp IDENTICAL to the vector<...> instance copy the landed
//   row 0x00BEF580 emits (22 / 22 shared COMDATs).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_ENGINE_MORPH_INFO_DESTRUCTION
#include "rebuild_abi.h"
#include "engine/CEngineTextureDecal.h"
#include "engine/CEngineInternalPrimitiveMorphInfo.h"
template std::vector<std::pair<std::pair<long,long>,CEngineTextureDecal> >::~vector();
