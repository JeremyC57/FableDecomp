// Behaviour test for 0x0056D4F0: std::_Rb_tree<NUISystem::CMenuEntry*, pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast>>::_M_insert(x, y, value, w) -- a new node below y, left or right of it; the head keeps the root and both ends
// Below the head, left and right of a node by key, by x and by w, at the ends and inside; the iterator is returned through the first address.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static void Litter(unsigned int size) { void* block[16]; int i; for (i = 0; i < 16; ++i) memset(block[i] = malloc(size), 0xA5, size); for (i = 0; i < 16; ++i) free(block[i]); }      // so that a new block is not all zero by chance
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unused")
extern "C" void* __fastcall Function(void* self, void*, void** result, void* x, void* y, const long* value, void* w);
#pragma comment(linker, "/alternatename:@Function@28=?_M_insert@?$_Rb_tree@PAVCMenuEntry@NUISystem@@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@U?$_Select1st@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@4@U?$less@PAVCMenuEntry@NUISystem@@@4@V?$allocator@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@4@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@U?$_Nonconst_traits@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@2@0@Z")
struct Node { long color; Node *parent, *left, *right; unsigned long key; long value; }; static Node g_head, g_root, g_low, g_high; static struct { Node* head; long count; } g_tree; static Node* g_new;
extern "C" void __cdecl Rebalance(Node* node, Node** root) { CHECK(root == &g_head.parent && !node->left && !node->right); g_new = node; Log("balance"); }
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
extern "C" void* __fastcall Boast(long* self, void*, const long* other) { *self = *other; Log("copy"); return self; }
#pragma comment(linker, "/alternatename:??0CBoast@CQuestManager@@QAE@ABV01@@Z=@Boast@12")
int main()
{
    char* const level = Here();
    long value[2]; Node* result; int k, kx, kw;
    for (k = 0; k < 2; ++k) { g_head.parent = 0; g_head.left = g_head.right = &g_head; g_tree.head = &g_head; g_tree.count = 0; value[0] = 5; value[1] = 77; Litter(0x34); CHECK((Dirty(), Function(&g_tree, 0, (void**)&result, 0, &g_head, value, k ? &g_root : 0)) == &result); EXPECT("copy balance ");
        CHECK(result == g_new && g_head.parent == result && g_head.left == result && g_head.right == result && result->parent == &g_head && g_tree.count == 1 && result->key == 5 && result->value == 77 && _msize(result) == 0x34); free(result); }
    static const unsigned long keys[] = { 1, 10, 11, 0x80000000, 0xFFFFFFFF }; Node* below[] = { &g_low, &g_root, &g_high };
    for (int at = 0; at < 3; ++at) for (k = 0; k < 5; ++k) for (kx = 0; kx < 2; ++kx) for (kw = 0; kw < 2; ++kw) {
        g_head.parent = &g_root; g_head.left = &g_low; g_head.right = &g_high; memset(&g_root, 0, sizeof g_root); g_low = g_high = g_root; g_root.key = 100; g_low.key = 10; g_high.key = 0x90000000; g_tree.count = 3; Node* y = below[at]; value[0] = keys[k]; value[1] = 1000 + k; Litter(0x34);
        CHECK((Dirty(), Function(&g_tree, 0, (void**)&result, kx ? &g_root : 0, y, value, kw ? &g_root : 0)) == &result); EXPECT("copy balance "); const bool left = !kw && (kx || keys[k] < y->key);
        CHECK(result == g_new && g_tree.count == 4 && result->parent == y && result->key == keys[k] && result->value == 1000 + k && _msize(result) == 0x34 && y->left == (left ? result : 0) && y->right == (left ? 0 : result));
        CHECK(g_head.parent == &g_root && g_head.left == (left && y == &g_low ? result : &g_low) && g_head.right == (!left && y == &g_high ? result : &g_high)); free(result);
    }
    CHECK(Here() == level);
    printf(g_fails ? "0056d4f0_TEST FAIL\n" : "0056d4f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
