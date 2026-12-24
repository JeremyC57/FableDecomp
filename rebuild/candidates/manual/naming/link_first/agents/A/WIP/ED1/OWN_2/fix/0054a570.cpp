// Leaf: ?GetEffectsDetail@CUserProfileManager@@QBEMXZ
// CUserProfileManager::GetEffectsDetail() const -- the effects detail of the profile in use (+0x124 new, +0x70 old)
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054A570. Members: Ego_r.pdb order at the retail offsets (engine/CUserProfileManager.h, FABLE_RETAIL_CUSERPROFILEMANAGER_LAYOUT).
#define FABLE_RETAIL_CUSERPROFILEMANAGER_GETEFFECTSDETAIL_DECL
#define FABLE_RETAIL_CUSERPROFILEMANAGER_LAYOUT
#include "engine/CUserProfileManager.h"

float CUserProfileManager::GetEffectsDetail() const
{
    if (UseNewProfileValues)
        return EffectsDetailNewProfile;
    return EffectsDetail;
}
