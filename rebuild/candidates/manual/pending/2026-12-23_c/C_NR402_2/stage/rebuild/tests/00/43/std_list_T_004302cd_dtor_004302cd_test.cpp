// Behaviour test for 0x004302CD ~_Rb_tree of map<CCharString, long>, linked with the row's own object: the string of every node ends once, every node is given back,
// and the header node last. Nothing is really given back, so nothing freed is read.
#pragma comment(linker, "/alternatename:@Row@8=??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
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
static void* g_log[16]; static int g_n = 0; static bool g_on = false;
extern "C" void __cdecl free(void* p) { if (g_on && g_n < 16) g_log[g_n++] = p; }
extern "C" void __fastcall StringEnd(void* self, int) { if (g_n < 16) g_log[g_n++] = self; }                 // 0x0099EAE0
extern "C" void __fastcall Row(STree* tree, int);
static int At(void* p) { int at = -1; for (int i = 0; i < g_n; ++i) if (g_log[i] == p) { if (at >= 0) return -2; at = i; } return at; }   // -1: not there, -2: twice
int main()
{
    static SNode h, n[4]; static STree tree = { &h, 4, 0 };
    Put(n[0], true, &h, &n[1], &n[2]); Put(n[1], true, &n[0], 0, 0); Put(n[2], true, &n[0], &n[3], 0); Put(n[3], false, &n[2], 0, 0); Put(h, false, &n[0], &n[1], &n[2]);
    g_on = true; Row(&tree, 0); g_on = false;
    NEED(g_n == 9);
    for (int i = 0; i < 4; ++i) { int s = At(&n[i].Item.Key), f = At(&n[i]); NEED(s >= 0 && f == s + 1); }   // the string, then its node
    NEED(At(&h) == 8);
    Put(h, false, 0, &h, &h); tree.Count = 0; g_n = 0;                      // an empty tree: the header only
    g_on = true; Row(&tree, 0); g_on = false;
    NEED(g_n == 1 && g_log[0] == &h);
    return Done("004302cd_TEST PASS");
}
