// CSalLimiter::ProcessFrame(pOutput, nTotalChannels, pInput, headroomBits) -- 128 samples of one plane through the 88-entry delay line into the interleaved 16-bit output: saturated while inactive or warming up, scaled by 32767 / tracker while active
// Leaf: ?ProcessFrame@CSalLimiter@@QAEXPAFIPBHI@Z
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalLimiter); called by CSalMixerLimiter::GetFrame 0x00C591C0.
// Naming (kit C_SALTABS_1): the self was ?Process@CLimiter@@QAEXPAFKPBJJ@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C593C0, 432 bytes, thiscall, `ret 10h`.
// Retail-asm: 0x00C59526 `fstp dword [esp+20h] ; fld dword [esp+20h] ; fistp dword [esp+18h]` -- libpk's inline-assembly
// Helper (2026-11-05 asm migration): the bare `fld` / `fistp dword` block is libpk's FtoL in the shared libpk/FtoL.h (byte-matching
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
#include "libpk/FtoL.h"

void CSalLimiter::ProcessFrame(short* out, unsigned int stride, const int* src, unsigned int shift)
{
    for (long count = 128; count != 0; --count) {
        long s = *src++ >> shift;
        m_buffer[m_cursor] = s;
        if (++m_cursor == 88)
            m_cursor = 0;
        long delayed = m_buffer[m_cursor];
        if (m_state == LIMITER_STATE_INACTIVE) {
            if (delayed > 32767)
                delayed = 32767;
            else if (delayed < -32768)
                delayed = -32768;
            *out = (short)delayed;
            unsigned long mag = s < 0 ? -1 - s : s;
            if (mag > 32767) {
                m_state = LIMITER_STATE_WARM_UP;
                m_warmupCount = 0;
                m_fMagnitudePeak = 0.0f;
                m_fMagnitudeTrackerValue = 0.0f;
                m_magnitudeCount = 0;
            }
        } else if (m_state == LIMITER_STATE_WARM_UP) {
            ProcessAGCSample();
            if (delayed > 32767)
                delayed = 32767;
            else if (delayed < -32768)
                delayed = -32768;
            *out = (short)delayed;
            if (++m_warmupCount > 44)
                m_state = LIMITER_STATE_ACTIVE;
        } else {
            ProcessAGCSample();
            if (m_fMagnitudeTrackerValue <= 32767.0f) {
                if (delayed > 32767)
                    delayed = 32767;
                else if (delayed < -32768)
                    delayed = -32768;
                *out = (short)delayed;
            } else {
                float gain = 32767.0f / m_fMagnitudeTrackerValue;
                long scaled = FtoL(gain * delayed);
                if (scaled > 32767)
                    scaled = 32767;
                else if (scaled < -32768)
                    scaled = -32768;
                *out = (short)scaled;
            }
        }
        out += stride;
    }
}
