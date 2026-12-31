// Behaviour test for 0x00485E5C _Rb_tree<CWideString, pair<const CWideString,bool>>::insert_unique: links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:??MCWideString@@QBE_NABV0@@Z=@less@12")
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCWideString@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBVCWideString@@_N@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCWideString@@_N@2@0@Z=@insert@28")
#pragma comment(linker, "/alternatename:@row@16=?insert_unique@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCWideString@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBVCWideString@@_N@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCWideString@@_N@2@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
struct Node { long color; Node* parent; Node* left; Node* right; long key; unsigned char value; unsigned char pad[3]; };
struct Tree { Node* header; unsigned count; };
struct Pair { long key; unsigned char value; unsigned char pad[3]; };
static int g_bad;
static int g_inserts; static Tree* g_tree; static Node *g_x, *g_y, *g_w, g_new; static const Pair* g_v;
extern "C" bool __fastcall less(const long* t, void*, const long* other) { return *t < *other; }
extern "C" Node** __fastcall insert(Tree* t, void*, Node** result, Node* x, Node* y, const Pair* v, Node* w) { ++g_inserts; if (t != g_tree) ++g_bad; g_x = x; g_y = y; g_v = v; g_w = w; *result = &g_new; return result; }
struct Result { Node* node; unsigned char inserted; unsigned char pad[3]; };
extern "C" Result* __fastcall row(Tree* t, void*, Result* result, const Pair* v);
static Node g_nodes[16];
static Node* Build(int lo, int hi, Node* parent)   // keys 10, 20 .. of the nodes lo .. hi - 1
{
    if (lo >= hi) return 0;
    int m = (lo + hi) / 2; Node* n = &g_nodes[m]; n->color = 1; n->key = 10 + 10 * m; n->parent = parent; n->left = Build(lo, m, n); n->right = Build(m + 1, hi, n); return n;
}

int main()
{
    for (int size = 0; size <= 15; ++size) for (int key = 5; key <= 10 * size + 10; key += 5) {
        ++g_case;
        Node header; memset(&header, 0, sizeof header); Tree t = { &header, size }; g_tree = &t; g_inserts = g_bad = 0; memset(g_nodes, 0, sizeof g_nodes);
        header.parent = Build(0, size, &header); header.left = size ? &g_nodes[0] : &header; header.right = size ? &g_nodes[size - 1] : &header;
        Pair v; v.key = key; v.value = 1; Result r = { 0, 7 };
        CHECK(row(&t, 0, &r, &v) == &r && g_bad == 0 && t.header == &header && t.count == (unsigned)size);
        if (key % 10 == 0 && key <= 10 * size) { CHECK(g_inserts == 0 && r.inserted == 0 && r.node == &g_nodes[key / 10 - 1]); }
        else {
            Node* y = &header; for (Node* x = header.parent; x; x = key < x->key ? x->left : x->right) y = x;
            bool leftmost = y == header.left && (y == &header || key < y->key);
            CHECK(g_inserts == 1 && r.inserted == 1 && r.node == &g_new && g_y == y && g_v == &v && g_w == 0 && g_x == (leftmost ? y : 0));
        }
    }
    puts("00485e5c_TEST PASS");
    return 0;
}
