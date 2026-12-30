// CAudioFormat::GetLoopStart() const -- the loop start of the sample
// Leaf: ?GetLoopStart@CAudioFormat@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2D900, 4 bytes: mov eax,[ecx+4] ; ret
// Name: descriptive (libpk is in no PDB name set and has no RTTI); the callers 0x00C271F0 and 0x00C351B0 take the loop's length as GetLoopEnd less this.
#define FABLE_RETAIL_CAUDIOFORMAT_LOOP
#include "libpk/CAudioFormat.h"

unsigned long CAudioFormat::GetLoopStart() const
{
    return m_loopStart;
}
