// CDataInputStream::ReadCompressed(void* data, long size) -- read a block written by WriteCompressed: a short compressed byte count (-1 escapes to a long), the compressed bytes into a scratch buffer, LZSS-decompress all but the last three bytes into data, then read those three raw; an uncompressed block (count <= 0) is read straight into data
// Leaf: ?ReadCompressed@CDataInputStream@@UAEXPAXJ@Z
// (Ego_r.pdb and FableWin.pdb; slot 4 of the input stream tables. On the shared class since kit NE3_STREAM_UNIT_1, as ReadZlibCompressed 0x00996230)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00995FB0, length 629 bytes (+ int3 padding), `ret 8` (virtual).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) @ 0x00993CA0 (landed),
//          vector<unsigned char>(n) @ 0x00514E20, lzo1x_decompress_asm_fast(src, srcLen, dst, &dstLen, work) @ 0x00C069D0
//          (cdecl), g_pfnAssertionFailed @ 0x013BC9FC (installed debug hook), free @ 0x00BFEA14.
// Layout: engine/CDataInputStream.h (StreamPos +4, CurrentSourcePtr +0x0c, SourceChunkBytesRemaining +0x14).
// Shape: the CByteArray / inline Read / ReadLong models of the landed ReadZlibCompressed 0x00996230; the short count
//   comes from an inline ReadShort() widened with movsx; the decompressed length starts as `size` and the assertion
//   fires unless it came out as size - 3.
#include "rebuild_abi.h"
#define FABLE_RETAIL_CAFILE_ERRORCALLBACK   // CAFile::m_errorCallback 0x013BC9FC
#include "engine/CAFile.h"
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE
#include "engine/CArray.h"
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#include "engine/CDataInputStream.h"

extern "C" int __cdecl lzo1x_decompress_asm_fast(const unsigned char* src, unsigned int srcLen, unsigned char* dst,
                                        unsigned int* dstLen, void* work);   // 0x00C069D0

void CDataInputStream::ReadCompressed(void* data, long size)
{
    if (size > 0) {
        long compressedSize = ReadSWORD();
        if (compressedSize == -1)
            compressedSize = ReadSLONG();
        if (compressedSize > 0) {
            CArray<unsigned char> buffer(compressedSize);
            Read(buffer.GetAsCArray(), compressedSize);
            unsigned int written = size;
            lzo1x_decompress_asm_fast(buffer.GetAsCArray(), compressedSize, (unsigned char*)data, &written, 0);
            if (written != (unsigned int)(size - 3)) {
                CAFile::DoErrorCallback();
            }
            Read((unsigned char*)data + size - 3, 3);
        } else
            Read(data, size);
    }
}
