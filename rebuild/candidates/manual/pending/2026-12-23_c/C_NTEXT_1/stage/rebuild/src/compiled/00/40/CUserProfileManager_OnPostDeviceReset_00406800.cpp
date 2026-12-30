// CUserProfileManager::OnPostDeviceReset() -- nothing to restore after a device reset: always true
// Leaf: ?OnPostDeviceReset@CUserProfileManager@@MAE_NXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x00406800, 3 bytes.
// Class: the override of CDeviceResetCallback, the second base of the class.
#define FABLE_RETAIL_CUSERPROFILEMANAGER_DEVICERESETCALLBACK
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/CUserProfileManager.h"

bool CUserProfileManager::OnPostDeviceReset()
{
    return true;
}
