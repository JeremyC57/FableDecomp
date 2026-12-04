#define FABLE_RETAIL_C3DANIMFILEBONEMASKCHUNK
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CDataInputStream.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
static unsigned char serialized[64];
static unsigned int streamLength, firstChunk, splits;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CDataStream::~CDataStream() {}
CDataInputStream::CDataInputStream()
    : StreamPos(0), StreamSize(streamLength), CurrentSourcePtr(serialized),
      SourceChunkStreamPos(0), SourceChunkBytesRemaining(firstChunk) {}
void CDataInputStream::Close() {}
void CDataInputStream::SetPosition(unsigned long) { abort(); }
void CDataInputStream::ReadCompressed(void*,long) { abort(); }
void CDataInputStream::ReadZlibCompressed(void*,long) { abort(); }
CCharString CDataInputStream::ReadNullTerminatedString() { abort(); }
CWideString CDataInputStream::ReadNullTerminatedWString() { abort(); }
void CDataInputStream::InternalReadNextSourceChunk(const unsigned char*&,long&) { abort(); }
bool CDataInputStream::NeedsBufferedRead(long) { abort(); }
void CDataInputStream::InternalReadUnbuffered(unsigned char*,long) { abort(); }
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* dst, long n)
{
    if (n < 0 || StreamPos + n > streamLength) abort();
    memcpy(dst, serialized + StreamPos, n);
    StreamPos += n;
    CurrentSourcePtr = serialized + StreamPos;
    SourceChunkStreamPos = StreamPos;
    SourceChunkBytesRemaining = streamLength - StreamPos;
    ++splits;
}
#ifndef FABLE_FIXTURE_LINKED_BOOL_RESIZE
// The stock runner links one production object. Provide the separately registered resize at this boundary.
namespace std {
template<> void vector<bool>::resize(unsigned int count, const bool& value) {
    const unsigned int previous = size();
    if (count > (_M_start ? static_cast<unsigned int>(_M_end_of_storage._M_data - _M_start) : 0u)) {
        bool* replacement = static_cast<bool*>(realloc(_M_start, count));
        if (!replacement) abort();
        _M_start = replacement;
        _M_end_of_storage._M_data = replacement + count;
    }
    for (unsigned int i = previous; i < count; ++i) _M_start[i] = value;
    _M_finish = _M_start ? _M_start + count : _M_start;
}
}
#endif

#include "engine/CChunkedFileLoader.h"
#include "engine/C3DAnimFileBoneMaskChunk.h"
CChunkedFileLoader::CChunkedFileLoader(const char*) : ReadUnknownChunkTypes(0) { SupportedFileType[0] = 0; }
CChunkedFileLoader::~CChunkedFileLoader() {}
CChunkedFileChunk::CChunkedFileChunk(const char*) : Parent(0) { ChunkType[0] = 0; }
CChunkedFileChunk::~CChunkedFileChunk() {}
const CCharString CChunkedFileChunk::GetChunkDescription() const { abort(); }
const CCharString CChunkedFileChunk::GetChunkInfo() const { abort(); }
int CChunkedFileChunk::IsSuperChunk() const { return 0; }
int CChunkedFileChunk::IsUnknownType() const { return 0; }
CChunkedFileSuperChunk* CChunkedFileChunk::GetAsSuperChunk() { return 0; }
const CChunkedFileSuperChunk* CChunkedFileChunk::GetAsSuperChunk() const { return 0; }
CChunkedFileChunk* CChunkedFileChunk::InitNewInstance(CChunkedFileChunk*) const { abort(); }
C3DAnimFileBoneMaskChunk::C3DAnimFileBoneMaskChunk() : CChunkedFileChunk(0) {}
C3DAnimFileBoneMaskChunk::~C3DAnimFileBoneMaskChunk() {}
const CCharString C3DAnimFileBoneMaskChunk::GetChunkDescription() const { abort(); }
const CCharString C3DAnimFileBoneMaskChunk::GetChunkInfo() const { abort(); }
void C3DAnimFileBoneMaskChunk::WriteToFile(CDataOutputStream&,CChunkedFileSaver&) const { abort(); }
CChunkedFileChunk* C3DAnimFileBoneMaskChunk::CreateNewInstance() const { abort(); }

int main() {
    unsigned int cases = 0;
    CChunkedFileLoader loader("BM");
    C3DAnimFileBoneMaskChunk chunk;
    for (unsigned int round = 0; round < 18; ++round) {
        for (unsigned int split = 0; split < 16; ++split) {
            unsigned long count = (round * 11 + split * 3) % 19;
            streamLength = 4 + count;
            firstChunk = split < streamLength ? split : streamLength;
            splits = 0;
            memcpy(serialized, &count, 4);
            for (unsigned int i = 0; i < count; ++i)
                serialized[4+i] = (round + i + split) % 3 == 0 ? 0 : static_cast<unsigned char>(0x80+i);
            CDataInputStream stream;
            chunk.ReadFromFile(stream, streamLength, loader);
            if (stream.GetPosition() != streamLength || splits != (firstChunk < streamLength ? 1u : 0u)) return 1;
            for (unsigned long i = 0; i < count; ++i)
                if (chunk.GetBoneEnable(i) != (serialized[4+i] != 0)) return 2;
            ++cases;
        }
    }
    printf("00ab0790_TEST PASS %u cases\n",cases);
    return 0;
}
