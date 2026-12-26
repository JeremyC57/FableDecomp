// CDataOutputStream::WriteZlibCompressed(const void* data, long size, long bufferSize) -- write a placeholder size word, zlib-compress the block through a scratch buffer (clamped to [1024, size + 1024] bytes) chunk by chunk, then seek back and patch the compressed byte count
// Leaf: ?WriteZlibCompressed@CDataOutputStream@@QAEXPBXJJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009967E0, length 400 bytes, `ret 0xc`.
// Callees: the stream's virtual SetPosition (slot 1, +4), GetPosition (slot 2, +8) and WriteData (slot 4, +0x10);
// vector<unsigned char>(n) @ 0x00514E20 (the zero-filling size constructor), CCompressorZlib::GetWorkspaceSize @ 0x00A3A7D0,
// CACompressor::CACompressor(long) @ 0x00A3AEA0, CCompressorZlib::Init @ 0x00A3AA10, ::SetStreamInput @ 0x00A3AB90,
// ::HasMoreInput @ 0x00A3A7E0 (label unverified: a 1-byte member test), ::CompressStream @ 0x00A3A7F0 (landed),
// ::FinishCompressStream @ 0x00A3A8C0 (landed), ~CCompressorZlib @ 0x00A3ACC0, free @ 0x00BFEA14.
// Layout: the stack CCompressorZlib is the retail 0x58-byte object (vtable 0x01245974) of the landed OpenMemorySource (0x00996A40);
// the byte buffer is the retail CArray with the GetData idiom (its own address when empty).
// Shape: the compressed size is written through the `bufferSize` PARAMETER (its home slot: the parameter is reassigned after the
// three-way clamp has chosen the chunk size, so the clamp itself stays in edi); `finished` is a frame byte cleared before the do/while.
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CCOMPRESSORZLIB_STREAM_INPUT
#define FABLE_RETAIL_CCOMPRESSORZLIB_STREAM_OUTPUT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_ZLIB
#include "engine/CArray.h"
#include "engine/CCompressorZlib.h"
#include "engine/CDataOutputStream.h"

// 0x00993EB0, of the same source file: expanded at both calls.
void CDataOutputStream::WriteSLONG(long value)
{
    Write(&value, 4);
}

void CDataOutputStream::WriteZlibCompressed(const void* data, long size, long bufferSize)
{
    if (size > 0) {
        long sizePosition = GetPosition();
        WriteSLONG(0);
        if (bufferSize < 1024)
            bufferSize = 1024;
        else if (bufferSize > size + 1024)
            bufferSize = size + 1024;
        CArray<unsigned char> buffer(bufferSize);
        CCompressorZlib compressor;
        compressor.SetStreamInput(data, size);
        long dataPosition = GetPosition();
        while (compressor.HasStreamInput()) {
            long written = compressor.CompressStream(buffer.GetAsCArray(), bufferSize);
            Write(buffer.GetAsCArray(), written);
        }
        bool finished = false;
        do {
            long written = compressor.FinishCompressStream(buffer.GetAsCArray(), bufferSize, finished);
            Write(buffer.GetAsCArray(), written);
        } while (!finished);
        long endPosition = GetPosition();
        SetPosition(sizePosition);
        WriteSLONG(endPosition - dataPosition);
        SetPosition(endPosition);
    }
}