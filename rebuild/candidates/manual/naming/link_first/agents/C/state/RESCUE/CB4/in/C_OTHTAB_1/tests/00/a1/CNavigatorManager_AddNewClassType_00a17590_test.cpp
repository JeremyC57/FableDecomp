// 0x00A17590 CNavigatorManager::AddNewClassType, linked against the built function: one call to CClassFactory::AddNewClassType with the same object and argument
#include <stdio.h>
#define FABLE_RETAIL_VT_CNAVIGATORMANAGER
#include "engine/CNavigatorManager.h"
class CClassTypeInit { public: int unused; };
static int g_calls; static const void* g_self; static const void* g_init;
void CClassFactory::AddNewClassType(const CClassTypeInit& init) { ++g_calls; g_self = this; g_init = &init; }
int main()
{
    static unsigned long storage[64];
    CClassTypeInit init;
    CNavigatorManager* manager = (CNavigatorManager*)storage;
    manager->CNavigatorManager::AddNewClassType(init);
    bool ok = g_calls == 1 && g_self == storage && g_init == &init;
    printf("%s_00a17590\n", ok ? "PASS" : "FAIL");
    return ok ? 0 : 1;
}
