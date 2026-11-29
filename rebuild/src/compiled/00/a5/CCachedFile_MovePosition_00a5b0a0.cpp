// CCachedFile::MovePosition(long offset) -- moves the read position by `offset`, throwing CBBBFileException(11) with a message before the start or past the disk file's length
// Leaf: MovePosition
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5B0A0, 240 bytes incl. padding (ret 4).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, operator+(const CCharString&, const char*) @ 0x0099F600
//          (__fastcall, result in ecx), ~CCharString @ 0x0099EAE0, CCharString(const CCharString&) @ 0x0099EC30,
//          operator const char* @ 0x0099E4C0, _CxxThrowException @ 0x00BFEB84 (ThrowInfo 0x01369380 = CBBBFileException),
//          the disk file's slot 9 (+0x24, GetLength). Strings: "" 0x0122D70E, "Cannot move before beginning of file"
//          0x0129A8B8, "Cannot seek past end of file" 0x0129A898.
// Layout (landed CCachedFile models): +4 Position, +0x1C PDiskFile {object, count} (retail is 4 bytes below Ego_r.pdb from
//          DataBuffer on: the 12-byte STLport array), so the class is modelled locally.
// Shape: the exception model of the landed CMemoryFile::MovePosition 0x009E9140 (CBBBFileException(CCharString by value, type)
//          over an empty CExceptionBase(const char*)): message at [F+0], the exception at [F+4], the "" prefix and the by-value
//          copy in the dead `offset` slot; no EH frame, so the message is never destroyed. Both tests spell `Position + offset`
//          and the store is `Position += offset`: the first sum is only sign-tested (`add ecx,eax ; jns`), the second re-reads
//          Position into edi across GetLength. A shared `position` local CSEs the sum and drops the frame to 4 bytes.
// NF488 class port (2026-11-29, route B-nobase / R483-1, R484-5): the base is the shared CAFile (its engine header under the landed
// define block below, copied from the landed includer 00/9f/CInputEventPackage_CInputEventPackage_009f5690.cpp). CCachedFile stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#include "engine/CAFile.h"
// NF488 (header chain): the row's local class CCharString is dropped; the base header's chain defines it
class CExceptionBase {
public:
    CExceptionBase(const char*) { }
};
class CBBBFileException : public CExceptionBase {
public:
    enum EFileExceptionType { SeekOutOfRange = 11 };
    EFileExceptionType Type;
    CBBBFileException(CCharString text, EFileExceptionType type) : CExceptionBase(static_cast<const char*>(text)), Type(type) { }
};
// NF488 (route B, R482-1): the row's bodiless callee declaration of the base CAFile is dropped; the base header declares it
#include "engine/CCountedPointer.h"

class CCachedFile : public CAFile  { public:
    long                    Position;           // +0x04
    long                    BufferStartPosition;// +0x08
    unsigned char           DataBuffer[0x0c];   // +0x0C
    void*                   Pathname;           // +0x18
    CCountedPointer<CAFile> PDiskFile;          // +0x1C
    void MovePosition(long offset);
};

void CCachedFile::MovePosition(long offset)
{
    if (Position + offset < 0) {
        CCharString message = CCharString("", -1) + "Cannot move before beginning of file";
        throw CBBBFileException(message, CBBBFileException::SeekOutOfRange);
    }
    if (Position + offset > PDiskFile->GetLength()) {
        CCharString message = CCharString("", -1) + "Cannot seek past end of file";
        throw CBBBFileException(message, CBBBFileException::SeekOutOfRange);
    }
    Position += offset;
}