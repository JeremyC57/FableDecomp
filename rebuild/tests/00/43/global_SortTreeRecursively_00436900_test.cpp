// Behaviour test for 0x00436900 std::_List_base<CIEngine*>::~_List_base(): frees both nodes and the sentinel, once each.
#include <stdio.h>
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"

static int g_armed = 0;
static int g_frees = 0;
static void* g_freed[8];
// Stands for the C runtime's free (0x00BFEA14): counts while armed around the call under test and releases nothing (the nodes are static).
extern "C" void __cdecl free(void* p)
{
    if (g_armed) { if (g_frees < 8) g_freed[g_frees] = p; ++g_frees; }
}

class CIEngine;
typedef std::_List_base<CIEngine*, std::allocator<CIEngine*> > CEngineListBase;
typedef std::_List_node<CIEngine*> CNode;

int main(void)
{
    static CNode head, a, b;
    head._M_next = &a; a._M_next = &b; b._M_next = &head;
    head._M_prev = &b; b._M_prev = &a; a._M_prev = &head;
    CNode* storage = &head;                     // the list is one word: the sentinel pointer
    g_armed = 1;
    ((CEngineListBase*)&storage)->~CEngineListBase();
    g_armed = 0;
    if (g_frees == 3 && g_freed[0] == &a && g_freed[1] == &b && g_freed[2] == &head && sizeof(CEngineListBase) == 4)
        printf("OK_00436900_3\n");
    else
        printf("FAIL_%d\n", g_frees);
    return 0;
}
