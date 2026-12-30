// Behaviour test for 0x0045087C: std::_Rb_tree<EOpinionAttitudeType, pair<const EOpinionAttitudeType, bool>>::_M_erase(node) -- frees the node and everything below it
// Trees of up to fifteen nodes. Blocks of 8 MB: the memory of the process ends if one of them is not given back. Nothing is asked of the head.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* self, void*, void* node);
#pragma comment(linker, "/alternatename:@Function@12=?_M_erase@?$_Rb_tree@W4EOpinionAttitudeType@@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@@3@U?$less@W4EOpinionAttitudeType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@@2@@Z")
struct Node { long color; Node *parent, *left, *right; long key; };
static int g_made; static Node* Make(int depth, unsigned int shape) { if (!depth) return 0; Node* node = (Node*)malloc(0x800000); if (!node) { CHECK(!"no memory"); return 0; } ++g_made; node->left = shape & 1 ? Make(depth - 1, shape >> 1) : 0; node->right = shape & 2 ? Make(depth - 1, shape >> 2) : 0; return node; }
int main()
{
    char* const level = Here();
    long tree[3] = { 1, 2, 3 }; (Dirty(), Function(tree, 0, 0));
    for (unsigned int round = 0; round < 200 && !g_fails; ++round) (Dirty(), Function(tree, 0, Make(4, round * 7 + 3))); CHECK(g_made > 600); for (int i = 0; i < 40 && !g_fails; ++i) (Dirty(), Function(tree, 0, Make(4, 0xFFFFFFFF))); CHECK(tree[0] == 1 && tree[1] == 2 && tree[2] == 3);
    CHECK(Here() == level);
    printf(g_fails ? "0045087c_TEST FAIL\n" : "LTextTreeWalkThrough_0045087c_TEST PASS\n");
    return g_fails ? 1 : 0;
}
