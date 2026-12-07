// CDiskFileWin32::Write -- write requested bytes, update position/length, throw typed file exceptions.
// Leaf: ?Write@CDiskFileWin32@@UAEXPBXJPAVCASuspendableProcess@@@Z
// Retail 0x0099AA90, length 314. Null buffer checked before the count; the requested count updates the position even on a short write.
// Port + respell (agent BEH55, 2026-12-07; T3 nf283 / NF283 D2, BEH54 lead): was the member of the made-up row-local `CDiskFileWriter`
//   (?Write@CDiskFileWriter@@QAEXPBXJPAVCASuspendableProcess@@@Z) on the generated (non-retail) layout with row-local exception classes.
//   Now the member on engine/CDiskFileWin32.h at the PDB spelling ?Write@CDiskFileWin32@@UAEXPBXJPAVCASuspendableProcess@@@Z (Ego_r +
//   FableWin; already bound to 0x0099AA90, witness 0x00A382E0; slot 4 of ??_7CDiskFileWin32@@6B@), the exception on
//   engine/CBBBFileException.h, the same form as the landed sibling Read 0x0099A960 (callees 0x0099EBF0 / 0x0099EC30 / 0x0099E4C0 /
//   0x0099EAE0 / _CxxThrowException 0x00BFEB84 in both). The hard-disk error callback 0x013BCA00 (Ego_d ?m_harddiskErrorCallback@CAFile@@,
//   one PDB) keeps its landed spelling through engine/CAFile.h's FABLE_RETAIL_CAFILE_SETCALLBACKS.
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_ERRORCALLBACK
#define FABLE_RETAIL_CAFILE_SETCALLBACKS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS
#include "engine/CDiskFileWin32.h"
#include "engine/CBBBFileException.h"
extern "C" __declspec(dllimport) int __stdcall WriteFile(void*,const void*,unsigned long,unsigned long*,void*);   // 0x0143FDA4
FABLE_FORCEINLINE CBBBFileException::CBBBFileException(CCharString message,EFileExceptionType type) : CExceptionBase(static_cast<const char*>(message)), Type(type) {}
void CDiskFileWin32::Write(const void* data, long size, CASuspendableProcess*)
{
    if (data == 0) {
        CCharString message("Null dst parameter", -1);
        throw CBBBFileException(message, CBBBFileException::BAD_PARAMETERS);
    }
    if (size == 0)
        return;
    if (AccessType != 2) {
        CCharString message("File is not open for writing", -1);
        throw CBBBFileException(message, CBBBFileException::NOT_OPEN_FOR_WRITING);
    }
    unsigned long written;
    if (WriteFile(WinFileHandle, data, size, &written, 0) != 1) {
        if (DebugMessage)
            DebugMessage("");
        CCharString message("Error writing file", -1);
        throw CBBBFileException(message, CBBBFileException::CANNOT_WRITE);
    }
    Position += size;
    if (Position > Length)
        Length = Position;
}
