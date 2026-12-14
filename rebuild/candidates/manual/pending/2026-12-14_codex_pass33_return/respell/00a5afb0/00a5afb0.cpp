// Leaf: ?Write@CCachedFile@@UAEXPBXJPAVCASuspendableProcess@@@Z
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

void CCachedFile::Write(const void*, long, CASuspendableProcess*)
{
    CCharString message = CCharString("") + "File is not open for writing";
    throw CBBBFileException(message, CBBBFileException::NOT_OPEN_FOR_WRITING);
}
