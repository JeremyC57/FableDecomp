// CUserProfileManager::IsShowingBuddyNames() const -- the buddy names option: the new profile's value while UseNewProfileValues (+0x0c) is set, else the current one
// Leaf: ?IsShowingBuddyNames@CUserProfileManager@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00548650. Members: +0x32 / +0xf1.
// Name: in FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILEVALUES
#include "engine/CUserProfileManager.h"

bool CUserProfileManager::IsShowingBuddyNames() const
{
    if (UseNewProfileValues)
        return ShowingBuddyNamesNewProfile;
    return ShowingBuddyNames;
}
