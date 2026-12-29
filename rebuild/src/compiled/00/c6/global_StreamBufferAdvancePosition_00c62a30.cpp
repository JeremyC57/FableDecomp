// C16BitSamplePtr::Advance(long frames) -- moves the cursor on by whole frames
// Leaf: ?Advance@C16BitSamplePtr@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C62A30.
// Name: descriptive; the class is that of the constructor 0x00C62A50. Caller: CPKDecompressedStream::Read 0x00C62790.
#include "libpk/CPKDecompressedStream.h"

void C16BitSamplePtr::Advance(long frames)
{
    m_pSamples += m_channels * frames;
}
