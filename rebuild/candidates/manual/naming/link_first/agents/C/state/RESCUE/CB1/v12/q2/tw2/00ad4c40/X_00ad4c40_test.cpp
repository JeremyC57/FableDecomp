// Behaviour test for 0x00AD4C40, CUniqueVertex::CUniqueVertex(), linked with the row's object: two header nodes of 0x14 bytes, each an empty red tree
// whose left and right are the node itself, both counts 0; Exists, the unused bytes and the nodes' values stay as they were; it returns this.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int Fail(const char* what) { printf("FAIL %s\n", what); return 1; }
static int g_watch = 0, g_calls = 0, g_wrong = 0; static size_t g_used = 0;
static unsigned long g_pool[0x4000];
struct Node { unsigned char colour, pad[3]; Node* parent; Node* left; Node* right; unsigned long value; };
struct Record { unsigned char exists, pad[3]; Node* header1; unsigned long count1, compare1; Node* header2; unsigned long count2, compare2; };
static Node g_node[2];
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { if (size != 0x14 || g_calls >= 2) { ++g_wrong; return g_node; } return &g_node[g_calls++]; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;           // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" void __cdecl free(void*) { if (g_watch) ++g_wrong; }
extern "C" void __cdecl Never() { ++g_wrong; }                                 // functions that the object names, but that the constructor does not reach
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@KKU?$_Identity@K@std@@U?$less@K@2@V?$allocator@K@2@@std@@AAEXPAU?$_Rb_tree_node@K@2@@Z=_Never")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCUniqueVertex@QuadricOptimiserInternals@@V?$allocator@VCUniqueVertex@QuadricOptimiserInternals@@@std@@@std@@QAEXIABVCUniqueVertex@QuadricOptimiserInternals@@@Z=_Never")
#pragma comment(linker, "/alternatename:??1CUniqueVertex@QuadricOptimiserInternals@@QAE@XZ=_Never")
extern "C" Record* __fastcall Make(Record* self);
#pragma comment(linker, "/alternatename:@Make@4=??0CUniqueVertex@QuadricOptimiserInternals@@QAE@XZ")
static int Empty(const Node* n) { return n->colour == 0 && n->parent == 0 && n->left == n && n->right == n && n->value == 0x5a5a5a5a && n->pad[0] == 0x5a; }

int main()
{
    Record r[2]; memset(r, 0x5a, sizeof r); memset(g_node, 0x5a, sizeof g_node);
    g_watch = 1; Record* p = Make(r); g_watch = 0;
    if (p != r) return Fail("the result");
    if (g_calls != 2 || g_wrong) return Fail("the calls of the allocator");
    if (r[0].header1 != &g_node[0] || r[0].header2 != &g_node[1]) return Fail("the headers");
    if (!Empty(&g_node[0]) || !Empty(&g_node[1])) return Fail("the empty trees");
    if (r[0].count1 != 0 || r[0].count2 != 0) return Fail("the counts");
    if (r[0].exists != 0x5a || r[1].exists != 0x5a || r[1].count1 != 0x5a5a5a5a) return Fail("a byte that is not its own");
    printf("00ad4c40_TEST PASS\n");
    return 0;
}
