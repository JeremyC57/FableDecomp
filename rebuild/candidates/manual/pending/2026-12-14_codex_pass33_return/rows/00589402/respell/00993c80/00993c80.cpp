// Flags: /O2 /Oy /W3
// Leaf: ?Close@CDataInputStream@@UAEXXZ
#define FABLE_RETAIL_CDATAINPUTSTREAM
#include "engine/CDataInputStream.h"

void CDataInputStream::Close()
{
    StreamPos = 0;
    StreamSize = 0;
    SourceChunkStreamPos = 0;
    SourceChunkBytesRemaining = 0;
    CurrentSourcePtr = 0;
}
