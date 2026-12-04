#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILECLOTHCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CMemoryDataInputStream.h"
#include "engine/C3DMeshFileClothChunk.h"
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
static char words[2][32];
static unsigned readWords;
CCharString CMemoryDataInputStream::ReadNullTerminatedString() {
    if(readWords==2) abort();
    char* word=words[readWords++];
    unsigned n=0;
    do {
        if(n==31) abort();
        word[n++]=(char)ReadUBYTE();
    } while(word[n-1]);
    return CCharString(word,n-1);
}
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

CChunkedFileSuperChunk::CChunkedFileSuperChunk(const char* type) : CChunkedFileChunk(type) {}
CChunkedFileSuperChunk::~CChunkedFileSuperChunk() {}
int CChunkedFileSuperChunk::IsSuperChunk() const { return 1; }
CChunkedFileSuperChunk* CChunkedFileSuperChunk::GetAsSuperChunk() { return this; }
const CChunkedFileSuperChunk* CChunkedFileSuperChunk::GetAsSuperChunk() const { return this; }
CChunkedFileChunk* CChunkedFileSuperChunk::InitNewInstance(CChunkedFileChunk*) const {abort();}
void CChunkedFileSuperChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const {abort();}

CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const char* text,long) : PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(text))) {}
CCharString::CCharString(const CCharString& s) : PStringData(s.PStringData) {}
CCharString::~CCharString() {}
const CCharString& CCharString::operator=(const CCharString& s) {PStringData=s.PStringData; return *this;}
CCharString::operator const char*() const {return reinterpret_cast<const char*>(PStringData);}
C3DMeshFileClothChunk::C3DMeshFileClothChunk() : CChunkedFileSuperChunk("CLTH") {}
const CCharString C3DMeshFileClothChunk::GetChunkDescription() const {abort();}
void C3DMeshFileClothChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const {abort();}
CChunkedFileChunk* C3DMeshFileClothChunk::CreateNewInstance() const {abort();}

static CChunkedFileLoader* loader;
static unsigned length,baseCalls;
static long material;
static char expected[90], name[32], particle[32];
void CChunkedFileSuperChunk::ReadFromFile(CDataInputStream& in,unsigned long rest,CChunkedFileLoader& context) {
    if(&context!=loader || rest!=4 || in.GetPosition()!=byteCount-4 || in.ReadULONG()!=0xbef031da) abort();
    ++baseCalls;
}
// Test probe through an existing class member, so private fields keep their original access.
const CCharString C3DMeshFileClothChunk::GetChunkInfo() const {
    if(MaterialIndex!=material || strcmp(Name,name) || strcmp(ParticleCode,particle)) abort();
    if(CompiledCode.size()!=length || (length && memcmp(CompiledCode.GetAsCArray(),expected,length))) abort();
    return Name;
}
template void std::vector<char>::resize(unsigned int,const char&);
int main() {
    C3DMeshFileClothChunk cloth;
    CChunkedFileLoader context("CLTH");
    loader=&context;
    for(unsigned step=0;step<144;++step) {
        unsigned long version=step%6;
        material=long(step*17)-800;
        sprintf(name,"cloth-%u",step);
        sprintf(particle,"particle-%u",step*7);
        unsigned offset=0;
        memcpy(buffer+offset,&version,4);offset+=4;
        strcpy((char*)buffer+offset,name);offset+=strlen(name)+1;
        memcpy(buffer+offset,&material,4);offset+=4;
        strcpy((char*)buffer+offset,particle);offset+=strlen(particle)+1;
        buffer[offset++]=(unsigned char)(step%3!=1);
        if(step%3!=1) {
            length=(step*19)%87;
            memcpy(buffer+offset,&length,4);offset+=4;
            for(unsigned i=0;i<length;++i) expected[i]=(char)(step+13*i);
            memcpy(buffer+offset,expected,length);offset+=length;
        }
        unsigned long footer=0xbef031da;
        memcpy(buffer+offset,&footer,4);byteCount=offset+4;
        available=step%2 ? byteCount : 0;
        readWords=baseCalls=0;
        CMemoryDataInputStream stream;
        cloth.C3DMeshFileClothChunk::ReadFromFile(stream,byteCount,context);
        if(readWords!=2 || baseCalls!=1 || stream.GetPosition()!=byteCount)return 1;
        cloth.GetChunkInfo();
    }
    puts("00ac6750_TEST PASS");
    return 0;
}
