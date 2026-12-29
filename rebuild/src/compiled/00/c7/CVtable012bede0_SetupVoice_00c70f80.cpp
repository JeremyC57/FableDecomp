// CSalRenderHrtfSSE2::Params3DInit(pFilter, fGain, pFir) -- sets up one filter: the gains for front and rear in Q15, at most 32767; the delay split at 8 samples; the coefficients scaled by the louder gain, the other one kept as gainAux
// Leaf: ?Params3DInit@CSalRenderHrtfSSE2@@AAEXPAUFilterHrtfSSE2@@MPBUFirFilter@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C70F80, 415 bytes.
// Name: GameCODA 2.10 SDK, CODAApi.lib SalRenderHrtfMMX.obj, the MMX class's function of this name against Fable.exe: 118 instructions, all the same. Descriptive: SDK 2.10 has no SSE2 class of this family, the names are those of the MMX twin 0x00C705B0.
// Callees: the coefficient kernel 0x00C7BA00.
// Retail-asm: 0x00c70f80 uses three bare fistp dword conversions after float stores; ordinary C++ casts call __ftol2 and truncate rather than obey the current x87 rounding mode. Only that original conversion is preserved, C++ reconstructs all surrounding arithmetic/branches.
// Helper: that conversion is FtoL of the shared libpk/FtoL.h (byte-matching path + FABLE_PORTABLE twin), called through sal_round of engine/SalMath.h; the row has no asm of its own.
#define FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#define FABLE_RETAIL_FILTER3D
#include "engine/CSalRenderHrtfSSE2.h"
#include "engine/CSalPlatform.h"   // g_pSal 0x0143BC2C
#include "engine/CSalHrtf.h"       // FirFilter
#include "engine/SalMath.h"        // sal_round: the bare fistp of Fable.exe, in the shared libpk/FtoL.h
void BuildKernelRows8(short const* source, long minor, short* coeffs, long gain);   // 0x00C7BA00

void CSalRenderHrtfSSE2::Params3DInit(FilterHrtfSSE2* pFilter, float fGain, const FirFilter* pFir)
{
    fGain *= m_fGain;
    if (g_pSal->GetSWOutputChannels() >= 4) {
        fGain *= 32767.0f;
        unsigned gainFront = sal_round(fGain * m_fGainFront);
        if (gainFront > 32767)
            gainFront = 32767;
        unsigned gainRear = sal_round(fGain * m_fGainRear);
        if (gainRear > 32767)
            gainRear = 32767;
        pFilter->itd = pFir->timeDelay;
        pFilter->itdMinor = pFilter->itd & 7;
        pFilter->itdMajor = pFilter->itd - pFilter->itdMinor;
        if (pFilter->bReverse) {
            pFilter->bSilent = gainRear == 0;
            if (!pFilter->bSilent)
                pFilter->gainAux = (unsigned short)(gainFront * 32767 / gainRear);
            BuildKernelRows8((const short*)pFir->coeff, pFilter->itdMinor, pFilter->pCoeffs, gainRear);
        } else {
            pFilter->bSilent = gainFront == 0;
            if (!pFilter->bSilent)
                pFilter->gainAux = (unsigned short)(gainRear * 32767 / gainFront);
            BuildKernelRows8((const short*)pFir->coeff, pFilter->itdMinor, pFilter->pCoeffs, gainFront);
        }
    } else {
        fGain *= 32767.0f;
        unsigned gain = sal_round(fGain);
        if (gain > 32767)
            gain = 32767;
        pFilter->itd = pFir->timeDelay;
        pFilter->itdMinor = pFilter->itd & 7;
        pFilter->itdMajor = pFilter->itd - pFilter->itdMinor;
        pFilter->bSilent = gain == 0;
        BuildKernelRows8((const short*)pFir->coeff, pFilter->itdMinor, pFilter->pCoeffs, gain);
    }
}
