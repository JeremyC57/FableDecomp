// CUserProfileManager::SetDefaultValuesGameplay(): the gameplay options back to their defaults, then ApplyValues 0x00407370 (tail call)
// Leaf: ?SetDefaultValuesGameplay@CUserProfileManager@@QAEXXZ
#define FABLE_RETAIL_CUSERPROFILEMANAGER_OPTIONVALUES
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SETTERS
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
