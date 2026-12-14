#define OPINION_STACK_CHAIN
#include <cassert>
#include <cstdio>
#include <cstring>
#ifdef OPINION_STACK_CHAIN
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_OPINIONREACTIONMANAGER
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#endif
#define FABLE_RETAIL_OPINION_SOURCE_POP_PASS33
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_BERSERK_CLEANUP_PASS29
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCOpinionSource.h"
#include "engine/COpinionReactionManager.h"

#ifdef OPINION_STACK_CHAIN
#include "engine/CScriptThing.h"
#include "engine/CWorld.h"
#include "engine/CGameScriptInterface.h"
#endif
namespace {
CTCOpinionSource* source;
CThing* thing;
CThing* held;
CBaseIntelligentPointer* tracked;
unsigned removes,reads,writes,pops,updates;
long expected;
bool accepted;
template<class M> void require(M method) {assert(method!=0);}
template<class T> void field(void* dest,unsigned offset,T value) {
    memcpy(static_cast<unsigned char*>(dest)+offset,&value,sizeof(value));
}
#ifdef OPINION_STACK_CHAIN
const CScriptThing* outer;
const CScriptThing* inner;
unsigned forwards,observations;
bool known;
CThing* FABLE_FASTCALL Forward(const CScriptThing* instance,void*) {
    ++forwards;
    assert(instance==outer);
    return instance->CScriptThing::GetPThing();
}
CThing* FABLE_FASTCALL Observe(const CScriptThing* instance,void*) {
    ++observations;
    assert(instance==inner);
    return known ? thing : 0;
}
#endif
}
#ifdef OPINION_STACK_CHAIN
inline bool CTCOpinionSource::SetupFromDef(long index) {
    assert(this==source && !reads && !removes && !writes && index==expected);
    ++updates;
    return accepted;
}
#else
inline bool CTCOpinionSource::PopCurrentSourceDef() {
    assert(this==source && !reads && !removes && !writes);
    ++pops;
    if (DefStack.empty()) return false;
    DefStack.pop_back();
    return true;
}
#endif
inline void CThing::RemoveTC(ETCInterfaceType id) {
    assert(this==thing && id==TCI_OPINION_SOURCE && !reads && !writes);
    ++removes;
}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    assert(this==tracked && !writes);
    ++reads;
    return held;
}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* value) {
    assert(this==tracked && held==thing && !value && reads==1);
    held=0;
    ++writes;
}
int main()
{
    unsigned long storage[256]={0},component[sizeof(CTCOpinionSource)/4]={0};
    unsigned long service[sizeof(COpinionReactionManager)/4]={0};
    source=reinterpret_cast<CTCOpinionSource*>(component);
    thing=reinterpret_cast<CThing*>(storage);
    COpinionReactionManager* manager=reinterpret_cast<COpinionReactionManager*>(service);
    tracked=reinterpret_cast<CBaseIntelligentPointer*>(service+0x714/4);
    require(&CThing::RemoveTC);
    require(&CBaseIntelligentPointer::GetPItem);
    require(&CBaseIntelligentPointer::SetPItem);
#ifdef OPINION_STACK_CHAIN
    require(&CTCOpinionSource::SetupFromDef);
    void* entry[79]={0};
    void* implementation[79]={0};
    entry[11]=reinterpret_cast<void*>(&Forward);
    implementation[11]=reinterpret_cast<void*>(&Observe);
    void* child[]={implementation,0,0};
    void* target[]={entry,0,0};
    void* world[sizeof(CWorld)/sizeof(void*)]={0};
    void* caller[sizeof(CGameScriptInterface)/sizeof(void*)]={0};
    outer=reinterpret_cast<const CScriptThing*>(target);
    inner=reinterpret_cast<const CScriptThing*>(child);
    world[0x74/sizeof(void*)]=manager;
    const CGameScriptInterface* script=reinterpret_cast<const CGameScriptInterface*>(caller);
#else
    require(&CTCOpinionSource::PopCurrentSourceDef);
#endif
    for (unsigned i=0;i<16384;++i) {
        bool present=(i&1)!=0, pop=(i&2)!=0;
        accepted=(i&4)!=0;
        CThing* other=reinterpret_cast<CThing*>(storage+128);
        held=(i&8) ? thing : (i&16) ? other : 0;
        CThing* before=held;
        std::pair<ETCInterfaceType,CTCBase*> entries[3];
        entries[0].first=static_cast<ETCInterfaceType>(i%79);
        entries[1].first=TCI_OPINION_SOURCE;
        entries[1].second=source;
        entries[2].first=static_cast<ETCInterfaceType>(81+i%90);
        field(storage,0x28,present ? 1UL<<16 : 0UL);
        field(storage,0x44,entries+(i/32)%2);
        field(storage,0x48,entries+2+(i/64)%2);
        long data[16],original[16];
        for (unsigned j=0;j<16;++j) original[j]=data[j]=long(i*65537u+j*0x80000001u);
        unsigned count=i%17;
        long* pointers[]={data,data+count,data+16};
        memcpy(component+3,pointers,sizeof(pointers));
        expected=count>1 ? data[count-2] : 0;
        removes=reads=writes=pops=updates=0;
#ifdef OPINION_STACK_CHAIN
        bool live=(i&128)!=0;
        known=(i&256)!=0;
        bool active=live && known;
        caller[1]=active ? world : 0;
        target[1]=live ? child : 0;
        forwards=observations=0;
        script->CGameScriptInterface::EntityUnsetAsOpinionSource(*outer,pop);
        assert(forwards==1 && observations==unsigned(live));
        assert(updates==unsigned(active && pop && present && count>1));
#else
        bool active=true;
        manager->ClearOpinionSource(*thing,pop);
        assert(pops==unsigned(present && pop));
#endif
        assert(removes==unsigned(active && present && (!pop || count<=1)));
        assert(reads==unsigned(active) && writes==unsigned(active && before==thing));
        assert(held==(writes ? 0 : before));
        if (active && present && pop && count) --pointers[1];
        assert(!memcmp(component+3,pointers,sizeof(pointers)));
        assert(!memcmp(data,original,sizeof(data)) && component[2]==0 && component[6]==0);
    }
#ifdef OPINION_STACK_CHAIN
    puts("00890a80_CHAIN PASS 16384 scripted live and missing opinion sources");
#else
    puts("007008c0_TEST PASS 16384 unconditional and selective clear cases");
#endif
    return 0;
}
