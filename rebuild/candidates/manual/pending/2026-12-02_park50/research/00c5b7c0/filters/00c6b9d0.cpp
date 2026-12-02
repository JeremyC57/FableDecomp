// Leaf: ?ProcessEQ@CSalSwFilter@@QAEXPAFI@Z
#define FABLE_RETAIL_CSALSWFILTER_VOICE_PORT30
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CSalSwFilter.h"
#include "engine/CodaCaps.h"
#include "fable_compiler.h"
#include "libpk/FtoL.h"
// truncation toward zero on top of the rounding helper: round(x - 0.5) is floor(x), negatives step back up by one
// (retail: `fsub [0.5f] ; fstp [slot] ; fld [slot] ; fistp dword [tmp] ; test ; jge ; inc`)
FABLE_FORCEINLINE long FloatToLongTruncate(float value)
{
    long result = FtoL(value - 0.5f);
    if (result < 0)
        ++result;
    return result;
}
void CSalSwFilter::ProcessEQ(short* samples, unsigned int count)
{
    unsigned int i = 0;
    if (m_Params.fF != m_NewParams.fF || m_Params.fG != m_NewParams.fG || m_Params.fQ != m_NewParams.fQ) {
        unsigned int ramp = g_SalCaps.SWMixer.nFrameStepSamples - m_nFadeSamples;
        if (ramp > count)
            ramp = count;
        ProcessEQFade(samples, ramp);
        m_nFadeSamples += ramp;
        i = ramp;
        if (m_nFadeSamples == g_SalCaps.SWMixer.nFrameStepSamples) {
            m_Params = m_NewParams;
            m_nFadeSamples = 0;
        }
    }
    for (; i < count; ++i) {
        float in = (float)samples[i];
        float high = in - m_fZ1 - m_Params.fQ * m_fZ0;
        m_fZ0 += high * m_Params.fF;
        m_fZ1 += m_fZ0 * m_Params.fF;
        long out = FloatToLongTruncate(in + m_Params.fG * m_Params.fQ * high);
        if (out > 0x7fff)
            out = 0x7fff;
        else if (out < -0x8000)
            out = -0x8000;
        samples[i] = (short)out;
    }
}
