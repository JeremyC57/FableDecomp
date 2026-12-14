#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
namespace NPlayerGui {class CDrawBase;}
using namespace NPlayerGui;
typedef std::vector<CDrawBase*> Draws;
static CDrawBase* registered;
static Draws* registration;
#ifndef FABLE_TEST_REAL_POINTERS

template<> void Draws::_M_insert_overflow(CDrawBase** pos,CDrawBase* const& value,
                                         const std::__true_type&,unsigned n,bool atEnd){
    assert(atEnd && n==1 && pos==end());
    assert(!registered && registration==this);
    registered=value;
    unsigned length=size();
    CDrawBase** block=static_cast<CDrawBase**>(malloc(8*(length+1)));
    if(length)memcpy(block,begin(),length*4);
    free(begin());
    block[length]=value;
    CDrawBase** bounds[3]={block,block+length+1,block+2*(length+1)};
    memcpy(this,bounds,sizeof(bounds));
}
#endif

int main(){
    int keys[24];
    for(int trial=0;trial<4096;++trial){
        Draws list;
        registration=&list;
        unsigned count=1+trial%24;
        CDrawBase* expected[24];
        for(unsigned i=0;i<count;++i){
            unsigned key=(i*7+trial)%24;
            expected[i]=key ? reinterpret_cast<CDrawBase*>(keys+key) : 0;
            registered=0;
            list.push_back(expected[i]);
            assert(list.size()==i+1);
            for(unsigned j=0;j<=i;++j)assert(list[j]==expected[j]);
        }
    }
    puts("00656806_TEST PASS 4096 draw sequences");
    return 0;
}
