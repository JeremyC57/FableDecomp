// Links the row's object: std::map<EDamageAttribute, CHeroStatIncreaseData>::clear. A map with elements hands its root to _M_erase (bound here) and is the empty tree
// afterwards; an empty map is left alone.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Tree;
struct Node { long Colour; Node *Up, *Left, *Right; long Key; };      // the value follows the key at +0x14
struct Tree { Node* Header; unsigned int Count; long Compare; };
static bool Empty(const Tree& t) { return t.Count == 0 && t.Header->Up == 0 && t.Header->Left == t.Header && t.Header->Right == t.Header; }
extern "C" void __fastcall Row(Tree* self, int);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=?clear@?$map@W4EDamageAttribute@@VCHeroStatIncreaseData@@U?$less@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@4@@std@@QAEXXZ")
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@W4EDamageAttribute@@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@U?$_Select1st@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@3@U?$less@W4EDamageAttribute@@@3@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@2@@Z=@Erase@12")
static int g_calls = 0; static const void *g_self, *g_root; static bool g_early;
extern "C" void __fastcall Erase(Tree* self, int, Node* root) { ++g_calls; g_self = self; g_root = root; g_early = self->Count != 5 || self->Header->Up != root; }
int main()
{
    Node header, root, a, b; Tree t = { &header, 5, 77 };
    header.Up = &root; header.Left = &a; header.Right = &b; header.Colour = 3; root.Colour = 9;
    Row(&t, 0);
    CHECK(g_calls == 1 && g_self == &t && g_root == &root && !g_early); CHECK(t.Header == &header && Empty(t) && t.Compare == 77 && header.Colour == 3 && root.Colour == 9);
    Row(&t, 0); CHECK(g_calls == 1 && Empty(t));
    header.Left = &a; Row(&t, 0); CHECK(g_calls == 1 && header.Left == &a);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("CTCCARRYABLE_ONKILL_006DC9B0_TEST PASS\n");
    return 0;
}
