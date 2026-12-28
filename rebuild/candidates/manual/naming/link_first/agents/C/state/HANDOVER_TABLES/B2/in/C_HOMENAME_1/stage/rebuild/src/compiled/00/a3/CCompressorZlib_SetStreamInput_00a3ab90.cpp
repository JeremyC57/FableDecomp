// CCompressorZlib::SetStreamInput(const void*, unsigned long) -- new input for the stream, no output yet
// Leaf: ?SetStreamInput@CCompressorZlib@@QAEXPBXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3AB90. Name: FableWin.pdb and Ego_r.pdb.
// Layout: Stream +0x1c.
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CCOMPRESSORZLIB_STREAM_INPUT
#include "engine/CCompressorZlib.h"
void CCompressorZlib::SetStreamInput(const void* src, unsigned long src_size)
{
    Stream.next_in = (unsigned char*)src;
    Stream.next_out = 0;
    Stream.avail_in = src_size;
    Stream.avail_out = 0;
}
