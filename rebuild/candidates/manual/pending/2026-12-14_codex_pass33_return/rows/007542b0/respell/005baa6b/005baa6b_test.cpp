#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdlib>
#include <cstdio>
#include <new>
#include "engine/CCompositeBlendDesc.h"
namespace std {
template<class T>class allocator{};
template<class T,class A>class _Vector_base{
public:T* first;T* last;T* end;_Vector_base(unsigned,const A&);
};
}
int main(){
    typedef std::_Vector_base<CCompositeBlendDesc,std::allocator<CCompositeBlendDesc> > Base;
    std::allocator<CCompositeBlendDesc> alloc;
    for(unsigned i=0;i<8192;++i){
        unsigned words[3]={i,i,i};unsigned n=i%65;
        Base* b=new(words) Base(n,alloc);
        assert(b==reinterpret_cast<Base*>(words) && b->first==b->last);
        if(n){assert(b->first && b->end-b->first==n);b->first[0].TextureIndex=i;b->first[n-1].TextureIndex=n;assert(b->first[n-1].TextureIndex==n);}
        else assert(!b->first && !b->end);
        free(b->first);
    }
    puts("005baa6b_TEST PASS 8192 sized allocations for 16-byte blending records");
}
