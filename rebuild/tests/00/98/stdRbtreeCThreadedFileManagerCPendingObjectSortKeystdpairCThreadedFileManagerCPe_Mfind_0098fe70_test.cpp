// Links the row's object: the tree of the pending file objects, _M_find(key). Expected for every set of 12 objects, in four forms of the tree: the node of the object, else the header. The order is: place of the file on the disc, number of the object, address of the object, all unsigned.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" void* __fastcall Row(const void* self, int, void* const& key);
#pragma comment(linker, "/alternatename:@Row@12=??$_M_find@VCPendingObjectSortKey@CThreadedFileManager@@@?$_Rb_tree@VCPendingObjectSortKey@CThreadedFileManager@@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@U?$_Select1st@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@U?$less@VCPendingObjectSortKey@CThreadedFileManager@@@4@V?$allocator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@1@ABVCPendingObjectSortKey@CThreadedFileManager@@@Z")
struct Node { long Color; Node *Parent, *Left, *Right; void* Object; void* Value; };
static char g_files[3][0x20], g_objects[12][0x30]; static int g_skew; static Node g_nodes[12], g_header; static int g_in[12];
static int Skew(int n) { return g_skew == 0 ? n / 2 : g_skew == 1 ? 0 : g_skew == 2 ? n - 1 : (n * 7 + 3) % n; }
static Node* Build(int first, int last) { if (first >= last) return 0; int m = first + Skew(last - first); Node* n = &g_nodes[m]; n->Object = g_objects[g_in[m]]; n->Value = 0; n->Left = Build(first, m); n->Right = Build(m + 1, last); return n; }
int main()
{
    int bits, i, n; for (i = 0; i < 3; ++i) At<unsigned long>(g_files[i], 0x14) = i < 2 ? 5 : 0x80000005u;                 // two files at the same place
    for (i = 0; i < 12; ++i) { At<void*>(g_objects[i], 0x28) = g_files[i < 6 ? i % 2 : 2]; At<unsigned long>(g_objects[i], 4) = i % 6 < 2 ? 0 : i % 6 < 4 ? 9 : 0x80000009u; }
    for (g_skew = 0; g_skew < 4; ++g_skew) for (bits = 0; bits < 4096; bits += g_skew ? 5 : 1) {
        for (n = i = 0; i < 12; ++i) if (bits >> i & 1) g_in[n++] = i; std::memset(g_nodes, 0, sizeof g_nodes); g_header.Object = (void*)1; g_header.Parent = Build(0, n); struct { Node* Header; long Count; } tree = { &g_header, n };
        for (i = 0; i < 12; ++i) { void* want = &g_header; for (int k = 0; k < n; ++k) if (g_in[k] == i) want = &g_nodes[k]; void* key = g_objects[i]; CHECK(Row(&tree, 0, key) == want); }
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0098fe70_TEST PASS\n");
    return 0;
}
// Everything else that the object names: never reached.
#pragma comment(linker, "/alternatename:?_M_lower_bound@?$_Rb_tree@VCPendingObjectSortKey@CThreadedFileManager@@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@U?$_Select1st@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@U?$less@VCPendingObjectSortKey@CThreadedFileManager@@@4@V?$allocator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@2@ABVCPendingObjectSortKey@CThreadedFileManager@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?_M_upper_bound@?$_Rb_tree@VCPendingObjectSortKey@CThreadedFileManager@@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@U?$_Select1st@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@U?$less@VCPendingObjectSortKey@CThreadedFileManager@@@4@V?$allocator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@2@ABVCPendingObjectSortKey@CThreadedFileManager@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?erase@?$_Rb_tree@VCPendingObjectSortKey@CThreadedFileManager@@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@U?$_Select1st@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@U?$less@VCPendingObjectSortKey@CThreadedFileManager@@@4@V?$allocator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@2@@2@0@Z=_Unexpected")
