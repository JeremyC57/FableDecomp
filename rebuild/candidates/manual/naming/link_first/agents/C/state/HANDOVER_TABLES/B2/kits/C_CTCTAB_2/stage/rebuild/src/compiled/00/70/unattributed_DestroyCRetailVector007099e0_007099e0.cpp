// std::vector<CEngineTextureDecal>::~vector() -- destroy each decal (its vector of blends owns one block), then free the storage
// Leaf: ??1?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007099E0, 58 bytes, thiscall. Name: FableWin.pdb.
// Identity: both callers destroy a member of this type (Ego_r.pdb): the deleting destructor of CTCTextureDecal 0x0070B320 its EngineDecals, and
//   ~CEnginePrimitiveMorphedAnimatingMesh 0x00709B10 its TextureDecals. The element has 20 bytes, the vector OverlaidBlends at +0x08.
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CEngineTextureDecal.h"
template std::vector<CEngineTextureDecal>::~vector();
