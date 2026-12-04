#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDegradableInfo.h"
#include "engine/CPersistTraits.h"


#include "engine/EEngineGraphicType.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned char buffer[16];
static unsigned available,overflowCalls;
static long fallback;
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CDataStream::~CDataStream() {}
CDataInputStream::CDataInputStream()
    : StreamPos(0), StreamSize(sizeof(buffer)), CurrentSourcePtr(buffer), SourceChunkStreamPos(0), SourceChunkBytesRemaining(available) {}
void CDataInputStream::Close() {}
void CDataInputStream::SetPosition(unsigned long) { abort(); }
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* target,long bytes) {
    if(bytes!=4)abort();
    ++overflowCalls; memcpy(target,&fallback,4);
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
int main() {
    for(long k=0;k<7;++k) for(unsigned remain=0;remain<=8;++remain) {
        long word=k; memcpy(buffer,&word,4); available=remain; overflowCalls=0; fallback=6-k;
        CMemoryDataInputStream stream; CPersistTraits<EEngineGraphicType> reader;
        EEngineGraphicType result=ENGINE_GRAPHIC_NULL;
        reader.TransferBinaryIn(stream,result);
        if(remain>=4) {if(long(result)!=k || stream.GetPosition()!=4 || overflowCalls)return 1;}
        else {if(long(result)!=fallback || overflowCalls!=1)return 2;}
    }
    puts("00632470_TEST PASS");
    return 0;
}
