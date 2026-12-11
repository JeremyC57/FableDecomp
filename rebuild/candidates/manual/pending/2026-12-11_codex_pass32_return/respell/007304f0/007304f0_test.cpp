#include <stdio.h>
#include <stdlib.h>
#ifdef FABLE_TEST_LINK_SUBJECT
class CThingMarker;
namespace std { template<class Iter> void __fastcall random_shuffle(Iter,Iter); }
#else
#include "007304f0.cpp"
#endif
int main()
{
    unsigned long storage[18];
    for(unsigned mode=0;mode<4096;++mode) {
        CThingMarker* actual[18]; CThingMarker* expected[18];
        unsigned n=mode%17;
        for(unsigned j=0;j<18;++j) actual[j]=expected[j]=reinterpret_cast<CThingMarker*>(storage+j);
        srand(mode);
        for(unsigned j=1;j<n;++j) {
            unsigned k=rand()%(j+1);
            CThingMarker* tmp=expected[j]; expected[j]=expected[k]; expected[k]=tmp;
        }
        int after=rand();
        srand(mode);
        std::random_shuffle(actual,actual+n);
        if(rand()!=after) return 1;
        for(unsigned j=0;j<18;++j) if(actual[j]!=expected[j]) return 2;
    }
    puts("4096 seeded marker shuffles passed");
    puts("007304f0_TEST PASS"); return 0;
}
