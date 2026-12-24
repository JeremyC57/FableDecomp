// CCompositeSurfaceCache::ReleaseTexture() -- when the frame's smaller dimension exceeds the owner's minimum surface size, drop one mipmap level through the owner's texture manager and refresh the resource size
// Leaf: ?ReleaseTexture@CCompositeSurfaceCache@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B2B120, length 94 bytes (+ int3 padding).
// Callees: CTextureManager::ReduceMipmapLevel(CGraphicFrame&, CManagedTexture&, ulong) @ 0x00A69F70
// (the texture manager embedded at +0x9d4 of the owner; result dropped), then the inlined
// UpdateResourceSize (CGraphicFrameData::Sizeof @ 0x009FCBF0, CResource::SetResourceSize @ 0x009FBF20,
// 0x00B2AFD0). Retail offsets: Owner +0x1c, GraphicFrame +0x4c, ManagedTexture +0x50
// (PDB +0x54/+0x58: the two 20-byte morphs before them), the frame data's Width/Height ushorts at
// +0x14/+0x16, the owner's MinRenderTargetSize at +0x10cc. The smaller
// dimension is the Dinkumware `_Right < _Left ? _Right : _Left` minimum written inline; the
// comparison with the owner's limit is unsigned (`jbe`), and the frame handle's address is hoisted
// because it is passed by reference and re-read by the inlined size update.
// Unit: the source is in the row of UpdateResourceSize 0x00B2AFD0, which retail expands here.
#include "../src/compiled/00/b2/CCompositeSurfaceCache_UpdateResourceSize_00b2afd0.cpp"
