// NUISystem::CManager::ClearErrorMessage() -- closes the error message: hides its component and deletes it
// Leaf: ?ClearErrorMessage@CManager@NUISystem@@QAEXXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0041CE6A, 51 bytes.
#define FABLE_RETAIL_CMANAGER_ERRORMESSAGE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CManager.h"
#pragma optimize("s", on)

namespace NUISystem {
void CManager::ClearErrorMessage()
{
    m_bHasErrorMessage = false;
    m_pErrorMessage->ChangeState(0UL);
    delete m_pErrorMessage;
    m_pErrorMessage = 0;
}
}
