#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CMemoryDataInputStream.h"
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
void CMemoryDataInputStream::ReadCompressed(void*,long) { abort(); }
CCharString CMemoryDataInputStream::ReadNullTerminatedString() { abort(); }
CWideString CMemoryDataInputStream::ReadNullTerminatedWString() { abort(); }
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
template<class T> void FABLE_FASTCALL GFSerialiseVectorBinaryIn(CMemoryDataInputStream&,std::vector<T>&);
class FixtureValues : public std::vector<bool> {
public:
    void allocate_fixture(unsigned int count,unsigned int capacity) {
        if (!capacity) return;
        _M_start=static_cast<bool*>(malloc(capacity));
        _M_finish=_M_start+count;
        _M_end_of_storage._M_data=_M_start+capacity;
        for(unsigned int i=0;i<capacity;++i) _M_start[i]=true;
    }
};
int main() {
    unsigned int checked=0;
    for(unsigned int count=0;count<13;++count) {
        for(unsigned int initial=0;initial<10;++initial) {
            for(unsigned int extra=0;extra<=4;extra+=2) {
                for(unsigned int split=0;split<5;++split) {
                    FixtureValues values;
                    values.allocate_fixture(initial,initial+extra);
                    const bool* old=values.begin();
                    streamLength=4+count;
                    firstChunk=split==4?streamLength:split;
                    splits=0;
                    memcpy(serialized,&count,4);
                    for(unsigned int i=0;i<count;++i)
                        serialized[4+i]=(i+initial)%3?static_cast<unsigned char>(128+i):0;
                    CMemoryDataInputStream stream;
                    GFSerialiseVectorBinaryIn(stream,values);
                    if(values.size()!=count || stream.GetPosition()!=streamLength) return 1;
                    if(count<=initial+extra && values.begin()!=old) return 2;
                    if(splits!=(split<4?1u:0u)) return 3;
                    for(unsigned int i=0;i<count;++i)
                        if(values[i]!=(serialized[4+i]!=0)) return 4;
                    ++checked;
                }
            }
        }
    }
    printf("004675f6_TEST PASS %u cases\n",checked);
    return 0;
}
