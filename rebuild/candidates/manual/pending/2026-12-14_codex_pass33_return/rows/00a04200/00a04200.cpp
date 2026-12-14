// Flags: /O2 /Oy /W3
// Leaf: ?TransformControllerInputFromRadiallyToRectangularlyLimited@?A0x9ab0773c@@YI?AVC2DVector@@ABV2@@Z
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR_MAGNITUDE_GFFASTSQRT_PASS26
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_GFANGLES_SIGNED_ROUNDING
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/GFAngles.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"
#include "engine/GFSqr.h"

namespace {
C2DVector FABLE_FASTCALL TransformControllerInputFromRadiallyToRectangularlyLimited(const C2DVector& input)
{
    float length=input.GetMagnitude();
    if(length<DELTA_NOTIONAL_ZERO)
        return input;
    float dot=input.Dot(C2DVector(0.0f,1.0f))/length;
    if(dot < -1.0f) dot=-1.0f;
    else if(dot > 1.0f) dot=1.0f;
    float angle=GFArcCos(dot);
    float offset=input.X<0.0f ? 0.5f : 0.0f;
    float scale=length*(1.0f+(GFRoot(2.0f)-1.0f)*(GFSqr(static_cast<float>(GFSin(angle*2.0f)))));
    C2DVector result(static_cast<float>(scale*GFSin(angle+offset)),static_cast<float>(scale*GFCos(angle)));
    if(result.X < -1.0f) result.X=-1.0f;
    else if(result.X > 1.0f) result.X=1.0f;
    if(result.Y < -1.0f) result.Y=-1.0f;
    else if(result.Y > 1.0f) result.Y=1.0f;
    return result;
}
}
