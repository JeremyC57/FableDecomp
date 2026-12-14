#ifdef FABLE_TEST_WITH_DEFINITION_LOADER
#define FABLE_LOADER_NONCONST
#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
class CDefClassBase {public:void* table;long refs;void* resourceList;void* previous;void* next;unsigned size,lastFrame;};
template<class T> class CDefPointer {
public:T* value;CDefPointer(const CDefPointer& x):value(x.value){if(value)++const_cast<CDefClassBase*>(value)->refs;}
};
struct Entry {int metadata[3]; CDefClassBase* def;};
class CDefinitionManager {
public:unsigned words[56];
    CDefPointer<const CDefClassBase> GetPDefFromGlobalIndex(long)const;
protected:CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long);
};
struct Manager : CDefinitionManager {using CDefinitionManager::GetPDefFromGlobalIndex;};
extern unsigned loaderReads,loaderMisses,loaderProgress;
int main(){
    static Manager manager;static Entry indexed[8];static Entry* table[8];static CDefClassBase defs[8];
    *(Entry***)(manager.words+0xa4/4)=table;
    for(unsigned k=0;k<8;++k)table[k]=indexed+k;
    for(unsigned i=0;i<8192;++i){
        unsigned index=(i/2)%8;bool exists=(i%2)!=0;
        indexed[index].def=exists?defs+index:0;defs[index].refs=i%43+1;
        unsigned count=loaderReads;
#ifdef FABLE_LOADER_NONCONST
        CDefPointer<CDefClassBase> value=manager.GetPDefFromGlobalIndex(index);
#else
        CDefPointer<const CDefClassBase> value=static_cast<const Manager&>(manager).GetPDefFromGlobalIndex(index);
#endif
        assert(value.value==indexed[index].def && defs[index].refs==long(i%43+1+exists));
        assert(loaderReads==count+!exists && loaderMisses==loaderReads && loaderProgress==loaderReads);
    }
    printf("8192 definition queries against the frozen loader, %u cold misses\n",loaderMisses);
#ifdef FABLE_LOADER_NONCONST
    puts("009ada10_TEST PASS");
#else
    puts("009ad9e0_TEST PASS");
#endif
}

#else
#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstring>
#include <cassert>
class CDefClassBase { public: void* table; long refs; };
template<class T> class CDefPointer {
public:
    T* value;
    CDefPointer(const CDefPointer& rhs) : value(rhs.value) { if(value) ++const_cast<CDefClassBase*>(value)->refs; }
};
struct Entry { void* metadata[3]; CDefClassBase* def; };
class CDefinitionManager {
public:
    unsigned char beforeTable[0xa4]; Entry** records;
protected:
    CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long);
protected:
    void LoadDef(unsigned long) const;
};
struct Access : CDefinitionManager { using CDefinitionManager::GetPDefFromGlobalIndex; using CDefinitionManager::LoadDef; };
static Access manager;
static CDefClassBase definitions[5]; static Entry entry[8]; static Entry* indexTable[8];static unsigned current,expected,loads;
inline void CDefinitionManager::LoadDef(unsigned long index) const {
    assert(this==&manager&&index==expected);
    ++loads;
    entry[index].def=(current&1)?definitions+(current/16)%5:0;
}
int main() {
    manager.records=indexTable;
    for(unsigned i=0;i<8;++i)indexTable[i]=&entry[i];
    manager.LoadDef(0); assert(loads==1); loads=0;
    for(current=0;current<8192;++current){
        expected=current/2%8;
        CDefClassBase* target=(current&1)?definitions+(current/16)%5:0;
        for(unsigned d=0;d<5;++d)definitions[d].refs=long(current%71+d);
        for(unsigned e=0;e<8;++e)entry[e].def=definitions+(e+1)%5;
        CDefPointer<CDefClassBase> result=manager.GetPDefFromGlobalIndex(expected);
        assert(result.value==target&&loads==current+1);
        for(unsigned d=0;d<5;++d)assert(definitions[d].refs==long(current%71+d)+(target==definitions+d));
    }
    std::printf("8192 definition reload and ownership cases\n009ada10_TEST PASS\n");
    return 0;
}

#endif
