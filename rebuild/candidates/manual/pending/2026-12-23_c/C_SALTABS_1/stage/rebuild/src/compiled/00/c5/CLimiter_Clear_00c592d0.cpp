// CSalLimiter::Reset() -- clears the delay line, its cursor and the state
// Leaf: ?Reset@CSalLimiter@@QAEXXZ
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalLimiter); called for each of the six limiters by CSalMixerLimiter::Reset 0x00C3F000.
// Naming (kit C_SALTABS_1): the self was ?Clear@CLimiter@@QAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C592D0, 29 bytes (+ int3 padding), thiscall, plain `ret`.
// Retail bytes:  mov edx,ecx ; push edi ; xor eax,eax ; mov ecx,58h ; lea edi,[edx+4] ; rep stosd ;
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
#include <string.h>

void CSalLimiter::Reset()
{
    memset(m_buffer, 0, sizeof(m_buffer));
    m_cursor = 0;
    m_state = LIMITER_STATE_INACTIVE;
}
