// Links the row's object: std::map<unsigned long, CFileObject*>::operator[]. Expected: the slot of a key that is there, else a new node {key, null} in the order of the keys and its slot; the count grows by one for each new key only.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Node { long color; Node* parent; Node* left; Node* right; unsigned long key; void* object; };
struct Tree { Node* header; unsigned long count; long compare; };
extern "C" void** __fastcall Row(Tree* self, void*, const unsigned long& key);
#pragma comment(linker, "/alternatename:@Row@12=??A?$map@KPAVCFileObject@CThreadedFileManager@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@@4@@std@@QAEAAPAVCFileObject@CThreadedFileManager@@ABK@Z")
static Node* g_added; static int g_calls;
extern "C" void __cdecl Rebalance(Node* node, Node*& root) { ++g_calls; g_added = node; CHECK(root != 0); node->color = 1; }   // the shape stays as inserted
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
static unsigned long g_keys[32]; static int g_n;
static void Walk(Node* n) { if (n) { Walk(n->left); g_keys[g_n++] = n->key; Walk(n->right); } }
int main()
{
    static const unsigned long keys[] = { 50, 20, 90, 0, 0xFFFFFFFF, 35, 0x80000000, 60, 49, 51 };
    const int all = sizeof keys / sizeof keys[0]; int i, k; Node header; Tree tree = { &header, 0, 0 }; void** slots[16];
    std::memset(&header, 0, sizeof header); header.left = header.right = &header;
    for (i = 0; i < all; ++i) {
        unsigned long key = keys[i]; int calls = g_calls; void** slot = slots[i] = Row(&tree, 0, key);
        CHECK(g_calls == calls + 1 && slot == &g_added->object && !*slot && g_added->key == keys[i] && !g_added->left && !g_added->right && tree.count == (unsigned long)i + 1 && key == keys[i] && tree.header == &header);
        *slot = (void*)(0x1000 + i);
        g_n = 0; Walk(header.parent); CHECK(g_n == i + 1); for (k = 1; k < g_n; ++k) CHECK(g_keys[k - 1] < g_keys[k]);
        CHECK(header.left->key == g_keys[0] && header.right->key == g_keys[g_n - 1]);
        for (k = 0; k <= i; ++k) { key = keys[k]; CHECK(Row(&tree, 0, key) == slots[k] && *slots[k] == (void*)(0x1000 + k)); }      // what is there is found, nothing is added
        CHECK(g_calls == calls + 1 && tree.count == (unsigned long)i + 1);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009913d0_TEST PASS\n");
    return 0;
}
