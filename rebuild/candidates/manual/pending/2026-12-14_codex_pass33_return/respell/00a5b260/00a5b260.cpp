// Leaf: ?Open@CCachedFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#include "engine/CCachedFile.h"
#include "engine/CBBBFileException.h"
inline CBBBFileException::CBBBFileException(CCharString message, EFileExceptionType type)
    : CExceptionBase(static_cast<const char*>(message)), Type(type)
{
}

#define FABLE_RETAIL_CDISKFILEWIN32
#include "engine/CDiskFileWin32.h"
void CCachedFile::Open(const CWideString& filename, FileAccessType access, unsigned long flags)
{
    const CWideString path = ConvertPathToFullPath(filename);
    if (PathExists(path)) {
        CDiskFileWin32 file(filename, access, flags);
        BufferValid = false;
        Pathname = filename;
        Position = 0;
        Opened = true;
        PDiskFile.Reset(file.Clone());
        return;
    }
    CCharString message = CCharString("File does not exist: ") + path.ToCharString();
    throw CBBBFileException(message, CBBBFileException::BAD_PATH);
}
