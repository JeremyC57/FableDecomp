// Leaf: ?CaptureBackBufferForUIBackgroundIfNonExistant@CUserProfileManager@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SETTERS
#define FABLE_RETAIL_CUSERPROFILEMANAGER_TARGETINGSTATUS
#define FABLE_RETAIL_UI_BACKGROUND_CAPTURE_PASS33
#include "engine/CUserProfileManager.h"

void CUserProfileManager::CaptureBackBufferForUIBackgroundIfNonExistant()
{
    if (!PBackBufferTexture)
        CaptureBackBufferForUIBackground();
}
