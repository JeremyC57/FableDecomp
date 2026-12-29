// Behaviour test for 0x00516AF0 _Rb_tree<CCharString, pair<const CCharString, long>, ..>::insert_unique(iterator position, const value_type&), linked with the row's own
// object: the hint at the begin, at the end and inside the tree, the hint that does not fit (plain insert_unique 0x00431606) and the key that is there already.
#pragma comment(linker, "/alternatename:@Row@20=?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@J@2@@Z")
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCCharString@@J@2@0@Z=@Insert@28")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCCharString@@J@2@@Z=@InsertUnique@16")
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
struct SResult { SNode* Node; bool Inserted; };
static int g_plain = 0; static SNode g_found;
extern "C" SResult* __fastcall InsertUnique(STree* tree, int, SResult* result, const SPair* v) { ++g_plain; g_tree_ = tree; g_v = v; result->Node = &g_found; result->Inserted = true; return result; }
extern "C" SNode** __fastcall Row(STree* tree, int, SNode** result, SNode* position, const SPair* v);
static SPair g_item; static SNode* g_result;
static void Try(SNode* position, SText* key) { g_item.Key = key; g_result = 0; g_inserts = g_plain = 0; g_x = g_y = g_w = 0; NEED(Row(&g_tree, 0, &g_result, position, &g_item) == &g_result); if (g_inserts + g_plain) NEED(g_tree_ == &g_tree && g_v == &g_item); }
static void New(SNode* position, SText* key, SNode* x, SNode* y, SNode* w) { Try(position, key); NEED(g_inserts == 1 && g_plain == 0 && g_result == &g_new && g_x == x && g_y == y && g_w == w); }
static void Plain(SNode* position, SText* key) { Try(position, key); NEED(g_inserts == 0 && g_plain == 1 && g_result == &g_found); }
static void Old(SNode* position, SText* key) { Try(position, key); NEED(g_inserts == 0 && g_plain == 0 && g_result == position); }
int main()
{
    Build();
    SText a, h, p, z, f, m, t; Text(a, "a"); Text(h, "h"); Text(p, "p"); Text(z, "z"); Text(f, "f"); Text(m, "m"); Text(t, "t");
    New(&g_f, &a, &g_f, &g_f, 0);                                           // at the begin: before it, equal, right after it, too far
    Old(&g_f, &f);
    New(&g_f, &h, 0, &g_f, &g_f);
    Plain(&g_f, &p); Plain(&g_f, &m);
    New(&g_header, &z, 0, &g_t, &g_header);                                 // at the end
    Plain(&g_header, &t); Plain(&g_header, &a);
    New(&g_m, &h, 0, &g_f, &g_f);                                           // inside: between f and m, between m and t, equal, no fit
    New(&g_m, &p, &g_t, &g_t, 0);
    Old(&g_m, &m);
    Plain(&g_m, &a); Plain(&g_m, &z); Plain(&g_m, &f); Plain(&g_m, &t);
    New(&g_t, &p, &g_t, &g_t, 0);                                           // the last node: m has a right child, so t's left side
    New(&g_t, &z, 0, &g_t, &g_t);
    Old(&g_t, &t); Plain(&g_t, &h);
    Put(g_f, true, &g_header, 0, 0); Put(g_header, false, &g_f, &g_f, &g_f); g_tree.Count = 1;   // one node: after it comes the header
    New(&g_f, &p, 0, &g_f, &g_f);
    Put(g_header, false, 0, &g_header, &g_header); g_tree.Count = 0;        // an empty tree
    Plain(&g_header, &m);
    return Done("00516af0_TEST PASS");
}
