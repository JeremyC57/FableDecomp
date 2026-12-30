// Leaf: ??0CAmbientTrigger@@QAE@K@Z
// CAmbientTrigger::CAmbientTrigger(unsigned long soundId) -- no time, no voice, no offset yet.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62320, length 32 bytes.
#define FABLE_RETAIL_CAMBIENTTRIGGER_CTOR_ONE
#include "libpk/CAmbientTrigger.h"

CAmbientTrigger::CAmbientTrigger(unsigned long soundId)
    : m_soundId(soundId), m_time(0), m_handle(-1)
{
    m_offset[0] = 0.0f;
    m_offset[1] = 0.0f;
    m_offset[2] = 0.0f;
}
