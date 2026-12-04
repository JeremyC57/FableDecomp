#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILEXTRIANGLESTRIPCHUNK
#define FABLE_RETAIL_C3DMESHFILEXTRIANGLESTRIPCHUNK_ACCESSORS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CMemoryDataInputStream.h"
#include "engine/C3DMeshFileXTriangleStripChunk.h"
#include "engine/CChunkedFileLoader.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static unsigned char buffer[200];
static unsigned byteCount, available, overflowCalls;
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CDataStream::~CDataStream() {}
CDataInputStream::CDataInputStream()
    : StreamPos(0), StreamSize(sizeof(buffer)), CurrentSourcePtr(buffer), SourceChunkStreamPos(0), SourceChunkBytesRemaining(available) {}
void CDataInputStream::Close() {}
void CDataInputStream::SetPosition(unsigned long) { abort(); }
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* target,long bytes) {
    if (bytes <= 0 || StreamPos + bytes > byteCount) abort();
    ++overflowCalls; memcpy(target, buffer + StreamPos, bytes); StreamPos += bytes; CurrentSourcePtr = buffer + StreamPos; SourceChunkBytesRemaining = 0;
}
void CMemoryDataInputStream::ReadCompressed(void*,long) { abort(); }
CCharString CMemoryDataInputStream::ReadNullTerminatedString() { abort(); }
CWideString CMemoryDataInputStream::ReadNullTerminatedWString() { abort(); }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
void CDataInputStream::ReadCompressed(void*,long) { abort(); }
void CDataInputStream::ReadZlibCompressed(void*,long) { abort(); }
CCharString CDataInputStream::ReadNullTerminatedString() { abort(); }
CWideString CDataInputStream::ReadNullTerminatedWString() { abort(); }
void CDataInputStream::InternalReadNextSourceChunk(const unsigned char*&,long&) { abort(); }
bool CDataInputStream::NeedsBufferedRead(long) { abort(); }
void CDataInputStream::InternalReadUnbuffered(unsigned char*,long) { abort(); }

CChunkedFileLoader::CChunkedFileLoader(const char*) : ReadUnknownChunkTypes(0) {}
CChunkedFileLoader::~CChunkedFileLoader() {}
CChunkedFileChunk::CChunkedFileChunk(const char* tag) : Parent(0) {memcpy(ChunkType, tag, 5);}
CChunkedFileChunk::~CChunkedFileChunk() {}
const CCharString CChunkedFileChunk::GetChunkDescription() const {abort();}
const CCharString CChunkedFileChunk::GetChunkInfo() const {abort();}
int CChunkedFileChunk::IsSuperChunk() const {return 0;}
int CChunkedFileChunk::IsUnknownType() const {return 0;}
CChunkedFileSuperChunk* CChunkedFileChunk::GetAsSuperChunk() {return 0;}
const CChunkedFileSuperChunk* CChunkedFileChunk::GetAsSuperChunk() const {return 0;}
CChunkedFileChunk* CChunkedFileChunk::InitNewInstance(CChunkedFileChunk*) const {abort();}
const CCharString C3DMeshFileXTriangleStripChunk::GetChunkDescription() const {abort();}
void C3DMeshFileXTriangleStripChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const {abort();}
CChunkedFileChunk* C3DMeshFileXTriangleStripChunk::CreateNewInstance() const {abort();}
template void std::vector<unsigned short>::resize(unsigned int, const unsigned short&);

int main() {
    C3DMeshFileXTriangleStripChunk chunk;
    CChunkedFileLoader loader("XTST");
    unsigned short expected[65];
    for (unsigned step = 0; step < 195; ++step) {
        unsigned long count = (step * 43) % 65;
        memcpy(buffer, &count, 4);
        for (unsigned i = 0; i < count; ++i) expected[i] = (unsigned short)(65535 - step * i);
        memcpy(buffer + 4, expected, count * 2);
        byteCount = 4 + count * 2;
        unsigned long footer = 0xa5870123;
        memcpy(buffer + byteCount, &footer, 4);
        byteCount += 4;
        available = step % 3 == 0 ? byteCount : step % 3 == 1 ? 4 : 0;
        overflowCalls = 0;
        CMemoryDataInputStream stream;
        chunk.C3DMeshFileXTriangleStripChunk::ReadFromFile(stream, byteCount - 4, loader);
        if (stream.GetPosition() != byteCount - 4 || chunk.GetCount() != count) return 1;
        unsigned slow = (available < 4) + (count && available < 4 + 2 * count);
        if (overflowCalls != slow) return 2;
        for (unsigned j = 0; j < count; ++j) if (chunk.GetStripVertex(j) != expected[j]) return 3;
        if (stream.ReadULONG() != footer) return 4;
    }
    puts("00aa6960_TEST PASS");
    return 0;
}
