#define FABLE_TEST_LINK_SUBJECT
#include "fable_compiler.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_BYTE_GROWTH_PASS33
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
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
namespace std {
inline void* FABLE_FASTCALL __copy_trivial_backward(const void* first,const void* last,void* result) {
    const int n=static_cast<const char*>(last)-static_cast<const char*>(first);
    return n>0 ? memmove(static_cast<char*>(result)-n,first,n) : result;
}
inline void FABLE_FASTCALL fill(unsigned char* first,unsigned char* last,const unsigned char& value) {
    if(first!=last)memset(first,value,last-first);
}
}
struct Bytes : std::vector<unsigned char> { using std::vector<unsigned char>::_M_insert_overflow; };
struct Storage { unsigned char *first,*last,*end; };
int main(){
    unsigned char scratch[3]={0,0,0};
    assert(std::__copy_trivial(scratch,scratch,scratch)==scratch);
    assert(std::__copy_trivial_backward(scratch,scratch,scratch)==scratch);std::fill(scratch,scratch+3,(const unsigned char&)scratch[0]);assert(scratch[1]==0);
    for(unsigned k=0;k<8192;++k) {
        unsigned count=k%13,space=(k/13)%11,cap=count+space,at=(k/19)%(count+1),n=(k/23)%10;
        Bytes v;Storage& raw=reinterpret_cast<Storage&>(v);
        raw.first=cap?static_cast<unsigned char*>(malloc(cap)):0;raw.last=raw.first+count;raw.end=raw.first+cap;
        unsigned char expected[40];for(unsigned i=0;i<count;++i)raw.first[i]=expected[i]=static_cast<unsigned char>(i*3+k);
        n=1+n;bool atEnd=(k&16)!=0;if(atEnd)at=count;
        unsigned char value=static_cast<unsigned char>(k^71);
        const unsigned char* arg=(count && (k&128))?raw.first+((k/7)%count):&value;
        unsigned char saved=*arg;memmove(expected+at+n,expected+at,count-at);memset(expected+at,saved,n);
        v._M_insert_overflow(raw.first+at,*arg,std::__true_type(),n,atEnd);
        assert(raw.end-raw.first==int(count+(n>count?n:count)));
        assert(v.size()==count+n);if(v.size())assert(!memcmp(raw.first,expected,v.size()));
    } puts("8192 byte-container branches with boundaries, aliasing and overlap");puts("00485b6c_TEST PASS");return 0;
}
