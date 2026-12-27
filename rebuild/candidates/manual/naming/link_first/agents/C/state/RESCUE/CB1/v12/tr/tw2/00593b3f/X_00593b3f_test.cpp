// Behaviour test for 0x00593B3F, the tree constructor of map<CDateAndTime, CWideString>, linked with the row's object.
// malloc and free are the test's own, so the number and the size of the allocations are seen.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node { unsigned long color; Node* parent; Node* left; Node* right; };   // _Rb_tree_node_base; color is the first byte only
struct Tree { Node* header; unsigned long count; unsigned long compare; };

static unsigned long g_block[32];
static unsigned long g_pool[0x4000];
static size_t g_used = 0, g_size = 0;
static int g_watch = 0, g_allocations = 0, g_frees = 0;

extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { ++g_allocations; g_size = size; return g_block; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;               // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" void __cdecl free(void*) { if (g_watch) ++g_frees; }

extern "C" Tree* __fastcall Construct(Tree* self, void*, const void*, const void*);
#pragma comment(linker, "/alternatename:@Construct@16=??0?$_Rb_tree@VCDateAndTime@@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@U?$_Select1st@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@U?$less@VCDateAndTime@@@3@V?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@@std@@QAE@ABU?$less@VCDateAndTime@@@1@ABV?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@1@@Z")

static int Fail(const char* what) { printf("FAIL %s\n", what); return 1; }

int main()
{
    static unsigned long before[32];
    static const char g_empty = 0;
    memset(g_block, 0x5a, sizeof g_block); memcpy(before, g_block, sizeof before);
    Tree tree = { (Node*)1, 0x11111111, 0x22222222 };
    g_watch = 1;
    Tree* result = Construct(&tree, 0, &g_empty, &g_empty);
    g_watch = 0;
    if (result != &tree) return Fail("result");
    if (g_allocations != 1 || g_frees != 0) return Fail("number of allocations");
    if (g_size != 0x30) return Fail("size of the node");
    if (tree.header != (Node*)g_block) return Fail("header");
    if (tree.count != 0) return Fail("count");
    Node* node = tree.header;
    if (*(unsigned char*)node != 0) return Fail("the header is not red");
    if (node->parent != 0 || node->left != node || node->right != node) return Fail("links of the empty tree");
    if (memcmp(g_block + 4, before + 4, sizeof before - 16) != 0) return Fail("write behind the links");
    if ((tree.compare & 0xffffff00) != 0x22222200) return Fail("write behind the tree");
    printf("LISTINIT_00593b3f_PASS\n");
    return 0;
}

// The other functions of the object do not run here; what they call ends the test.
extern "C" void __cdecl NotReached() { printf("FAIL a function outside the test was called\n"); fflush(stdout); exit(16); }
void __cdecl operator delete(void*) { NotReached(); }   // defined here: the library has one too, so /alternatename would not be taken
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_NotReached")
