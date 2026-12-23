// Behaviour test for 0x0065F300 std::_List_base<CIntelligentPointer<CThingMarker> >::~_List_base(): one call of clear(), then one free of the sentinel; no free for a null sentinel.
#include <stdio.h>
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
class CThingMarker;
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"

static int g_armed = 0, g_frees = 0, g_clears = 0, g_clear_after_free = 0;
static void* g_freed = 0;
static void* g_cleared = 0;
// Stands for the C runtime's free (0x00BFEA14): counts while armed and releases nothing (the node is static).
extern "C" void __cdecl free(void* p)
{
    if (g_armed) { g_freed = p; ++g_frees; }
}
typedef std::_List_base<CIntelligentPointer<CThingMarker>, std::allocator<CIntelligentPointer<CThingMarker> > > CListBase;
template<> void std::_List_base<CIntelligentPointer<CThingMarker>, std::allocator<CIntelligentPointer<CThingMarker> > >::clear() { ++g_clears; g_cleared = this; if (g_frees) g_clear_after_free = 1; }

int main(void)
{
    static std::_List_node_base head;
    head._M_next = head._M_prev = &head;
    std::_List_node_base* storage = &head;      // the list is one word: the sentinel pointer
    g_armed = 1;
    ((CListBase*)&storage)->~CListBase();
    g_armed = 0;
    bool ok = g_clears == 1 && g_cleared == &storage && g_frees == 1 && g_freed == &head && !g_clear_after_free && sizeof(CListBase) == 4;
    storage = 0; g_clears = g_frees = 0;
    g_armed = 1;
    ((CListBase*)&storage)->~CListBase();
    g_armed = 0;
    ok = ok && g_clears == 1 && g_frees == 0;
    printf(ok ? "OK_0065f300\n" : "FAIL_%d_%d\n", g_clears, g_frees);
    return ok ? 0 : 1;
}
