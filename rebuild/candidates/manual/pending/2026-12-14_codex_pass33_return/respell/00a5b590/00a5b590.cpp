// Leaf: ??0CCachedFile@@QAE@J@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_FILL_NOINLINE
#include "engine/CCachedFile.h"

CCachedFile::CCachedFile(long bufferSize)
    : BufferStartPosition(0), DataBuffer(bufferSize, 0), Opened(false), BufferValid(false)
{
}
