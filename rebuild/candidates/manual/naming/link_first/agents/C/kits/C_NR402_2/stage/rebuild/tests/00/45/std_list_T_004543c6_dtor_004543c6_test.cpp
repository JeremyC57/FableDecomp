// Behaviour test for 0x004543C6 ~_Rb_tree of map<CCharString, EGameAction>, linked with the row's own object: the nodes are cleared (0x00453630, called once with the
// tree), then the header node is given back, when there is one.
#pragma comment(linker, "/alternatename:@Row@8=??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@QAE@XZ")
#pragma comment(linker, "/alternatename:?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@QAEXXZ=@Clear@8")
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
static void* g_log[8]; static int g_n = 0; static bool g_on = false;
extern "C" void __cdecl free(void* p) { if (g_on && g_n < 8) g_log[g_n++] = p; }
static SNode* g_swap = 0;
extern "C" void __fastcall Clear(STree* tree, int) { if (g_n < 8) g_log[g_n++] = tree; if (g_swap) tree->Header = g_swap; }
extern "C" void __fastcall Row(STree* tree, int);
int main()
{
    static SNode h, h2; static STree tree = { &h, 3, 0 };
    g_on = true; Row(&tree, 0);
    NEED(g_n == 2 && g_log[0] == &tree && g_log[1] == &h);
    g_n = 0; g_swap = &h2; Row(&tree, 0);                                   // the header is read after the clear
    NEED(g_n == 2 && g_log[1] == &h2);
    g_n = 0; g_swap = 0; tree.Header = 0; Row(&tree, 0);                    // no header node: nothing to give back
    NEED(g_n == 1 && g_log[0] == &tree);
    g_on = false;
    return Done("004543c6_TEST PASS");
}
