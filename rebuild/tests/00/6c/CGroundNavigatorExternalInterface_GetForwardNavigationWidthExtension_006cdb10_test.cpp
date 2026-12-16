// Behaviour test for 0x006CDB10 CGroundNavigatorExternalInterface::GetForwardNavigationWidthExtension (P4A_E3B): links the row object and
// calls the member non-virtually on a zeroed buffer (the body does not read `this`); it must return the float at 0x01241D68 (2.5f in retail),
// defined here.
#include <stdio.h>
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#include "engine/CGroundNavigatorExternalInterface.h"
float g_value_01241d68 = 2.5f;
static double g_obj[(sizeof(CGroundNavigatorExternalInterface) + 7) / 8];
int main(void)
{
    const CGroundNavigatorExternalInterface* p = (const CGroundNavigatorExternalInterface*)g_obj;
    float a = p->CGroundNavigatorExternalInterface::GetForwardNavigationWidthExtension();
    g_value_01241d68 = -1.0f;
    float b = p->CGroundNavigatorExternalInterface::GetForwardNavigationWidthExtension();
    if (a == 2.5f && b == -1.0f) { printf("PASS_006cdb10\n"); return 0; }
    printf("FAIL_006cdb10\n");
    return 1;
}
