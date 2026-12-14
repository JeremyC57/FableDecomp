// Leaf: ?GetPathname@CCachedFile@@UBE?AVCWideString@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#include "engine/CCachedFile.h"

CWideString CCachedFile::GetPathname() const
{
    return Pathname;
}
