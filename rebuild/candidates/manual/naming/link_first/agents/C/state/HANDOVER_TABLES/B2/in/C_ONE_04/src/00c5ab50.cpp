// CSalSwBaseVoice::CalcMultiFuncLFO(const _CMULTIFUNCLFO*) -- the multi function LFO of one frame: state 0 waits out the start delay and then enters the rising half (counter = half a period); in the rising (0x8000) and the falling (0x10000) half the halves change when the counter runs out, then pitch, gain and filter cutoff are each multiplied by the factor of the half when their modulation is not zero; the state goes back into the status bits 15 and 16
// Leaf: ?CalcMultiFuncLFO@CSalSwBaseVoice@@AAEXPBU_CMULTIFUNCLFO@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5AB50, length 294 bytes (+ int3 padding); `ret 4`.
// Name: SDK 2.10 of CODA. Caller: 0x00C5AED5 in the software voice's frame, after UpdateMultiFuncLFO 0x00C5A9D0, which computes the factors.
//   No callees. Constant 0.0f @ 0x0122DEDC.
// Shape, as in CSalBaseVoice::CalcPitchLFO 0x00C59890: a switch on `m_ffStatus & 0x18000`; the default writes the state straight back in its
//   own tail copy, case 0 falls into the other two, `state = ..` stands before the counter store in both arms.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#include "engine/CSalSwBaseVoice.h"

void CSalSwBaseVoice::CalcMultiFuncLFO(const _CMULTIFUNCLFO* mod)
{
    unsigned long state = m_ffStatus & 0x18000;
    switch (state) {
    case 0:
        if (m_nMultiLFOFrames-- > 0)
            break;
        state = 0x8000;
        m_nMultiLFOFrames = m_nMultiLFOFrameCount / 2;
    case 0x8000:
    case 0x10000:
        if (m_nMultiLFOFrames-- <= 0) {
            state ^= 0x18000;
            m_nMultiLFOFrames = m_nMultiLFOFrameCount;
        }
        if (mod->fPitchModulation != 0.0f)
            m_fMultiLFOPitch *= state == 0x8000 ? m_fMultiLFOPitchDeltaUp : m_fMultiLFOPitchDeltaDown;
        if (mod->iLevelModulation != 0)
            m_fMultiLFOGain *= state == 0x8000 ? m_fMultiLFOGainDeltaUp : m_fMultiLFOGainDeltaDown;
        if (mod->fFilterCutOff != 0.0f)
            m_fMultiLFOCutoff *= state == 0x8000 ? m_fMultiLFOCutoffDeltaUp : m_fMultiLFOCutoffDeltaDown;
        break;
    }
    m_ffStatus = (m_ffStatus & ~0x18000) | state;
}
