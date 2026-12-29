// CSalRenderHrtfMMX::Hrtf(pSrc, nLoops, pFilter, pDstFront, pDstRear) -- filters nLoops steps at constant gain; nothing for a silent filter; with four or more output channels into front and rear, the louder of the two first
// Leaf: ?Hrtf@CSalRenderHrtfMMX@@CAXPBFIPBUFilterHrtfMMX@@PAH2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C70390, 228 bytes.
// Name: GameCODA 2.10 SDK, CODAApi.lib SalRenderHrtfMMX.obj, the function of this name against Fable.exe: 66 instructions, all the same.
// Callees: the FIR kernels 0x00C79FD0 (two outputs) and 0x00C78A10 (one).
#define FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#include "engine/CSalRenderHrtfMMX.h"
#include "engine/CSalPlatform.h"   // g_pSal 0x0143BC2C
void ResampleStereoMMX(const short* source, unsigned long phase, unsigned long increment, unsigned long count, long* first, long* second, unsigned short pan);   // 0x00C79FD0
void ResampleMonoMMX(const short* source, unsigned long phase, unsigned long increment, unsigned long count, long* output);                                     // 0x00C78A10
// The landed kernels take pointers to long and an address for the coefficients; these two only rename the types.
static inline long* AccumulatorOf(int* pDst) { return reinterpret_cast<long*>(pDst); }
static inline unsigned long CoeffsOf(const FilterHrtfMMX* pFilter) { return reinterpret_cast<unsigned long>(pFilter->pCoeffs); }

void FABLE_CDECL CSalRenderHrtfMMX::Hrtf(const short* pSrc, const unsigned nLoops, const FilterHrtfMMX* pFilter, int* pDstFront, int* pDstRear)
{
    if (pFilter->bSilent)
        return;
    if (g_pSal->GetSWOutputChannels() >= 4) {
        if (pFilter->bReverse)
            ResampleStereoMMX(pSrc - pFilter->itdMajor, CoeffsOf(pFilter), pFilter->itdMinor, nLoops, AccumulatorOf(pDstRear), AccumulatorOf(pDstFront), pFilter->gainAux);
        else
            ResampleStereoMMX(pSrc - pFilter->itdMajor, CoeffsOf(pFilter), pFilter->itdMinor, nLoops, AccumulatorOf(pDstFront), AccumulatorOf(pDstRear), pFilter->gainAux);
    } else
        ResampleMonoMMX(pSrc - pFilter->itdMajor, CoeffsOf(pFilter), pFilter->itdMinor, nLoops, AccumulatorOf(pDstFront));
}
