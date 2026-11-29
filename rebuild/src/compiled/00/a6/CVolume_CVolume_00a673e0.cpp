// CVolume::CVolume(const CVolume& other) -- copy constructor: base, vtable, share the volume interface and AddRef it
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A673E0, length 40 bytes (+ int3 padding).
// Leaf: ??0CVolume
// Callees: CBaseClass::CBaseClass() @ 0x0099A2D0, COM AddRef (slot 1, +0x04). Vtable 0x0129C840 = CVolume (rtti-vtables.tsv); the
// catalog label "CVolumeTexture::CVolumeTexture" is propagated (CVolumeTexture's vtable is 0x0129DC18).
// Shape: base call, vtable store, the pointer initialised from the other and null-tested in the body (the store lands
// between `test` and `je`).
// Header port (HP5, 2026-11-29; RHP4-4): the local IUnknownLike / D3DVOLUME_DESC / IDirect3DVolume9 / CVolume models are replaced by
//   engine/CVolume.h (FABLE_RETAIL_CVOLUME, _CTORS: the copy ctor ??0CVolume@@QAE@ABV0@@Z, Ego_r + FableWin). The member is the PDB
//   PD3DVolume (was m_pVolume, same offset +4).
// The ctor's vftable emits CVolume's `??_G` pick-any: with FABLE_RETAIL_CVOLUME_DTOR_BODY (+ _LIFETIME) it expands the destructor
//   (Uninitialise(1)) and is EQ at 0x009FCD10 (pk; HEAD's copy, from the local model's implicit destructor, was NEQ, 30 v 45 B).
#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_CTORS
#define FABLE_RETAIL_CVOLUME_LIFETIME
#define FABLE_RETAIL_CVOLUME_DTOR_BODY
#include "engine/CVolume.h"
CVolume::CVolume(const CVolume& other) : PD3DVolume(other.PD3DVolume)
{
    if (PD3DVolume)
        PD3DVolume->AddRef();
}
