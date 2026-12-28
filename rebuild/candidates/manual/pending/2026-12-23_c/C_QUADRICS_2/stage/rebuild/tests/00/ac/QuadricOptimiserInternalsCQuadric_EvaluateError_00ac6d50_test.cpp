// Behaviour test for 0x00AC6D50, CQuadric::EvaluateError, linked with the row's object: the value of the quadratic form for (x, y, z, 1), one coefficient at a time and all together.
// The wanted value is the sum over the symmetric 4 x 4 matrix; all numbers are small powers of two or whole, so it is exact. Weight plays no part.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Quadric { double v[11]; };                                       // AA AB AC AD BB BC BD CC CD DD Weight
static int Fail(const char* what, int n) { printf("FAIL %s %d\n", what, n); return 1; }
extern "C" double __fastcall Error(const Quadric* self, int, const float* v);
#pragma comment(linker, "/alternatename:@Error@12=?EvaluateError@CQuadric@QuadricOptimiserInternals@@QBENABVC3DVector@@@Z")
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
static double Wanted(const Quadric& q, const float* v)
{
    static const int at[4][4] = { { 0, 1, 2, 3 }, { 1, 4, 5, 6 }, { 2, 5, 7, 8 }, { 3, 6, 8, 9 } };
    double p[4] = { v[0], v[1], v[2], 1 }, sum = 0; int i, j;
    for (i = 0; i < 4; ++i) for (j = 0; j < 4; ++j) sum += q.v[at[i][j]] * p[i] * p[j];
    return sum;
}

int main()
{
    int k, i, n;
    for (k = 0; k <= 11; ++k) for (n = 0; n < 125; ++n) {
        Quadric q, before; float v[3] = { (n % 5 - 2) * 1.5f, (n / 5 % 5 - 1) * 0.5f, (n / 25 - 3) * 2.0f }, w[3];
        for (i = 0; i < 11; ++i) q.v[i] = k == 11 ? (i % 3 + 1) * (i % 2 ? 0.25 : -8.0) : i == k ? 3.0 : 0.0;
        if (k != 10) q.v[10] = 1000000.0;
        before = q; memcpy(w, v, sizeof v);
        if (Error(&q, 0, v) != Wanted(q, v)) return Fail("value, coefficient", k);
        if (memcmp(&q, &before, sizeof q) != 0 || memcmp(v, w, sizeof v) != 0) return Fail("write to an argument", k);
    }
    printf("00ac6d50_TEST PASS\n");
    return 0;
}
