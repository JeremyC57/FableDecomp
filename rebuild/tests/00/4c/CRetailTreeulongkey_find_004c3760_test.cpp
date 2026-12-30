// Behaviour test for 0x004C3760 std::_Rb_tree<void*, ..., CMeshEffectPriorityEntry>::find, linked with the row's object: the element with the key, or the end; keys compare without sign.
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
extern "C" void* __fastcall Find(STree* self, void*, SNode** result, void* const* key);
#pragma NAME("@Find@16", "??$find@PAX@?$_Rb_tree@PAXU?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Select1st@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Nonconst_traits@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@1@ABQAX@Z")

static SNode g_node[64];
int main()
{
    STree tree; SNode header; unsigned int seed = 7;
    for (int n = 0; n <= 60; ++n) {
        g_case = n; memset(&header, 0, sizeof header); header.Left = header.Right = &header; tree.Header = &header; tree.Count = n;
        for (int i = 0; i < n; ++i) {
            SNode* x = g_node + i; memset(x, 0, sizeof *x); seed = seed * 1103515245u + 12345u; x->Key = (void*)((seed >> 8 & 0x7f) * 2 + (seed & 0x10000 ? 0x80000000u : 0));
            SNode** at = &header.Parent; SNode* up = &header; while (*at) { up = *at; at = x->Key < up->Key ? &up->Left : &up->Right; } *at = x; x->Parent = up;
        }
        for (unsigned int k = 0; k < 520; ++k) {
            void* key = (void*)(k < 260 ? k : 0x80000000u + k - 260); SNode* first = &header;                      // of equal keys the one that comes first
            for (SNode* p = header.Parent; p; ) if (p->Key < key) p = p->Right; else { if (p->Key == key) first = p; p = p->Left; }
            SNode* found = 0; void* r = Find(&tree, 0, &found, &key); CHECK(r == &found && found == first && tree.Header == &header && tree.Count == (unsigned int)n);
        }
    }
    puts("004c3760_TEST PASS");
    return 0;
}
