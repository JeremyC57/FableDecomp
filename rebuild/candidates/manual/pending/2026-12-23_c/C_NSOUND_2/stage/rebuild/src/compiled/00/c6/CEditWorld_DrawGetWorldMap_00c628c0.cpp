// CPKDecompressedStream::GetUserData() -- the loops that are left, 0 without a decoder
// Leaf: ?GetUserData@CPKDecompressedStream@@QAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C628C0, 14 bytes.
// Name: descriptive (libpk has no PDB or RTTI), the one its caller CASyncDecoderWorker::Run 0x00C47F10 uses.
#include "libpk/CPKDecompressedStream.h"

long CPKDecompressedStream::GetUserData()
{
    if (!m_stream)
        return 0;
    return m_userData;
}
