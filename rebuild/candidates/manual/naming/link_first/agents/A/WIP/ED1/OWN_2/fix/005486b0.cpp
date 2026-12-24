// Leaf: ?GetResolution@CUserProfileManager@@QBEKXZ
// CUserProfileManager::GetResolution() const -- the resolution of the profile in use (+0x104 new, +0x48 old)
// Retail: Fable.exe (TLC, VC7.1) @ 0x005486B0. Members: Ego_r.pdb order at the retail offsets (engine/CUserProfileManager.h, FABLE_RETAIL_CUSERPROFILEMANAGER_LAYOUT).
#define FABLE_RETAIL_CUSERPROFILEMANAGER_GETRESOLUTION_DECL
#define FABLE_RETAIL_CUSERPROFILEMANAGER_LAYOUT
#include "engine/CUserProfileManager.h"

unsigned long CUserProfileManager::GetResolution() const
{
    if (UseNewProfileValues)
        return ResolutionNewProfile;
    return Resolution;
}
