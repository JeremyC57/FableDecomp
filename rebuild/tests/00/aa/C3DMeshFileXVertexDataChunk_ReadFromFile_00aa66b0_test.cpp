#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILEXVERTEXDATACHUNK
#define FABLE_RETAIL_CVERTEXCOMPRESSIONPARAMS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CMemoryDataInputStream.h"
#include "engine/C3DMeshFileXVertexDataChunk.h"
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
const CCharString C3DMeshFileXVertexDataChunk::GetChunkDescription() const {abort();}
void C3DMeshFileXVertexDataChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const {abort();}
CChunkedFileChunk* C3DMeshFileXVertexDataChunk::CreateNewInstance() const {abort();}
template void std::vector<char>::resize(unsigned int, const char&);


// The standalone row supplies the versioned compression reader. The grouped test
// replaces this fixture provider with the registered production function at 00AA5460.
#ifndef FABLE_TEST_LINK_COMPRESSION_READER
void FABLE_FASTCALL ReadFromFile(CVertexCompressionParams& p, CDataInputStream& in) {
    p.PosScaleX=in.ReadFloat(); p.PosScaleY=in.ReadFloat();
    p.PosScaleZ=in.ReadFloat(); p.PosScaleW=in.ReadFloat();
    p.PosBiasX=in.ReadFloat(); p.PosBiasY=in.ReadFloat();
    p.PosBiasZ=in.ReadFloat(); p.PosBiasW=in.ReadFloat();
}
#endif
int main() {
    C3DMeshFileXVertexDataChunk chunk;
    CChunkedFileLoader loader("XVBD");
    for (unsigned step = 0; step < 180; ++step) {
        unsigned long h[5] = {step%4, step+7, (step*3)%17, step%5, step+11};
        unsigned offset = sizeof(h);
        memcpy(buffer, h, offset);
        float params[8];
        for (int k=0; k<8; ++k) params[k] = float(step*2+k) * 0.25f;
        if (h[0] >= 2) {memcpy(buffer+offset, params, sizeof(params)); offset += sizeof(params);}
        unsigned length = h[2]*h[3];
        for (unsigned i=0; i<length; ++i) buffer[offset+i] = (unsigned char)(step - 31*i);
        byteCount = offset+length;
        available = step%3==0 ? byteCount : step%3==1 ? 4 : 0;
        CMemoryDataInputStream stream;
        chunk.C3DMeshFileXVertexDataChunk::ReadFromFile(stream,byteCount,loader);
        if (stream.GetPosition()!=byteCount || chunk.VertexData.size()!=length) return 1;
        if (chunk.FormatID!=h[1] || chunk.VertexCount!=h[2] || chunk.VertexSize!=h[3] || chunk.InitFlags!=h[4]) return 2;
        if (length && memcmp(chunk.VertexData.GetAsCArray(),buffer+offset,length)) return 3;
        if (h[0]>=2 && memcmp(&chunk.VBCParams,params,sizeof(params))) return 4;
    }
    puts("00aa66b0_TEST PASS");
    return 0;
}
