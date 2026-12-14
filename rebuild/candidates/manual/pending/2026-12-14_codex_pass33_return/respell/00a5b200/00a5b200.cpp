// Leaf: ?GetLength@CCachedFile@@UBEJXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#include "engine/CCachedFile.h"

long CCachedFile::GetLength() const
{
    CAFile* file = PDiskFile.Get();
    if (!file)
        return 0;
    return file->GetLength();
}
