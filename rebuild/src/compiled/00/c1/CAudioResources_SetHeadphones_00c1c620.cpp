// Leaf: ?SetHeadphones@CAudioResources@@QAEX_N@Z
// Flags: /O2 /Oy /W3 /EHsc
#include "libpk/CAudioResources.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundLock;
#define FABLE_RETAIL_CODA_OUTPUT_CONFIG
#include "engine/CodaPositionApi.h"
void CAudioResources::SetHeadphones(bool enabled)
{
    if (Headphones != enabled)
    {
        Headphones = enabled;
        PKCProtectionInstance guard(&g_soundLock);
        CODA_SetOutputConfig(Headphones ? C_OUTPUT_HEADPHONES : C_OUTPUT_STEREO, 0);
        UpdateSourcePositions();
    }
}
