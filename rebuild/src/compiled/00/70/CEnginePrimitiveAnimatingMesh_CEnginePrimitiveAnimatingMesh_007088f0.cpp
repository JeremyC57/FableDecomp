// CEnginePrimitiveAnimatingMesh::CEnginePrimitiveAnimatingMesh(unsigned __int64, unsigned long, const C3DAnimationInterpolator&, const C3DPositionInterpolator&, const C3DOrientationInterpolator&, float, bool, unsigned char, CRGBColour, float, EEngineInterpolationSet, const CEnginePrimitiveThemeChannelDesc&, bool) -- construct an animating-mesh descriptor: primitive type 9, mesh index, size, fade start, alpha, lit flag, position/orientation/animation interpolators (copied), no mesh effect, theme channel, tint and the bullet-time cloth flag
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007088F0, length 304 bytes (`ret 38h`: the unused 64-bit id + 12 arguments).
// Callees: none (every copy constructor is inline). Vtables: 0x0123981C C3DPositionInterpolator, 0x01239824
// C3DOrientationInterpolator, 0x01239840 C3DAnimationInterpolator, 0x01239838 C3DAnimationBlendState.
// Layout: PDB CEnginePrimitiveAnimatingMesh (0x90 bytes, retail identical): MeshIndex +0x0c, Size +0x10, FadeStart +0x14,
// Alpha +0x18, Lit bit 0 of +0x19, WorldPos +0x1c, Orientation +0x38, Anim +0x6c, MeshEffect +0x80, ThemeChannelDesc +0x84,
// TintColour +0x88, BulletTimeAffectsCloth +0x8c. Model = the landed CEnginePrimitive2DAnimatingMesh ctor 0x00550A70 /
// CEnginePrimitive2DStaticMesh ctor 0x00550940 (CEnginePrimitive base, member-wise copy ctors, CMeshTint::Set).
// Shape: the animation interpolator is COPIED (both blend states add-ref their animation; no CBaseClass call: the base copy
// is implicit); the lit flag is a one-bit init-list member (`xor ; and 1 ; xor` merge); one `xor ebx,ebx` zero register
// serves the theme-channel bytes, the null tests and the empty MeshEffect.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007088f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#include "rebuild_abi.h"
// Leaf: ??0CEnginePrimitiveAnimatingMesh@@QAE@_KKABVC3DAnimationInterpolator@@ABVC3DPositionInterpolator@@ABVC3DOrientationInterpolator@@M_NEVCRGBColour@@MW4EEngineInterpolationSet@@ABVCEnginePrimitiveThemeChannelDesc@@4@Z
#define FABLE_RETAIL_ANIMATED_PRIMITIVE_PASS33
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_GENERATED_COPY_PASS23
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CIVCountedPointer.h"
#include "engine/CRGBColour.h"
#include "engine/EEnginePrimitiveType.h"
#include "engine/C3DPositionInterpolator.h"
#include "engine/C3DOrientationInterpolator.h"
#include "engine/C3DAnimationInterpolator.h"
class CEngineMeshEffect;
#include "engine/CEnginePrimitiveAnimatingMesh.h"

CEnginePrimitiveAnimatingMesh::CEnginePrimitiveAnimatingMesh(unsigned __int64 id, unsigned long mesh,
    const C3DAnimationInterpolator& anim, const C3DPositionInterpolator& pos,
    const C3DOrientationInterpolator& orientation, float size, bool lit, unsigned char alpha,
    CRGBColour tint, float fade, EEngineInterpolationSet interpolation,
    const CEnginePrimitiveThemeChannelDesc& theme, bool bullet_time_affects_cloth)
    : CEnginePrimitive(ENGINE_PRIMITIVE_ANIMATING_MESH, id, interpolation), MeshIndex(mesh),
      Size(size), FadeStart(fade), Alpha(alpha), Lit(lit), WorldPos(pos), Orientation(orientation),
      Anim(anim), MeshEffect(), ThemeChannelDesc(theme), TintColour(tint),
      BulletTimeAffectsCloth(bullet_time_affects_cloth)
{
}
