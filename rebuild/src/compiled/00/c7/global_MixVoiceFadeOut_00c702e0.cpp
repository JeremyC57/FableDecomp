// CSalRenderHrtfMMX::HrtfFadeOut(pSrc, pFilter, pDstFront, pDstRear) -- as HrtfFadeIn, with the gain falling from 0x7FFF by 0x100 a step
// Leaf: ?HrtfFadeOut@CSalRenderHrtfMMX@@CAXPBFPBUFilterHrtfMMX@@PAH2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C702E0, 163 bytes.
// Name: GameCODA 2.10 SDK, CODAApi.lib SalRenderHrtfMMX.obj, the function of this name against Fable.exe: 50 instructions, all the same.
// Callees: the ramped FIR kernels 0x00C7AB20 (two outputs) and 0x00C79440 (one).
#define FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#include "engine/CSalRenderHrtfMMX.h"
#include "engine/CSalPlatform.h"   // g_pSal 0x0143BC2C
void ResampleStereoRampMMX(short const*, unsigned long, unsigned long, unsigned long, long*, long*, unsigned short, short, short);   // 0x00C7AB20
void ResampleMonoRampMMX(short const*, unsigned long, unsigned long, unsigned long, long*, short, short);                         // 0x00C79440
// The landed kernels take pointers to long and an address for the coefficients; these two only rename the types.
static inline long* AccumulatorOf(int* pDst) { return reinterpret_cast<long*>(pDst); }
static inline unsigned long CoeffsOf(const FilterHrtfMMX* pFilter) { return reinterpret_cast<unsigned long>(pFilter->pCoeffs); }

void FABLE_CDECL CSalRenderHrtfMMX::HrtfFadeOut(const short* pSrc, const FilterHrtfMMX* pFilter, int* pDstFront, int* pDstRear)
{
    if (g_pSal->GetSWOutputChannels() >= 4) {
        if (pFilter->bReverse)
            ResampleStereoRampMMX(pSrc - pFilter->itdMajor, CoeffsOf(pFilter), pFilter->itdMinor, 32, AccumulatorOf(pDstRear), AccumulatorOf(pDstFront), pFilter->gainAux, 0x7fff, -0x100);
        else
            ResampleStereoRampMMX(pSrc - pFilter->itdMajor, CoeffsOf(pFilter), pFilter->itdMinor, 32, AccumulatorOf(pDstFront), AccumulatorOf(pDstRear), pFilter->gainAux, 0x7fff, -0x100);
    } else
        ResampleMonoRampMMX(pSrc - pFilter->itdMajor, CoeffsOf(pFilter), pFilter->itdMinor, 32, AccumulatorOf(pDstFront), 0x7fff, -0x100);
}
