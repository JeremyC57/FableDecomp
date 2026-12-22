// Behaviour test for 0x0065F22C std::_List_base<CIntelligentPointer<CThingTrackNode>, std::allocator<CIntelligentPointer<CThingTrackNode> > >::~_List_base(): the row's defines and includes; clear is out of line in retail
// (0x0065E535) and is supplied here. The destructor runs clear once and then frees the sentinel, if there is one.
#include <stdio.h>
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
class CThingTrackNode;
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
typedef std::_List_base<CIntelligentPointer<CThingTrackNode>, std::allocator<CIntelligentPointer<CThingTrackNode> > > CListBase;

static int g_armed = 0;
static int g_frees = 0;
static void* g_freed = 0;
// Stands for the C runtime's free (0x00BFEA14): records while armed around the call under test and releases nothing.
extern "C" void __cdecl free(void* p)
{
    if (g_armed) { ++g_frees; g_freed = p; }
}

static int g_clears = 0;
static bool g_clear_first = false;
template <> void std::_List_base<CIntelligentPointer<CThingTrackNode>, std::allocator<CIntelligentPointer<CThingTrackNode> > >::clear()
{
    ++g_clears;
    g_clear_first = g_frees == 0;
}

int main(void)
{
    static int sentinel[4];
    void* storage = sentinel;                   // the list is one word: the sentinel pointer
    g_armed = 1;
    ((CListBase*)&storage)->~CListBase();
    bool ok = sizeof(CListBase) == 4 && g_clears == 1 && g_clear_first && g_frees == 1 && g_freed == sentinel;
    storage = 0;                                // no sentinel: nothing to free
    ((CListBase*)&storage)->~CListBase();
    g_armed = 0;
    ok = ok && g_clears == 2 && g_frees == 1;
    if (!ok) { printf("FAIL_0065f22c\n"); return 1; }
    printf("OK_0065f22c\n");
    return 0;
}
