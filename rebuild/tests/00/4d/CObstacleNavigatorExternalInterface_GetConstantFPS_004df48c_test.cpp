// Behaviour test for 0x004DF48C CObstacleNavigatorExternalInterface::GetConstantFPS (P4A_E3A): links the row object and calls the member
// non-virtually on a zeroed buffer (the body does not read `this`); it must return CMainGameComponent::ConstantFPS, defined here.
#include <stdio.h>
#include "engine/CMainGameComponent.h"
#include "engine/CObstacleNavigatorExternalInterface.h"
long CMainGameComponent::ConstantFPS = 30;
static double g_obj[(sizeof(CObstacleNavigatorExternalInterface) + 7) / 8];
int main(void)
{
    const CObstacleNavigatorExternalInterface* p = (const CObstacleNavigatorExternalInterface*)g_obj;
    long a = p->CObstacleNavigatorExternalInterface::GetConstantFPS();
    if (a == 30 && a == CMainGameComponent::GetConstantFPS()) { printf("PASS_004df48c\n"); return 0; }
    printf("FAIL_004df48c\n");
    return 1;
}
