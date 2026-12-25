// CTCCreatureModeManager::CTCCreatureModeManager(CThing& thing) -- CTCBase(thing), empty PModes list and AvailableIdleModes vector, TimeForNextIdleMode = 30 s of frames, then AddMode(0)
// Leaf: ??0CTCCreatureModeManager@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073AF00, 87 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x01268854 (retail RTTI .?AVCTCCreatureModeManager@@).
// Calls: CTCBase::CTCBase(CThing&) 0x00686800, malloc 0x00BFEA0E (the node allocator of the STLport list), __ftol2 0x00BFEA70, CTCCreatureModeManager::AddMode 0x0073AE10.
// Shape: the frame count is converted after the vector's three zero stores, so it is an assignment in the body and not an initialiser.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_IDLEMODES_VECTOR
#define FABLE_RETAIL_VT_CTCCREATUREMODEMANAGER
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCCreatureModeManager.h"

CTCCreatureModeManager::CTCCreatureModeManager(CThing& thing)
    : CTCBase(thing)
{
    TimeForNextIdleMode = (long)(CMainGameComponent::GetConstantFPS() * 30.0f);
    AddMode(0);
}
