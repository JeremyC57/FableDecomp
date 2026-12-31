// Behaviour test for 0x00485BF0 _Rb_tree<CWideString, pair<const CWideString,bool>>::_M_insert: links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:??MCWideString@@QBE_NABV0@@Z=@less@12")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@copy_wide@12")
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_rebalance")
#pragma comment(linker, "/alternatename:@row@28=?_M_insert@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCWideString@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBVCWideString@@_N@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCWideString@@_N@2@0@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
struct Node { long color; Node* parent; Node* left; Node* right; long key; unsigned char value; unsigned char pad[3]; };
struct Tree { Node* header; unsigned count; };
struct Pair { long key; unsigned char value; unsigned char pad[3]; };
static int g_bad;
static int g_copies, g_rebalances; static const void* g_from; static Node* g_node; static Node** g_root; static Node g_seen;
extern "C" long* __fastcall copy_wide(long* t, void*, const long* from) { ++g_copies; g_from = from; *t = *from; return t; }
extern "C" bool __fastcall less(const long* t, void*, const long* other) { return *t < *other; }
extern "C" void __cdecl rebalance(Node* n, Node** root) { ++g_rebalances; g_node = n; g_root = root; g_seen = *n; }
extern "C" Node** __fastcall row(Tree* t, void*, Node** result, Node* x, Node* y, const Pair* v, Node* w);

int main()
{
    for (int at_header = 0; at_header < 2; ++at_header) for (int x = 0; x < 2; ++x) for (int w = 0; w < 2; ++w) for (int key = 4; key <= 6; ++key) for (int ends = 0; ends < 4; ++ends) {
        ++g_case;
        Node other, header, parent; memset(&other, 0x11, sizeof other); memset(&header, 0x22, sizeof header); memset(&parent, 0x33, sizeof parent); parent.key = 5;
        header.parent = &parent; header.left = ends & 1 ? &parent : &other; header.right = ends & 2 ? &parent : &other;
        Tree t = { &header, 40 }; Pair v; v.key = key; v.value = (unsigned char)(ends & 1); Node* y = at_header ? &header : &parent;
        Node h = header, p = parent, o = other; Node* result = 0; g_copies = g_rebalances = 0;
        Node** r = row(&t, 0, &result, x ? &other : 0, y, &v, w ? &other : 0);
        Node* n = result; CHECK(r == &result && n && n != &other && t.header == &header && t.count == 41);
        CHECK(n->key == key && n->value == v.value && g_copies == 1 && g_from == &v.key && g_rebalances == 1 && g_node == n && g_root == &header.parent);
        CHECK(g_seen.parent == y && g_seen.left == 0 && g_seen.right == 0);
        bool left = at_header || (!w && (x || key < 5));
        if (at_header) { h.left = n; h.parent = n; h.right = n; }
        else if (left) { p.left = n; if (h.left == &parent) h.left = n; }
        else { p.right = n; if (h.right == &parent) h.right = n; }
        CHECK(memcmp(&h, &header, sizeof h) == 0 && memcmp(&p, &parent, sizeof p) == 0 && memcmp(&o, &other, sizeof o) == 0);
        free(n);
    }
    puts("00485bf0_TEST PASS");
    return 0;
}
