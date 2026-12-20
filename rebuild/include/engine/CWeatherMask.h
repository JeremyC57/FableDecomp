#ifndef FABLE_ENGINE_CWEATHERMASK_H
#define FABLE_ENGINE_CWEATHERMASK_H
// NEW (chunk 2008, row 0x00B54890 CEngineWeatherRenderer::RenderRain via SetCommonParticleShaderConstants 0x00B52160). Ego_r.pdb CWeatherMask
// (class, 0x5C bytes, no containers: retail = Ego_r): BSphere +0x00 (C3DBoundingSphere), BBox +0x10 (C3DBoundingBox), InvTransform +0x28
// (CMatrix3x4), Scale +0x58. SetCommonParticleShaderConstants uploads InvTransform transposed and the box corners (0x00B521A8..0x00B52236);
// ClipBoxToWeatherMaskSphere 0x00B52090 reads BSphere. Needs FABLE_RETAIL_C3DBOUNDINGBOX for the corner accessors.
#include "engine/C3DBoundingSphere.h"
#include "engine/C3DBoundingBox.h"
#include "engine/CMatrix3x4.h"
class CWeatherMask {
public:
    C3DBoundingSphere BSphere;                                           // +0x00
    C3DBoundingBox    BBox;                                              // +0x10
    CMatrix3x4        InvTransform;                                      // +0x28
    float             Scale;                                             // +0x58
#ifdef FABLE_RETAIL_CWEATHERMASK_CTOR
    // Opt-in (row 0x00BB6B50 CEnginePrimitiveManagerWeatherMask::RenderSubPrimitive, kit LF2_WEATHERMASK_1): Ego_r.pdb
    // ??0CWeatherMask@@QAE@ABVC3DBoundingSphere@@ABVC3DBoundingBox@@ABVCMatrix3x4@@M@Z, the member-initialising constructor (no out-of-line
    // copy in Fable.exe: the caller builds the mask in place). No layout change.
    CWeatherMask(const C3DBoundingSphere& bSphere, const C3DBoundingBox& bBox, const CMatrix3x4& invTransform, float scale)
        : BSphere(bSphere), BBox(bBox), InvTransform(invTransform), Scale(scale) { }
#endif
};
FABLE_STATIC_ASSERT_AT(17, sizeof(CWeatherMask) == 0x5c);   // pinned at its old line (LF2_WEATHERMASK_1)
#endif
