// CPKDecompressedStream::GetRate() -- the sample rate that the decoder gives, -1 without a decoder
// Leaf: ?GetRate@CPKDecompressedStream@@QAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C628D0, 19 bytes.
// Name: descriptive (libpk has no PDB or RTTI), the one its caller CASyncDecoderWorker::Run 0x00C47F10 uses.
#include "libpk/CPKDecompressedStream.h"

long CPKDecompressedStream::GetRate()
{
    if (!m_stream)
        return -1;
    return m_stream->GetRate();
}
