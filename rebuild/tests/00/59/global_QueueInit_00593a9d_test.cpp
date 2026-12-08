// Behaviour test for 0x00593A9D: the STLport tree constructor of map<long, NUISystem::CComponent*> (shared stlport/fable_map.h). The header
// node is allocated, coloured red (0), parentless, its left / right linked to itself, and the node count is zero.
// Pass: LISTINIT_00593a9d_PASS
#include <cstdio>
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
typedef std::pair<const long, NUISystem::CComponent*> V;
typedef std::_Rb_tree<long, V, std::_Select1st<V>, std::less<long>, std::allocator<V> > Tree;
int main()
{
    std::less<long> c; std::allocator<V> a;
    Tree* t = new Tree(c, a);
    unsigned char* header = *(unsigned char**)t;
    void** links = (void**)header;
    if (!header || header[0] != 0 || links[1] != 0 || links[2] != header || links[3] != header || t->size() != 0) { std::printf("00593a9d FAIL\n"); return 1; }
    std::printf("LISTINIT_00593a9d_PASS\n");
    return 0;
}
