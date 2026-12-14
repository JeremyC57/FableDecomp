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
