// CAudioFormat::GetApproxDurationInSecs() -- seconds of audio in the whole byte length
// Leaf: ?GetApproxDurationInSecs@CAudioFormat@@QAEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2D9A0, 9 bytes (`mov eax,[ecx] ; push eax ; call BytesToSeconds ; ret`; callee 0x00C2D890).
// Descriptive (libpk, no PDB): the shared header's name.
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#include "libpk/CAudioFormat.h"

float CAudioFormat::GetApproxDurationInSecs()
{
    return BytesToSeconds(m_length);
}
