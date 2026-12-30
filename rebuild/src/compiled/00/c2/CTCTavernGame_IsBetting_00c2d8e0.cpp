// CAudioFormat::HasLoop() -- 1 when the sample has a loop start or a loop end, else 0
// Leaf: ?HasLoop@CAudioFormat@@QAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2D8E0, 23 bytes.
// Name: descriptive (libpk is in no PDB name set and has no RTTI); the caller 0x00C271F0 calls it so.
#define FABLE_RETAIL_CAUDIOFORMAT_LOOP
#include "libpk/CAudioFormat.h"

long CAudioFormat::HasLoop()
{
    return m_loopStart > 0 || m_loopEnd > 0;
}
