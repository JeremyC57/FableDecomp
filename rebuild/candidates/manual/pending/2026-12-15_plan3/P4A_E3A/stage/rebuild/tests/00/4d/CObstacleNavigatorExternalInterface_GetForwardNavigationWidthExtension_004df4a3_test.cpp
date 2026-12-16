// Behaviour test for 0x004DF4A3 CObstacleNavigatorExternalInterface::GetForwardNavigationWidthExtension (P4A_E3A): links the row object and
// calls the member non-virtually on a zeroed buffer (the body does not read `this`); it must return the float at 0x01241D68 (2.5f in retail),
// defined here.
#include <stdio.h>
#include "engine/CObstacleNavigatorExternalInterface.h"
float g_value_01241d68 = 2.5f;
static double g_obj[(sizeof(CObstacleNavigatorExternalInterface) + 7) / 8];
int main(void)
{
    const CObstacleNavigatorExternalInterface* p = (const CObstacleNavigatorExternalInterface*)g_obj;
    float a = p->CObstacleNavigatorExternalInterface::GetForwardNavigationWidthExtension();
    g_value_01241d68 = -1.0f;
    float b = p->CObstacleNavigatorExternalInterface::GetForwardNavigationWidthExtension();
    if (a == 2.5f && b == -1.0f) { printf("PASS_004df4a3\n"); return 0; }
    printf("FAIL_004df4a3\n");
    return 1;
}
