// Behaviour test for 0x00AC82A0, COptimisedPrimitive::ComputeSubContractionCost, linked with the row's object: half the error of the summed quadrics at the position, plus the group
// difference times GroupWeight, plus the larger cost of the two vertices, plus HighPenalty when their normals point away from each other.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int Fail(const char* what, int n) { printf("FAIL %s %d\n", what, n); return 1; }
struct Node { unsigned long color; Node* parent; Node* left; Node* right; unsigned long key; float value; };   // node of map<unsigned long, float>
static Node g_nodes[64]; static int g_used = 0;
static Node* Grow(const unsigned long* keys, const float* values, int n, Node* parent)
{
    if (n == 0) return 0;
    Node* x = &g_nodes[g_used++]; int m = n / 2; x->color = 1; x->parent = parent; x->key = keys[m]; x->value = values[m];
    x->left = Grow(keys, values, m, x); x->right = Grow(keys + m + 1, values + m + 1, n - m - 1, x); return x;
}
static void Map(void* map, const unsigned long* keys, const float* values, int n)         // keys go up; map: header, number, compare
{
    Node* head = &g_nodes[g_used++]; Node* x; head->color = 0; head->key = 0xdeadbeef; head->value = 1000000.0f;
    head->parent = Grow(keys, values, n, head); head->left = head->right = head;
    if ((x = head->parent) != 0) { while (x->left) x = x->left; head->left = x; for (x = head->parent; x->right; x = x->right) {} head->right = x; }
    ((Node**)map)[0] = head; ((unsigned long*)map)[1] = n;
}
extern "C" float __fastcall Cost(unsigned char* self, int, const unsigned long* sub, const float* position);
#pragma comment(linker, "/alternatename:@Cost@16=?ComputeSubContractionCost@COptimisedPrimitive@QuadricOptimiserInternals@@AAEMABVCSubContraction@2@ABVC3DVector@@@Z")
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
static union { double align; unsigned char bytes[4 * 0xb8]; } g_vertices; // CArray<COptimisedVertex>: Normal +0xC, PositionError +0x28, Cost +0x80, Groups +0x9C
static unsigned char g_primitive[0x84];                                 // Vertices +0x10, Parameters.GroupWeight +0x68, Parameters.HighPenalty +0x7C
static void PutF(unsigned char* p, float f) { memcpy(p, &f, 4); }

int main()
{
    static const float normals[4][3] = { { 1, 2, 3 }, { 2, 1, -1 }, { -1, -2, 1 }, { 3, 0, -1 } };   // dots: 0/1 1, 0/2 -2, 0/3 0, 1/2 -5, 1/3 7, 2/3 -4
    static const float costs[4] = { 1, 3, 2, 0.5f }; static const unsigned long keys[] = { 1, 2, 3, 4 }; static const float weights[] = { 1, 2, 4, 8 };
    static const float dots[4][4] = { { 14, 1, -2, 0 }, { 1, 6, -5, 7 }, { -2, -5, 6, -4 }, { 0, 7, -4, 10 } };
    int i, j, n; unsigned char* at;
    memset(g_primitive, 0x7f, sizeof g_primitive); at = g_vertices.bytes; memcpy(g_primitive + 0x10, &at, 4); PutF(g_primitive + 0x68, 16); PutF(g_primitive + 0x7c, 4096);
    memset(&g_vertices, 0x7f, sizeof g_vertices);
    for (i = 0; i < 4; ++i) {
        at = g_vertices.bytes + i * 0xb8; memcpy(at + 0xc, normals[i], 12); PutF(at + 0x80, costs[i]);
        double q[11] = { i + 1, 0, 0, i == 2, 2 * i, 0, 0, 1, 0, 4 * i, 1000 }; memcpy(at + 0x28, q, sizeof q);
        Map(at + 0x9c, keys, weights, i);                              // vertex i has the groups 1 to i
    }
    for (n = 0; n < 3; ++n) for (i = 0; i < 4; ++i) for (j = 0; j < 4; ++j) {
        static unsigned char before[4 * 0xb8]; memcpy(before, &g_vertices, sizeof before);
        const float p[3] = { (float)n, (float)(2 - n), 2 }; unsigned long sub[2] = { i, j };
        double error = (i + j + 2) * p[0] * p[0] + 2 * ((i == 2) + (j == 2)) * p[0] + 2 * (i + j) * p[1] * p[1] + 2 * p[2] * p[2] + 4 * (i + j), groups = (1 << (i > j ? i : j)) - (1 << (i < j ? i : j));
        double want = error * 0.5 + groups * 16 + (costs[i] > costs[j] ? costs[i] : costs[j]) + (dots[i][j] < 0 ? 4096 : 0);
        if (Cost(g_primitive, 0, sub, p) != want) return Fail("cost, vertices * 10 + position", (i * 10 + j) * 10 + n);
        if (memcmp(before, &g_vertices, sizeof before) != 0) return Fail("write to a vertex", i * 10 + j);
    }
    printf("00ac82a0_TEST PASS\n");
    return 0;
}
