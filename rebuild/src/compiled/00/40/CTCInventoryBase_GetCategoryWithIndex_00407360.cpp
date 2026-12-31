// CUserProfileManager::GetSaveSlotFileName(long) const: the file name of a save slot, by reference
// Leaf: ?GetSaveSlotFileName@CUserProfileManager@@QBEABVCWideString@@J@Z
#define FABLE_RETAIL_CUSERPROFILEMANAGER_OPTIONVALUES
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SAVELIST
#include "engine/CUserProfileManager.h"
const CWideString& CUserProfileManager::GetSaveSlotFileName(long slot) const
{
    return SaveGameNames[slot];
}
