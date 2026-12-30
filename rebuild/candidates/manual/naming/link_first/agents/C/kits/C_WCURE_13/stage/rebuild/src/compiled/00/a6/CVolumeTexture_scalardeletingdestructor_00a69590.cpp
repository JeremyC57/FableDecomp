// CVolumeTexture::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the inline destructor (own vtable
//   store, then Uninitialise()) and the out-of-line ~CBaseClass, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCVolumeTexture@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A69590, 43 bytes (+ int3 padding), thiscall, `ret 4`; reached only through vtable
//   0x0129DC18 slot 0.
// Identity: vtable 0x0129DC18 slot 0, RTTI .?AVCVolumeTexture@@ : CBaseClass (directly). FableWin.pdb names ??1CVolumeTexture@@UAE@XZ, Ego_d.pdb ??_GCVolumeTexture@@UAEPAXI@Z.
// Callees: CVolumeTexture::Uninitialise() 0x00A68060, CBaseClass::~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC.
// TU: VC7.1 emits ??_GCVolumeTexture@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr. 0x00A699D0
//   CManagedTextureData::CreateVolumeTexture expands the constructor and stores vftable 0x0129DC18, so this function is produced by that
//   translation unit, included below with no code of its own (thin row). The destructor is the inline one of engine/CVolumeTexture.h.
#include "../src/compiled/00/a6/CManagedTextureData_CreateVolumeTexture_00a699d0.cpp"
