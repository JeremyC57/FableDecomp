// Leaf: ?SetPosition@CDiskFileWin32@@UAEXJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDISKFILEWIN32
#include "engine/CDiskFileWin32.h"
#include "engine/CBBBFileException.h"
extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer(void* file, long distance, long* distanceHigh,
                                                                        unsigned long moveMethod);   // 0x0143FDE8
extern "C" __declspec(dllimport) int __stdcall FlushFileBuffers(void* file);                     // 0x0143FDA8

enum { FILE_BEGIN = 0, FILE_CURRENT = 1 };

union LARGE_INTEGER {
    struct {
        unsigned long LowPart;
        long          HighPart;
    };
    __int64 QuadPart;
};

// Inline-budget: the sibling Write and Read expand conversion and construction.
FABLE_FORCEINLINE CBBBFileException::CBBBFileException(CCharString message,EFileExceptionType type)
    : CExceptionBase(static_cast<const char*>(message)), Type(type) {}

void CDiskFileWin32::SetPosition(long position)
{
    if (Position != position) {
        SetFilePointer(WinFileHandle, 0, 0, FILE_CURRENT);
        if (position > Length) {
            CCharString message("Cannot seek past end of file", -1);
            throw CBBBFileException(message, CBBBFileException::BAD_SEEK);
        }
        Position = position;
        LARGE_INTEGER distance;
        distance.QuadPart = position;
        FlushFileBuffers(WinFileHandle);
        LARGE_INTEGER* p = &distance;
        SetFilePointer(WinFileHandle, p->LowPart, 0, FILE_BEGIN);
    }
}
