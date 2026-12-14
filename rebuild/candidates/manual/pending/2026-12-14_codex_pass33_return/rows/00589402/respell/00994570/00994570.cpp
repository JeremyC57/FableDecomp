// Flags: /O2 /Oy /W3
// Leaf: ?OpenMemorySource@CMemoryDataInputStream@@QAEXPBXK@Z
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_MEMORY_SOURCE_PASS33
#define FABLE_RETAIL_CDATAINPUTSTREAM
#include "engine/CDataInputStream.h"

#include "engine/CMemoryDataInputStream.h"

void CMemoryDataInputStream::OpenMemorySource(const void* source, unsigned long size)
{
    StreamPos = 0;
    SourceChunkStreamPos = 0;
    CurrentSourcePtr = static_cast<const unsigned char*>(source);
    StreamSize = size;
    SourceChunkBytesRemaining = size;
    StreamSource = static_cast<const unsigned char*>(source);
}
