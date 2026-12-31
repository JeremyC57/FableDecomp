// CSalSwBaseVoice::CalcLevelEnvelope(const _CLEVELENVELOPE* env, bool recompute) -- advance the amplitude envelope one block: in the release stage (flag 0x20) re-derive the release factor on request, multiply the level by it and, once the level is under 1/32768, enter the done stage (0x40) at level 0; any other stage goes to the attack/hold/decay update; always reports true from the release stage
// Leaf: ?CalcLevelEnvelope@CSalSwBaseVoice@@IAE_NPBU_CLEVELENVELOPE@@_N@Z
// Name: GameCODA SDK 2.10 CODAApi.lib; engine/CSalSwBaseVoice.h declares the class.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5A480, length 118 bytes (+ int3 padding); `ret 8`.
// Callees: CalcExpDelta(float, float) @ 0x00C59D80 (`(1.0f, env->release)`), CCodaVoice::UpdateEnvelopeStages
// @ 0x00C59E20 (thiscall, same two arguments). Caller: the software voice block update 0x00C5AE58.
// Globals: 1/32768 (3.0517578125e-05f) @ 0x0129EF88.
// Label: the manifest's "CAudioSource_UpdateTimeOffsetAdvanced" is propagated. It was CCodaVoice::UpdateEnvelope.
// Shape: the release arm is the fall-through (`if (m_ffStatus & 0x20) { ... }`, the stage call after it); `<` is
// `fcomp ; test ah,5 ; jp`; the level is zeroed before the flag store (retail's store order) and the multiply is
// `delta * level` (`fld [esi+34h] ; fmul [esi+30h]`).
// GameCODA voice model (CSalBaseVoice of the SDK; CCodaVoice in the rows with an older name) = the voice base (vtable 0x012B5C10, 19 slots,
// ctor 0x00C59BA0, 0xB4 bytes): the state flags +0x28 (envelope stage bits 0x02..0x40, vibrato phase 0x180, pitch
// envelope 0x7E00, second pitch LFO 0x18000, filter bits 0x60000/0x180000), the amplitude envelope +0x30..+0x38, the vibrato
// +0x3C..+0x4C, the pitch envelope +0x74..+0x84 and the second pitch LFO +0x88..+0xB0. CSoftwareVoice (vtable 0x012B5C60,
// 28 slots, ctor 0x00C5B1A0) adds the source ring +0xB4, two biquad filters +0xDC and the resampler +0x1E8/+0x1EC;
// CSoftwareStreamVoice (vtable 0x012B5D70) overrides slot 22 (SetParameters).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#include "engine/CSalSwBaseVoice.h"
#include "engine/CodaSourceTypes.h"

struct SEnvelopeParams : _CLEVELENVELOPE {};             // the landed names of 0x00C59C20 0x00C59E20: the same record
class CCodaVoice : public CSalBaseVoice {
public:
    bool UpdateEnvelopeStages(const SEnvelopeParams* env, bool recompute);       // 0x00C59E20
};

bool CSalSwBaseVoice::CalcLevelEnvelope(const _CLEVELENVELOPE* env, bool recompute)
{
    if (m_ffStatus & 0x20) {
        if (env && recompute)
            m_fLevelEnvDelta = CalcExpDelta(1.0f, env->fRelease);
        if (m_fLevelEnvGain < 3.0517578125e-05f) {
            m_fLevelEnvGain = 0.0f;
            m_ffStatus = (m_ffStatus & ~0x20) | 0x40;
        } else
            m_fLevelEnvGain = m_fLevelEnvDelta * m_fLevelEnvGain;
        return true;
    }
    return reinterpret_cast<CCodaVoice*>(this)->UpdateEnvelopeStages(static_cast<const SEnvelopeParams*>(env), recompute);
}
