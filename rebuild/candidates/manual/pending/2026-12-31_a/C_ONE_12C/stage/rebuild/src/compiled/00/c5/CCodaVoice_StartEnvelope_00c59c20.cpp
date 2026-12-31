// CCodaVoice::StartEnvelope(const SEnvelopeParams* env) -- (re)start the voice's amplitude envelope: clear the stage bits, then either arm the pre-delay (counter = delay in mix blocks, level 0) or, with no envelope, hold the level at 1
// Leaf: ?StartEnvelope@CCodaVoice@@QAEXPBUSEnvelopeParams@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C59C20, length 56 bytes (+ int3 padding); `ret 4`.
// Callee: TimeToFrames(float) @ 0x00C59B00. Caller: CSoftwareVoice::SetParameters 0x00C5BD44 (desc+0x18).
// Label: the manifest's "CAudioSource_SetInitialTimeOffset" is propagated; GameCODA (Sensaura "CODA", beside libpk)
// has no PDB/RTTI: the name of this row is descriptive; the members are those of the SDK class CSalBaseVoice.
// Shape: `and edx,0FFFFFFA1h` clears the stage bits 0x5E (0x02..0x10 and the done bit 0x40; the release bit 0x20 survives); the float delay is
// pushed through eax (`mov eax,[eax] ; push eax`).
// GameCODA voice model (CSalBaseVoice of the SDK; CCodaVoice in the rows with an older name) = the voice base (vtable 0x012B5C10, 19 slots,
// ctor 0x00C59BA0, 0xB4 bytes): the state flags +0x28 (envelope stage bits 0x02..0x40, vibrato phase 0x180, pitch
// envelope 0x7E00, second pitch LFO 0x18000, filter bits 0x60000/0x180000), the amplitude envelope +0x30..+0x38, the vibrato
// +0x3C..+0x4C, the pitch envelope +0x74..+0x84 and the second pitch LFO +0x88..+0xB0. CSoftwareVoice (vtable 0x012B5C60,
// 28 slots, ctor 0x00C5B1A0) adds the source ring +0xB4, two biquad filters +0xDC and the resampler +0x1E8/+0x1EC;
// CSoftwareStreamVoice (vtable 0x012B5D70) overrides slot 22 (SetParameters).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#include "engine/CSalBaseVoice.h"
#include "engine/CodaSourceTypes.h"

struct SEnvelopeParams : _CLEVELENVELOPE {};             // the landed names of 0x00C59C20 0x00C59E20: the same record
class CCodaVoice : public CSalBaseVoice {
public:
    void StartEnvelope(const SEnvelopeParams* env);                              // 0x00C59C20
};

void CCodaVoice::StartEnvelope(const SEnvelopeParams* env)
{
    m_ffStatus &= ~0x5e;
    if (env) {
        m_nLevelEnvFrames = TimeToFrames(env->fDelay);
        m_fLevelEnvGain = 0.0f;
    } else
        m_fLevelEnvGain = 1.0f;
}
