// Leaf: ??_GCCachedFile@@UAEPAXI@Z
// Flags: /O2 /Oy /W3
// Grade the scalar deleting entry from the constructor unit. Link the unit once.
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_FILL_NOINLINE
#include "engine/CCachedFile.h"

CCachedFile::CCachedFile(long bufferSize)
    : BufferStartPosition(0), DataBuffer(bufferSize, 0), Opened(false), BufferValid(false)
{
}
