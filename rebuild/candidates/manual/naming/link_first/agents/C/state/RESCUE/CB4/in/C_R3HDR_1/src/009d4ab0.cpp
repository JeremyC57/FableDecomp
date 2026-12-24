// CDefStringTable::ReadTable(CDataInputStream&) -- read the magic (discarded), the random id, the string count and the blob size, then size the string stream, fill it from the input stream and publish the blob start (past its first word) in the global string-table pointer
// Leaf: ?ReadTable@CDefStringTable@@QAEXAAVCDataInputStream@@@Z
// Identity: the name is in the Ego_r.pdb and FableWin.pdb name sets; CDefStringTable::LoadTable 0x009D4C30 calls this address where its FableWin
//   counterpart calls the name.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D4AB0, length 368 bytes (+ int3 padding), `ret 4`.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) 0x00993CA0 for the four inlined 4-byte reads,
//   CMemoryDataOutputStream::ReserveSize(unsigned long) 0x00996BC0, CDataOutputStream::CopyFrom(CDataInputStream&, unsigned long) 0x00996970,
//   CMemoryDataOutputStream::PeekData() 0x00995E70. Global 0x013CA824: the string-table data pointer (blob + 4).
// Layout: retail CDefStringTable as the landed WriteTable (0x009D4A50): StringStream +0x0c (24 bytes), StringCount +0x24, RandomID +0x2c.
// CDataInputStream: engine/CDataInputStream.h (StreamPos +4, CurrentSourcePtr +0x0c, SourceChunkBytesRemaining +0x14).
// Shape: four inlined ReadLong()s of the landed ReadPixelFormat (0x00994670) family; the helper's frame word lives in the dead
// argument slot (no frame of its own); the stream sub-object is addressed once (`add edi,0Ch`) through a named pointer.
#include "fable_compiler.h"
#include <string.h>
#pragma intrinsic(memcpy)
#include "fable_string.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#include "engine/CDataInputStream.h"
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_COPYFROM
#include "engine/CDataOutputStream.h"
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM_RESERVESIZE
#include "engine/CMemoryDataOutputStream.h"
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
    stream.ReadType<long>();
    RandomID = stream.ReadType<long>();
    StringCount = stream.ReadType<long>();
    long size = stream.ReadType<long>();
    CMemoryDataOutputStream* data = &StringStream;
    data->ReserveSize(size);
    data->CopyFrom(stream, size);
    g_pStringTableData = (unsigned char*)((void*)data->PeekData()) + 4;
}
