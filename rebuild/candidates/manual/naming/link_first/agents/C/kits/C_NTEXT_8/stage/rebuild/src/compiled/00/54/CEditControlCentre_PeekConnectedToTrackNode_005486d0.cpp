// CUserProfileManager::GetRefreshRate() const -- the refresh rate: the new profile's value while UseNewProfileValues (+0x0c) is set, else the current one
// Leaf: ?GetRefreshRate@CUserProfileManager@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005486D0. Members: +0x4c / +0x108.
// Name: in FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILEVALUES
#include "engine/CUserProfileManager.h"

unsigned long CUserProfileManager::GetRefreshRate() const
{
    if (UseNewProfileValues)
        return RefreshRateNewProfile;
    return RefreshRate;
}
