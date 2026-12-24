// Leaf: ?GetSaveSlotFileName@CUserProfileManager@@QBEABVCWideString@@J@Z
// CUserProfileManager::GetSaveSlotFileName(long slot) const -- the name of save game number slot (SaveGameNames, +0xc0)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00407360. Members: Ego_r.pdb order at the retail offsets (engine/CUserProfileManager.h, FABLE_RETAIL_CUSERPROFILEMANAGER_LAYOUT).
#define FABLE_RETAIL_CUSERPROFILEMANAGER_GETSAVESLOTFILENAME_DECL
#define FABLE_RETAIL_CUSERPROFILEMANAGER_LAYOUT
#include "engine/CUserProfileManager.h"

const CWideString& CUserProfileManager::GetSaveSlotFileName(long slot) const
{
    return SaveGameNames[slot];
}
