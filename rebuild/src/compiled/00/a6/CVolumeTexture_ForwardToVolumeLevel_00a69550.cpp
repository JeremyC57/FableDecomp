// CVolumeTexture::Unswizzle(long level, CVolumeLockedBox& box) -- fetch the wrapped D3D volume of mip level `level` as a temporary CVolume, unswizzle the box through it (CVolume::Unswizzle, empty in this build), then release the temporary
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A69550, length 63 bytes.
// Leaf: ?Unswizzle@CVolumeTexture@@QAEXJAAVCVolumeLockedBox@@@Z
// Identity (wfr3 C06 u9; was the descriptive CVolumeTexture::ForwardToVolumeLevel(unsigned long, void*)): FableWin.pdb / Ego_d.pdb
//   ?Unswizzle@CVolumeTexture@@QAEXJAAVCVolumeLockedBox@@@Z (debug only in Ego_r: inline there). Its body is the one the landed
//   CVolumeTexture::GetAsTextureList 0x00A68910 expands, `GetVolumeLevel(level).Unswizzle(box)`, and its helper 0x00A67450 is
//   ?Unswizzle@CVolume@@QAEXAAVCVolumeLockedBox@@@Z (Ego_r.pdb / FableWin.pdb; was the stand-in Helper_00a67450(void*)); the twin
//   0x009FCD40 calls 0x00A67440, CVolume::Swizzle. A pointer and a reference pass the same word: the bytes are unchanged.
// Callees: CVolumeTexture::GetVolumeLevel @ 0x00A67EA0 (CVolume returned through the hidden pointer), CVolume::Unswizzle @ 0x00A67450
//   (a bare `ret 4`), CVolume::Uninitialise @ 0x00A67460, CBaseClass::~CBaseClass @ 0x0099A2E0.
// Shape: `GetVolumeLevel(level).Unswizzle(box)` -- VC pushes the member call's argument before it evaluates the object expression,
//   so `box` is pushed first and stays on the stack across the GetVolumeLevel call to be consumed by Unswizzle; the temporary's
//   inline CVolume destructor (FABLE_RETAIL_CVOLUME_DTOR_BODY) stores the CVolume vtable (0x0129C840), calls Uninitialise(true)
//   and the out-of-line CBaseClass destructor.
// Ported (wfr3 C06 u9) onto engine/CVolume.h and engine/CVolumeTexture.h (the row-local CVolume / CVolumeTexture models are gone).
#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_LIFETIME
#define FABLE_RETAIL_CVOLUME_DTOR_BODY
#define FABLE_RETAIL_CVOLUME_HP7_DECLS
#define FABLE_RETAIL_CVOLUMETEXTURE_GETASTEXTURELIST
#include "engine/CVolume.h"
#include "engine/CVolumeTexture.h"

// Inline, as in retail (Ego_r.pdb does not list it: inline there); the landed CVolumeTexture::GetAsTextureList 0x00A68910 defines the same
// inline body and emits it as a pick-any COMDAT (pk EQ at 0x00A69550). A regular definition here would clash with that copy (LNK2005).
inline void CVolumeTexture::Unswizzle(long level, CVolumeLockedBox& box)
{
    GetVolumeLevel(level).Unswizzle(box);
}

namespace {
// Fidelity: scaffolding, not retail: the inline Unswizzle body is emitted by this object as its pick-any COMDAT through the member's
// address, the form of retail's unreferenced out-of-line copy (the landed 0x0075F980 shape). Internal to this TU.
void (CVolumeTexture::*ReferenceUnswizzle())(long, CVolumeLockedBox&)
{
    return &CVolumeTexture::Unswizzle;
}
}
