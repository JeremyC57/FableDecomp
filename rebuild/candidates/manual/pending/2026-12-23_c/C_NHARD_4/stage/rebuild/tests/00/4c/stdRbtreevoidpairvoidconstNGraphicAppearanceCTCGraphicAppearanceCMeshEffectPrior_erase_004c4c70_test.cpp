// Behaviour test for 0x004C4C70 std::_Rb_tree<void*, ..., CMeshEffectPriorityEntry>::erase, linked with the row's object: _Rebalance_for_erase gives the node that goes, its effect is let go (deleted with the last holder), the node is freed, the count goes down.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

#define NAME(plain, full) comment(linker, "/alternatename:" plain "=" full)     // the plain name stands for the full one of the engine
static int g_case;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d, %d calls)\n", __LINE__, #c, g_case, g_calls); return 1; } } while (0)
struct SCall { int What; long A, B, C; };                               // a call of the row, in its order
static SCall g_call[256]; static int g_calls;
static void Log(int what, long a, long b, long c) { SCall& r = g_call[g_calls++ % 256]; r.What = what; r.A = a; r.B = b; r.C = c; }
#define LOG(what, a, b, c) Log(what, (long)(a), (long)(b), (long)(c))
static bool Is(int i, int what, long a, long b, long c) { const SCall& r = g_call[i]; return i < g_calls && r.What == what && r.A == a && r.B == b && r.C == c; }
#define IS(i, what, a, b, c) Is(i, what, (long)(a), (long)(b), (long)(c))
struct SNode { long Colour; SNode* Parent; SNode* Left; SNode* Right; void* Key; struct SEffect* Effect; long Priority; char EffectsCarriedItems, EffectsWeapons, Pad[2]; };      // 0x20 bytes
struct SEffect { void** Table; long Count; };
struct STree { SNode* Header; unsigned int Count; };
extern "C" void __cdecl free(void* p) { if (p) LOG('F', p, 0, 0); }       // records only: nothing is given back, nothing freed is read
static void __fastcall Delete(SEffect* self) { LOG('X', self, self->Count, 0); }
static void* g_table[2] = { 0, (void*)Delete };
static SNode* g_gives; static SNode** g_right;
extern "C" SNode* __cdecl Rebalance(SNode* node, SNode*& root, SNode*& left, SNode*& right) { LOG('B', node, &root, &left); g_right = &right; return g_gives; }
#pragma NAME("?_Rebalance_for_erase@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@AAPAU32@11@Z", "_Rebalance")
extern "C" void __fastcall Erase(STree* self, void*, SNode* place);
#pragma NAME("@Erase@12", "?erase@?$_Rb_tree@PAXU?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Select1st@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Nonconst_traits@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@2@@Z")

int main()
{
    SNode header, node, other; SEffect effect; STree tree;
    for (int count = 0; count <= 3; ++count) for (int same = 0; same < 2; ++same) {
        g_case = count * 10 + same; g_calls = 0; memset(&header, 0, sizeof header); memset(&node, 0, sizeof node); memset(&other, 0, sizeof other); effect.Table = g_table; effect.Count = count;
        g_gives = same ? &node : &other; g_gives->Effect = count ? &effect : 0; tree.Header = &header; tree.Count = 9;
        Erase(&tree, 0, &node);
        int k = 0; CHECK(IS(0, 'B', &node, &header.Parent, &header.Left) && g_right == &header.Right); ++k;
        if (count == 1) { CHECK(IS(k, 'X', &effect, 0, 0)); ++k; } if (count) CHECK(effect.Count == count - 1);
        CHECK(IS(k, 'F', g_gives, 0, 0) && g_calls == k + 1 && tree.Count == 8 && tree.Header == &header && g_gives->Effect == 0);
    }
    puts("004c4c70_TEST PASS");
    return 0;
}
