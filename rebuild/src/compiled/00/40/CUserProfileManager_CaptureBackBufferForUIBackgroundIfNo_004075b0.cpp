//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004075b0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
