// Behaviour test for 0x004DB72D: the base of an empty list allocates one node that is its own neighbour
#include "../src/compiled/00/4d/global_ListNodeInitSelfLinked14_004db72d.cpp"
#include <stdio.h>
#include <string.h>
static double g_storage[4];

int main()
{
    typedef std::allocator<std::pair<CIntelligentPointer<CThing>, long> > TAllocator;
    typedef std::_List_base<std::pair<CIntelligentPointer<CThing>, long>, TAllocator> TBase;
    memset(g_storage, 0xAB, sizeof g_storage);
    TAllocator allocator;
    TBase* base = new (g_storage) TBase(allocator);
    std::_List_node_base* node = *(std::_List_node_base**)base;
    // An empty list is one node that points to itself in both directions; the base is that one pointer.
    bool ok = sizeof(TBase) == 4 && node != 0 && node->_M_next == node && node->_M_prev == node && *((unsigned long*)g_storage + 1) == 0xABABABABUL;
    printf(ok ? "CIRCULARINIT_004db72d_PASS\n" : "004db72d_TEST FAIL\n");
    return ok ? 0 : 1;
}
