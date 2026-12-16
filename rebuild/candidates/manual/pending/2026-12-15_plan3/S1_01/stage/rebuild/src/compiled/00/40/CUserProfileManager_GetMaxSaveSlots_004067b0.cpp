// CUserProfileManager::GetMaxSaveSlots() const -- the number of manual save slots (50)
// Leaf: ?GetMaxSaveSlots@CUserProfileManager@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004067B0, 6 bytes: `mov eax,32h ; ret`.
// Naming: Ego_r.pdb / FableWin.pdb ?GetMaxSaveSlots@CUserProfileManager@@QBEJXZ, declared by engine/CUserProfileManager.h under
//   FABLE_RETAIL_CUSERPROFILEMANAGER_SAVELIST (out of line at 0x004067B0). Was the propagated stand-in
//   CEngineInternalPrimitiveBase_AddChildPrimitive(CEngineInternalPrimitiveBase*, void*) on an empty local class.
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SAVELIST
#include "fable_string.h"
#include "engine/CDateAndTime.h"
#include "stlport/fable_containers.h"
#include "engine/CUserProfileManager.h"

long CUserProfileManager::GetMaxSaveSlots() const
{
    return 0x32;
}
