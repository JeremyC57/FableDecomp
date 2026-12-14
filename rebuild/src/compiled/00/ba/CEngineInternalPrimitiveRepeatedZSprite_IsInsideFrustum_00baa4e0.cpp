// CEngineInternalPrimitiveRepeatedZSprite::IsInsideFrustum(const CEngineCamera& camera, bool ignoreFrustum) -- distance-cull the sprite group's bounding sphere against the scaled fade-out distance and the fade-in start, then (unless told to skip it) test the sphere against the camera's near/far planes and four frustum planes
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetLength respelled GetMagnitude (the header / FableWin.pdb method, same computation).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BAA4E0, 444 bytes (+2 int3), `ret 8`; vtable 0x012A524C slot 20. Ego_r.pdb:
//   ?IsInsideFrustum@CEngineInternalPrimitiveRepeatedZSprite@@UAE_NABVCEngineCamera@@_N@Z.
// Callees: CEngineInternalPrimitiveRepeatedZSprite::GetTransitionFade() const 0x00BAA460 (landed; Ego_r.pdb
//   ?GetTransitionFade@CEngineInternalPrimitiveRepeatedZSprite@@QBE?AVCEngineFadeDistance@@XZ, `ret 4`: the 8-byte
//   CEngineFadeDistance {FadeBeginDistance, MaxDrawDistance} returned through a hidden pointer; this reads its begin).
//   Global: the renderer's shared data 0x01436E80 (Ego_r.pdb CEnginePrimitiveRendererSharedData: float
//   ZSpriteDrawDistanceFactor +0x8C; the same binding and name as the landed 0x00BAA460).
// Layout: `this` is engine/CEngineInternalPrimitiveRepeatedZSprite.h (BoundingSphere +0x64, radius +0x70; the base's
//   CEngineFadeDistance FadeDistance +0x14 is flattened, its far word +0x18 read from `_pad_0x18`); the camera is
//   engine/CEngineCamera.h (CameraDesc +0x14 = CEngineCameraDesc: WorldPosition +0x54, NearZPlane +0x6c, FarZPlane +0x70;
//   LookVector +0x1b4; FrustrumPlanes +0x1c0, four 16-byte CPlane {Normal, D}). The virtual is a __fastcall free function.
// Shape: the sphere test is an inline camera helper taking the radius BY VALUE (copied with integer moves into the dead
//   `ignoreFrustum` slot) and the centre difference as a frame C3DVector; the near/far test is ONE `||` condition (two
//   separate ifs put the near-plane failure inline instead of retail's shared `fstp st(0)` exit); the planes are tested in
//   retail's order 2, 3, 0, 1; the fade distance needs a user constructor so it is returned through the hidden pointer.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   The members read here are modelled by the local CEnginePrimitiveRendererSharedData view of that object (name debt: the shared
//   engine/CEnginePrimitiveRenderer.h retail branch).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00baa4e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsInsideFrustum@CEngineInternalPrimitiveRepeatedZSprite@@UAE_NABVCEngineCamera@@_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_REPEATED_SPRITE_FRUSTUM_PASS33
#define FABLE_RETAIL_CENGINECAMERADESC_STRUCT
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_CLIPSPHERE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_SOURCE_DEST_SUMS
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_ZSPRITE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE_TYPED_PASS26
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEFADEDISTANCE_INLINE_CTOR
#include "fable_compiler.h"
#include <math.h>
#pragma intrinsic(sqrt)
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEngineInternalPrimitiveRepeatedZSprite.h"
#include "engine/CEngineCamera.h"

namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }

bool CEngineInternalPrimitiveRepeatedZSprite::IsInsideFrustum(const CEngineCamera& camera, bool ignoreFrustum)
{
    float distance = (BoundingSphere.Center - camera.PeekCameraPos()).GetMagnitude();
    if (distance - BoundingSphere.Radius >
        NEngineInternal::GPPrimitiveRenderer->GetZSpriteDrawDistanceFactor() * FadeDistance.MaxDrawDistance)
        return false;
    if (distance + BoundingSphere.Radius < GetTransitionFade().FadeBeginDistance)
        return false;
    if (ignoreFrustum)
        return true;
    return camera.ClipSphere(BoundingSphere.Center, BoundingSphere.Radius);
}
