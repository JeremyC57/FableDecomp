// Behaviour test for 0x00AC7CB0, COptimisedPrimitive::GetFaceNormal, linked with the row's object: (c - a) x (b - a) for the face's three vertices; it gets the length 1 when its
// length is above DELTA_NOTIONAL_ZERO, else it stays as it is. The table for 1/sqrt is filled here by its meaning, so the length is right to about 1 part in 10,000.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <math.h>
static int Fail(const char* what, int n) { printf("FAIL %s %d\n", what, n); return 1; }
extern "C" float* __fastcall Normal(const unsigned char* self, int, float* result, const unsigned long* face);
#pragma comment(linker, "/alternatename:@Normal@16=?GetFaceNormal@COptimisedPrimitive@QuadricOptimiserInternals@@ABE?AVC3DVector@@ABVCOptimisedFace@2@@Z")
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
#pragma comment(linker, "/alternatename:?ComputeVertexCost@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCOptimisedVertex@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?FindFaceTextureTangents@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCOptimisedFace@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Initialise@CQuadric@QuadricOptimiserInternals@@QAEXABVC3DVector@@0M@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MeasureSegments@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?PaintSegments@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXXZ=_NotReached")
static unsigned char g_vertices[8 * 0xb8], g_primitive[0x84];           // CArray<COptimisedVertex> at +0x10, Position first in a vertex
static void FillTable()                                                 // index: the lowest bit of the exponent and six bits of the mantissa
{
    int i; for (i = 0; i < 128; ++i) { unsigned long bits = ((126 + (i >> 6)) << 23) | ((i & 63) << 17) | 0x10000; float f; memcpy(&f, &bits, 4); f = (float)(1 / sqrt((double)f)); memcpy(&bits, &f, 4); g_table[i] = (bits >> 15) & 0xff; }
}

int main()
{
    static const float positions[8][3] = { { 0, 0, 0 }, { 2, 0, 0 }, { 0, 3, 0 }, { 1, 2, 3 }, { -4, 5, 0.5f }, { 0.5f, 0, 0 }, { 0, 1, 0 }, { 0, 0.875f, 0.75f } };
    unsigned long face[18]; int a, b, c, i; unsigned char* at = g_vertices;
    FillTable(); memset(g_primitive, 0x7f, sizeof g_primitive); memcpy(g_primitive + 0x10, &at, 4); memset(g_vertices, 0x7f, sizeof g_vertices); memset(face, 0x7f, sizeof face);
    for (i = 0; i < 8; ++i) memcpy(g_vertices + i * 0xb8, positions[i], 12);
    int above = 0, below = 0, equal = 0;
    for (a = 0; a < 8; ++a) for (b = 0; b < 8; ++b) for (c = 0; c < 8; ++c) {
        double u[3], v[3], n[3], length; float r[4] = { 9, 9, 9, 9 };
        for (i = 0; i < 3; ++i) { u[i] = positions[c][i] - positions[a][i]; v[i] = positions[b][i] - positions[a][i]; }
        for (i = 0; i < 3; ++i) n[i] = u[(i + 1) % 3] * v[(i + 2) % 3] - u[(i + 2) % 3] * v[(i + 1) % 3];
        length = sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
        face[0] = a; face[1] = b; face[2] = c;
        if (Normal(g_primitive, 0, r, face) != r || r[3] != 9) return Fail("result's place, face", a * 100 + b * 10 + c);
        if (length > 0.5) ++above; else if (length < 0.5) ++below; else ++equal;
        for (i = 0; i < 3; ++i) if (length > 0.5 ? fabs(r[i] - n[i] / length) > 0.0002 : r[i] != n[i]) return Fail("coordinate, face * 10 + coordinate", (a * 100 + b * 10 + c) * 10 + i);
    }
    if (above == 0 || below == 0 || equal == 0) return Fail("a kind of face is missing", 0);
    printf("00ac7cb0_TEST PASS\n");
    return 0;
}
