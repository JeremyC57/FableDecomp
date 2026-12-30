// CDataOutputStream::Write(const CMemoryDataOutputStream& stream) -- write the memory stream's bytes through the virtual Write(const void*, long)
// Leaf: ?Write@CDataOutputStream@@QAEXABVCMemoryDataOutputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00995EB0, length 42 bytes.
// Callees: virtual slot 4 Write(const void*, long) on `this`.
// Shape: PeekData and GetLength (0x00995E70, 0x00994B40, ordinary functions of the same retail file) are expanded: the first byte's address, or the array's own
// address when it is empty (`sub esi,edx ; jne ; mov edx,eax`), and the length `end - begin`, read again after the test.
#include "engine/CMemoryDataOutputStream.h"

struct CRetailByteVector {                     // the stream's Data, CArray<char>: begin, end, end of storage
    unsigned char* m_pFirst;
    unsigned char* m_pLast;
    unsigned char* m_pEnd;
    long GetCount() const { return m_pLast - m_pFirst; }
    const void* GetData() const { return GetCount() != 0 ? (const void*)m_pFirst : (const void*)this; }
};

class CDataOutputStream { public:                     // engine/CDataOutputStream.h: vptr +0, NewLine +4
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void Write(const void* data, long length);   // slot 4
    void* NewLine_PStringData;                 // +0x04
    void Write(const CMemoryDataOutputStream& stream);
};

void CDataOutputStream::Write(const CMemoryDataOutputStream& stream)
{
    Write(((const CRetailByteVector*)stream.Data)->GetData(), ((const CRetailByteVector*)stream.Data)->GetCount());
}
