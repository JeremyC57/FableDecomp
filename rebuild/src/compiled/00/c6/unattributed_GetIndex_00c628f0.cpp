// CPKDecompressedStream::GetChannels() -- the channel count that the decoder gives (its slot 5), -1 without a decoder
// Leaf: ?GetChannels@CPKDecompressedStream@@QAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C628F0, 19 bytes.
// Name: descriptive (libpk has no PDB or RTTI), the one its caller CASyncDecoderWorker::Run 0x00C47F10 uses.
#include "libpk/CPKDecompressedStream.h"

long CPKDecompressedStream::GetChannels()
{
    if (!m_stream)
        return -1;
    return m_stream->GetState();           // slot 5: 2 for a valid Ogg stream (0x00C88770) and for the test tone (0x00C73EE0), the channels of a frame
}
