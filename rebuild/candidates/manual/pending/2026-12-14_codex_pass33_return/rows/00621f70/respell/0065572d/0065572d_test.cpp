#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#include "engine/CIntelligentPointer.h"
#include <cassert>
#include <cstdio>
class CThing;
static unsigned calls;
template<> inline CIntelligentPointer<CThing>& CIntelligentPointer<CThing>::operator=(const CIntelligentPointer<CThing>& source){
    ++calls;reinterpret_cast<unsigned*>(this)[1]=reinterpret_cast<const unsigned*>(&source)[1];return *this;
}
namespace std {template<class Iter,class T> void __fastcall fill(Iter,Iter,const T&);}
int main(){
    unsigned cases=0;unsigned data[32][2]={0},value[2]={41,49};
    typedef CIntelligentPointer<CThing> Ptr;
    Ptr* range=reinterpret_cast<Ptr*>(data);
    Ptr& chosen=*reinterpret_cast<Ptr*>(value);range[0]=chosen;
    for(unsigned start=0;start<=32;++start)for(unsigned last=start;last<=32;++last)for(unsigned v=0;v<8;++v) {
        value[1]=v*0x1234;for(unsigned i=0;i<32;++i){data[i][0]=271;data[i][1]=~0u-i;}
        calls=0;std::fill(range+start,range+last,chosen);assert(calls==last-start);
        for(unsigned j=0;j<32;++j)assert(data[j][0]==271&&data[j][1]==(j>=start&&j<last?value[1]:~0u-j));++cases;
    }
    printf("0065572d_TEST PASS %u intelligent pointer ranges\n",cases);return 0;
}
