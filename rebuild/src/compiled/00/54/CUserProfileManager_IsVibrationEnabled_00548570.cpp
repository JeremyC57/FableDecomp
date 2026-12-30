// CUserProfileManager::IsVibrationEnabled() const -- the controller vibration option: the new profile's value while UseNewProfileValues (+0x0c) is set, else the current one
// Leaf: ?IsVibrationEnabled@CUserProfileManager@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00548570. Members: +0x0e / +0xce.
// Name: in FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILEVALUES
#include "engine/CUserProfileManager.h"

bool CUserProfileManager::IsVibrationEnabled() const
{
    if (UseNewProfileValues)
        return VibrationEnabledNewProfile;
    return VibrationEnabled;
}
