// Behaviour test for 0x00AC7750, COptimisedPrimitive::ComputeOptimalVertexPlacement, linked with the row's object: the place with the smallest error, if the determinant is above
// DELTA_NOTIONAL_ZERO, the error is smaller than in the middle of the two positions and the place is nearer to the middle than twice their distance; else the middle.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Quadric { double v[11]; };                                       // AA AB AC AD BB BC BD CC CD DD Weight
static int Fail(const char* what, int n) { printf("FAIL %s %d\n", what, n); return 1; }
extern "C" float* __fastcall Place(void* self, int, float* result, const Quadric* quadric, const float* position1, const float* position2);
#pragma comment(linker, "/alternatename:@Place@24=?ComputeOptimalVertexPlacement@COptimisedPrimitive@QuadricOptimiserInternals@@AAE?AVC3DVector@@ABVCQuadric@2@ABV3@1@Z")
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
static const struct { double q[6], l[3]; float a[3], b[3], want[3]; } g_cases[] = {    // AA AB AC BB BC CC, AD BD CD, the two positions, the result
    { { 2.0, 1.0, 0.0, 2.0, 1.0, 2.0 }, { -7.0, -7.0, -5.0 }, { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f }, { 3.0f, 1.0f, 2.0f } },   // the best place
    { { -5.0, -3.0, -5.0, 1.0, 2.0, 4.0 }, { 6.0, 3.0, 5.0 }, { 2.0f, 0.0f, 2.0f }, { 4.0f, 4.0f, 0.0f }, { 3.0f, 2.0f, 1.0f } },   // the determinant is not above the limit
    { { -3.0, 4.0, -2.0, -5.0, 1.0, 3.0 }, { 1.0, -3.0, 5.0 }, { 2.0f, 2.0f, 2.0f }, { 4.0f, 4.0f, 0.0f }, { 3.0f, 3.0f, 1.0f } },   // the best place is not better
    { { 1.0, 0.0, 0.0, 1.0, 0.0, 0.5 }, { -3.0, -1.0, -1.0 }, { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f }, { 2.0f, 0.0f, 0.0f } },   // the determinant is not above the limit
    { { 1.0, 0.0, 0.0, 1.0, 0.0, 1.0 }, { -3.0, -1.0, -1.0 }, { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f }, { 3.0f, 1.0f, 1.0f } },   // the best place
    { { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0 }, { -3.0, -1.0, -1.0 }, { 0.0f, 2.0f, 0.0f }, { 4.0f, 0.0f, 6.0f }, { 2.0f, 1.0f, 3.0f } },   // the determinant is not above the limit
    { { 1.0, 0.0, 0.0, 1.0, 0.0, 1.0 }, { -5.0, 0.0, 0.0 }, { 0.0f, 0.0f, 0.0f }, { 2.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } },   // the best place is too far away
    { { 1.0, 0.0, 0.0, 1.0, 0.0, 1.0 }, { -4.875, 0.0, 0.0 }, { 0.0f, 0.0f, 0.0f }, { 2.0f, 0.0f, 0.0f }, { 4.875f, 0.0f, 0.0f } },   // the best place
    { { 1.0, 0.0, 0.0, 1.0, 0.0, 1.0 }, { -2.0, -7.75, 0.0 }, { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f }, { 2.0f, 7.75f, 0.0f } },   // the best place
    { { 1.0, 0.0, 0.0, 1.0, 0.0, 1.0 }, { -2.0, 0.0, -8.25 }, { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f }, { 2.0f, 0.0f, 0.0f } },   // the best place is too far away
    { { -1.0, 0.0, 0.0, -1.0, 0.0, 1.0 }, { 3.0, 0.0, -2.0 }, { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f }, { 3.0f, 0.0f, 2.0f } },   // the best place
    { { -1.0, 0.0, 0.0, -1.0, 0.0, 4.0 }, { 2.25, 0.0, -8.0 }, { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f }, { 2.25f, 0.0f, 2.0f } },   // the best place
    { { -1.0, 0.0, 0.0, 1.0, 0.0, 1.0 }, { -3.0, -1.0, -1.0 }, { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f }, { 2.0f, 0.0f, 0.0f } },   // the determinant is not above the limit
    { { 1.0, 0.0, 0.0, 1.0, 0.0, 1.0 }, { -4.0, -4.0, -4.0 }, { 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f } },   // the best place is too far away
    { { 2.0, 2.0, -3.0, 2.0, -4.0, 1.0 }, { -5.0, -6.0, 8.0 }, { -2.0f, -1.0f, -1.0f }, { -1.0f, 1.0f, 1.0f }, { -1.5f, 0.0f, 0.0f } },   // the determinant is not above the limit
    { { -0.5, 2.0, -0.5, 0.0, 0.0, -1.0 }, { 7.0, -6.0, 0.5 }, { 2.0f, -2.0f, -2.0f }, { 2.0f, 0.0f, 0.0f }, { 2.0f, -1.0f, -1.0f } },   // the best place is not better
    { { 1.0, -0.5, -0.5, -1.0, -1.5, 1.5 }, { -5.5, -1.0, -2.5 }, { 0.0f, -1.0f, -1.0f }, { -2.0f, 0.0f, -2.0f }, { -1.0f, -0.5f, -1.5f } },   // the determinant is not above the limit
    { { 0.5, -0.5, 0.0, 0.5, 1.5, 1.5 }, { 1.5, 9.0, 4.5 }, { 0.0f, 1.0f, 2.0f }, { -2.0f, 1.0f, 1.0f }, { -1.0f, 1.0f, 1.5f } },   // the determinant is not above the limit
    { { 2.0, 2.0, -0.5, 0.0, 1.0, 0.5 }, { -18.0, -10.0, -7.5 }, { 0.0f, -1.0f, 1.0f }, { -2.0f, -1.0f, 1.0f }, { -1.0f, -1.0f, 1.0f } },   // the determinant is not above the limit
    { { 1.5, -1.5, 0.5, -0.5, 0.5, 0.0 }, { -18.5, 0.5, 1.5 }, { -2.0f, 1.0f, 2.0f }, { -4.0f, -1.0f, 3.0f }, { -3.0f, 0.0f, 2.5f } },   // the determinant is not above the limit
    { { -2.0, 2.0, 2.0, 1.0, -1.0, -1.5 }, { -2.0, 18.0, 6.5 }, { -2.0f, -3.0f, 2.0f }, { -1.0f, -4.0f, 0.0f }, { -1.5f, -3.5f, 1.0f } },   // the determinant is not above the limit
    { { -0.5, -1.0, -2.0, 1.0, -2.0, -2.0 }, { -11.0, -27.0, -10.0 }, { 2.0f, 2.0f, -3.0f }, { 0.0f, 1.0f, -5.0f }, { 1.0f, 1.5f, -4.0f } },   // the determinant is not above the limit
    { { 0.0, 0.0, -2.0, 3.0, -4.0, 1.0 }, { 6.0, 27.0, -31.0 }, { -1.0f, 1.0f, 2.0f }, { 0.0f, 2.0f, 1.0f }, { -0.5f, 1.5f, 1.5f } },   // the determinant is not above the limit
    { { -1.0, 0.0, 1.0, -0.5, 1.0, 1.0 }, { -8.0, 1.0, 6.0 }, { 2.0f, 0.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 1.5f, 0.5f, 1.0f } },   // the best place is not better
    { { -1.0, 0.0, 2.0, 1.5, 0.5, 2.0 }, { 13.0, 2.0, 15.5 }, { -3.0f, 1.0f, 1.0f }, { -2.0f, 2.0f, 0.0f }, { -2.5f, 1.5f, 0.5f } },   // the determinant is not above the limit
    { { 0.5, 0.5, 1.0, 2.0, -1.0, -0.5 }, { 3.0, 13.0, 3.0 }, { -3.0f, 0.0f, -1.0f }, { -5.0f, 0.0f, 0.0f }, { -4.0f, 0.0f, -0.5f } },   // the determinant is not above the limit
    { { 0.5, -0.5, -1.0, 1.0, -1.5, -2.0 }, { 0.0, -14.5, -10.0 }, { -3.0f, -3.0f, 1.0f }, { -3.0f, -2.0f, 2.0f }, { -3.0f, -2.5f, 1.5f } },   // the determinant is not above the limit
    { { 2.0, -2.0, -2.0, 0.0, 2.0, 1.5 }, { 0.0, 12.0, -2.5 }, { -3.0f, -3.0f, -2.0f }, { -3.0f, -5.0f, -3.0f }, { -3.0f, -4.0f, -2.5f } },   // the best place is not better
    { { 1.0, 1.0, -1.0, 3.0, -3.0, 1.0 }, { -6.0, -26.0, 18.0 }, { -2.0f, -1.0f, -2.0f }, { -4.0f, -2.0f, -1.0f }, { -3.0f, -1.5f, -1.5f } },   // the determinant is not above the limit
    { { 0.0, -1.0, 0.0, -4.0, -4.0, -2.0 }, { 4.0, 48.0, 28.0 }, { 1.0f, -3.0f, 1.0f }, { 1.0f, -2.0f, -1.0f }, { 1.0f, -2.5f, 0.0f } },   // the best place is not better
    { { 3.0, 0.0, 1.0, -1.0, 2.0, -4.0 }, { 14.0, -2.0, 8.0 }, { -1.0f, 2.0f, -3.0f }, { -1.0f, 1.0f, -4.0f }, { -1.0f, 1.5f, -3.5f } },   // the best place is not better
    { { -1.0, -4.0, 4.0, 3.0, -2.0, 1.0 }, { 27.0, -20.0, 13.0 }, { 2.0f, -1.0f, -2.0f }, { 1.0f, 1.0f, 0.0f }, { -1.0f, 2.0f, -5.0f } },   // the best place
    { { -3.0, 1.0, -2.0, -1.0, 2.0, -3.0 }, { 20.0, -4.0, 11.0 }, { -3.0f, 1.0f, -2.0f }, { -5.0f, -1.0f, 0.0f }, { -4.0f, 0.0f, -1.0f } },   // the best place is not better
    { { 0.0, 1.0, 4.0, -1.0, -2.0, -1.0 }, { 14.0, -9.0, -10.0 }, { 0.0f, -3.0f, -1.0f }, { 1.0f, -4.0f, -1.0f }, { 0.5f, -3.5f, -1.0f } },   // the best place is too far away
    { { 4.0, -2.0, -3.0, -4.0, 1.0, 2.0 }, { -36.0, 2.0, 25.0 }, { 2.0f, -1.0f, -1.0f }, { 0.0f, 1.0f, -3.0f }, { 6.0f, -3.0f, -2.0f } },   // the best place
    { { 4.0, -4.0, 0.0, -1.0, -2.0, -1.0 }, { 40.0, -11.0, 11.0 }, { -3.0f, 3.0f, -2.0f }, { -2.0f, 1.0f, 0.0f }, { -3.0f, 7.0f, -3.0f } },   // the best place
    { { 3.0, -2.0, 0.0, 2.0, 0.0, 1.0 }, { 16.0, -16.0, -3.0 }, { -1.0f, 2.0f, 3.0f }, { -3.0f, 4.0f, 5.0f }, { 0.0f, 8.0f, 3.0f } },   // the best place
    { { 2.0, 1.5, 1.0, 0.0, 0.5, 0.0 }, { -19.0, -8.0, -5.0 }, { 1.0f, 1.0f, -1.0f }, { 3.0f, 2.0f, 1.0f }, { 2.0f, 1.5f, 0.0f } },   // the best place is too far away
    { { 2.0, 2.0, -2.0, -4.0, 0.0, 1.0 }, { -4.0, 12.0, 0.0 }, { -3.0f, 2.0f, 3.0f }, { -2.0f, 4.0f, 2.0f }, { 2.0f, 4.0f, 4.0f } },   // the best place
    { { 1.0, 1.0, 0.0, 4.0, -1.0, 3.0 }, { 4.0, 6.0, -6.0 }, { 1.0f, -2.0f, -2.0f }, { -1.0f, -4.0f, -2.0f }, { 0.0f, -3.0f, -2.0f } },   // the best place is too far away
    { { 1.5, -0.5, -2.0, -0.5, 2.0, -1.0 }, { -2.0, 0.0, 2.0 }, { -2.0f, -3.0f, 1.0f }, { -3.0f, -4.0f, 2.0f }, { -2.5f, -3.5f, 1.5f } },   // the best place is too far away
    { { 2.0, 0.0, -1.0, 1.5, 0.5, 2.0 }, { 18.0, -13.0, -24.0 }, { -2.0f, 1.0f, 2.0f }, { -2.0f, 3.0f, 4.0f }, { -2.0f, 2.0f, 3.0f } },   // the best place is too far away
    { { -2.0, 3.0, -1.0, -2.0, 3.0, 0.0 }, { 9.0, -4.0, 9.0 }, { 1.0f, -1.0f, 1.0f }, { 3.0f, -1.0f, 0.0f }, { 3.0f, -2.0f, -3.0f } },   // the best place
    { { -2.0, -0.5, -2.0, 0.0, -2.0, 0.0 }, { 5.5, 10.5, -8.0 }, { -3.0f, 3.0f, 2.0f }, { -2.0f, 1.0f, 1.0f }, { -2.5f, 2.0f, 1.5f } },   // the best place is too far away
    { { 0.0, 1.0, -1.0, 3.0, -3.0, -1.0 }, { -4.0, -5.0, -7.0 }, { -1.0f, 3.0f, -2.0f }, { -1.0f, 5.0f, -4.0f }, { -1.0f, 4.0f, -3.0f } },   // the best place is too far away
    { { 3.0, -1.0, -2.0, -2.0, -1.0, 0.0 }, { -17.0, 4.0, 9.0 }, { 2.0f, 3.0f, 0.0f }, { 3.0f, 1.0f, -2.0f }, { 2.5f, 2.0f, -1.0f } },   // the best place is too far away
    { { -1.0, -2.0, -2.0, 2.0, 1.0, -0.5 }, { -6.0, -5.0, -5.5 }, { -3.0f, 1.0f, 3.0f }, { -5.0f, 2.0f, 4.0f }, { -4.0f, -2.0f, 1.0f } },   // the best place
    { { 1.0, 3.0, -2.0, -1.0, 0.0, 0.0 }, { -21.0, 9.0, -2.0 }, { -3.0f, 2.0f, 0.0f }, { -2.0f, 2.0f, -2.0f }, { -1.0f, 6.0f, -2.0f } },   // the best place
    { { 4.0, 4.0, 3.0, 0.0, 1.0, 1.0 }, { -12.0, 16.0, 7.0 }, { 0.0f, 3.0f, 2.0f }, { -1.0f, 5.0f, 4.0f }, { -0.5f, 4.0f, 3.0f } },   // the best place is too far away
    { { 3.0, -1.0, -1.0, 0.0, 0.0, -4.0 }, { -3.0, 0.0, 0.0 }, { -1.0f, 0.0f, 1.0f }, { -1.0f, -1.0f, 2.0f }, { -1.0f, -0.5f, 1.5f } },   // the best place is too far away
    { { 0.5, 1.0, 1.5, 0.5, 0.5, -1.0 }, { -6.5, -3.0, 2.5 }, { -1.0f, -3.0f, 2.0f }, { -3.0f, -5.0f, 3.0f }, { 1.0f, 0.0f, 4.0f } },   // the best place
    { { 0.0, -1.0, -4.0, 2.0, 4.0, -1.0 }, { 15.0, -18.0, -8.0 }, { -2.0f, 1.0f, 0.0f }, { -2.0f, -1.0f, 1.0f }, { -4.0f, -1.0f, 4.0f } },   // the best place
    { { 1.0, 2.0, 2.0, 2.0, 2.0, 0.0 }, { 13.0, 14.0, 0.0 }, { -1.0f, 2.0f, -3.0f }, { 0.0f, 4.0f, -4.0f }, { -1.0f, 1.0f, -7.0f } },   // the best place
    { { -2.0, 1.0, 1.0, 2.0, 0.5, -0.5 }, { -5.0, -1.5, 0.5 }, { -3.0f, -2.0f, 1.0f }, { -1.0f, -4.0f, 1.0f }, { -2.0f, 2.0f, -1.0f } },   // the best place
};

int main()
{
    int n, i; static const int at[6] = { 0, 1, 2, 4, 5, 7 }, vat[3] = { 3, 6, 8 };
    for (n = 0; n < (int)(sizeof g_cases / sizeof g_cases[0]); ++n) {
        Quadric q; float r[4] = { 9, 9, 9, 9 };
        for (i = 0; i < 6; ++i) q.v[at[i]] = g_cases[n].q[i];
        for (i = 0; i < 3; ++i) q.v[vat[i]] = g_cases[n].l[i];
        q.v[9] = 3; q.v[10] = 1000;
        if (Place(0, 0, r, &q, g_cases[n].a, g_cases[n].b) != r) return Fail("result's address, case", n);
        for (i = 0; i < 3; ++i) if (r[i] != g_cases[n].want[i]) return Fail("coordinate, case * 10 + coordinate", n * 10 + i);
        if (r[3] != 9) return Fail("write behind the result, case", n);
    }
    printf("00ac7750_TEST PASS\n");
    return 0;
}
