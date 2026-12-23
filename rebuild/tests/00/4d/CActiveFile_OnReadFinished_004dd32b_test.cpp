// Behaviour test for 0x004DD32B ~_Rb_tree(): frees the three nodes, then the header node, once each; an empty tree frees the header node only.
#include <stdio.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_map.h"
#include "engine/EObjectAugmentationType.h"
#include "engine/CDefString.h"

static int g_armed = 0;
static int g_frees = 0;
static void* g_freed[8];
// Stands for the C runtime's free (0x00BFEA14): counts while armed around the call under test and releases nothing (the nodes are static).
extern "C" void __cdecl free(void* p)
{
    if (g_armed) { if (g_frees < 8) g_freed[g_frees] = p; ++g_frees; }
}
typedef std::_Rb_tree<EObjectAugmentationType, std::pair<EObjectAugmentationType const, CDefString>, std::_Select1st<std::pair<EObjectAugmentationType const, CDefString> >, std::less<EObjectAugmentationType>, std::allocator<std::pair<EObjectAugmentationType const, CDefString> > > CTree;

int main(void)
{
    static std::_Rb_tree_node_base header, root, left, right;
    header._M_parent = &root; header._M_left = &left; header._M_right = &right;
    root._M_parent = &header; root._M_left = &left; root._M_right = &right;
    left._M_parent = &root; right._M_parent = &root;
    void* storage[3] = { &header, (void*)3, 0 };       // the tree is three words: header node, count, comparison
    g_armed = 1;
    ((CTree*)storage)->~CTree();
    g_armed = 0;
    int seen = 0;
    for (int i = 0; i < 3 && i < g_frees; ++i)
        seen |= g_freed[i] == &root ? 1 : g_freed[i] == &left ? 2 : g_freed[i] == &right ? 4 : 8;
    bool ok = sizeof(CTree) == 12 && g_frees == 4 && seen == 7 && g_freed[3] == &header;
    header._M_parent = 0; header._M_left = header._M_right = &header;
    storage[1] = 0;
    g_frees = 0;
    g_armed = 1;
    ((CTree*)storage)->~CTree();
    g_armed = 0;
    ok = ok && g_frees == 1 && g_freed[0] == &header;
    printf(ok ? "OK_004dd32b\n" : "FAIL_004dd32b %d\n", g_frees);
    return ok ? 0 : 1;
}
