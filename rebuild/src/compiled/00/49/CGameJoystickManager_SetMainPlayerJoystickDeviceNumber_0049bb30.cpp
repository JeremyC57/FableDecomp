// CGameJoystickManager::SetMainPlayerJoystickDeviceNumber(long device) -- remember the main player's joystick and that it was set explicitly
// Leaf: ?SetMainPlayerJoystickDeviceNumber@CGameJoystickManager@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049BB30, `ret 4`. Name: Ego_r.pdb / FableWin.pdb.
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_MAINPLAYERJOYSTICK
#include "engine/CGameJoystickManager.h"

void CGameJoystickManager::SetMainPlayerJoystickDeviceNumber(long device)
{
    MainPlayerJoystickDeviceNumber = device;
    MainPlayerJoystickDeviceNumberSet = true;
}
