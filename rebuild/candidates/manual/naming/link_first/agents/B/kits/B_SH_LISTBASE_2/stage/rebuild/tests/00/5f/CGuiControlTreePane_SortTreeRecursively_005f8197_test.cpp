// Behaviour test for 0x005F8197 std::_List_base<EHeroAbility>::clear(): frees both nodes, keeps the sentinel and links it to itself; an empty list frees nothing.
#include <stdio.h>
#define FABLE_RETAIL_STLP_LIST
#include "engine/EHeroAbility.h"
#include "stlport/fable_containers.h"

static int g_armed = 0;
static int g_frees = 0;
static void* g_freed[8];
// Stands for the C runtime's free (0x00BFEA14): counts while armed around the call under test and releases nothing (the nodes are static).
extern "C" void __cdecl free(void* p)
{
    if (g_armed) { if (g_frees < 8) g_freed[g_frees] = p; ++g_frees; }
}
typedef std::_List_base<EHeroAbility, std::allocator<EHeroAbility> > CListBase;

int main(void)
{
    static std::_List_node_base head, a, b;
    head._M_next = &a; a._M_next = &b; b._M_next = &head;
    head._M_prev = &b; b._M_prev = &a; a._M_prev = &head;
    std::_List_node_base* storage = &head;      // the list is one word: the sentinel pointer
    g_armed = 1;
    ((CListBase*)&storage)->clear();
    g_armed = 0;
    bool ok = g_frees == 2 && g_freed[0] == &a && g_freed[1] == &b && storage == &head && head._M_next == &head && head._M_prev == &head;
    g_armed = 1;
    ((CListBase*)&storage)->clear();
    g_armed = 0;
    ok = ok && g_frees == 2 && head._M_next == &head && head._M_prev == &head;
    printf(ok ? "PASS_005f8197\n" : "FAIL_%d\n", g_frees);
    return ok ? 0 : 1;
}
