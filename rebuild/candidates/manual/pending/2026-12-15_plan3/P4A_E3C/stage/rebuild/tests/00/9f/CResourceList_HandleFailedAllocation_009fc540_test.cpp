// Behaviour test for 0x009FC540 CResourceList::HandleFailedAllocation (P4A_E3C): links the row object and calls the member non-virtually on a
// zeroed buffer; whatever size it is given, it must call UnloadNextResource(0) (stubbed here) once and return that call's result.
#include <stdio.h>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_UNLOAD_NEXT_PASS33
#include "engine/CResourceList.h"
static unsigned long g_seen = 0xFFFFFFFFUL;
static int g_calls = 0;
bool CResourceList::UnloadNextResource(unsigned long min_size) { g_seen = min_size; ++g_calls; return g_calls == 1; }
static double g_obj[(sizeof(CResourceList) + 7) / 8];
int main(void)
{
    CResourceList* p = (CResourceList*)g_obj;
    bool a = p->CResourceList::HandleFailedAllocation(1234);
    unsigned long first = g_seen;
    bool b = p->CResourceList::HandleFailedAllocation(5);
    if (a && !b && first == 0 && g_seen == 0 && g_calls == 2) { printf("RB_9fc540_OK\n"); return 0; }
    printf("FAIL_009fc540\n");
    return 1;
}
