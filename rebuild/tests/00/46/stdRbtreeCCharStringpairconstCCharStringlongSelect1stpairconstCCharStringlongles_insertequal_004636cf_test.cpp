// Behaviour test for 0x004636CF _Rb_tree<CCharString, pair<const CCharString, long>, ..>::insert_equal(const value_type&), linked with the row's own object: the walk
// down by key, where an equal key goes to the right, and what goes to _M_insert.
#pragma comment(linker, "/alternatename:@Row@16=?insert_equal@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@2@ABU?$pair@$$CBVCCharString@@J@2@@Z")
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCCharString@@J@2@0@Z=@Insert@28")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SNode; 
#pragma pack(push, 1)
struct SText { const char* Chars; unsigned long Length; unsigned long Room; unsigned char Fast; long Refs; };   // CCharStringData, 17 bytes
#pragma pack(pop)
struct SPair { SText* Key; long Value; };                                   // pair<const CCharString, long>
struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; SPair Item; };   // colour +0, parent +4, left +8, right +0x0c, value +0x10
struct STree { SNode* Header; unsigned long Count; long Less; };
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
extern "C" void __cdecl Unexpected() { printf("FAIL a call that is not expected\n"); exit(1); }
static void Text(SText& t, const char* chars) { t.Chars = chars; t.Length = (unsigned long)strlen(chars); t.Refs = 1; }
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
static int Done(const char* pass) { if (g_line) { printf("FAIL line %d\n", g_line); return 1; } printf("%s\n", pass); return 0; }
static SText g_text[8]; static SNode g_header, g_f, g_m, g_t;                // the tree: m, with f and t under it
static STree g_tree = { &g_header, 3, 0 };
static void Build()
{
    Text(g_text[0], "f"); Text(g_text[1], "m"); Text(g_text[2], "t");
    g_f.Item.Key = &g_text[0]; g_m.Item.Key = &g_text[1]; g_t.Item.Key = &g_text[2];
    Put(g_m, true, &g_header, &g_f, &g_t); Put(g_f, false, &g_m, 0, 0); Put(g_t, false, &g_m, 0, 0); Put(g_header, false, &g_m, &g_f, &g_t);
}
static int g_inserts = 0; static STree* g_tree_; static SNode* g_x; static SNode* g_y; static SNode* g_w; static const SPair* g_v;
static SNode g_new;                                                         // what the insertion gives back
extern "C" SNode** __fastcall Insert(STree* tree, int, SNode** result, SNode* x, SNode* y, const SPair* v, SNode* w)   // _M_insert 0x004316CF
{
    ++g_inserts; g_tree_ = tree; g_x = x; g_y = y; g_w = w; g_v = v; *result = &g_new; return result;
}
extern "C" SNode** __fastcall Row(STree* tree, int, SNode** result, const SPair* v);
static void Try(SText* key, SNode* x, SNode* y)
{
    SPair v; v.Key = key; v.Value = 5; SNode* r = 0; g_inserts = 0; g_w = &g_new;
    NEED(Row(&g_tree, 0, &r, &v) == &r && r == &g_new && g_inserts == 1 && g_tree_ == &g_tree && g_v == &v && g_x == x && g_y == y && g_w == 0);
}
int main()
{
    Build();
    SText a, h, p, z, f, m, t, mm, neg; Text(a, "a"); Text(h, "h"); Text(p, "p"); Text(z, "z"); Text(f, "f"); Text(m, "m"); Text(t, "t"); Text(mm, "mm"); Text(neg, "\xe9");
    Try(&a, 0, &g_f); Try(&h, 0, &g_f); Try(&p, 0, &g_t); Try(&z, 0, &g_t);
    Try(&f, 0, &g_f); Try(&t, 0, &g_t);
    Try(&m, 0, &g_t); Try(&g_text[1], 0, &g_t);                             // equal: to the right of m, so to the left of t
    Try(&mm, 0, &g_t);
    Try(&neg, 0, &g_f);                                                     // characters are compared with their sign
    Try(0, 0, &g_f);                                                        // a string without text data stands before every other
    g_t.Left = &g_new; g_new.Item.Key = 0; g_new.Left = g_new.Right = 0;    // a node without text data: every key goes to its right
    Try(&p, 0, &g_new); g_t.Left = 0;
    Put(g_header, false, 0, &g_header, &g_header); g_tree.Count = 0;        // an empty tree
    Try(&m, 0, &g_header);
    NEED(g_tree.Count == 0);
    return Done("004636cf_TEST PASS");
}
