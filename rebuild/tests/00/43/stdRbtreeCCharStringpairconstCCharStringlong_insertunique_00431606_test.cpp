// Behaviour test for 0x00431606 _Rb_tree<CCharString, pair<const CCharString, long>, ..>::insert_unique(const value_type&), linked with the row's own object: the walk
// down by key, the leftmost case, the step back that finds an equal key, and what goes to _M_insert (the node under which the new one hangs, and the side).
#pragma comment(linker, "/alternatename:@Row@16=?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCCharString@@J@2@@Z")
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCCharString@@J@2@0@Z=@Insert@28")
#pragma comment(linker, "/alternatename:?Compare@?$CBasicString@D@@KIJPBD0@Z=@Compare@8")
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
extern "C" long __fastcall Compare(const char* a, const char* b) { return strcmp(a, b); }                  // 0x00411570
struct SResult { SNode* Node; bool Inserted; };
extern "C" SResult* __fastcall Row(STree* tree, int, SResult* result, const SPair* v);
static SResult Try(SText* key) { static SPair v; v.Key = key; v.Value = 5; SResult r = { 0, false }; g_inserts = 0; g_x = g_y = g_w = 0; g_v = 0; NEED(Row(&g_tree, 0, &r, &v) == &r); if (g_inserts) NEED(g_v == &v && g_tree_ == &g_tree); return r; }
static void New(SText* key, SNode* x, SNode* y) { SResult r = Try(key); NEED(r.Inserted && r.Node == &g_new && g_inserts == 1 && g_x == x && g_y == y && g_w == 0); }
static void Old(SText* key, SNode* node) { SResult r = Try(key); NEED(!r.Inserted && r.Node == node && g_inserts == 0); }
int main()
{
    Build();
    SText a, h, p, z, f, m, t; Text(a, "a"); Text(h, "h"); Text(p, "p"); Text(z, "z"); Text(f, "f"); Text(m, "m"); Text(t, "t");
    New(&a, &g_f, &g_f);                                                    // before the leftmost node: x is the node too
    New(&h, 0, &g_f); New(&p, 0, &g_t); New(&z, 0, &g_t);
    New(0, &g_f, &g_f);                                                     // a string without text data stands before every other
    Old(&f, &g_f); Old(&m, &g_m); Old(&t, &g_t);
    Old(&g_text[1], &g_m);                                                  // the same data block
    Put(g_header, false, 0, &g_header, &g_header); g_tree.Count = 0;        // an empty tree
    New(&m, &g_header, &g_header);
    NEED(g_tree.Count == 0);                                                // the count is _M_insert's work
    return Done("00431606_TEST PASS");
}
