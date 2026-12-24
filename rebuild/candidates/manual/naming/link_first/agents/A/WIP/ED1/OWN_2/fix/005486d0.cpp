// Leaf: ?GetRefreshRate@CUserProfileManager@@QBEKXZ
// CUserProfileManager::GetRefreshRate() const -- the refresh rate of the profile in use (+0x108 new, +0x4c old)
// Retail: Fable.exe (TLC, VC7.1) @ 0x005486D0. Members: Ego_r.pdb order at the retail offsets (engine/CUserProfileManager.h, FABLE_RETAIL_CUSERPROFILEMANAGER_LAYOUT).
#define FABLE_RETAIL_CUSERPROFILEMANAGER_GETREFRESHRATE_DECL
#define FABLE_RETAIL_CUSERPROFILEMANAGER_LAYOUT
#include "engine/CUserProfileManager.h"

unsigned long CUserProfileManager::GetRefreshRate() const
{
    if (UseNewProfileValues)
        return RefreshRateNewProfile;
    return RefreshRate;
}
