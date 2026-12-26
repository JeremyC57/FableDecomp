// CSalLimiter::CSalLimiter() -- clears the 88-sample delay line, its cursor and the state; the destructor stands in the same file, so the deleting destructor expands it as in Fable.exe
// Leaf: ??0CSalLimiter@@QAE@XZ
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalLimiter); the constructor stores the class table 0x012B8F64.
// Naming (kit C_SALTABS_1): the self was ??0CLimiter@@QAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C59570, length 37 bytes (+ int3 padding); `ret`, returns `this`.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
#include <string.h>

CSalLimiter::~CSalLimiter()
{
}

CSalLimiter::CSalLimiter()
{
    memset(m_buffer, 0, sizeof(m_buffer));
    m_cursor = 0;
    m_state = LIMITER_STATE_INACTIVE;
}
