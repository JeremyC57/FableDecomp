#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_LOADGAME_PASS24
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CDataInputStream.h"
#include "engine/CArray.h"
#include "fable_string.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifndef FABLE_FIXTURE_EXTERNAL_BUFFER
template std::vector<char>::vector(unsigned int);
template CArray<char>::CArray(unsigned int);   // DEF60 bq409: the row calls CArray<char>(unsigned) out of line (0x00411910)
#endif

namespace {
struct StringRecord {
    const CCharString* owner;
    char text[96];
};
StringRecord strings[8];
unsigned char serialized[128];
unsigned int streamLength;
unsigned int firstChunk;
unsigned int splits;
bool valid = true;

StringRecord& lookup(const CCharString* object, bool create)
{
    for (unsigned int i = 0; i < 8; ++i) {
        if (strings[i].owner == object)
            return strings[i];
    }
    if (create) {
        for (unsigned int i = 0; i < 8; ++i) {
            if (!strings[i].owner) {
                strings[i].owner = object;
                strings[i].text[0] = 0;
                return strings[i];
            }
        }
    }
    abort();
}
}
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
CCharString::CCharString(const char* text, long count) : PStringData(0)
{
    StringRecord& item = lookup(this, true);
    if (count != -1 || strlen(text) >= sizeof(item.text)) abort();
    strcpy(item.text, text);
}
CCharString::CCharString(const CCharString& rhs) : PStringData(0)
{
    strcpy(lookup(this, true).text, lookup(&rhs, false).text);
}
CCharString::~CCharString() { lookup(this, false).owner = 0; }

int main()
{
    unsigned int cases = 0;
    for (unsigned int len = 0; len <= 65; ++len) {
        memcpy(serialized, &len, 4);
        char expected[68];
        for (unsigned int i = 0; i < len; ++i)
            expected[i] = serialized[4 + i] = '!' + (i * 7 + len) % 83;
        expected[len] = 0;
        streamLength = 4 + len;
        for (firstChunk = 0; firstChunk <= streamLength; ++firstChunk) {
            splits = 0;
            CDataInputStream stream;
            CCharString value = stream.ReadPresizedString();
            if (strcmp(lookup(&value, false).text, expected)
                || stream.GetPosition() != streamLength
                || splits != (firstChunk < streamLength ? 1U : 0U)) valid = false;
            ++cases;
        }
    }
    if (!valid) return 1;
    printf("00996390_TEST PASS %u string and chunk boundaries\n", cases);
    return 0;
}
