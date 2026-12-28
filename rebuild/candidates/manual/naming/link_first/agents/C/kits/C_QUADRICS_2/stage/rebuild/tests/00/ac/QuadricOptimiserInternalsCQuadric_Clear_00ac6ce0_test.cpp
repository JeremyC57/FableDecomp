// Behaviour test for 0x00AC6CE0, CQuadric::Clear, linked with the row's object: all eleven values are 0 after it, and nothing behind them is written.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Quadric { double v[11]; };                                       // AA AB AC AD BB BC BD CC CD DD Weight
static int Fail(const char* what, int n) { printf("FAIL %s %d\n", what, n); return 1; }
extern "C" void __fastcall Clear(Quadric* self);
#pragma comment(linker, "/alternatename:@Clear@4=?Clear@CQuadric@QuadricOptimiserInternals@@QAEXXZ")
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

int main()
{
    struct { Quadric q; double behind[2]; } a; int i; unsigned char zero[88] = { 0 };
    for (i = 0; i < 13; ++i) a.q.v[i] = i + 1 / 3.0;
    Clear(&a.q);
    if (memcmp(&a.q, zero, 88) != 0) return Fail("a value is left", 0);
    if (a.behind[0] != 11 + 1 / 3.0 || a.behind[1] != 12 + 1 / 3.0) return Fail("write behind the quadric", 0);
    printf("00ac6ce0_TEST PASS\n");
    return 0;
}
