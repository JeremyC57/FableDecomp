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
