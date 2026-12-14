//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0049bb50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?HasExplicitMainPlayerJoystickDeviceNumber@CGameJoystickManager@@QBE_NXZ
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_MAINPLAYERJOYSTICK
#define FABLE_RETAIL_FRONTEND_JOYSTICK_PASS33
#include "engine/CGameJoystickManager.h"
bool CGameJoystickManager::HasExplicitMainPlayerJoystickDeviceNumber() const
{
    return MainPlayerJoystickDeviceNumberSet;
}
