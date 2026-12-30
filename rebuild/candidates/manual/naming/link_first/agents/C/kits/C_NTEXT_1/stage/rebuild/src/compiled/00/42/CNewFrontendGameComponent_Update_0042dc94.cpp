// CNewFrontendGameComponent::Update() -- one step of the front end, at most 0.1 seconds, with the message for a controller that is gone
// Leaf: ?Update@CNewFrontendGameComponent@@AAEXXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0042DC94, 148 bytes.
// Callees: IsControllerDisconnected 0x0042DC63, NUISystem::CFrontEndManager::CanStartAttractMode 0x00595A03 and Update 0x00599E3F,
// NUISystem::CManager::GetInstance 0x0041E5F2 and ClearErrorMessage 0x0041CE6A, ShowErrorMessage 0x0041E61B.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_RUN
#define FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_FILENAMES_FILETIMES
#define FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_CTOR_DTOR
#define FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_ISCONTROLLERDISCONNECTED
#define FABLE_RETAIL_CMANAGER_ERRORMESSAGE
#define FABLE_RETAIL_CMANAGER_ERRORMESSAGE_ENUMERATORS
#define FABLE_RETAIL_CFRONTENDMANAGER
#define FABLE_RETAIL_CFRONTENDMANAGER_RUN
#define FABLE_RETAIL_CFRONTENDMANAGER_UPDATE
#include "fable_string.h"
#include "engine/CNewFrontendGameComponent.h"
#include "engine/CFrontEndManager.h"
#include "engine/NUISystem_CManager.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

double FABLE_FASTCALL GFGetTime();                          // 0x009E1BC0

void CNewFrontendGameComponent::Update()
{
    float dt = (float)(GFGetTime() - m_fLastRealUpdateTime);
    if (dt > 0.1f)
        dt = 0.1f;
    if (IsControllerDisconnected() && !m_pFrontEndManager->CanStartAttractMode()) {
        if (!NUISystem::CManager::GetInstance()->HasErrorMessage())
            ShowErrorMessage(EMT_CONTROLLER_DISCONNECT);
    } else if (NUISystem::CManager::GetInstance()->HasErrorMessage()) {
        NUISystem::CManager::GetInstance()->ClearErrorMessage();
    }
    m_pFrontEndManager->Update(dt);
    m_fLastRealUpdateTime = GFGetTime();
}
