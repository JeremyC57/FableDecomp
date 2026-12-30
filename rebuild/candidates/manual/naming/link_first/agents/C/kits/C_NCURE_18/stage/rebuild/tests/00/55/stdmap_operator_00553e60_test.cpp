// Behaviour test for 0x00553E60 std::map<unsigned long, unsigned long>::operator[], linked with the row's object: a key that is there gives its word, a missing one is put in with 0, in the tree's order.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
namespace std {
struct _Rb_tree_node_base { bool Red; _Rb_tree_node_base* Parent; _Rb_tree_node_base* Left; _Rb_tree_node_base* Right; };
template <class T> struct _Rb_global { static void __cdecl _Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root); };
template <> void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root) { x->Red = false; root->Red = false; }   // links stay as inserted
}
typedef std::_Rb_tree_node_base Node;
struct Map { Node* Header; unsigned Count; long Compare; };
struct Entry : Node { unsigned long Key, Value; };
extern "C" unsigned long& __fastcall Subscript(Map* map, int, const unsigned long& key);
#pragma comment(linker, "/alternatename:@Subscript@12=??A?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@QAEAAKABK@Z")
static Node g_header; static Map g_map;
static int Walk(Node* n, unsigned long* keys, int count) { if (!n) return count; count = Walk(n->Left, keys, count); keys[count++] = ((Entry*)n)->Key; return Walk(n->Right, keys, count); }

int main()
{
    g_header.Red = false; g_header.Left = g_header.Right = &g_header; g_map.Header = &g_header;
    static const unsigned long in[7] = { 50, 20, 90, 70, 0x80000001, 10, 60 }, sorted[7] = { 10, 20, 50, 60, 70, 90, 0x80000001 };
    int i;
    for (i = 0; i < 7; ++i) {
        unsigned long key = in[i]; unsigned long& word = Subscript(&g_map, 0, key);
        CHECK(word == 0 && g_map.Count == (unsigned)i + 1 && key == in[i]);
        word = in[i] * 3;
    }
    unsigned long keys[16]; CHECK(Walk(g_header.Parent, keys, 0) == 7 && memcmp(keys, sorted, sizeof sorted) == 0);
    CHECK(((Entry*)g_header.Left)->Key == 10 && ((Entry*)g_header.Right)->Key == 0x80000001);
    for (i = 0; i < 7; ++i) CHECK(Subscript(&g_map, 0, sorted[i]) == sorted[i] * 3 && g_map.Count == 7);                                    // found: nothing goes in
    CHECK(Subscript(&g_map, 0, 71) == 0 && g_map.Count == 8 && Subscript(&g_map, 0, 70) == 210 && Subscript(&g_map, 0, 90) == 270);
    puts("00553e60_TEST PASS");
    return 0;
}
