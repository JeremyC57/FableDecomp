// CDataInputStream::ReadZlibCompressed(void* data, long size) -- read a block written by WriteZlibCompressed: the compressed byte count, the compressed bytes into a scratch buffer, then zlib-inflate them into data (the assertion hook fires if fewer than size bytes come out)
// Retail: Fable.exe @ 0x00996230, 341 bytes, `ret 8`.
// Body: size <= 0 -> nothing. Read(&compressedSize, 4); CArray<unsigned char> buffer(compressedSize) (vector<unsigned char>(n)
// 0x00514E20); Read(buffer.GetAsCArray(), compressedSize); CCompressorZlib (CACompressor(GetRequiredWorkspaceSize()) 0x00A3AEA0 /
// 0x00A3A7D0, vtable 0x01245974, Init 0x00A3AA10); InternalDecompress(buffer.GetAsCArray(), compressedSize, data, size)
// (0x00A3AB00) != size -> g_pfnAssertionFailed (0x013BC9FC) if installed; ~CCompressorZlib 0x00A3ACC0; free 0x00BFEA14.
// The inline stream Read is the landed CMemoryDataInputStream::Read (64-bit position range check, chunk memcpy fast
// path, ReadWithSrcChunkOverflow 0x00993CA0).
// Layout: engine/CDataInputStream.h (StreamPos +4, CurrentSourcePtr +0xC, SourceChunkBytesRemaining +0x14).
// Shape: CByteArray / CCompressorZlib models of the landed CDataOutputStream::WriteZlibCompressed 0x009967E0, the
// FABLE_ASSERT hook of the landed CCompressedMemoryDataInputStream sources. The count comes from an inline ReadLong()
// with its own local (a caller local is homed in the dead `size` slot); Read starts with `if (size <= 0) return;` and
// tests `size <= SourceChunkBytesRemaining` (size on the left for `cmp ebp,[ebx+14h] ; jg`).
// Opt: /O2 (16-aligned entry).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF93 (q11297): the local CByteArray model replaced by engine/CArray.h: CArray<unsigned char> (FableWin ??0?$CArray@E@@QAE@I@Z 0x00514E20,
//   out of line; Ego_d types these buffers CArray<unsigned char>), the null-tested release, GetAsCArray (the start, or its own address).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00589402/respell/00996230 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?ReadZlibCompressed@CDataInputStream@@UAEXPAXJ@Z
#include "rebuild_abi.h"
#define FABLE_RETAIL_CAFILE_ERRORCALLBACK
#include "engine/CAFile.h"
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#include "engine/CArray.h"
#include "engine/CCompressorZlib.h"
#define FABLE_RETAIL_CDATAINPUTSTREAM
#include "engine/CDataInputStream.h"

void CDataInputStream::ReadZlibCompressed(void* data, long size)
{
    if (size > 0) {
        const long compressedSize = ReadType<long>();
        CArray<unsigned char> buffer(compressedSize);
        Read(buffer.GetAsCArray(), compressedSize);
        CCompressorZlib compressor;
        const unsigned long written = compressor.InternalDecompress(
            buffer.GetAsCArray(), compressedSize, data, size);
        if (written != static_cast<unsigned long>(size))
            CAFile::DoErrorCallback();
    }
}
