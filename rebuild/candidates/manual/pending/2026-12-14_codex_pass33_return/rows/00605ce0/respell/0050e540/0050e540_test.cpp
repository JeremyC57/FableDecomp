#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include "stlport/fable_containers.h"
namespace std { template<class I,class T>I __fastcall __find(I,I,const T&,const random_access_iterator_tag&); }
int main(){
    long values[81];unsigned cases=0;
    for(unsigned seed=0;seed<128;++seed){
        for(unsigned i=0;i<81;++i)values[i]=(long)((i*17+seed*31+(i>>2))%23)-11;
        for(unsigned length=0;length<=80;++length){
            for(long key=-13;key<=13;++key){
                long* end=values+length; long* expected=values;while(expected!=end&&*expected!=key)++expected;
                assert(std::__find(values,end,key,std::random_access_iterator_tag())==expected);++cases;
            }
        }
    }
    printf("0050e540_TEST PASS %u first-match, duplicate and remainder cases\n",cases);return 0;
}
