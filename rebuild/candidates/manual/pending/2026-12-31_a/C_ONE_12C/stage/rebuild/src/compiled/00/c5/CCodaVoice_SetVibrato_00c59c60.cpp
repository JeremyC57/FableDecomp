// CSalBaseVoice::UpdatePitchLFO(const _CPITCHLFO* vib) -- configure the vibrato: half-period length in mix blocks from the rate (0.5 / rate seconds, none for a rate <= 0) and the per-block pitch factors of the rising and falling halves (2^(2 * depth / blocks) and 2^(-2 * depth / blocks)), counter 0 and pitch scale 1; no period or no description leaves the factors at 1
// Leaf: ?UpdatePitchLFO@CSalBaseVoice@@IAEXPBU_CPITCHLFO@@@Z
// Name: GameCODA SDK 2.10 CODAApi.lib; engine/CSalBaseVoice.h declares the class.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C59C60, length 210 bytes (+ int3 padding); `ret 4`.
// Callees: TimeToFrames 0x00C59B00, _CIpow (import thunk 0x00BFEB40) x2. Globals: 0.0f 0x0122DEDC, 0.5f
// 0x0122F59C, 2.0 (double) 0x01244480, -2.0f 0x01246050. Callers: CCodaVoice::StartVibrato 0x00C59FC9, 0x00C5AE9E.
// Label: the manifest's "GraphicalElement_ComputeAnimationTransform" is propagated. It was CCodaVoice::SetVibrato.
// Shape (chunk 631): the two factors are `pow(2.0f, x)` through <math.h>'s C++ `float pow(float, float)` overload (VC7.1:
// `powf(x, y)` = `(float)pow((double)x, (double)y)`): the float result of the inline overload lets VC7.1 schedule `pop edi`
// between the second _CIpow call and its `fstp` as retail does; a direct `(float)pow(2.0, ...)` stores first.
// Shape: the non-null body is the fall-through (`je` to the null arm at the end, which re-clears the phase bits);
// the period is re-read as `(float)m_nPitchLFOFrameCount` per division (a float local is CSE'd into one reciprocal
// multiply, 220 bytes); the zero-period arm stores counter, up, down, scale in that order.
// GameCODA voice model (CSalBaseVoice of the SDK; CCodaVoice in the rows with an older name) = the voice base (vtable 0x012B5C10, 19 slots,
// ctor 0x00C59BA0, 0xB4 bytes): the state flags +0x28 (envelope stage bits 0x02..0x40, vibrato phase 0x180, pitch
// envelope 0x7E00, second pitch LFO 0x18000, filter bits 0x60000/0x180000), the amplitude envelope +0x30..+0x38, the vibrato
// +0x3C..+0x4C, the pitch envelope +0x74..+0x84 and the second pitch LFO +0x88..+0xB0. CSoftwareVoice (vtable 0x012B5C60,
// 28 slots, ctor 0x00C5B1A0) adds the source ring +0xB4, two biquad filters +0xDC and the resampler +0x1E8/+0x1EC;
// CSoftwareStreamVoice (vtable 0x012B5D70) overrides slot 22 (SetParameters).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#include <math.h>
#include "engine/CSalBaseVoice.h"
#include "engine/CodaSourceTypes.h"

void CSalBaseVoice::UpdatePitchLFO(const _CPITCHLFO* vib)
{
    m_ffStatus &= ~0x180;
    if (vib) {
        if (vib->fFrequency > 0.0f)
            m_nPitchLFOFrameCount = TimeToFrames(0.5f / vib->fFrequency);
        else
            m_nPitchLFOFrameCount = 0;
        if (m_nPitchLFOFrameCount) {
            m_fPitchLFODeltaUp = pow(2.0f, (vib->fPitchModulation + vib->fPitchModulation) / (float)m_nPitchLFOFrameCount);
            m_fPitchLFODeltaDown = pow(2.0f, vib->fPitchModulation * -2.0f / (float)m_nPitchLFOFrameCount);
            m_nPitchLFOFrames = 0;
            m_fPitchLFOPitch = 1.0f;
        } else {
            m_nPitchLFOFrames = 0;
            m_fPitchLFODeltaUp = 1.0f;
            m_fPitchLFODeltaDown = 1.0f;
            m_fPitchLFOPitch = 1.0f;
        }
    } else {
        m_ffStatus &= ~0x180;
        m_nPitchLFOFrames = 0;
        m_fPitchLFOPitch = 1.0f;
    }
}
