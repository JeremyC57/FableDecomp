#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "rebuild_abi.h"
#define FABLE_RETAIL_CAFILE_ERRORCALLBACK
#define FABLE_RETAIL_CAFILE_SETCALLBACKS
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

#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#include "engine/CCompressorZlib.h"

static unsigned state, initialised, ended, inflates, deflates, errors, reads;
static bool shortRead;
static unsigned char inBuffer[8], outBuffer[8];
inline CACompressor::CACompressor(long n) : Workspace(0), WorkspaceSize(n), CompressionOn(false), OwnWorkspace(state & 8 ? 24 : 0)
{
    assert(n == 0);
}
inline void CACompressor::CompressAsImage(void*,unsigned long,void*,unsigned long,long,long,long,CCompressionInfo&) { abort(); }
inline void CACompressor::Compress(void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }
inline void CACompressor::Decompress(void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }
inline void CACompressor::SetQuality(float) { abort(); }
inline void CCompressorZlib::Compress(const void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }
inline void CCompressorZlib::CompressAsImage(const void*,unsigned long,void*,unsigned long,long,long,long,CCompressionInfo&) { abort(); }
inline void CCompressorZlib::Decompress(const void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }
inline unsigned long FABLE_FASTCALL CCompressorZlib::GetRequiredWorkspaceSize() { return 0; }
inline void CCompressorZlib::Initialise()
{
    ++initialised;
    ZlibInitialised = (state & 1) != 0;
    Compressing = (state & 2) != 0;
    Stream.next_in = inBuffer;
    Stream.avail_in = sizeof(inBuffer);
    Stream.next_out = outBuffer;
    Stream.avail_out = sizeof(outBuffer);
}
#define FABLE_RETAIL_CARRAY
#include "engine/CArray.h"
static void FABLE_FASTCALL countError() { ++errors; }
CAFile::ErrorCallbackType CAFile::m_errorCallback = countError;
inline CACompressor::~CACompressor() {}
inline CCompressorZlib::~CCompressorZlib() { ++ended; }
inline unsigned long CCompressorZlib::InternalDecompress(const void* src, unsigned long n, void* dst, unsigned long size)
{
    ++reads;
    assert(n <= size && !memcmp(src, bytes + 4, n));
    memcpy(dst, src, n);
    return size - unsigned(shortRead);
}

int main()
{
    // Check the controlled data and codec services before calling the reader.
    {
        CArray<unsigned char> payload(1);
        CDataInputStream emptyChunk;
        emptyChunk.Read(payload.GetAsCArray(), 1);
        assert(overflowCalls == 1 && payload[0] == 0);
        CCompressorZlib compressor;
        unsigned char out = 17;
        assert(compressor.InternalDecompress(payload.GetAsCArray(), 1, &out, 1) == 1 && out == 0);
    }
    assert(initialised == 1 && ended == 1 && reads == 1);
    initialised = ended = reads = 0;
    for (unsigned i = 0; i != 8192; ++i) {
        available = i % sizeof(bytes);
        state = i;
        shortRead = (i & 1) != 0;
        const bool callback = (i & 2) != 0;
        CAFile::SetErrorCallback(callback ? countError : 0);
        unsigned n = 1 + (i/64)%47;
        unsigned char out[64];
        memset(out, 0, sizeof(out));
        memcpy(bytes, &n, 4);
        memset(bytes + 4, 1 + i % 254, n);
        CDataInputStream stream;
        stream.ReadZlibCompressed(out, -1);
        stream.ReadZlibCompressed(out, 0);
        assert(stream.GetPosition() == 7 && reads == i);
        const unsigned before = errors, overflows = overflowCalls;
        stream.ReadZlibCompressed(out, n + 1);
        assert(stream.GetPosition() == n + 11 && !memcmp(out, bytes + 4, n) && !out[n]);
        assert(reads == i + 1 && initialised == reads && ended == reads);
        assert(errors == before + unsigned(shortRead && callback));
        assert(overflowCalls == overflows + unsigned(available < 4) + unsigned(available < n + 4));
    }
    puts("8192 linked stream fixture cases PASS");
    return 0;
}
