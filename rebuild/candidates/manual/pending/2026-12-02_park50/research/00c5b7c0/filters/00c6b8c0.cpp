// Leaf: ?ProcessLPFade@CSalSwFilter@@AAEXPAFI@Z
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
void CSalSwFilter::ProcessLPFade(short* samples, unsigned int count)
{
    for (unsigned int i = 0; i < count; ++i) {
        float t = (float)(m_nFadeSamples + i) / (float)g_SalCaps.SWMixer.nFrameStepSamples;
        long in = samples[i];
        float f = (1.0f - t) * m_Params.fF + t * m_NewParams.fF;
        float damping = (1.0f - t) * m_Params.fQ + t * m_NewParams.fQ;
        m_fZ0 = f * (((float)in - m_fZ1) - damping * m_fZ0) + m_fZ0;
        m_fZ1 = f * m_fZ0 + m_fZ1;
        long out = FloatToLongTruncate(m_fZ1);
        if (out > 0x7fff)
            out = 0x7fff;
        else if (out < -0x8000)
            out = -0x8000;
        samples[i] = (short)out;
    }
}
