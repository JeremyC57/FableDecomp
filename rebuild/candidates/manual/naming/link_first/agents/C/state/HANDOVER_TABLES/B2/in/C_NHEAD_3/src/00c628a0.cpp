// CPKDecompressedStream::GetUnitSize() -- the length that the decoder gives, -1 without a decoder
// Leaf: ?GetUnitSize@CPKDecompressedStream@@QAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C628A0, 19 bytes.
// Name: descriptive (libpk has no PDB or RTTI), the one its caller CASyncDecoder::Run 0x00C47F10 uses.
#include "libpk/CPKDecompressedStream.h"

long CPKDecompressedStream::GetUnitSize()
{
    if (!m_stream)
        return -1;
    return m_stream->GetLength();
}
