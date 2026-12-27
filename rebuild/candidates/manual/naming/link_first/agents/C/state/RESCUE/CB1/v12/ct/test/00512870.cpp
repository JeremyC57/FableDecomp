// Behaviour test for 0x00512870: the base of an empty list allocates one node that is its own neighbour
#include "../src/compiled/00/51/std_list_T_0x8_00512870_list_00512870.cpp"
#include <stdio.h>
#include <string.h>
static double g_storage[4];

int main()
{
    typedef std::allocator<CIntelligentPointer<CThingAICreature> > TAllocator;
    typedef std::_List_base<CIntelligentPointer<CThingAICreature>, TAllocator> TBase;
    memset(g_storage, 0xAB, sizeof g_storage);
    TAllocator allocator;
    TBase* base = new (g_storage) TBase(allocator);
    std::_List_node_base* node = *(std::_List_node_base**)base;
    // An empty list is one node that points to itself in both directions; the base is that one pointer.
    bool ok = sizeof(TBase) == 4 && node != 0 && node->_M_next == node && node->_M_prev == node && *((unsigned long*)g_storage + 1) == 0xABABABABUL;
    printf(ok ? "00512870_TEST PASS\n" : "00512870_TEST FAIL\n");
    return ok ? 0 : 1;
}
