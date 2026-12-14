// Flags: /O2 /Oy /W3
// C3DBoundingBox::InitialiseFromOBB -- Build axis-aligned bounds around a transformed box.
// Leaf: ?InitialiseFromOBB@C3DBoundingBox@@QAEXABV1@ABVCMatrix3x4@@@Z
// Retail: 0x00ADE080, 2735 bytes, thiscall.
// Retail-asm: 0x00ADE334 mov eax,[esp+24h] loads the four diagonals for the SSE corner bounds.
// Inline-budget: the in-place matrix wrapper expands into the center transform at 0x00ADE211.
#define FABLE_RETAIL_CMATRIX4X4
#define FABLE_RETAIL_CMATRIX4X4_FROMMATRIX3X4
#define FABLE_RETAIL_CMATRIX4X4_OBB_INPLACE_PASS32
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_C4DVECTOR_ASSIGN3D
#define FABLE_RETAIL_C3DBOUNDINGBOX_SETMINMAX
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGBOX_OBB
#define FABLE_RETAIL_CMATRIX4X4_ALIGNEDTRANSFORMTRANSPOSEDASSUMEW
#define FABLE_RETAIL_CMATRIX4X4_INITIALISETRANSPOSED
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_LTR
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#include "engine/C3DBoundingBox.h"
#include "engine/CMatrix3x4.h"
#include "engine/CMatrix4x4.h"
#include <xmmintrin.h>
#ifdef _MSC_VER
#define FABLE_OBB_ALIGN16 __declspec(align(16))
#else
#define FABLE_OBB_ALIGN16 __attribute__((aligned(16)))
#endif
extern bool GEnableSIMD;   // 0x013D2880

void C3DBoundingBox::InitialiseFromOBB(const C3DBoundingBox& src, const CMatrix3x4& transform)
{
    if (GEnableSIMD) {
        FABLE_OBB_ALIGN16 C4DVector center(src.GetCenter(),0.0f);
        FABLE_OBB_ALIGN16 C4DVector diag[4];
        FABLE_OBB_ALIGN16 C4DVector min_coord;
        FABLE_OBB_ALIGN16 C4DVector max_coord;
        FABLE_OBB_ALIGN16 CMatrix4x4 sse_transform;
        diag[0] = src.GetDiagonal();
        diag[1].Initialise(diag[0].X,-diag[0].Y,diag[0].Z,0.0f);
        diag[2].Initialise(-diag[0].X,diag[0].Y,diag[0].Z,0.0f);
        diag[3].Initialise(-diag[0].X,-diag[0].Y,diag[0].Z,0.0f);
        sse_transform.InitialiseTransposed(transform);
        sse_transform.TransformTransposedAssumeW(center, 1.0f);
        sse_transform.AlignedTransformTransposedAssumeW(diag, 4, 0.0f);
        C4DVector* diag_ptr = diag;
        {
            const float* d = (const float*)diag_ptr;
            __m128 c = _mm_load_ps((const float*)&center);
            __m128 a = _mm_load_ps(d);
            __m128 p = _mm_add_ps(c, a), m = _mm_sub_ps(c, a);
            __m128 lo = _mm_min_ps(p, m), hi = _mm_max_ps(p, m);
            a = _mm_load_ps(d + 4); p = _mm_add_ps(c, a); m = _mm_sub_ps(c, a);
            lo = _mm_min_ps(lo, p); hi = _mm_max_ps(hi, p); lo = _mm_min_ps(lo, m); hi = _mm_max_ps(hi, m);
            a = _mm_load_ps(d + 8); p = _mm_add_ps(c, a); m = _mm_sub_ps(c, a);
            lo = _mm_min_ps(lo, p); hi = _mm_max_ps(hi, p); lo = _mm_min_ps(lo, m); hi = _mm_max_ps(hi, m);
            a = _mm_load_ps(d + 12); p = _mm_add_ps(c, a); m = _mm_sub_ps(c, a);
            lo = _mm_min_ps(lo, p); hi = _mm_max_ps(hi, p); lo = _mm_min_ps(lo, m); hi = _mm_max_ps(hi, m);
            _mm_store_ps((float*)&min_coord, lo); _mm_store_ps((float*)&max_coord, hi);
        }
        MinCoord = min_coord.ToC3DVector();
        MaxCoord = max_coord.ToC3DVector();
        return;
    }
    C3DVector diag1 = src.GetDiagonal();
    C3DVector diag2(diag1.X, -diag1.Y, diag1.Z);
    C3DVector diag3(-diag1.X, diag1.Y, diag1.Z);
    C3DVector diag4(-diag1.X, -diag1.Y, diag1.Z);
    transform.TransformVector(diag1);
    transform.TransformVector(diag2);
    transform.TransformVector(diag3);
    transform.TransformVector(diag4);
    C3DVector center = src.GetCenter();
    transform.TransformPoint(center);

    MaxCoord = center + diag1;
    MinCoord = MaxCoord;
    MinCoord.LimitUpper(center - diag1);
    MaxCoord.LimitLower(center - diag1);
    MinCoord.LimitUpper(center + diag2);
    MaxCoord.LimitLower(center + diag2);
    MinCoord.LimitUpper(center - diag2);
    MaxCoord.LimitLower(center - diag2);
    MinCoord.LimitUpper(center + diag3);
    MaxCoord.LimitLower(center + diag3);
    MinCoord.LimitUpper(center - diag3);
    MaxCoord.LimitLower(center - diag3);
    MinCoord.LimitUpper(center + diag4);
    MaxCoord.LimitLower(center + diag4);
    MinCoord.LimitUpper(center - diag4);
    MaxCoord.LimitLower(center - diag4);
}
