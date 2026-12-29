// CSalRenderHrtfMMX::SetGain(fGain, pMacroFXGain, bNew) -- takes over new gains and updates the filters when one of the three is another
// Leaf: ?SetGain@CSalRenderHrtfMMX@@UAEXMPBM_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C70840, 92 bytes, slot 3 of the class table 0x012BEDCC.
// Name: GameCODA 2.10 SDK, CODAApi.lib SalRenderHrtfMMX.obj, the function of this name against Fable.exe: 29 instructions, all the same.
// Callees: UpdateFilters 0x00C70750.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#include "engine/CSalRenderHrtfMMX.h"
void CSalRenderHrtfMMX::SetGain(float fGain, const float* pMacroFXGain, bool bNew)
{
    if (m_fGain != fGain || m_fMacroFXGain[0] != pMacroFXGain[0] || m_fMacroFXGain[1] != pMacroFXGain[1]) {
        m_fGain = fGain;
        m_fMacroFXGain[0] = pMacroFXGain[0];
        m_fMacroFXGain[1] = pMacroFXGain[1];
        UpdateFilters(bNew);
    }
}
