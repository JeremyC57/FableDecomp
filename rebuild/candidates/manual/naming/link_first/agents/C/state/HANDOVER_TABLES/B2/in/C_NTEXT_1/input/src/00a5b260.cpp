// CCachedFile::Open(filename, access, flags) -- opens an existing file through a copy of a CDiskFileWin32 behind the cache; else an exception
// Leaf: ?Open@CCachedFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x00A5B260, 265 bytes.
// Callees: ConvertPathToFullPath 0x00999110, PathExists 0x00999230, the constructor of CDiskFileWin32 0x0099AD80, its Clone 0x0099AE00,
// CCountedPointer<CAFile>::Reset 0x0050F550, CWideString::ToCharString 0x0099B2C0. The destructor of the local file is expanded here.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CBBBFileException.h"
#include "engine/CCachedFile.h"

inline CBBBFileException::CBBBFileException(CCharString message, EFileExceptionType type)
    : CExceptionBase(static_cast<const char*>(message)), Type(type)
{
}

void CCachedFile::Open(const CWideString& filename, FileAccessType access, unsigned long flags)
{
    CWideString path = CAFile::ConvertPathToFullPath(filename);
    if (CAFile::PathExists(path)) {
        CDiskFileWin32 file(filename, access, flags);
        BufferValid = false;
        Pathname = filename;
        Position = 0;
        Opened = true;
        PDiskFile.Reset(file.Clone());
        return;
    }
    CCharString message = CCharString("File does not exist: ", -1) + path.ToCharString();
    throw CBBBFileException(message, CBBBFileException::BAD_PATH);
}
