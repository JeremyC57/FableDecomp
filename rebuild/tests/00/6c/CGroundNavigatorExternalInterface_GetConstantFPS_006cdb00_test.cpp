// Behaviour test for 0x006CDB00 CGroundNavigatorExternalInterface::GetConstantFPS (P4A_E3B): links the row object and calls the member
// non-virtually on a zeroed buffer (the body does not read `this`); it must return CMainGameComponent::ConstantFPS, defined here.
#include <stdio.h>
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#include "engine/CMainGameComponent.h"
#include "engine/CGroundNavigatorExternalInterface.h"
long CMainGameComponent::ConstantFPS = 30;
static double g_obj[(sizeof(CGroundNavigatorExternalInterface) + 7) / 8];
int main(void)
{
    const CGroundNavigatorExternalInterface* p = (const CGroundNavigatorExternalInterface*)g_obj;
    long a = p->CGroundNavigatorExternalInterface::GetConstantFPS();
    if (a == 30 && a == CMainGameComponent::GetConstantFPS()) { printf("PASS_006cdb00\n"); return 0; }
    printf("FAIL_006cdb00\n");
    return 1;
}
