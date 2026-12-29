// CUserProfileManager::GetResolution() const -- the screen resolution: the new profile's value while UseNewProfileValues (+0x0c) is set, else the current one
// Leaf: ?GetResolution@CUserProfileManager@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005486B0. Members: +0x48 / +0x104.
// Name: in FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILEVALUES
#include "engine/CUserProfileManager.h"

unsigned long CUserProfileManager::GetResolution() const
{
    if (UseNewProfileValues)
        return ResolutionNewProfile;
    return Resolution;
}
