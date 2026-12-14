#define FABLE_TEST_LINK_SUBJECT
#include "fable_compiler.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "stlport/fable_containers.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
namespace std {
inline void* FABLE_FASTCALL __copy_trivial(const void* first,const void* last,void* result) {
    const int n=static_cast<const char*>(last)-static_cast<const char*>(first);
    if(n>0)memmove(result,first,n);
    return static_cast<char*>(result)+n;
}
}
struct Bytes : std::vector<unsigned char> { using std::vector<unsigned char>::_M_insert_overflow; };
struct Storage { unsigned char *first,*last,*end; };
int main(){
    unsigned char scratch[3]={0,0,0};
    assert(std::__copy_trivial(scratch,scratch,scratch)==scratch);
    for(unsigned k=0;k<8192;++k) {
        unsigned count=k%13,space=(k/13)%11,cap=count+space,at=(k/19)%(count+1),n=(k/23)%10;
        Bytes v;Storage& raw=reinterpret_cast<Storage&>(v);
        raw.first=cap?static_cast<unsigned char*>(malloc(cap)):0;raw.last=raw.first+count;raw.end=raw.first+cap;
        unsigned char expected[40];for(unsigned i=0;i<count;++i)raw.first[i]=expected[i]=static_cast<unsigned char>(i*3+k);
        unsigned last=at+((k/29)%(count-at+1));
        memmove(expected+at,expected+last,count-last);
        unsigned char* prior=raw.first;
        assert(v.erase(raw.first+at,raw.first+last)==raw.first+at);
        assert(raw.first==prior && raw.end==raw.first+cap && v.size()==count-(last-at));
        if(v.size())assert(!memcmp(raw.first,expected,v.size()));
    } puts("8192 byte-container branches with boundaries, aliasing and overlap");puts("00485b18_TEST PASS");return 0;
}
