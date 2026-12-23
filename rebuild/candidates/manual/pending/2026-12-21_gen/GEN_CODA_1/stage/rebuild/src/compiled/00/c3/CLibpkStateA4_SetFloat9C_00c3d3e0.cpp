// CCodaContext::SetMacroFxFactor(float fFactor) -- store the macro effects factor; a change marks the sources for an update
// Leaf: ?SetMacroFxFactor@CCodaContext@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D3E0, 42 bytes, thiscall `ret 4`. Its caller is CODA_SetMacroFXFactor 0x00C33670.
// Name: GameCODA 2.10 SDK CODAApi.lib, CodaContext.obj ?SetMacroFxFactor@CCodaContext@@QAEXM@Z: the same instructions and the same bit 0x800000; its members lie
//   8 bytes further on (m_fMacroFxFactor, m_ffUpdate); one source.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_SETTINGS
#include "engine/CCodaContext.h"

void CCodaContext::SetMacroFxFactor(float fFactor)
{
    if (m_fMacroFxFactor != fFactor) {
        m_fMacroFxFactor = fFactor;
        m_ffUpdate |= 0x800000;
    }
}
