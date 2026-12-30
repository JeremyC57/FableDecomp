// ShowErrorMessage(ERRORMESSAGE_TYPE type) -- shows the message through the one user interface manager
// Leaf: ?ShowErrorMessage@@YIXW4ERRORMESSAGE_TYPE@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0041E61B, 14 bytes.
// Callees: NUISystem::CManager::GetInstance 0x0041E5F2, ShowErrorMessage 0x0041DB84. Callers: CMainGameComponent::Update 0x00418289 and
// CNewFrontendGameComponent::Update 0x0042DC94.
#define FABLE_RETAIL_CMANAGER_SHOWERRORMESSAGE
#include "fable_string.h"
#include "engine/NUISystem_CManager.h"

void FABLE_FASTCALL ShowErrorMessage(ERRORMESSAGE_TYPE type)
{
    NUISystem::CManager::GetInstance()->ShowErrorMessage(type);
}
