// Behaviour test for 0x00AC7200, COptimisedPrimitive::MakeOrthogonal, linked with the row's object: the vector less its part along the normal, brought back to the vector's own
// length. A vector no longer than DELTA_NOTIONAL_ZERO comes back as it is, and a rest no longer than that keeps its length.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int Fail(const char* what, int n) { printf("FAIL %s %d\n", what, n); return 1; }
extern "C" float* __fastcall Orthogonal(const void* self, int, float* result, const float* vect, const float* normal);
#pragma comment(linker, "/alternatename:@Orthogonal@20=?MakeOrthogonal@COptimisedPrimitive@QuadricOptimiserInternals@@ABE?AVC3DVector@@ABV3@0@Z")
extern "C" { unsigned long g_table[128]; }
#pragma comment(linker, "/alternatename:?GFastOneOverSqrtTable@@3PAKA=_g_table")
extern "C" { extern const float g_delta = 0.5f; }                         // the test's own limit, so that both sides of it are easy to reach
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_delta")
// Nothing else of the object runs here.
extern "C" void __cdecl NotReached() { printf("FAIL a function outside the test was called\n"); fflush(stdout); exit(16); }
#pragma comment(linker, "/alternatename:?erase@?$vector@VCOptimisedEdge@QuadricOptimiserInternals@@V?$allocator@VCOptimisedEdge@QuadricOptimiserInternals@@@std@@@std@@QAEPAVCOptimisedEdge@QuadricOptimiserInternals@@PAV34@0@Z=_NotReached")
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??0?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@QAE@ABV01@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?JoinAdjacentFaces@COptimisedPrimitive@QuadricOptimiserInternals@@AAE_NKK@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetIntersection@CIndexList@QuadricOptimiserInternals@@QBE?AV12@ABV12@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??A?$map@KVCContractionReference@QuadricOptimiserInternals@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@4@@std@@QAEAAVCContractionReference@QuadricOptimiserInternals@@ABK@Z=_NotReached")
#pragma comment(linker, "/alternatename:?ComputeSelfContraction@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCVertexPairContraction@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?ComputeContraction@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCVertexPairContraction@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??A?$map@U?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@@std@@QAEAAV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@ABU?$pair@JJ@1@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?FindFaceTextureTangents@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCOptimisedFace@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Initialise@CQuadric@QuadricOptimiserInternals@@QAEXABVC3DVector@@0M@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MeasureSegments@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?PaintSegments@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXXZ=_NotReached")
static unsigned long g_seed = 1;
static long Pick(long low, long high) { g_seed = g_seed * 1664525 + 1013904223; return low + (long)((g_seed >> 12) % (unsigned long)(high - low + 1)); }
static double Length(const double* v) { return sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); }

int main()
{
    static const float normals[6][3] = { { 0, 0, 1 }, { 0.6f, 0.8f, 0 }, { -0.8f, 0, 0.6f }, { 0, -1, 0 }, { 2, -1, 0.5f }, { 0, 0, 0 } };
    int whole = 0, shortvect = 0, shortrest = 0, i, n;
    for (n = 0; n < 6000; ++n) {
        float vect[4], normal[4], r[4] = { 9, 9, 9, 9 }, vect0[4], normal0[4]; double want[3], length, rest, dot = 0;
        for (i = 0; i < 3; ++i) { vect[i] = Pick(-12, 12) * (n % 3 == 0 ? 0.03125f : 0.25f); normal[i] = normals[n % 6][i]; }
        if (n % 7 == 0) for (i = 0; i < 3; ++i) vect[i] = normal[i] * 2 + (i == n % 3 ? 0.25f : 0);    // nearly along the normal
        vect[3] = normal[3] = 7; memcpy(vect0, vect, 16); memcpy(normal0, normal, 16);
        for (i = 0; i < 3; ++i) { want[i] = vect[i]; dot += (double)vect[i] * normal[i]; }
        length = Length(want);
        if (fabs(length - 0.5) < 0.0001) continue;
        if (length > 0.5) {
            for (i = 0; i < 3; ++i) want[i] -= normal[i] * dot;
            rest = Length(want);
            if (fabs(rest - 0.5) < 0.0001) continue;
            if (rest > 0.5) { ++whole; for (i = 0; i < 3; ++i) want[i] *= length / rest; } else ++shortrest;
        } else ++shortvect;
        if (Orthogonal(0, 0, r, vect, normal) != r || r[3] != 9) return Fail("result's place, case", n);
        if (memcmp(vect, vect0, 16) != 0 || memcmp(normal, normal0, 16) != 0) return Fail("an argument changed, case", n);
        for (i = 0; i < 3; ++i) if (fabs(r[i] - want[i]) > 0.00002 * (1 + length)) return Fail("coordinate, case * 10 + coordinate", n * 10 + i);
    }
    if (whole < 100 || shortvect < 100 || shortrest < 100) return Fail("too few of a kind", whole);
    printf("00ac7200_TEST PASS\n");
    return 0;
}
