// CSalRenderHrtfSSE2::SetPosition(fAzimuth, fElevation, fBlend, fGain, pMacroFXGain, bNew, bForce) -- looks up the filter pair of the direction, shares the gain out between front and rear by the azimuth and the elevation, and updates the filters when something is another
// Leaf: ?SetPosition@CSalRenderHrtfSSE2@@UAEXMMMMPBM_N1@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C71270, 397 bytes, slot 4 of the class table 0x012BEDE0.
// Name: GameCODA 2.10 SDK, CODAApi.lib SalRenderHrtfMMX.obj, the MMX class's function of this name against Fable.exe: 122 instructions, all the same. Descriptive: SDK 2.10 has no SSE2 class of this family, the names are those of the MMX twin 0x00C708A0.
// Callees: filter3dGetFilterPair 0x00C400D0, UpdateFilters 0x00C71120.
#define FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCONFIG
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#define FABLE_RETAIL_FILTER3D
#include "engine/CSalRenderHrtfSSE2.h"
#include "engine/CSalPlatform.h"   // g_pSal 0x0143BC2C
#include "engine/CSalHrtf.h"       // FirFilter, filter3dGetFilterPair 0x00C400D0
#include <math.h>
#ifdef _MSC_VER
#pragma intrinsic(fabs)
#endif

void CSalRenderHrtfSSE2::SetPosition(float fAzimuth, float fElevation, float fBlend, float fGain, const float* pMacroFXGain, bool bNew, bool bForce)
{
    const FirFilter* pLeft;
    const FirFilter* pRight;
    bool bChanged = false;
    filter3dGetFilterPair(g_pSal->GetSWOutputConfig(), fAzimuth, fElevation, &pLeft, &pRight);
    if (bForce || m_pFilterLeft != pLeft) {
        m_pFilterLeft = pLeft;
        m_pFilterRight = pRight;
        bChanged = true;
    }
    float fFront = ((1.0f - (float)fabs(fElevation) * (1.0f / 90.0f)) * ((float)fabs(fAzimuth) * (1.0f / 90.0f) - 1.0f) + 1.0f) * 0.5f;
    if (fFront < 0.25f)
        fFront = 0.25f;
    else if (fFront > 0.75f)
        fFront = 0.75f;
    if (fBlend < 0.5f)
        fFront = (fFront - 0.5f) * fBlend * 2.0f + 0.5f;
    fFront = (0.75f - fFront) * 2.0f;
    if (bForce || m_fGain != fGain || m_fMacroFXGain[0] != pMacroFXGain[0] || m_fMacroFXGain[1] != pMacroFXGain[1] || m_fGainFront != fFront) {
        m_fGain = fGain;
        m_fMacroFXGain[0] = pMacroFXGain[0];
        m_fMacroFXGain[1] = pMacroFXGain[1];
        m_fGainFront = fFront;
        m_fGainRear = 1.0f - fFront;
        bChanged = true;
    }
    if (bChanged)
        UpdateFilters(bNew);
}
