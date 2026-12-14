#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_NAMED_DEF_DECLARATIONS
#include "009ada40.cpp"
#include "engine/CDefClassBase.h"
#include <assert.h>
#include <stdio.h>
struct Pair {void* table;unsigned refs;};
static unsigned manager[48],nameStorage[2],entries[5][4],calls,loads,mode;static void* lookup[5];static Pair pool[5];static long selected;
long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& name)const{assert(this==reinterpret_cast<CDefinitionManager*>(manager)&&&name==reinterpret_cast<CCharString*>(nameStorage));++calls;return selected;}
void CDefinitionManager::LoadDef(unsigned long index) const {
    assert(this==reinterpret_cast<CDefinitionManager*>(manager)&&selected>0&&index==unsigned(selected)&&calls==1);++loads;
    if(mode&1)*reinterpret_cast<void**>(&entries[index][3])=(mode&2)?0:pool+((index+1)%5);
}
int main(){unsigned cases=0;*reinterpret_cast<void***>(reinterpret_cast<unsigned char*>(manager)+0xa4)=lookup;
    for(selected=-3;selected<=4;++selected)for(mode=0;mode<4;++mode)for(unsigned initial=0;initial<5;++initial)for(unsigned ref=1;ref<=32;++ref){
        for(unsigned k=0;k<5;++k){lookup[k]=entries[k];pool[k].refs=k+ref;*reinterpret_cast<void**>(&entries[k][3])=initial==4?0:pool+initial;}
        calls=loads=0;Pair* expected=selected<=0?0:mode&1?(mode&2?0:pool+((selected+1)%5)):(initial==4?0:pool+initial);
        {CDefPointer<const CDefClassBase> out=reinterpret_cast<CDefinitionManager*>(manager)->GetPDefFromInstantiationName(*reinterpret_cast<const CCharString*>(nameStorage));
         assert(out.Get()==reinterpret_cast<CDefClassBase*>(expected)&&calls==1&&loads==unsigned(selected>0));for(unsigned j=0;j<5;++j)assert(pool[j].refs==j+ref+unsigned(expected==pool+j));}
        for(unsigned j=0;j<5;++j)assert(pool[j].refs==j+ref);++cases;
    }printf("%u native name resolution, load-time substitution, empty and counted return cases\n009ada40_TEST PASS\n",cases);return 0;
}
