#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "rebuild_abi.h"
#define FABLE_RETAIL_CAFILE_ERRORCALLBACK
#include "engine/CAFile.h"
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}

#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMemoryDataInputStream.h"

static unsigned char bytes[64];
static unsigned available;
static unsigned overflowCalls;
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CDataStream::~CDataStream() {}
inline CDataInputStream::CDataInputStream()
    : StreamPos(7), StreamSize(sizeof(bytes)), CurrentSourcePtr(bytes),
      SourceChunkStreamPos(3), SourceChunkBytesRemaining(available) {}
inline void CDataInputStream::SetPosition(unsigned long pos)
{
    assert(StreamPos == pos && SourceChunkStreamPos == 0);
    assert(SourceChunkBytesRemaining == StreamSize);
    assert(CurrentSourcePtr == (StreamSize ? bytes : 0));
}
inline void CDataInputStream::Close() { abort(); }
inline void CDataInputStream::ReadZlibCompressed(void*,long) { abort(); }
inline void CDataInputStream::ReadCompressed(void*,long) { abort(); }
inline CCharString CDataInputStream::ReadNullTerminatedString() { abort(); }
inline CWideString CDataInputStream::ReadNullTerminatedWString() { abort(); }
inline void CDataInputStream::InternalReadNextSourceChunk(const unsigned char*&,long&) { abort(); }
inline bool CDataInputStream::NeedsBufferedRead(long) { abort(); }
inline void CDataInputStream::InternalReadUnbuffered(unsigned char*,long) { abort(); }
inline void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* out, long count)
{
    assert(count > SourceChunkBytesRemaining && count <= StreamSize);
    ++overflowCalls;
    memcpy(out, CurrentSourcePtr, count);
    CurrentSourcePtr += count;
    StreamPos += count;
    SourceChunkBytesRemaining = 0;
}
inline void CMemoryDataInputStream::ReadCompressed(void*,long) { abort(); }
inline CCharString CMemoryDataInputStream::ReadNullTerminatedString() { abort(); }
inline CWideString CMemoryDataInputStream::ReadNullTerminatedWString() { abort(); }


int main()
{
    for (unsigned i = 0; i != 8192; ++i) {
        available = i % sizeof(bytes);
        CMemoryDataInputStream stream;
        stream.OpenMemorySource(0, 0);
        stream.SetPosition(0);
        unsigned n = 1 + i % sizeof(bytes);
        bytes[n-1] = static_cast<unsigned char>(i);
        stream.OpenMemorySource(bytes, n);
        assert(stream.GetLength() == n);
        stream.SetPosition(0);
        unsigned char result[sizeof(bytes)];
        stream.Read(result, n);
        assert(!memcmp(result, bytes, n) && stream.GetPosition() == n);
        assert(overflowCalls == 0);
    }
    puts("8192 linked stream fixture cases PASS");
    return 0;
}
