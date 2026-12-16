// CDefStringTable::ReadTable(CDataInputStream&) -- read the magic (discarded), the random id, the string count and the blob size, then size the string stream, fill it from the input stream and publish the blob start (past its first word) in the global string-table pointer
// Leaf: ?ReadTable@CDefStringTable@@QAEXAAVCDataInputStream@@@Z
// Naming kit P4A_C7A (PLAN4 C7, PDB-hint; ruling R11 tier B + caller match): ?ReadTable@CDefStringTable@@QAEXAAVCDataInputStream@@@Z (the stream
//   as CDataInputStream&) is in the Ego_r and FableWin name sets. Placement: Ego_r object order, name-blind, and the caller match: the landed
//   CDefStringTable::LoadTable 0x009D4C30 calls this address, and its FableWin proc calls the hint at the same position (2 of 4). Was
//   ...@@QAEXAAUCDataInputStreamReader@@@Z (the row's reader view); the body reads through that view of the same object.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D4AB0, length 368 bytes (+ int3 padding), `ret 4`.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) @ 0x00993CA0 (landed) for the four inlined 4-byte reads,
// CMemoryDataOutputStream::ReserveSize(long) @ 0x00996BC0 (a thunk onto the +8 buffer, label unverified), CMemoryDataOutputStream::
// ReadFromInputStream(CDataInputStream&, long) @ 0x00996970 (a thunk onto 0x009964E0, label unverified), CMemoryDataOutputStream::PeekData()
// @ 0x00995E70. Global 0x013CA824: the string-table data pointer (blob + 4).
// Layout: retail CDefStringTable as the landed WriteTable (0x009D4A50): StringStream +0x0c (24 bytes), StringCount +0x24, RandomID +0x2c.
// CDataInputStream: engine/CDataInputStream.h (StreamPos +4, CurrentSourcePtr +0x0c, SourceChunkBytesRemaining +0x14).
// Shape: four inlined ReadLong()s of the landed ReadPixelFormat (0x00994670) family; the helper's frame word lives in the dead
// argument slot (no frame of its own); the stream sub-object is addressed once (`add edi,0Ch`) through a named pointer.
#include "fable_compiler.h"
#define FABLE_CDATAINPUTSTREAM_FRIEND struct CDataInputStreamReader   // reaches the private CDataInputStream::ReadWithSrcChunkOverflow (0x00993CA0)
#include "engine/CDataInputStream.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)

struct CDataInputStreamReader : CDataInputStream {         // the engine layout plus the retail member functions
    static FABLE_FORCEINLINE bool IsValidPosition(__int64 position) { return position >= 0 && position <= 0x7fffffff; }
    FABLE_FORCEINLINE void Read(void* buffer, long size)
    {
        if (size <= 0)
            return;
        __int64 newPosition = (__int64)(StreamPos + size);
        if (!IsValidPosition(newPosition))
            return;
        if (size <= SourceChunkBytesRemaining) {
            memcpy(buffer, CurrentSourcePtr, size);
            CurrentSourcePtr = (unsigned char*)CurrentSourcePtr + size;
            SourceChunkBytesRemaining -= size;
            StreamPos += size;
        }
        else
            ReadWithSrcChunkOverflow((unsigned char*)buffer, size);
    }
    FABLE_FORCEINLINE long ReadLong()
    {
        long value;
        Read(&value, 4);
        return value;
    }
};

class CMemoryDataOutputStream { public:                           // 24 bytes
    unsigned char _body[0x18];
    void ReadFromInputStream(CDataInputStreamReader& in, long size);   // 0x00996970
    void const* PeekData() const;                                      // 0x00995E70
public:
    void ReserveSize(unsigned long);   // 0x00996BC0
};
extern void* g_pStringTableData;                           // 0x013CA824

struct CDefStringTable {
    unsigned char           StringMap[0xc];                // +0x00 map<CCharString, long>
    CMemoryDataOutputStream StringStream;                  // +0x0c
    unsigned long           StringCount;                   // +0x24
    unsigned long           SharedCount;                   // +0x28
    unsigned long           RandomID;                      // +0x2c
    void ReadTable(CDataInputStream& stream);
};

void CDefStringTable::ReadTable(CDataInputStream& stream)
{
    CDataInputStreamReader& in = static_cast<CDataInputStreamReader&>(stream);
    in.ReadLong();
    RandomID = in.ReadLong();
    StringCount = in.ReadLong();
    long size = in.ReadLong();
    CMemoryDataOutputStream* data = &StringStream;
    data->ReserveSize(size);
    data->ReadFromInputStream(in, size);
    g_pStringTableData = (unsigned char*)((void*)data->PeekData()) + 4;
}