#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#include "fable_string.h"
#include <new>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
static unsigned stringAllocations, stringReleases;
template<> inline CBasicString<char>::CBasicString(const char* text)
{
    StringLength=strlen(text);DataLength=StringLength+1;UseFastExtend=false;
    PData=static_cast<char*>(malloc(DataLength));memcpy(PData,text,DataLength);++stringAllocations;
}
inline void CCharString::UnassignString()
{
    unsigned char* block=reinterpret_cast<unsigned char*>(PStringData);
    if (--*reinterpret_cast<long*>(block+13)==0) {
        free(*reinterpret_cast<char**>(block));::operator delete(PStringData);++stringReleases;
    }
    PStringData=0;
}
struct StringAccess: CCharString {using CCharString::UnassignString;};
int main() {
    const char* names[]={"left", "right", "EYE_LEFT_DUMMY_OBJECT_NAME", "", 0};
    for(unsigned i=0;i<8192;++i) {
        void* slot=0;void* alias=0;CCharString& target=*reinterpret_cast<CCharString*>(&slot);
        const char* first=names[i%5];const char* second=names[(i/5)%5];
        assert(&(target=first)==&target);
        if(first&&*first){
            assert(slot && !strcmp(*reinterpret_cast<char**>(slot),first) && *reinterpret_cast<long*>(static_cast<char*>(slot)+13)==1);
            if(i&1){alias=slot;++*reinterpret_cast<long*>(static_cast<char*>(slot)+13);}
        }else assert(!slot);
        assert(&(target=second)==&target);
        if(second&&*second)assert(slot && !strcmp(*reinterpret_cast<char**>(slot),second));else assert(!slot);
        target=static_cast<const char*>(0);assert(!slot);
        if(alias){assert(!strcmp(*reinterpret_cast<char**>(alias),first));reinterpret_cast<StringAccess*>(&alias)->UnassignString();}
        assert(stringAllocations==stringReleases);
    }
    unsigned char direct[20];CBasicString<char>* basic=new(direct) CBasicString<char>("eye");assert(!strcmp(*reinterpret_cast<char**>(basic),"eye"));free(*reinterpret_cast<char**>(basic));
    printf("0099efe0_TEST PASS 8192 empty, shared, replacement and release cases, %u allocations\n",stringAllocations);
}
