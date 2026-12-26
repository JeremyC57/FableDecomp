// CSalLimiter::ProcessAGCSample() -- follows the magnitude of the sample 44 entries back in the delay line: holds the largest one for up to 44 samples, moves the tracker towards it, and ends the active state when the tracker is back at full scale
// Leaf: ?ProcessAGCSample@CSalLimiter@@AAEXXZ
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalLimiter); called by ProcessFrame 0x00C593C0 only.
// Naming (kit C_SALTABS_1): the self was ?UpdateEnvelope@CLimiter@@QAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C592F0, length 208 bytes; `ret`, returns nothing.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalLimiter::ProcessAGCSample()
{
    long idx = m_cursor - 44;
    if (idx < 0)
        idx += 88;
    long s = m_buffer[idx];
    unsigned long mag = s < 0 ? -1 - s : s;
    float level = (float)mag;
    if (level > m_fMagnitudePeak || m_magnitudeCount == 44) {
        m_fMagnitudePeak = level;
        m_magnitudeCount = 0;
    } else
        ++m_magnitudeCount;
    if (m_fMagnitudePeak >= m_fMagnitudeTrackerValue)
        m_fMagnitudeTrackerValue = (m_fMagnitudePeak - m_fMagnitudeTrackerValue) * 0.0586f + m_fMagnitudeTrackerValue + 100.0f;
    else {
        m_fMagnitudeTrackerValue *= 0.99994761f;
        if (m_fMagnitudeTrackerValue <= 32767.0f && m_state == LIMITER_STATE_ACTIVE)
            m_state = LIMITER_STATE_INACTIVE;
    }
}
