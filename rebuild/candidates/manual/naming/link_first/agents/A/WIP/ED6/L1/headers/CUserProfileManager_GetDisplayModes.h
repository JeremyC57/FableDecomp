#ifndef FABLE_ENGINE_CUSERPROFILEMANAGER_GETDISPLAYMODES_H
#define FABLE_ENGINE_CUSERPROFILEMANAGER_GETDISPLAYMODES_H
// The one body of ?GetDisplayModes@CUserProfileManager@@QBE.. 0x00406880 (class: fable_user_profile.h). In retail it is an ordinary function of
// user_profile_manager.cpp, lines 3450-3452 in FableWin.pdb and Ego_r.pdb. Four functions of the same file have it in place: 0x004093E0, 0x00409B70,
// 0x0040A7F0 and 0x0040C790. Their rows are units of their own here, so the body stands in this header and is inline; it is an ordinary function
// again when the rows of the file are one unit.
#include "fable_user_profile.h"
inline const std::vector<CDisplayModeDesc>& CUserProfileManager::GetDisplayModes() const
{
    return DisplayModes;
}
#endif
