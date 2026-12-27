// NUISystem::CFrontEndManager::DoPressStart() -- "press start": route to profile creation, straight into the only profile, or to the profile menu
// Retail 0x00599D5C, 227 bytes, plain `ret` (Ego_r.pdb ?DoPressStart@CFrontEndManager@NUISystem@@IAEXXZ).
// Body: profiles = GetProfileNames() (0x005955AB, into a local vector<CWideString>); no profiles ->
// GotoNewProfileScreen() (0x00595845). One profile whose save signature checks out (VerifySignatureCached
// 0x005957D9 on CTBaseSingleton<CUserProfileManager>::Get() (0x0040D2A0).GetProfileDir(profiles[0], false) (0x004082D0, a CWideString
// temporary destroyed only when built) -> LoadProfile(profiles[0]) (0x0059899A) and GotoNextScreen(m_mapScreens[0],
// true) (map::operator[] 0x0059B5D7, GotoNextScreen 0x00596763). Otherwise GotoProfileMenu() (0x00597B20) and the
// profile manager re-applies its values (UseNewProfileValues +0x0C = true, then 0x0040BC80). Every path ends by
// handing the frontend's last active joystick (CNewFrontendGameComponent::Get() 0x013B871C, +0x140) to
// CGameJoystickManager::Get() (0x0049BB90).SetMainPlayerJoystickDeviceNumber (0x0049BB30); ~vector<CWideString>
// (0x00412130) closes the function.
// Shape: size TU (`optimize("s")`) with the unwind frame; the single-profile
// test is a named bool, so the GetProfileDir temporary's construction flag sits in a frame word ([ebp-8], zeroed at
// entry) and the result in a frame byte ([ebp-1]); the screen key temporary reuses the dead string slot.
// Layout: m_mapScreens +0x54 as the landed CFrontEndManager rows; CUserProfileManager UseNewProfileValues +0x0C
// (Ego_r.pdb); CNewFrontendGameComponent LastActiveJoystickDeviceNumber at retail +0x140 (Ego_r.pdb +0x148).
// Leaf: ?DoPressStart@CFrontEndManager@NUISystem@@IAEXXZ
// Flags: /O2 /Oy /W3 /GS
// Unit: compiled from the source of 0x00596CCE (ui_frontend_manager.obj), which holds this function (Option S).
#include "../src/compiled/00/59/NUISystemCFrontEndManager_RefreshAvailableProfiles_00596cce.cpp"
