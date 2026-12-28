// Behaviour test for 0x00AC70F0, CQuadric::GetInverseMatrixPart, linked with the row's object: the inverse of the symmetric 3 x 3 part, for eight matrices whose determinant is a
// power of two, so that every element is exact. The fourth row of the result is not asked for: the function does not set it.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Quadric { double v[11]; };                                       // AA AB AC AD BB BC BD CC CD DD Weight
static int Fail(const char* what, int n) { printf("FAIL %s %d\n", what, n); return 1; }
extern "C" float* __fastcall Inverse(const Quadric* self, int, float* result);
#pragma comment(linker, "/alternatename:@Inverse@12=?GetInverseMatrixPart@CQuadric@QuadricOptimiserInternals@@QBE?AVCMatrix3x4@@XZ")
extern "C" { unsigned long g_table[128]; }
#pragma comment(linker, "/alternatename:?GFastOneOverSqrtTable@@3PAKA=_g_table")
extern "C" { extern const float g_delta = 0.5f; }                         // the test's own limit, so that both sides of it are easy to reach
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_delta")
// Nothing else of the object runs here.
extern "C" void __cdecl NotReached() { printf("FAIL a function outside the test was called\n"); fflush(stdout); exit(16); }
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?_Rebalance_for_erase@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@AAPAU32@11@Z=_NotReached")
#pragma comment(linker, "/alternatename:??0?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@QAE@ABV01@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?PerformContraction@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCVertexPairContraction@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?DetectFoldOver@COptimisedPrimitive@QuadricOptimiserInternals@@AAE_NABVCVertexPairContraction@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?IsIllegal@CVertexPairContraction@QuadricOptimiserInternals@@QAE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:??1CUniqueVertex@QuadricOptimiserInternals@@QAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?ContainsAllVertices@CVertexPairContraction@QuadricOptimiserInternals@@QAE_NABVCIndexList@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetRemainingVertices@COptimisedPrimitive@QuadricOptimiserInternals@@ABE?AVCIndexList@2@ABV32@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?ComputeSelfContraction@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCVertexPairContraction@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Kill@COptimisedVertex@QuadricOptimiserInternals@@QAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?ComputeVertexCost@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCOptimisedVertex@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?InterpolateGroups@COptimisedVertex@QuadricOptimiserInternals@@QAEXABV12@M@Z=_NotReached")
#pragma comment(linker, "/alternatename:??XCQuadric@QuadricOptimiserInternals@@QAEXN@Z=_NotReached")
#pragma comment(linker, "/alternatename:?UpdatePairContractions@COptimisedVertex@QuadricOptimiserInternals@@QAEXKAAVCOptimisedPrimitive@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?RemapIndex@CVertexPairContraction@QuadricOptimiserInternals@@QAEXKK@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetUnion@CIndexList@QuadricOptimiserInternals@@QBE?AV12@ABV12@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?IsDegenerate@COptimisedFace@QuadricOptimiserInternals@@QBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?HasPairContraction@COptimisedVertex@QuadricOptimiserInternals@@QBE_NK@Z=_NotReached")
static const struct { double q[6]; float want[9]; } g_cases[] = {        // AA AB AC BB BC CC, then the inverse by rows
    { { 1, 0, 0, 2, 0, 4 }, { 1.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0.25f } },
    { { -2, 0, 0, 4, 0, 8 }, { -0.5f, 0.0f, 0.0f, 0.0f, 0.25f, 0.0f, 0.0f, 0.0f, 0.125f } },
    { { -1, 3, 1, -3, -5, 0 }, { 12.5f, 2.5f, 6.0f, 2.5f, 0.5f, 1.0f, 6.0f, 1.0f, 3.0f } },
    { { -5, -3, -5, 1, 2, 4 }, { 0.0f, -2.0f, 1.0f, -2.0f, 45.0f, -25.0f, 1.0f, -25.0f, 14.0f } },
    { { -4, 0, 1, -4, 3, -2 }, { -0.125f, 0.375f, 0.5f, 0.375f, 0.875f, 1.5f, 0.5f, 1.5f, 2.0f } },
    { { -3, 4, -2, -5, 1, 3 }, { -4.0f, -3.5f, -1.5f, -3.5f, -3.25f, -1.25f, -1.5f, -1.25f, -0.25f } },
    { { 1, 1, 2, -4, 5, 2 }, { -33.0f, 8.0f, 13.0f, 8.0f, -2.0f, -3.0f, 13.0f, -3.0f, -5.0f } },
    { { 0, -2, 1, 0, 4, -2 }, { 2.0f, 0.0f, 1.0f, 0.0f, 0.125f, 0.25f, 1.0f, 0.25f, 0.5f } },
};

int main()
{
    int n, i; static const int at[6] = { 0, 1, 2, 4, 5, 7 };
    for (n = 0; n < (int)(sizeof g_cases / sizeof g_cases[0]); ++n) {
        Quadric q, before; float result[14];
        for (i = 0; i < 11; ++i) q.v[i] = 1000.0 + i;                  // the vector part, the constant and the weight play no part
        for (i = 0; i < 6; ++i) q.v[at[i]] = g_cases[n].q[i];
        for (i = 0; i < 14; ++i) result[i] = 77.0f;
        before = q;
        if (Inverse(&q, 0, result) != result) return Fail("result's address, matrix", n);
        for (i = 0; i < 9; ++i) if (result[i] != g_cases[n].want[i]) return Fail("element, matrix * 10 + element", n * 10 + i);
        if (result[12] != 77.0f || result[13] != 77.0f || memcmp(&q, &before, sizeof q) != 0) return Fail("another write, matrix", n);
    }
    printf("00ac70f0_TEST PASS\n");
    return 0;
}
