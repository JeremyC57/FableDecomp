#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
namespace NThingMap {class CThingMap{};}
namespace std {template<class T> class allocator {};template<class T,class A=allocator<T> >class vector{public:T* erase(T*,T*);T* first;T* last;T* limit;};}
int main(){
    NThingMap::CThingMap maps[32];unsigned cases=0;
    for(unsigned n=0;n<32;++n)for(unsigned first=0;first<=n;++first)for(unsigned last=first;last<=n;++last){
        NThingMap::CThingMap* entries[33];for(unsigned i=0;i<33;++i)entries[i]=maps+(i%32);
        std::vector<NThingMap::CThingMap*> array;array.first=entries;array.last=entries+n;array.limit=entries+32;
        if(array.erase(entries+first,entries+last)!=entries+first || array.first!=entries || array.limit!=entries+32 || array.last!=entries+n-(last-first))return 1;
        for(unsigned j=0;j<n-(last-first);++j)if(entries[j]!=maps+(j<first?j:j+last-first))return 2;
        ++cases;
    }
    std::printf("00436a80_TEST PASS %u map-pointer range erasures\n",cases);return 0;
}
