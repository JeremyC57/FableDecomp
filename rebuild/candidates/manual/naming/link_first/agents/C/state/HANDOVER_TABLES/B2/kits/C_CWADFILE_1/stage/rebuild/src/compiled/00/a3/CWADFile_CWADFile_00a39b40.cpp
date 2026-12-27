// CWADFile -- one entry of a WAD bank, read through the interface of CAFile: all functions of its source file
// Leaf: ??0CWADFile@@QAE@AAVCWADBank@@@Z
// Retail: Fable.exe (TLC, VC7.1). The functions stand in the order of retail's file:
//   0x00A39B40 CWADFile(CWADBank&)               0x00A39B70 CWADFile(const CWADFile&)
//   0x00A39BA0 Close                             0x00A39BB0 Read
//   0x00A39BE0 Write                             0x00A39BF0 SetPosition
//   0x00A39C00 MovePosition                      0x00A39C10 GetPosition
//   0x00A39C20 GetLength                         0x00A39C30 IsIOFinished
//   0x00A39C40 GetPathname                       0x00A39C70 GetAlignment
//   0x00A39C80 Clone                             0x00A39CC0 InternalOpen
//   0x00A39D20 GetFileInformation                0x00A39D80 CWADFile(CWADBank&, ...)
//   0x00A39DC0 Open                              0x00A39DD0 SetLength
//   0x00A39DE0 IsOpen                            0x00A39DF0 the deleting destructor
// Class table 0x0129CF8C, 16 slots. The destructor is implicit (compiler-made in Ego_r.pdb). Each address has a file that only includes this one.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_PRIMITIVE_STAT_NAMES
#define FABLE_RETAIL_CBANKFILE_PEEKENTRYUPDATEDATA
#define FABLE_RETAIL_CBANKFILE_GETALIGNMENT_DECL
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_CBANKFILE_READENTRYDATA
#define FABLE_RETAIL_CBANKFILE_ENTRYSYMBOL
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_READINFO
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_CDATEANDTIME_CTOR
#define FABLE_RETAIL_CWADFILE
#define FABLE_RETAIL_CWADFILE_COMPLETE
#include "fable_string.h"
#include "engine/CWADBank.h"
#include "engine/CBankFileEntryUpdateData.h"
#include "engine/CFileInformation.h"
#include "engine/CWADFile.h"

CWADFile::CWADFile(CWADBank& bank)                                                                 // 0x00A39B40
    : Bank(&bank), Index(0), FilePos(0)
{
}

CWADFile::CWADFile(const CWADFile& other)                                                          // 0x00A39B70
    : Bank(other.Bank), Index(other.Index), FilePos(other.FilePos)
{
}

void CWADFile::Close()                                                                             // 0x00A39BA0
{
    Index = 0;
    FilePos = 0;
}

void CWADFile::Read(void* buffer, long size, CASuspendableProcess*)                                // 0x00A39BB0
{
    Bank->ReadEntryData(Index, FilePos, buffer, size);
    FilePos += size;
}

void CWADFile::Write(const void*, long, CASuspendableProcess*)                                     // 0x00A39BE0
{
}

void CWADFile::SetPosition(long position)                                                          // 0x00A39BF0
{
    FilePos = position;
}

void CWADFile::MovePosition(long offset)                                                           // 0x00A39C00
{
    FilePos += offset;
}

long CWADFile::GetPosition() const                                                                 // 0x00A39C10
{
    return FilePos;
}

long CWADFile::GetLength() const                                                                   // 0x00A39C20
{
    return Bank->GetEntryDataSize(Index);
}

bool CWADFile::IsIOFinished() const                                                                // 0x00A39C30
{
    return true;
}

CWideString CWADFile::GetPathname() const                                                          // 0x00A39C40
{
    return Bank->GetEntrySymbol(Index).ToWideString();
}

long CWADFile::GetAlignment() const                                                                // 0x00A39C70
{
    return Bank->GetAlignment();
}

CAFile* CWADFile::Clone() const                                                                    // 0x00A39C80
{
    return new CWADFile(*this);
}

void CWADFile::InternalOpen(const CWideString& name, FileAccessType, unsigned long)                // 0x00A39CC0
{
    Index = Bank->FindIndexBySymbolCRC(name.ToCharString().GetCRC());
    FilePos = 0;
}

CFileInformation CWADFile::GetFileInformation()                                                    // 0x00A39D20
{
    CFileInformation information;
    Bank->PeekEntryUpdateData(Index)->ReadInfo(0, &information, sizeof(information));
    return information;
}

CWADFile::CWADFile(CWADBank& bank, const CWideString& name, FileAccessType access, unsigned long flags)   // 0x00A39D80
    : Bank(&bank), Index(0), FilePos(0)
{
    InternalOpen(name, access, flags);
}

void CWADFile::Open(const CWideString& name, FileAccessType access, unsigned long flags)           // 0x00A39DC0
{
    InternalOpen(name, access, flags);
}

void CWADFile::SetLength(long)                                                                     // 0x00A39DD0
{
}

bool CWADFile::IsOpen() const                                                                      // 0x00A39DE0
{
    return Index != 0;
}
