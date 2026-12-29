// CSalRenderHrtfSSE2::UpdateFilters(bNew) -- under the lock: sets up the left and right filter from the gains and the directions; bNew takes the other parameter set, and the next Process fades over to it
// Leaf: ?UpdateFilters@CSalRenderHrtfSSE2@@AAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C71120, 225 bytes.
// Name: GameCODA 2.10 SDK, CODAApi.lib SalRenderHrtfMMX.obj, the MMX class's function of this name against Fable.exe: 63 instructions, 58 of them alike in order. Descriptive: SDK 2.10 has no SSE2 class of this family, the names are those of the MMX twin 0x00C70750.
// Callees: EnterCriticalSection / LeaveCriticalSection (CSalMutex, in line), Params3DInit 0x00C70F80.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#define FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE
#include "engine/CSalRenderHrtfSSE2.h"
void CSalRenderHrtfSSE2::UpdateFilters(const bool bNew)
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
