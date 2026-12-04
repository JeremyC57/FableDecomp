// Leaf: ?Read@CDiskFileWin32@@UAEXPAXJPAVCASuspendableProcess@@@Z
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS
#include "engine/CDiskFileWin32.h"
#include "engine/CBBBFileException.h"
extern "C" __declspec(dllimport) int __stdcall ReadFile(void*,void*,unsigned long,unsigned long*,void*);

FABLE_FORCEINLINE CBBBFileException::CBBBFileException(CCharString message,EFileExceptionType type) : CExceptionBase(static_cast<const char*>(message)), Type(type) {}
void CDiskFileWin32::Read(void* destination, long size, CASuspendableProcess* process)
{
    if (destination == 0) {
        CCharString message("Null dst parameter", -1);
        throw CBBBFileException(message, CBBBFileException::BAD_PARAMETERS);
    }
    if (size != 0) {
        if (Position == Length) {
            CCharString message("Cannot read past end of file", -1);
            throw CBBBFileException(message, CBBBFileException::END_OF_FILE);
        }
        unsigned long bytesRead;
        if (ReadFile(WinFileHandle, destination, size, &bytesRead, 0) != 1) {
            CCharString message("Cannot read file", -1);
            throw CBBBFileException(message, CBBBFileException::CANNOT_READ);
        }
        Position += bytesRead;
    }
}