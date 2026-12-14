#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_CCHARSTRING_APPEND_TEXT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING_FORMAT_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CCHARSTRING_APPEND_CHAR
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
CCharString FABLE_FASTCALL GFIntVectorToCharString(const std::vector<long>&);

#include <stdio.h>
#include <assert.h>
#include <string.h>

#ifndef FABLE_TEST_PASS32_STRING_STORAGE_H
#define FABLE_TEST_PASS32_STRING_STORAGE_H
long CCharString::NoStrings=0;
const char CCharString::NullChar=0;
static unsigned int allocations;

// Allocations cross the production CBasicString/retail allocator boundary.
// Preserve written, terminator and padded byte ownership in the 32-bit object.
template<> inline void CBasicString<char>::SetString(const char* text,unsigned long length)
{
    PData=new char[length+4];
    ++allocations;
    memcpy(PData,text,length);
    memset(PData+length,0,4);
    StringLength=length;
    DataLength=length+4;
}
template<> inline CBasicString<char>::CBasicString(const char* text)
    : PData(0), StringLength(0), DataLength(0), UseFastExtend(true)
{
    SetString(text,static_cast<unsigned long>(strlen(text)));
}
template<> inline void CBasicString<char>::ExtendData(unsigned long length)
{
    if (length+4<=DataLength) return;
    char* buffer=new char[length+4];
    ++allocations;
    memcpy(buffer,PData,StringLength+1);
    delete[] PData;
    PData=buffer;
    DataLength=length+4;
}
inline CCharString::CCharString(const char* text,long length) : PStringData(0)
{
    ++NoStrings;
    SetString(text,length);
}
class StringObserver : public CCharString {
public:
    static long live() { return NoStrings; }
};


// The native lower-level buffer append is supplied to the stock two-object test.
template <>
inline void CBasicString<char>::Append(const char* src,unsigned long addLen)
{

    ExtendData(StringLength + addLen);

    char* dest = PData + StringLength;
    memcpy(dest, src, addLen);
    dest[addLen] = 0;

    unsigned int newLen = StringLength + addLen;
    StringLength = newLen;
    PData[newLen] = 0;

    unsigned int start = StringLength;
    char* padStart = PData;
    start = start + 1;
    unsigned int alignedEnd = (start + 3) & ~3u;
    unsigned int pad = alignedEnd - start;
    padStart = padStart + start;
    memset(padStart, 0, pad);
}

#endif

// Only the scalar conversion is provided here. The subject handles list punctuation,
// empty/singleton inputs, temporaries, assignment and the lifetime of the result.
inline CCharString FABLE_FASTCALL GFIntToCharString(long value)
{
    char buffer[16];
    const int length = sprintf(buffer, "%ld", value);
    return CCharString(buffer, length);
}
#ifdef FABLE_TEST_WITH_STRING_OWNERS
const CCharString& assignFromCaller(CCharString&,const CCharString&);
#endif
int main()
{
    {
        CBasicString<char> prefix("1");
        prefix.Append("2",1);
        CCharString sample=GFIntToCharString(12);
        assert(!strcmp(sample.GetAsCharArray(),"12"));
    }
    unsigned state=721305;
    for (unsigned sample=0;sample<4096;++sample) {
        unsigned count=sample%33;
        long values[34];
        char expected[512]={0};
        for (unsigned i=0;i<count;++i) {
            state=state*1664525+1013904223;
            values[i]=static_cast<long>(state);
            if ((i+sample)%17==0) values[i]=(-2147483647L-1);
            if ((i+sample)%11==0) values[i]=2147483647L;
            if ((i+sample)%7==0) values[i]=0;
            if (i) strcat(expected,i+1==count ? " and " : ", ");
            sprintf(expected+strlen(expected),"%ld",values[i]);
        }
        values[count]=127493;
        {
            std::vector<long> input(count,0L);
            for(unsigned i=0;i<count;++i) input[i]=values[i];
            CCharString text=GFIntVectorToCharString(input);
            CCharString shared(text);
#ifdef FABLE_TEST_WITH_STRING_OWNERS
            {
                CCharString destination("previous");
                assert(&assignFromCaller(destination,text)==&destination);
                assert(destination.GetAsCharArray()==text.GetAsCharArray());
                assert(&assignFromCaller(destination,destination)==&destination);
                assert(destination.GetAsCharArray()==text.GetAsCharArray());
            }
#endif
            for(unsigned i=0;i<count;++i) if(input[i]!=values[i]) return 3;
            if (text.GetAsCharArray()!=shared.GetAsCharArray() || strcmp(text.GetAsCharArray(),expected) || strcmp(shared.GetAsCharArray(),expected)
                || values[count]!=127493 || StringObserver::live()!=2) return 1;
        }
        if (StringObserver::live()!=0) return 2;
    }
    printf("4096 integer lists, sizes 0..32, count and copy lifetime balanced\n0099fb60_TEST PASS\n");
    return 0;
}
