// CCodaVoice::StartVibrato(const SVibratoParams* vib) -- (re)start the voice's vibrato: compute its rate and depth through UpdatePitchLFO, then arm the vibrato delay counter (+0x48) with the description's delay converted from seconds to mix blocks
// Leaf: ?StartVibrato@CCodaVoice@@QAEXPBUSVibratoParams@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C59FC0, 37 bytes (+ int3 padding), thiscall `ret 4`.
// Retail bytes:  push esi ; push edi ; mov edi,[esp+0Ch] ; push edi ; mov esi,ecx ; call UpdatePitchLFO ; test edi,edi ; je done ;
//   mov eax,[edi] ; push eax ; call TimeToFrames ; add esp,4 ; mov [esi+48h],eax ; done: pop edi ; pop esi ; ret 4
// Identity (sweep1, 2026-10-25; FINDINGS chunk 441 "0xC59FC0 "CMaterialState::SetAnimatedStage" = CCodaVoice::StartVibrato
//   (models callee 0xC59B00 as long(long), it takes float seconds)"):
//   - `this` is the GameCODA voice base (vtable 0x012B5C10, ctor 0x00C59BA0): 0x00C59C60 is CSalBaseVoice::UpdatePitchLFO
//     (rate +0x40/+0x44, period +0x4c from the SVibratoParams rate/depth), and +0x48 is the vibrato counter the per-block
//     update 0x00C59890 counts down;
//   - 0x00C59B00 is TimeToFrames (retail inline-asm `fld`/`fmul`/`fistp`, parked by agent441): its argument is the
//     float delay at SVibratoParams +0, pushed through eax because it is only copied (`mov eax,[edi] ; push eax`);
//   - the same "convert the delay at +0" pattern starts the pitch envelope and the second LFO inside SetParameters
//     0x00C5BD00 (agent441's inline StartPitchEnvelope / StartModulation).
//   The CMaterialState name is a propagated manifest label; descriptive names (GameCODA: no PDB/RTTI).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#include "engine/CSalBaseVoice.h"
#include "engine/CodaSourceTypes.h"

struct SVibratoParams : _CPITCHLFO {};                   // the landed name of 0x00C59FC0: the same record
class CCodaVoice : public CSalBaseVoice {
public:
    void StartVibrato(const SVibratoParams* vib);                                // 0x00C59FC0
};

void CCodaVoice::StartVibrato(const SVibratoParams* vib)
{
    UpdatePitchLFO(vib);
    if (vib)
        m_nPitchLFOFrames = TimeToFrames(vib->fDelay);
}
