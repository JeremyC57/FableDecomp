// Behaviour test for 0x00AC8C80, COptimisedPrimitive::ComputeVertexCost, linked with the row's object (GetFaceNormal and MakeOrthogonal of the same object run with it).
// The vertex's normal is the unit sum of its faces' normals; every face's two tangents are laid into the plane of that normal; for U and for V the diagonal of the box of
// all tangents is divided by the longest tangent, unless that is no longer than DELTA_NOTIONAL_ZERO; the cost is the square of the larger quotient times TextureWeight.
// Above 1 the penalty is stored first and written over at once, so it is never seen. The block of the list of normals is asked for once and freed exactly once; it holds the normals then.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int Fail(const char* what, int n) { printf("FAIL %s %d\n", what, n); return 1; }
extern "C" void __fastcall Cost(const unsigned char* self, int, unsigned char* vertex);
#pragma comment(linker, "/alternatename:@Cost@12=?ComputeVertexCost@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCOptimisedVertex@2@@Z")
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
static unsigned long g_pool[0x4000], g_block[64], g_list[64]; static size_t g_used = 0, g_size; static int g_watch = 0, g_made, g_freed, g_wrong;
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { ++g_made; g_size = size; return size <= sizeof g_block ? g_block : 0; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;              // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
// what stands in the block is copied when it is given back
extern "C" void __cdecl free(void* p) { if (g_watch) { if (p == g_block) { ++g_freed; memcpy(g_list, g_block, sizeof g_list); } else ++g_wrong; } }
void* __cdecl operator new(size_t) { NotReached(); return 0; }
void __cdecl operator delete(void*) { NotReached(); }
static unsigned long g_seed = 1;
static long Pick(long low, long high) { g_seed = g_seed * 1664525 + 1013904223; return low + (long)((g_seed >> 12) % (unsigned long)(high - low + 1)); }
static void FillTable()                                                 // index: the lowest bit of the exponent and six bits of the mantissa
{
    int i; for (i = 0; i < 128; ++i) { unsigned long bits = ((126 + (i >> 6)) << 23) | ((i & 63) << 17) | 0x10000; float f; memcpy(&f, &bits, 4); f = (float)(1 / sqrt((double)f)); memcpy(&bits, &f, 4); g_table[i] = (bits >> 15) & 0xff; }
}
struct Node { unsigned char colour, pad[3]; Node* parent; Node* left; Node* right; unsigned long value; };
static Node g_node[8], g_header;
static Node* Tree(int low, int high, int shape, Node* parent)             // a search tree over the faces low .. high - 1, leaning right, leaning left, even, or left below one or two steps to the right
{
    if (low == high) return 0;
    int middle = shape == 0 || shape >= 3 ? low : shape == 1 ? high - 1 : (low + high) / 2; Node* n = g_node + middle;
    n->colour = 0x7f; memset(n->pad, 0x7f, 3); n->parent = parent; n->left = Tree(low, middle, shape, n); n->right = Tree(middle + 1, high, shape == 4 ? 3 : shape == 3 ? 1 : shape, n); return n;
}
static double Length(const double* v) { return sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); }
static int g_close;                                                       // a length so near the limit that the fast square root may decide
static bool Above(double length) { if (fabs(length - 0.5) < 0.002) g_close = 1; return length > 0.5; }
static void Orthogonal(const float* v, const double* n, double* r)
{
    double dot = 0, length, rest; int i; for (i = 0; i < 3; ++i) { r[i] = v[i]; dot += r[i] * n[i]; }
    if (!Above(length = Length(r))) return;
    for (i = 0; i < 3; ++i) r[i] -= n[i] * dot;
    if (Above(rest = Length(r))) for (i = 0; i < 3; ++i) r[i] *= length / rest;
}
static float g_position[6][3], g_tangent[8][2][3]; static unsigned long g_index[8][3]; static double g_normal[8][3];
static double Expect(int count, float weight, int* kind)
{
    double normal[3] = { 0, 0, 0 }, cost = 0, length; int f, i, k;
    for (f = 0; f < count; ++f) {
        double u[3], v[3], n[3]; const float *a = g_position[g_index[f][0]], *b = g_position[g_index[f][1]], *c = g_position[g_index[f][2]];
        for (i = 0; i < 3; ++i) { u[i] = c[i] - a[i]; v[i] = b[i] - a[i]; }
        for (i = 0; i < 3; ++i) n[i] = u[(i + 1) % 3] * v[(i + 2) % 3] - u[(i + 2) % 3] * v[(i + 1) % 3];
        length = Length(n); if (!Above(length)) length = 1;
        for (i = 0; i < 3; ++i) normal[i] += g_normal[f][i] = n[i] / length;
    }
    if (count > 0) { length = Length(normal); if (Above(length)) for (i = 0; i < 3; ++i) normal[i] /= length; else *kind |= 1; }
    for (k = 0; k < 2 && count > 0; ++k) {
        double low[3], high[3], longest = 0, box[3], t[3];
        for (f = 0; f < count; ++f) {
            Orthogonal(g_tangent[f][k], normal, t); if (Length(t) > longest) longest = Length(t);
            for (i = 0; i < 3; ++i) { if (f == 0 || t[i] < low[i]) low[i] = t[i]; if (f == 0 || t[i] > high[i]) high[i] = t[i]; }
        }
        for (i = 0; i < 3; ++i) box[i] = high[i] - low[i];
        if (!Above(longest)) *kind |= 2; else if (Length(box) / longest > cost) { cost = Length(box) / longest; *kind |= 4 << k; }
    }
    return cost * cost * weight;
}

