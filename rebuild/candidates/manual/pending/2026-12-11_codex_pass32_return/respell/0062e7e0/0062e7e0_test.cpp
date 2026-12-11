#include <stdio.h>
#include <stdlib.h>
#ifdef FABLE_TEST_LINK_SUBJECT
class CThingMarker;
namespace std {
template<class T> class allocator;
template<class T,class A=allocator<T> > class vector {
public:
    T* First; T* Last; T* End;
    void push_back(const T&);
};
}
#else
#include "0062e7e0.cpp"
#endif
int main()
{
    unsigned long storage[37];
    for(unsigned mode=0;mode<4096;++mode) {
        CThingMarker* expected[37];
        CThingMarker** words[3]={0,0,0};
        std::vector<CThingMarker*>* v=reinterpret_cast<std::vector<CThingMarker*>*>(words);
        unsigned count=mode%37;
        for(unsigned n=0;n<count;++n) {
            unsigned k=(n+mode)%37;
            expected[n]=k%7 ? reinterpret_cast<CThingMarker*>(storage+k) : 0;
            v->push_back(expected[n]);
            if(words[1]!=words[0]+n+1 || words[1]>words[2]) return 1;
            for(unsigned j=0;j<=n;++j) if(words[0][j]!=expected[j]) return 2;
        }
        free(words[0]);
    }
    puts("4096 marker-vector growth scenarios passed");
    puts("0062e7e0_TEST PASS"); return 0;
}
