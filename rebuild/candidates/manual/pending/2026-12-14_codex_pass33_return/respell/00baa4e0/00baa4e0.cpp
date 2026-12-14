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
