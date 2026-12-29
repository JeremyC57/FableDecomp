// CUserProfileManager::GetEffectsDetail() const -- the effects detail: the new profile's value while UseNewProfileValues (+0x0c) is set, else the current one
// Leaf: ?GetEffectsDetail@CUserProfileManager@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054A570. Members: +0x70 / +0x124.
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILEVALUES
#include "engine/CUserProfileManager.h"

float CUserProfileManager::GetEffectsDetail() const
{
    if (UseNewProfileValues)
        return EffectsDetailNewProfile;
    return EffectsDetail;
}
