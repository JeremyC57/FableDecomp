// CCRCSymbolMap::SaveBinary(const CWideString& filename) -- serialise the CRC -> symbol map into a memory stream (count, then each key/value pair) and write the buffer to a new disk file
// Leaf: ?SaveBinary@CCRCSymbolMap@@QAEXABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A382E0, 198 bytes (ret 4).
// Callees: CMemoryDataOutputStream::CMemoryDataOutputStream @ 0x00996AF0 / ~ @ 0x00996B30, CDataOutputStream::WriteSLONG
//          @ 0x00993EB0, CDiskFileWin32::CDiskFileWin32(const CWideString&, FileAccessType, ulong) @ 0x0099AD80 (access 4 =
//          write, flags 2), CMemoryDataOutputStream::GetLength @ 0x00994B40 / PeekData @ 0x00995E70, CDiskFileWin32::Write
//          @ 0x0099AA90, then the local file's inline destructor (vtable 0x0122D06C, Close @ 0x0099A920, ~CWideString
//          @ 0x0099B510, ~CBaseClassNonCopyable @ 0x0099A300). Manifest labels of 0x00994B40 / 0x00996B30 are propagated.
// Layout (Ego_r.pdb CCRCSymbolMap): SLONGMap CVectorMap<unsigned long, long> +4 (the retail vector {first +4, last +8}),
//          8-byte {key, value} pairs.
// Shape: size() is the inline (last - first) / 8 re-read every iteration; the file's Write arguments are evaluated right to left.
// Table (kit C_DISKFILE_2): CDiskFileWin32 comes from engine/CDiskFileWin32.h and the strings from fable_string.h; the class table 0x0122D06C is whole.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
class CASuspendableProcess;

class CDataOutputStream { public:
    virtual void v00();
    void WriteSLONG(long value);                   // 0x00993EB0
};
class CMemoryDataOutputStream : public CDataOutputStream {
public:
    unsigned long GetLength() const;   // 0x00994B40 (Ego_r.pdb ?GetLength@CMemoryDataOutputStream@@QBEKXZ)
private: public:
    unsigned char _body[0x14];                     // +0x04 .. +0x17
    CMemoryDataOutputStream();                     // 0x00996AF0
    virtual ~CMemoryDataOutputStream();                    // 0x00996B30
    void const* PeekData() const;                              // 0x00995E70
};

struct CSymbolPair {
    unsigned long first;                           // CRC
    long          second;                          // symbol
};
struct CVectorMap {
    CSymbolPair* m_pFirst;                         // +0
    CSymbolPair* m_pLast;                          // +4
    CSymbolPair* m_pEnd;                           // +8
    unsigned int size() const { return m_pLast - m_pFirst; }
    CSymbolPair& operator[](unsigned int i) { return m_pFirst[i]; }
};

class CCRCSymbolMap {
public:
    void*      __vftable;                          // +0x00
    CVectorMap SLONGMap;                           // +0x04
    void SaveBinary(const CWideString& filename);
};

void CCRCSymbolMap::SaveBinary(const CWideString& filename)
{
    CMemoryDataOutputStream stream;
    stream.WriteSLONG(SLONGMap.size());
    for (unsigned int i = 0; i < SLONGMap.size(); ++i) {
        stream.WriteSLONG(SLONGMap[i].first);
        stream.WriteSLONG(SLONGMap[i].second);
    }
    CDiskFileWin32 file(filename, FILE_ACCESS_CREATE, 2);
    file.Write(((void*)stream.PeekData()), ((CMemoryDataOutputStream*)&stream)->GetLength(), 0);
}