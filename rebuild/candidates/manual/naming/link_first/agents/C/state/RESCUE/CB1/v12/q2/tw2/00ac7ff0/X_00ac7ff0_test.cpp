// Behaviour test for 0x00AC7FF0, COptimisedVertex::GetGroupDifference, linked with the row's object: the sum of the weights of the groups that only one of the two vertices has.
// A group that both have adds nothing, whatever its weights are: retail subtracts the weight from itself.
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
extern "C" float __fastcall Difference(const unsigned char* self, int, const unsigned char* other);
#pragma comment(linker, "/alternatename:@Difference@12=?GetGroupDifference@COptimisedVertex@QuadricOptimiserInternals@@QBEMABV12@@Z")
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
static union { double align; unsigned char bytes[0xb8]; } g_a, g_b;       // Groups is at +0x9C
static int Ask(const unsigned long* ka, const float* va, int na, const unsigned long* kb, const float* vb, int nb, float want)
{
    static Node before[64]; g_used = 0; memset(&g_a, 0x5a, sizeof g_a); memset(&g_b, 0xa5, sizeof g_b);
    Map(g_a.bytes + 0x9c, ka, va, na); Map(g_b.bytes + 0x9c, kb, vb, nb); memcpy(before, g_nodes, sizeof before);
    return Difference(g_a.bytes, 0, g_b.bytes) == want && Difference(g_b.bytes, 0, g_a.bytes) == want && memcmp(before, g_nodes, sizeof before) == 0;
}

int main()
{
    static const unsigned long k1[] = { 1, 2, 5, 9, 12, 0x80000001 }, k2[] = { 2, 3, 9, 10, 0x80000000 };
    static const float v1[] = { 2, 3, 0.5f, 8, 32, 64 }, v2[] = { 17, 5, 100, 0.25f, 128 };
    if (!Ask(k1, v1, 0, k2, v2, 0, 0)) return Fail("no groups", 0);
    if (!Ask(k1, v1, 6, k2, v2, 0, 109.5f)) return Fail("groups in one only", 0);
    if (!Ask(k1, v1, 2, k2, v2, 2, 7)) return Fail("two and two", 0);
    if (!Ask(k1, v1, 6, k1, v1, 6, 0)) return Fail("the same groups", 0);
    if (!Ask(k1, v1, 6, k2, v2, 5, 2 + 0.5f + 32 + 64 + 5 + 0.25f + 128)) return Fail("six and five", 0);
    unsigned long k3[31]; float v3[31]; int i; for (i = 0; i < 31; ++i) { k3[i] = 3 * i + 1; v3[i] = (float)(i + 1); }     // a deep tree: every way from a node to the next
    if (!Ask(k3, v3, 31, k2, v2, 0, 496)) return Fail("31 groups in one only", 0);
    if (!Ask(k3, v3, 31, k2, v2, 5, 496 - v3[3] + 17 + 5 + 100 + 128)) return Fail("31 and five", 0);
    if (!Ask(k1 + 4, v1 + 4, 1, k2, v2, 5, 32 + 17 + 5 + 100 + 0.25f + 128)) return Fail("one and five", 0);
    printf("00ac7ff0_TEST PASS\n");
    return 0;
}
