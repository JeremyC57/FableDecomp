// Leaf: ?CopyFileInternal@CWorld@@IBEXABVCWideString@@0@Z
// CWorld::CopyFileInternal(const CWideString&, const CWideString&) const -- copy one disk file to another through two CDiskFileWin32 objects
// Retail: Fable.exe @ 0x0049DD50, 124 bytes. PDB ?CopyFileInternal@CWorld@@IBEXABVCWideString@@0@Z (protected const)
// Callees: CDiskFileWin32(const CWideString&, FileAccessType, unsigned long) 0x0099AD80 (twice: access 1 = read for the
// source, 4 for the destination, both with flags 2), the static __fastcall CAFile::CopyFileW(CAFile&, CAFile&) 0x00998E70 (Ego_r.pdb; CopyFile under <windows.h>),
// and the inlined virtual ~CDiskFileWin32: vtable 0x0122D06C store, CDiskFileWin32::Close() 0x0099A920 (direct, as in
// any destructor), ~CWideString 0x0099B510 on Pathname, then ~CBaseClassNonCopyable 0x0099A300 (~CAFile is implicit and expanded).
// CDiskFileWin32 (28 bytes, PDB = retail): CAFile vptr +0, AccessType +4, Position +8, Length +0xC, WinFileHandle +0x10,
// Opened +0x14, CWideString Pathname +0x18. No EH frame in retail (the TU builds without /EHsc).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_COPYFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
class CWorld { public:
protected:
    void CopyFileInternal(const CWideString& source, const CWideString& destination) const;
public:
};

void CWorld::CopyFileInternal(const CWideString& source, const CWideString& destination) const
{
    CDiskFileWin32 sourceFile(source, FILE_ACCESS_READ, 2);
    CDiskFileWin32 destinationFile(destination, FILE_ACCESS_CREATE, 2);
    CAFile::CopyFileW(sourceFile, destinationFile);
}