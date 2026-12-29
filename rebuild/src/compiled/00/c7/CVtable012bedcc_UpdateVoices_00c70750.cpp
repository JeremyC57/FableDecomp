// CSalRenderHrtfMMX::UpdateFilters(bNew) -- under the lock: sets up the left and right filter from the gains and the directions; bNew takes the other parameter set, and the next Process fades over to it
// Leaf: ?UpdateFilters@CSalRenderHrtfMMX@@AAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C70750, 225 bytes.
// Name: GameCODA 2.10 SDK, CODAApi.lib SalRenderHrtfMMX.obj, the function of this name against Fable.exe: 63 instructions, 58 of them alike in order.
// Callees: EnterCriticalSection / LeaveCriticalSection (CSalMutex, in line), Params3DInit 0x00C705B0.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#define FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE
#include "engine/CSalRenderHrtfMMX.h"
void CSalRenderHrtfMMX::UpdateFilters(const bool bNew)
{
    m_mutexUpdate.Enter();
    m_bUpdate = bNew;
    if (bNew) {
        m_pParamsNew->left.bReverse = m_pParamsNew->right.bReverse = m_fGainRear > m_fGainFront;
        Params3DInit(&m_pParamsNew->left, m_fMacroFXGain[0], m_pFilterLeft);
        Params3DInit(&m_pParamsNew->right, m_fMacroFXGain[1], m_pFilterRight);
    } else {
        m_pParamsCurrent->left.bReverse = m_pParamsCurrent->right.bReverse = m_fGainRear > m_fGainFront;
        Params3DInit(&m_pParamsCurrent->left, m_fMacroFXGain[0], m_pFilterLeft);
        Params3DInit(&m_pParamsCurrent->right, m_fMacroFXGain[1], m_pFilterRight);
    }
    m_mutexUpdate.Leave();
}
