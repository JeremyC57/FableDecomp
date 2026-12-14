#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include <cstdio>
#include <cassert>
#include <new>
struct Watch {void* object;unsigned count;};
static void destroy(CBaseIntelligentPointer* pointer){ delete pointer; }
int main(){
    for(unsigned i=0;i<4096;++i) {
        unsigned storage[2]={0xaaaaaaaau,0xbbbbbbbbu};
        Watch watch={&storage,3+i%127};
        unsigned count=watch.count;
        CBaseIntelligentPointer* pointer=new(storage) CBaseIntelligentPointer;
        assert(storage[0]&&storage[0]!=0xaaaaaaaau&&!storage[1]);
        if(i%2)storage[1]=reinterpret_cast<unsigned>(&watch);
        pointer->~CBaseIntelligentPointer();
        assert(!storage[1]&&watch.count==count-(i%2));
        pointer=new CBaseIntelligentPointer;
        reinterpret_cast<unsigned*>(pointer)[1]=reinterpret_cast<unsigned>(&watch);
        destroy(pointer);
        assert(watch.count==count-(i%2)-1);
    }
    printf("00a01b10_TEST PASS 4096 placement constructions and 4096 virtual deletes\n");return 0;
}
