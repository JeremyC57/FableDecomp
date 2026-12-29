// CSalRenderHrtfSSE2::Hrtf(pSrc, nLoops, pFilter, pDstFront, pDstRear) -- filters nLoops steps at constant gain; nothing for a silent filter; with four or more output channels into front and rear, the louder of the two first
// Leaf: ?Hrtf@CSalRenderHrtfSSE2@@CAXPBFIPBUFilterHrtfSSE2@@PAH2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C70D60, 228 bytes.
// Name: GameCODA 2.10 SDK, CODAApi.lib SalRenderHrtfMMX.obj, the MMX class's function of this name against Fable.exe: 66 instructions, all the same. Descriptive: SDK 2.10 has no SSE2 class of this family, the names are those of the MMX twin 0x00C70390.
// Callees: the FIR kernels 0x00C812F0 (two outputs) and 0x00C7BAF0 (one).
#define FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#include "engine/CSalRenderHrtfSSE2.h"
#include "engine/CSalPlatform.h"   // g_pSal 0x0143BC2C
void ResampleStereoFIR(const short* source, unsigned long phase, unsigned long increment, unsigned long count, long* first, long* second, unsigned short pan);   // 0x00C812F0
void ResampleMonoFIR(const short* source, unsigned long phase, unsigned long increment, unsigned long count, long* output);                                     // 0x00C7BAF0
// The landed kernels take pointers to long and an address for the coefficients; these two only rename the types.
static inline long* AccumulatorOf(int* pDst) { return reinterpret_cast<long*>(pDst); }
static inline unsigned long CoeffsOf(const FilterHrtfSSE2* pFilter) { return reinterpret_cast<unsigned long>(pFilter->pCoeffs); }

void FABLE_CDECL CSalRenderHrtfSSE2::Hrtf(const short* pSrc, const unsigned nLoops, const FilterHrtfSSE2* pFilter, int* pDstFront, int* pDstRear)
{
    if (pFilter->bSilent)
        return;
    if (g_pSal->GetSWOutputChannels() >= 4) {
        if (pFilter->bReverse)
            ResampleStereoFIR(pSrc - pFilter->itdMajor, CoeffsOf(pFilter), pFilter->itdMinor, nLoops, AccumulatorOf(pDstRear), AccumulatorOf(pDstFront), pFilter->gainAux);
        else
            ResampleStereoFIR(pSrc - pFilter->itdMajor, CoeffsOf(pFilter), pFilter->itdMinor, nLoops, AccumulatorOf(pDstFront), AccumulatorOf(pDstRear), pFilter->gainAux);
    } else
        ResampleMonoFIR(pSrc - pFilter->itdMajor, CoeffsOf(pFilter), pFilter->itdMinor, nLoops, AccumulatorOf(pDstFront));
}
