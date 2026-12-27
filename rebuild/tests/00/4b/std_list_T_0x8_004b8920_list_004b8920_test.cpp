// Behaviour test for 0x004B8920: the base of an empty list allocates one node that is its own neighbour
#include "../src/compiled/00/4b/std_list_T_0x8_004b8920_list_004b8920.cpp"
#include <stdio.h>
#include <string.h>
static double g_storage[4];

int main()
{
    typedef std::allocator<CIntelligentPointer<CThing> > TAllocator;
    typedef std::_List_base<CIntelligentPointer<CThing>, TAllocator> TBase;
    memset(g_storage, 0xAB, sizeof g_storage);
    TAllocator allocator;
    TBase* base = new (g_storage) TBase(allocator);
    std::_List_node_base* node = *(std::_List_node_base**)base;
    // An empty list is one node that points to itself in both directions; the base is that one pointer.
    bool ok = sizeof(TBase) == 4 && node != 0 && node->_M_next == node && node->_M_prev == node && *((unsigned long*)g_storage + 1) == 0xABABABABUL;
    printf(ok ? "004b8920_TEST PASS\n" : "004b8920_TEST FAIL\n");
    return ok ? 0 : 1;
}
