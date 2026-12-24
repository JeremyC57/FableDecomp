// CWADFile::CWADFile(const CWADFile& other) -- copy constructor: default base, then bank, index and position copied
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A39B70, length 42 bytes (+ int3 padding).
// Leaf: ??0CWADFile@@QAE@ABV0@@Z
// Callee: CBaseClassNonCopyable::CBaseClassNonCopyable() @ 0x0099A2F0 (the DEFAULT base constructor -- an implicit copy constructor would copy the base inline).
// Shape: the vtable store comes right after the argument load and before the member copies (each copy through its own
// register); a user copy constructor with an initialiser list. Local polymorphic model (see 0x00A39B40).
class CBankFileAsync;

// Types that the virtual functions below name (declarations only)
class CAFile;
class CASuspendableProcess;
class CFileInformation;
class CWideString;
enum FileAccessType;
/* CBaseClassNonCopyable: from the shared header */

#include "engine/CAFile.h"
class CWADFile : public CAFile { public:                   // vtable 0x0129CF8C (rtti-vtables.tsv); sizeof 0x10
    CBankFileAsync* Bank;                   // +0x04
    unsigned long   Index;                  // +0x08
    long            FilePos;                // +0x0c
    CWADFile(CBankFileAsync* bank);
    CWADFile(const CWADFile& other);
    virtual void Open(const CWideString&, FileAccessType, unsigned long);
    virtual void Close();
    virtual void Read(void*, long, CASuspendableProcess*);
    virtual void Write(const void*, long, CASuspendableProcess*);
    virtual void SetPosition(long);
    virtual void MovePosition(long);
    virtual long GetPosition() const;
    virtual void SetLength(long);
    virtual long GetLength() const;
    virtual bool IsOpen() const;
    virtual CWideString GetPathname() const;
    virtual bool IsIOFinished() const;
    virtual long GetAlignment() const;
    virtual CAFile* Clone() const;
    virtual CFileInformation GetFileInformation();

};

CWADFile::CWADFile(const CWADFile& other) : Bank(other.Bank), Index(other.Index), FilePos(other.FilePos)
{
}