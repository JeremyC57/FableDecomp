#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
namespace std {void* __fastcall __copy_trivial_backward(const void*,const void*,void*);}
int main(){
    for(unsigned k=0;k<8192;++k) {
        char values[64],want[64];for(unsigned i=0;i<64;++i)want[i]=values[i]=char((k+19*i)&127);
        long len=long(k%19)-2;unsigned first=8+(k/19)%12,end=23+(k/29)%21;
        if(len>0)memmove(want+end-len,want+first,len);
        void* out=std::__copy_trivial_backward(values+first,values+first+len,values+end);
        assert(out==values+end-(len>0?len:0) && memcmp(values,want,64)==0);
    }
    puts("8192 overlapping and empty backward moves");puts("00405bc0_TEST PASS");return 0;
}
