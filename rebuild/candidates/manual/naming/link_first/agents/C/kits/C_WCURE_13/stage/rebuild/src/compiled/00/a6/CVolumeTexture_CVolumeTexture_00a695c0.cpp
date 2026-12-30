// CVolumeTexture::CVolumeTexture() -- construct an empty volume texture (no D3D texture, no data block)
// Leaf: ??0CVolumeTexture@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A695C0, length 26 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 (root of the engine's polymorphic classes, vtable 0x01231710).
// Label correction: the manifest calls this "CTargetPoint::CTargetPoint" (propagated); the vtable it stores,
// 0x0129DC18, is CVolumeTexture's (rtti-vtables.tsv).
// Layout (Ego_r.pdb CVolumeTexture, 16 bytes): vptr +0, PD3DVolumeTexture +4, ByteLength +8, PData +0xc.
// Shape: base call, the texture pointer and the data pointer cleared from one zero register, ByteLength left
// untouched, then the derived vtable store (plain initialisers precede it).
// TU: FableWin.pdb has this constructor in lib_volume_texture.hpp (an inline function). CManagedTextureData::CreateVolumeTexture 0x00A699D0
//   uses it with `new`; the function is the copy in that row's object. The file is included below with no code of its own (thin row).
#include "../src/compiled/00/a6/CManagedTextureData_CreateVolumeTexture_00a699d0.cpp"
