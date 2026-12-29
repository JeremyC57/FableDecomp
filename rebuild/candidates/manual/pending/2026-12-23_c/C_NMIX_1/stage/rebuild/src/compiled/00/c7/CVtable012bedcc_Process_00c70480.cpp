// CSalRenderHrtfMMX::Process(pSrc, ppDst) -- takes in 128 samples and mixes the left filter into outputs 0 and 2, the right one into 1 and 3; after an update the old filters fade out and the new ones in; then keeps the last 64 samples as history
// Leaf: ?Process@CSalRenderHrtfMMX@@UAEXPBFAAY03PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C70480, 294 bytes, slot 2 of the class table 0x012BEDCC.
// Name: GameCODA 2.10 SDK, CODAApi.lib SalRenderHrtfMMX.obj, the function of this name against Fable.exe: 94 instructions, 88 of them alike in order.
// Callees: EnterCriticalSection / LeaveCriticalSection (CSalMutex, in line), HrtfFadeOut 0x00C702E0, HrtfFadeIn 0x00C70240, Hrtf 0x00C70390, mmxMemcpy128 0x00C70040.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#define FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE
#include "engine/CSalRenderHrtfMMX.h"
#include <string.h>
#ifdef _MSC_VER
#pragma intrinsic(memcpy)
#endif
void FABLE_CDECL mmxMemcpy128(void* dst, const void* src);   // 0x00C70040

void CSalRenderHrtfMMX::Process(const short* pSrc, int*(&ppDst)[4])
{
    memcpy(m_pAudio, pSrc, 128 * sizeof(short));
    m_mutexUpdate.Enter();
    if (m_bUpdate) {
        m_bUpdate = false;
        HrtfFadeOut(m_pAudio, &m_pParamsCurrent->left, ppDst[0], ppDst[2]);
        HrtfFadeOut(m_pAudio, &m_pParamsCurrent->right, ppDst[1], ppDst[3]);
        ParamsHrtfMMX* pParams = m_pParamsCurrent;
        m_pParamsCurrent = m_pParamsNew;
        m_pParamsNew = pParams;
        HrtfFadeIn(m_pAudio, &m_pParamsCurrent->left, ppDst[0], ppDst[2]);
        HrtfFadeIn(m_pAudio, &m_pParamsCurrent->right, ppDst[1], ppDst[3]);
    } else {
        Hrtf(m_pAudio, 32, &m_pParamsCurrent->left, ppDst[0], ppDst[2]);
        Hrtf(m_pAudio, 32, &m_pParamsCurrent->right, ppDst[1], ppDst[3]);
    }
    m_mutexUpdate.Leave();
    mmxMemcpy128(m_pAudio - 64, m_pAudio + 64);
}
