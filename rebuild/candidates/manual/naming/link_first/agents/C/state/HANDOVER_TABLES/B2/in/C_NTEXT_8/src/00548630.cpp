// CUserProfileManager::IsUsingHeadPhones() const -- the headphones option: the new profile's value while UseNewProfileValues (+0x0c) is set, else the current one
// Leaf: ?IsUsingHeadPhones@CUserProfileManager@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00548630. Members: +0x30 / +0xf0.
// Name: in FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILEVALUES
#include "engine/CUserProfileManager.h"

bool CUserProfileManager::IsUsingHeadPhones() const
{
    if (UseNewProfileValues)
        return UsingHeadPhonesNewProfile;
    return UsingHeadPhones;
}
