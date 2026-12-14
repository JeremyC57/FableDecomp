// Leaf: ?GetPosition@CCachedFile@@UBEJXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#include "engine/CCachedFile.h"

long CCachedFile::GetPosition() const
{
    return Position;
}
