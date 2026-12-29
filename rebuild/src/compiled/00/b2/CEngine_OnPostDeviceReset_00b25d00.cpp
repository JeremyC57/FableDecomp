// private: virtual bool __thiscall CEngine::OnPostDeviceReset(void)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B25D00.
// Leaf: ?OnPostDeviceReset@CEngine@@EAE_NXZ
// The override of CDeviceResetCallback, whose sub-object is at CEngine +0x0C: ecx arrives there, [ecx+0B1h] is EnablePostDeviceReset
// (+0xBD of the engine). When it is clear the function returns true, else it restores the video memory of the components
// (0x00B24500, `this` moved back by 0x0C) and returns whether the result is not 2.
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#include "engine/CEngineInterpolationInfo.h"
#define FABLE_RETAIL_CENGINE_SMARTRESTORECOMPONENTVIDEOMEMORY
#include "engine/CEngine.h"

bool CEngine::OnPostDeviceReset()
{
    if (EnablePostDeviceReset)
        return SmartRestoreComponentVideoMemory() != SMART_RESTORE_COMPONENT_VIDEO_MEMORY_FAILED;
    return true;
}