int main()
{
    static unsigned char primitive[0x84], primitive0[0x84], vertices[6 * 0xb8], vertices0[6 * 0xb8], faces[8 * 0x48], faces0[8 * 0x48];
    int kinds[4] = { 0, 0, 0, 0 }, seen = 0, above = 0, n, i, k, f; unsigned char* at; float weight, penalty = 1000;
    FillTable();
    for (n = 0; n < 4000; ++n) {
        int count = n % 6, kind = 0; double want; float got;
        g_close = 0; weight = Pick(1, 16) * 0.25f;
        for (i = 0; i < 6; ++i) for (k = 0; k < 3; ++k) g_position[i][k] = (float)Pick(-3, 3);
        for (f = 0; f < 8; ++f) for (i = 0; i < 3; ++i) { g_index[f][i] = Pick(0, 5); for (k = 0; k < 2; ++k) g_tangent[f][k][i] = n % 5 == k ? Pick(-1, 1) * 0.125f : n % 3 == 0 ? (i == k) + Pick(-2, 2) * 0.0625f : Pick(-8, 8) * 0.25f; }
        want = Expect(count, weight, &kind);
        if (g_close) continue;
        memset(primitive, 0x7f, sizeof primitive); memset(vertices, 0x7f, sizeof vertices); memset(faces, 0x7f, sizeof faces);
        at = vertices; memcpy(primitive + 0x10, &at, 4); at = faces; memcpy(primitive + 0x1c, &at, 4); memcpy(primitive + 0x6c, &weight, 4); memcpy(primitive + 0x70, &penalty, 4);
        for (i = 0; i < 6; ++i) memcpy(vertices + i * 0xb8, g_position[i], 12);
        for (f = 0; f < 8; ++f) { memcpy(faces + f * 0x48, g_index[f], 12); memcpy(faces + f * 0x48 + 0x24, g_tangent[f], 24); g_node[f].value = f; }
        g_header.parent = Tree(0, count, n / 6 % 5, &g_header); g_header.left = count ? g_node : &g_header; g_header.right = count ? g_node + count - 1 : &g_header;
        Node* header = &g_header; memcpy(vertices + 0x84, &header, 4); memcpy(vertices + 0x88, &count, 4);
        memcpy(primitive0, primitive, sizeof primitive); memcpy(vertices0, vertices, sizeof vertices); memcpy(faces0, faces, sizeof faces);
        memset(g_block, 0x7f, sizeof g_block); g_made = g_freed = g_wrong = 0; g_watch = 1; Cost(primitive, 0, vertices); g_watch = 0;
        memcpy(&got, vertices + 0x80, 4);
        if (!(fabs(got - want) <= 0.002 * (0.05 + want))) { printf("%f, not %f\n", got, want); return Fail("cost, case", n); }
        if (g_made != (count > 0) || g_freed != g_made || g_wrong != 0 || (g_made && g_size != (size_t)count * 12)) return Fail("the block of the normals, case", n);
        for (f = 0; f < count; ++f) for (k = 0; k < 3; ++k) { memcpy(&got, g_list + f * 3 + k, 4); if (!(fabs(got - g_normal[f][k]) <= 0.0003)) return Fail("a normal in the list, case", n); }
        memcpy(vertices + 0x80, vertices0 + 0x80, 4);
        if (memcmp(primitive, primitive0, sizeof primitive) || memcmp(vertices, vertices0, sizeof vertices) || memcmp(faces, faces0, sizeof faces)) return Fail("something else changed, case", n);
        ++seen; if (want / weight > 1) ++above; if (count > 1) for (i = 0; i < 4; ++i) if (kind & 1 << i) ++kinds[i];
    }
    if (seen < 2000 || above < 100 || kinds[0] < 20 || kinds[1] < 100 || kinds[2] < 100 || kinds[3] < 100) return Fail("too few of a kind", seen);
    printf("00ac8c80_TEST PASS\n");
    return 0;
}
