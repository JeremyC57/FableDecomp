#define FABLE_TEST_LINK_SUBJECT
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#include "stlport/fable_containers.h"
namespace std {
template<class I,class O> O __fastcall __uninitialized_copy(I,I,O,const __true_type&);
#ifndef FABLE_TEST_WITH_MAP_COPY_OWNER
template<> inline long* __fastcall __uninitialized_copy<const long*,long*>(const long* first,const long* last,long* out,const __true_type&) {
    if(first==last)return out; const size_t n=last-first;memmove(out,first,n*sizeof(long));return out+n;
}
#endif
}
struct Input:std::vector<long> {
    long* allocate(unsigned count,const long* first,const long* last) {return _M_allocate_and_copy(count,first,last);}
};
int main(){
    long data[65],copy=0; for(unsigned j=0;j<65;++j)data[j]=long(j)*31-21;
#ifndef FABLE_TEST_WITH_MAP_COPY_OWNER
    assert((std::__uninitialized_copy<const long*,long*>(data,data+1,&copy,std::__true_type())==&copy+1&&copy==data[0]));
#endif
    Input v;unsigned cases=0;for(unsigned i=0;i<65;++i)for(unsigned n=0;n<=i;++n)for(unsigned start=0;start<=65-n;start+=13){
        long* out=v.allocate(i,data+start,data+start+n);assert((out!=0)==(i!=0)&&v.empty());
        for(unsigned j=0;j<n;++j)assert(out[j]==data[start+j]);free(out);++cases;
    }
    printf("%u native vector allocations and partial-range copies\n00454961_TEST PASS\n",cases);return 0;
}
