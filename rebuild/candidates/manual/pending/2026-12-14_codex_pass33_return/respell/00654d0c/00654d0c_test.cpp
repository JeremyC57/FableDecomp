#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#ifdef FABLE_TEST_REAL_POINTERS
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#endif
namespace NPlayerGui { class CDrawBase; }
typedef NPlayerGui::CDrawBase* Draw;
 #ifndef FABLE_TEST_REAL_POINTERS
namespace std {
template<class I,class N,class T> I __fastcall fill_n(I,N,const T&);
}
#endif
int main(){
    int records[16];
    for(unsigned trial=0;trial<4096;++trial){
        Draw values[33],sentinel=reinterpret_cast<Draw>(records);
        for(unsigned j=0;j<33;++j)values[j]=sentinel;
        Draw v=(trial&1)?reinterpret_cast<Draw>(records+trial%15+1):0;
        unsigned n=trial%33;
        Draw* end=std::fill_n<Draw*,unsigned,Draw>(values,n,v);
        assert(end==values+n);
        for(unsigned i=0;i<33;++i)assert(values[i]==(i<n?v:sentinel));
#ifdef FABLE_TEST_REAL_POINTERS
        std::vector<Draw> draws;
        for(unsigned k=0;k<n;++k)draws.push_back(values[k]);
        assert(draws.size()==n);
        for(unsigned l=0;l<n;++l)assert(draws[l]==v);
#endif
    }
    puts("00654d0c_TEST PASS 4096 pointer fills");
    return 0;
}
