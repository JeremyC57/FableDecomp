// Leaf: ?SetDefaultValuesGameplay@CUserProfileManager@@QAEXXZ
// CUserProfileManager::SetDefaultValuesGameplay() -- puts the gameplay options back to their default values, then ApplyValues() @ 0x00407370
// Retail: Fable.exe (TLC, VC7.1) @ 0x00408360. Members: Ego_r.pdb order at the retail offsets (engine/CUserProfileManager.h, FABLE_RETAIL_CUSERPROFILEMANAGER_LAYOUT).
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SETDEFAULTVALUESGAMEPLAY_DECL
#define FABLE_RETAIL_CUSERPROFILEMANAGER_LAYOUT
#include "engine/CUserProfileManager.h"

void CUserProfileManager::SetDefaultValuesGameplay()
{
    SubtitlingEnabled = true;
    VibrationEnabled = true;
    CameraXYInverted = false;
    CameraYZInverted = false;
    CameraFPBowXYInverted = false;
    CameraFPBowYZInverted = false;
    CameraPCBowXYInverted = false;
    CameraPCBowYZInverted = false;
    CameraPCViewHeroXYInverted = false;
    CameraPCViewHeroYZInverted = false;
    TutorialSystemEnabled = true;
    GuildMasterEnabled = true;
    HUDTooltipEnabled = true;
    ShowingBuddyNames = false;
    HUDAlpha = 1.0f;
    ShowTargetingStatus = true;
    CameraResetting = true;
    CameraSensitivity = 0.5f;
    ApplyValues();
}
