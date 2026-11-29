// CVolume::CVolume(IDirect3DVolume9* volume) -- construct an empty volume wrapper and initialise it from a volume-texture mip level
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A67DA0, length 39 bytes (48 with int3 padding).
// Leaf: ??0CVolume
// Callees: CBaseClass::CBaseClass() @ 0x0099A2D0, CVolume::InitialiseFromVolumeTextureMipmap(IDirect3DVolume9*) @ 0x00A67770
// (thiscall, `ret 4`: releases a held volume through slot 2, stores and AddRefs the new one, then caches its
// description). Vtable 0x0129C840 = CVolume (rtti-vtables.tsv).
// Label correction: the manifest's "CIntelligentPointer<const CThing>::CIntelligentPointer" is propagated, and so
// is the callee label "CSurface::InitialiseFromPreallocatedSurface". FableWin.pdb has
// ??0CVolume@@QAE@PAUIDirect3DVolume9@@@Z and ?InitialiseFromVolumeTextureMipmap@CVolume@@QAEXPAUIDirect3DVolume9@@@Z;
// the model is the landed CVolume copy constructor's (0x00A673E0: CBase base, the D3D volume at +4).
// Shape: base call; the argument push, the vtable store and the m_pVolume(0) initialiser scheduled before the
// body's Initialise call.
// Header port (HP5, 2026-11-29; RHP4-4): the local IUnknownLike / IDirect3DVolume9 / CVolume models are replaced by engine/CVolume.h
//   (FABLE_RETAIL_CVOLUME, _CTORS). The member is the PDB PD3DVolume (was m_pVolume, +4).
// The ctor's vftable emits CVolume's `??_G` pick-any: with FABLE_RETAIL_CVOLUME_DTOR_BODY (+ _LIFETIME) it expands the destructor
//   (Uninitialise(1)) and is EQ at 0x009FCD10 (pk; HEAD's copy, from the local model's implicit destructor, was NEQ, 30 v 45 B).
#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_LIFETIME
#define FABLE_RETAIL_CVOLUME_CTORS
#define FABLE_RETAIL_CVOLUME_DTOR_BODY
#include "engine/CVolume.h"
CVolume::CVolume(IDirect3DVolume9* volume) : PD3DVolume(0)
{
    InitialiseFromVolumeTextureMipmap(volume);
}
