// Behaviour test for 0x005932EA: the STLport tree-base constructor of map<long, NUISystem::CComponent*> (shared stlport/fable_map.h): it
// allocates the 24-byte header node (writable to its last byte) and stores it as the base's only member; the base destructor frees it.
// Pass: ALLOC22_005932ea_PASS
#include <cstdio>
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
typedef std::pair<const long, NUISystem::CComponent*> V;
int main()
{
    if (sizeof(std::_Rb_tree_node<V>) != 0x18) { std::printf("005932ea FAIL\n"); return 1; }
    std::allocator<V> a;
    std::_Rb_tree_base<V, std::allocator<V> >* b = new std::_Rb_tree_base<V, std::allocator<V> >(a);
    unsigned char* header = *(unsigned char**)b;
    if (!header) { std::printf("005932ea FAIL\n"); return 1; }
    header[0x17] = 0x5a;
    delete b;
    std::printf("ALLOC22_005932ea_PASS\n");
    return 0;
}
