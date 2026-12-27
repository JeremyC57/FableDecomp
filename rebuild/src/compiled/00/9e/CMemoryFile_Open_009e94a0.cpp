// CMemoryFile::Open(const CWideString& pathname, FileAccessType access, unsigned long flags) -- open a memory file: when the file exists on disk read it whole into the buffer, otherwise (read-only access) throw a "File does not exist" file exception; then record the name, rewind and mark it open
// Leaf: ?Open@CMemoryFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E94A0, length 324 bytes (padded to 336), `ret 0Ch`.
// Callees: ConvertPathToFullPath @ 0x00999110 and PathExists @ 0x00999230 (both `__fastcall`; the first returns a CWideString through
//   ecx with the path in edx), CDiskFileWin32(const CWideString&, FileAccessType, unsigned long) @ 0x0099AD80 / Read @ 0x0099A960 /
//   the inlined ~CDiskFileWin32 (vtable 0x0122D06C, Close 0x0099A920, ~CWideString 0x0099B510, ~CBaseClassNonCopyable 0x0099A300),
//   vector<unsigned char>::resize(size_type, const unsigned char&) @ 0x00486189, CWideString::ToCharString @ 0x0099B2C0,
//   CCharString(const char*, long) @ 0x0099EBF0, `__fastcall` operator+(const CCharString&, const CCharString&) @ 0x0099F570, the
//   CCharString copy ctor 0x0099EC30 / operator const char* 0x0099E4C0 / dtor 0x0099EAE0, _CxxThrowException @ 0x00BFEB84 with the
//   CBBBFileException ThrowInfo 0x01369380, CWideString::operator= @ 0x0099B7D0.
// Layout: as the landed CMemoryFile::Read 0x009E9220 / MovePosition: AccessType +4, Position +8, Length +0xc, DataBuffer +0x10 (here
//   the 12-byte STLport vector<unsigned char>), Opened +0x1c, Pathname +0x20 (engine/CMemoryFile.h with
//   FABLE_RETAIL_CMEMORYFILE). String "File does not exist: " @ 0x0129C37C.
// Shape: the exception path follows the landed Read (no EH frame: the TU has no /EHsc, the throw leaves locals undestroyed).
// Table (kit C_DISKFILE_2): CDiskFileWin32 comes from engine/CDiskFileWin32.h and the strings from fable_string.h; the class table 0x0122D06C is whole.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // vector<unsigned char>::resize 0x00486189 is called
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_MEMORY_FILE_LIFETIME_PASS33          // constructor and destructor declared only
#define FABLE_RETAIL_CAFILE
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CMemoryFile.h"
                    // 0x00999230

class CExceptionBase {
public:
    CExceptionBase(const char*) { }
};
class CBBBFileException : public CExceptionBase {
public:
    enum EFileExceptionType { NullParameter = 1, NotOpenForWriting = 2, ReadPastEnd = 3, FileNotFound = 10, SeekOutOfRange = 11 };
    EFileExceptionType Type;
    CBBBFileException(CCharString text, EFileExceptionType type) : CExceptionBase(static_cast<const char*>(text)), Type(type) { }
};

class CASuspendableProcess;

void CMemoryFile::Open(const CWideString& pathname, FileAccessType access, unsigned long flags)
{
    CWideString fullPath = CAFile::ConvertPathToFullPath(pathname);
    if (CAFile::PathExists(fullPath)) {
        CDiskFileWin32 file(pathname, access, flags);
        Length = file.GetLength();
        DataBuffer.resize(file.GetLength(), 0);
        if (Length > 0)
            file.Read(DataBuffer.begin(), file.GetLength(), 0);
        AccessType = access;
    } else {
        if (access == FILE_ACCESS_READ) {
            CCharString message = CCharString("File does not exist: ", -1) + ((CWideString*)&fullPath)->ToCharString();
            throw CBBBFileException(message, CBBBFileException::FileNotFound);
        }
        AccessType = access;
    }
    Pathname = pathname;
    Position = 0;
    Length = DataBuffer.size();
    Opened = true;
}