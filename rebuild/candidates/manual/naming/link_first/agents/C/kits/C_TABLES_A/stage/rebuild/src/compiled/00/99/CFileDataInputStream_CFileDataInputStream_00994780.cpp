// CFileDataInputStream::~CFileDataInputStream() -- closes the file, then unwinds to CDataStream/CBaseClass
// Leaf: ??1CFileDataInputStream@@UAE@XZ
// Retail: Fable.exe @ 0x00994780, 28 bytes. Stores the CFileDataInputStream vptr (0x0129A728), calls Close() directly
// (slot 3, 0x00994300), stores the CDataStream vptr (0x0129A69C; the intermediate CDataInputStream has an implicit dtor,
// so no store of its own), then tail-jumps to the out-of-line ~CBaseClassNonCopyable (0x0099A300; its body stores the CBaseClass
// vptr 0x01231710 and returns).
// Callee identity (advisor t03 audit, kit t06, 2026-12-15): retail RTTI gives CDataStream : CBaseClassNonCopyable : CBaseClass
// (rtti_bases over Fable.exe; CFileDataInputStream -> CDataInputStream -> CDataStream -> CBaseClassNonCopyable -> CBaseClass), and the
// landed row 0x0099A300 is ??1CBaseClassNonCopyable@@MAE@XZ while ~CBaseClass is 0x0099A2E0 (Ego_r orders ??1CBaseClass, then
// ??0 / ??1CBaseClassNonCopyable). The local CDataStream derived from CBaseClass, so the tail call bound ~CBaseClass to 0x0099A300
// (relocation-masked). Now it derives from the shared engine/CBaseClassNonCopyable.h: bytes unchanged, the tail call is respelt.
// Layout: engine/CFileDataInputStream.h / CDataInputStream.h are flat data-only headers; the destructor needs the
// polymorphic hierarchy (rtti-vtables.tsv), so the classes are modelled locally with the PDB data members.
class CAFile;
#include "engine/CBaseClassNonCopyable.h"             // ~CBaseClassNonCopyable 0x0099A300 (CBaseClass: ~CBaseClass 0x0099A2E0)
// Types that the virtual functions below name (declarations only)
class CCharString;
class CWideString;
class CDataStream : public CBaseClassNonCopyable {
public:
    virtual ~CDataStream() {}
    virtual void SetPosition(unsigned long) = 0;
    virtual unsigned long GetPosition() const = 0;
    virtual void Close() = 0;
    
};
class CDataInputStream : public CDataStream {
public:
    virtual void SetPosition(unsigned long);
    virtual unsigned long GetPosition() const;
    virtual void Close();
    virtual void ReadCompressed(void*, long);
    virtual void ReadZlibCompressed(void*, long);
    virtual CCharString ReadNullTerminatedString();
    virtual CWideString ReadNullTerminatedWString();
private:
    virtual void InternalReadNextSourceChunk(const unsigned char*&, long&);
    virtual bool NeedsBufferedRead(long);
    virtual void InternalReadUnbuffered(unsigned char*, long);
public:
    unsigned long  StreamPos;                            // +0x04
    long           StreamSize;                           // +0x08
    unsigned char* CurrentSourcePtr;                     // +0x0c
    unsigned long  SourceChunkStreamPos;                 // +0x10
    long           SourceChunkBytesRemaining;            // +0x14
};
class CFileDataInputStream : public CDataInputStream {
public:
    CAFile*        File;                                 // +0x18
    unsigned char* Buffer;                               // +0x1c
    long           BufferSize;                           // +0x20
    virtual ~CFileDataInputStream();
    virtual void Close();
private:
    virtual void InternalReadNextSourceChunk(const unsigned char*&, long&);
    virtual bool NeedsBufferedRead(long);
    virtual void InternalReadUnbuffered(unsigned char*, long);
public:
    
};
CFileDataInputStream::~CFileDataInputStream()
{
    Close();
}