// CPKDecompressedStream::GetLength() -- the length in frames that the decoder gives (its slot 1), -1 without a decoder
// Leaf: ?GetLength@CPKDecompressedStream@@QAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C628A0, 19 bytes.
// Name: descriptive (libpk has no PDB or RTTI), after the slot it hands on: 0x00C88620 returns ov_pcm_total, 0x00C73EB0 the sample rate times 3600.
//   Its caller CASyncDecoderWorker::Run 0x00C47F10 had GetUnitSize.
#include "libpk/CPKDecompressedStream.h"

long CPKDecompressedStream::GetLength()
{
    if (!m_stream)
        return -1;
    return m_stream->GetLength();
}
