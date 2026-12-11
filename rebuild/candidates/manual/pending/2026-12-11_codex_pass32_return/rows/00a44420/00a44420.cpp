// FableWin 0320CC20 and Ego_r 00B99B80, with Ego_d lib_vector_tools.obj locals.
// Leaf: ?GFIsPointInTriangle@@YI_NABVC3DVector@@0000@Z
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_LIB_VECTOR_TOOLS_DOT_PASS32
#define FABLE_RETAIL_UPDATEAI_VECTOR_SUB_PASS29
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22

#include "engine/C3DVector.h"

#include "engine/C2DVector.h"

bool __fastcall GFIsPointInTriangle(const C3DVector& a, const C3DVector& b, const C3DVector& c,
                                    const C3DVector& normal, const C3DVector& point)
{
    C3DVector edge1 = b - a;
    C3DVector edge2 = c - a;
    C3DVector edge3 = c - b;
    if (GFDotProduct(edge1 ^ (point - a), normal) <= DELTA_NOTIONAL_ZERO
        && GFDotProduct(edge3 ^ (point - b), normal) <= DELTA_NOTIONAL_ZERO
        && GFDotProduct((point - c) ^ edge2, normal) <= DELTA_NOTIONAL_ZERO)
        return true;
    return false;
}
