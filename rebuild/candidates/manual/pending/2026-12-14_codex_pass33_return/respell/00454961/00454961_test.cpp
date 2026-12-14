#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#include "stlport/fable_containers.h"

#ifndef FABLE_TEST_WITH_PARTICLE_CLEAR
namespace std {
template<class I,class O> inline O FABLE_FASTCALL __uninitialized_copy(I first,I last,O dest,const __true_type&) {
    while(first!=last)*dest++=*first++;
    return dest;
}
}
#endif
struct Probe:std::vector<long> {
    long* copy(unsigned n,const long* src,unsigned count){
        return _M_allocate_and_copy<const long*>(n,src,src+count);
    }
};
int main(){
    Probe v;
    long data[128];
    int trials=0;
#ifndef FABLE_TEST_WITH_PARTICLE_CLEAR
    const long* src=data;
    long* out=data;
    if(std::__uninitialized_copy<const long*,long*>(src,src,out,std::__true_type())!=out)return 4;
#endif
    for(unsigned n=0;n<=128;++n) {
        for(unsigned i=0;i<128;++i)data[i]=(long)((i*65537u)^(n*0xb371b5e1u));
        for(unsigned k=0;k<=n;++k){
            long* p=v.copy(n,data,k);
            if((p==0)!=(n==0)||!v.empty())return 1;
            if(k&&memcmp(p,data,k*sizeof(long)))return 2;
            if(n)p[n-1]=7;
            free(p);++trials;
        }
    }
    printf("%d cases 00454961_TEST PASS\n",trials);
    return 0;
}
