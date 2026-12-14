// Leaf: ?HasExplicitMainPlayerJoystickDeviceNumber@CGameJoystickManager@@QBE_NXZ
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_MAINPLAYERJOYSTICK
#define FABLE_RETAIL_FRONTEND_JOYSTICK_PASS33
#include "engine/CGameJoystickManager.h"
bool CGameJoystickManager::HasExplicitMainPlayerJoystickDeviceNumber() const
{
    return MainPlayerJoystickDeviceNumberSet;
}
