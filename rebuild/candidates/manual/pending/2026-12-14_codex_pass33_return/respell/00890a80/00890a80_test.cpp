#include <cassert>
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_OPINIONREACTIONMANAGER
#define FABLE_RETAIL_BERSERK_CLEANUP_PASS29
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CWorld.h"
#include "engine/COpinionReactionManager.h"
#include "engine/CGameScriptInterface.h"

namespace {
unsigned lookups,clears;
CThing* thing;
COpinionReactionManager* manager;
const CScriptThing* expected;
bool pop;
CThing* FABLE_FASTCALL Lookup(const CScriptThing* receiver,void*)
{
    assert(receiver==expected);
    ++lookups;
    return thing;
}
}
inline void COpinionReactionManager::ClearOpinionSource(CThing& owner,bool one)
{
    assert(this==manager && &owner==thing && one==pop);
    ++clears;
}
int main()
{
    void* functions[79]={0};
    functions[11]=reinterpret_cast<void*>(&Lookup);
    void* caller[sizeof(CGameScriptInterface)/sizeof(void*)]={0};
    void* target[]={functions,0,0};
    void* world[sizeof(CWorld)/sizeof(void*)]={0};
    unsigned long objects[16]={0},managers[16]={0};
    const CGameScriptInterface* api=reinterpret_cast<const CGameScriptInterface*>(caller);
    expected=reinterpret_cast<CScriptThing*>(target);
    void(COpinionReactionManager::*clear)(CThing&,bool)=&COpinionReactionManager::ClearOpinionSource;
    assert(clear!=0);
    for (unsigned i=0;i<8192;++i) {
        bool active=(i&1)!=0;
        pop=(i&2)!=0;
        manager=reinterpret_cast<COpinionReactionManager*>(managers+((i>>2)&15));
        thing=active ? reinterpret_cast<CThing*>(objects+((i>>6)&15)) : 0;
        caller[1]=active ? world : 0;
        world[0x74/sizeof(void*)]=manager;
        lookups=clears=0;
        api->CGameScriptInterface::EntityUnsetAsOpinionSource(*expected,pop);
        assert(lookups==1 && clears==unsigned(active));
        assert(caller[1]==(active ? world : 0) && world[0x74/sizeof(void*)]==manager);
        assert(target[0]==functions && !target[1] && !target[2]);
    }
    puts("00890a80_TEST PASS 8192 script cleanup calls");
    return 0;
}
