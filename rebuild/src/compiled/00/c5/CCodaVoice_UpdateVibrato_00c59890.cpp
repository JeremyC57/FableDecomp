// CSalBaseVoice::CalcPitchLFO(const _CPITCHLFO*) -- the pitch LFO of one frame: state 0 waits out the start delay and then enters the rising half (counter = half a period); in the rising (0x80) and the falling (0x100) half the halves change when the counter runs out and the LFO pitch is multiplied by the factor of the half; the state goes back into the status bits 7 and 8
// Leaf: ?CalcPitchLFO@CSalBaseVoice@@IAEXPBU_CPITCHLFO@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C59890, length 161 bytes; `ret 4`.
// Name: SDK 2.10 of CODA. Caller: 0x00C5AEAD in the software voice's frame. No callees. Constant 0.0f @ 0x0122DEDC.
// Shape: a switch on `m_ffStatus & 0x180` (0 / 0x80 / 0x100; the default 0x180 writes the state straight back in its own tail copy);
//   case 0 falls into the other two. `state = ..` stands BEFORE the counter store in both arms (`mov esi,80h` / `xor esi,180h` ahead of
//   the store); the other order puts the state into edx. `m_nPitchLFOFrames-- > 0` is `lea edx,[eax-1] ; mov [ecx+48h],edx ; jg`,
//   `!= 0.0f` is `fucompp ; test ah,44h ; jnp`.

#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#include "engine/CSalBaseVoice.h"

void CSalBaseVoice::CalcPitchLFO(const _CPITCHLFO* vib)
{
    unsigned long state = m_ffStatus & 0x180;
    switch (state) {
    case 0:
        if (m_nPitchLFOFrames-- > 0)
            break;
        state = 0x80;
        m_nPitchLFOFrames = m_nPitchLFOFrameCount / 2;
    case 0x80:
    case 0x100:
        if (vib->fPitchModulation != 0.0f) {
            if (m_nPitchLFOFrames-- <= 0) {
                state ^= 0x180;
                m_nPitchLFOFrames = m_nPitchLFOFrameCount;
            }
            m_fPitchLFOPitch *= state == 0x80 ? m_fPitchLFODeltaUp : m_fPitchLFODeltaDown;
        }
        break;
    }
    m_ffStatus = (m_ffStatus & ~0x180) | state;
}
