// Behaviour test for 0x004E1B46: the constructor of the list makes an empty list and returns it. The row's own file is the
// constructor of CTCDExplosiveTrail with its class table; the test makes the same list from the same shared headers instead.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
class CThing;
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include <stdio.h>
#include <string.h>
static double g_storage[4];

int main()
{
    typedef std::pair<CIntelligentPointer<CThing>, long> TValue;
    typedef std::list<TValue, std::allocator<TValue> > TList;
    memset(g_storage, 0xAB, sizeof g_storage);
    std::allocator<TValue> allocator;
    TList* list = new (g_storage) TList(allocator);
    std::_List_node_base* node = *(std::_List_node_base**)g_storage;
    // An empty list is one node that points to itself in both directions; the list is that one pointer.
    bool ok = sizeof(TList) == 4 && list == (TList*)g_storage && node != 0 && node->_M_next == node && node->_M_prev == node && *((unsigned long*)g_storage + 1) == 0xABABABABUL;
    printf(ok ? "004e1b46_TEST PASS\n" : "004e1b46_TEST FAIL\n");
    return ok ? 0 : 1;
}
