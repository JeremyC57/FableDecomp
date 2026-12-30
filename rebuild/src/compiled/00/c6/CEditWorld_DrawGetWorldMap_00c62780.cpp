// CPKDecompressedStream::GetPosition() -- the position in frames, -1 without a decoder
// Leaf: ?GetPosition@CPKDecompressedStream@@QAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C62780, 15 bytes.
// Name: descriptive (libpk has no PDB or RTTI), the one its caller CASyncDecoderWorker::Run 0x00C47F10 uses.
#include "libpk/CPKDecompressedStream.h"

long CPKDecompressedStream::GetPosition()
{
    if (!m_stream)
        return -1;
    return m_position;
}
