// CSalRenderHrtfSSE2::SetGain(fGain, pMacroFXGain, bNew) -- takes over new gains and updates the filters when one of the three is another
// Leaf: ?SetGain@CSalRenderHrtfSSE2@@UAEXMPBM_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C71210, 92 bytes, slot 3 of the class table 0x012BEDE0.
// Name: GameCODA 2.10 SDK, CODAApi.lib SalRenderHrtfMMX.obj, the MMX class's function of this name against Fable.exe: 29 instructions, all the same. Descriptive: SDK 2.10 has no SSE2 class of this family, the names are those of the MMX twin 0x00C70840.
// Callees: UpdateFilters 0x00C71120.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#include "engine/CSalRenderHrtfSSE2.h"
void CSalRenderHrtfSSE2::SetGain(float fGain, const float* pMacroFXGain, bool bNew)
{
    if (m_fGain != fGain || m_fMacroFXGain[0] != pMacroFXGain[0] || m_fMacroFXGain[1] != pMacroFXGain[1]) {
        m_fGain = fGain;
        m_fMacroFXGain[0] = pMacroFXGain[0];
        m_fMacroFXGain[1] = pMacroFXGain[1];
        UpdateFilters(bNew);
    }
}
