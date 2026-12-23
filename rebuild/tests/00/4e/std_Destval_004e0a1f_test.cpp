// Behaviour test for 0x004E0A1F CFireEffectCreationSet::~CFireEffectCreationSet(): the empty map at +0x08 frees its header node, then the base destructor runs once.
#include <stdio.h>
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_COMPARE_FRIEND
#include "engine/CFireEffectCreationSet.h"

static int g_armed = 0;
static int g_frees = 0;
static void* g_freed[8];
// Stands for the C runtime's free (0x00BFEA14): counts while armed around the call under test and releases nothing (the nodes are static).
extern "C" void __cdecl free(void* p)
{
    if (g_armed) { if (g_frees < 8) g_freed[g_frees] = p; ++g_frees; }
}
static int g_base = 0;
// Stands for ~CInitBaseClass 0x0099A410 and ~CBaseClass 0x0099A2E0.
CBaseClass::~CBaseClass() { }
CInitBaseClass::~CInitBaseClass() { ++g_base; }

int main(void)
{
    static std::_Rb_tree_node_base header;
    header._M_left = header._M_right = &header;
    void* storage[5] = { 0, 0, &header, 0, 0 };
    g_armed = 1;
    ((CFireEffectCreationSet*)storage)->CFireEffectCreationSet::~CFireEffectCreationSet();
    g_armed = 0;
    bool ok = sizeof(CFireEffectCreationSet) == 20 && g_base == 1 && g_frees == 1 && g_freed[0] == &header;
    printf(ok ? "DESTVAL_004e0a1f_OK\n" : "FAIL_004e0a1f %d\n", g_frees);
    return ok ? 0 : 1;
}
