#include <cassert>
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_OPINIONREACTIONMANAGER
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_ATTACHOPINIONSOURCE
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CWorld.h"
#include "engine/COpinionReactionManager.h"
#include "engine/CGameScriptInterface.h"


namespace {
unsigned lookups,attachments,failures;
CThing* thing;
COpinionReactionManager* manager;
const CCharString* source;
const CScriptThing* expected;
bool answer;
CThing* FABLE_FASTCALL Lookup(const CScriptThing* receiver,void*)
{
    assert(receiver==expected);
    ++lookups;
    return thing;
}
}
inline bool COpinionReactionManager::AttachOpinionSource(CThing& owner,const CCharString& name,
    CTCOpinionSource** output) const
{
    assert(this==manager && &owner==thing && &name==source && !output);
    ++attachments;
    if (!answer) ++failures;
    return answer;
}

int main()
{
    void* functions[79]={0};
    functions[11]=reinterpret_cast<void*>(&Lookup);
    void* caller[sizeof(CGameScriptInterface)/sizeof(void*)]={0};
    void* target[]={functions,0,0};
    void* world[sizeof(CWorld)/sizeof(void*)]={0};
    unsigned long objects[16]={0},managers[16]={0},names[16]={0};
    const CGameScriptInterface* api=reinterpret_cast<const CGameScriptInterface*>(caller);
    expected=reinterpret_cast<CScriptThing*>(target);
    typedef bool(COpinionReactionManager::*Attach)(CThing&,const CCharString&,CTCOpinionSource**) const;
    Attach attach=&COpinionReactionManager::AttachOpinionSource;
    assert(attach!=0);
    for (unsigned i=0;i<8192;++i) {
        bool active=(i&1)!=0;
        answer=(i&2)!=0;
        manager=reinterpret_cast<COpinionReactionManager*>(managers+((i>>2)&15));
        source=reinterpret_cast<CCharString*>(names+((i>>4)&15));
        thing=active ? reinterpret_cast<CThing*>(objects+((i>>6)&15)) : 0;
        caller[1]=active ? world : 0;
        world[0x74/sizeof(void*)]=manager;
        lookups=attachments=failures=0;
        api->CGameScriptInterface::EntitySetAsOpinionSource(*expected,*source);
        assert(lookups==1 && attachments==unsigned(active) && failures==unsigned(active&&!answer));
        assert(caller[1]==(active ? world : 0) && world[0x74/sizeof(void*)]==manager);
        assert(target[0]==functions && !target[1] && !target[2]);
    }
    puts("00890a20_TEST PASS 8192 opinion source calls");
    return 0;
}
