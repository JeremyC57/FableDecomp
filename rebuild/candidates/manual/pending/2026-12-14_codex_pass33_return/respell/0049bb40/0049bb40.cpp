// Leaf: ?GetMainPlayerJoystickDeviceNumber@CGameJoystickManager@@QBEJXZ
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_MAINPLAYERJOYSTICK
#define FABLE_RETAIL_FRONTEND_JOYSTICK_PASS33
#include "engine/CGameJoystickManager.h"
long CGameJoystickManager::GetMainPlayerJoystickDeviceNumber() const
{
    return MainPlayerJoystickDeviceNumber;
}
