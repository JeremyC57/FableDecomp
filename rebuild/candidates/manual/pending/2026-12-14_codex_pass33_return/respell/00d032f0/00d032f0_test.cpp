#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <new>
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_BanditCampScript.h"
#include "engine/fable_script_def_global.h"
#ifdef FABLE_TEST_WITH_VECTOR_OWNERS
template<> unsigned long* std::vector<unsigned long>::erase(unsigned long*,unsigned long*);
template<> std::vector<unsigned long>::vector(const std::allocator<unsigned long>&);
template<> std::_STLP_alloc_proxy<unsigned long*,unsigned long,std::allocator<unsigned long> >::_STLP_alloc_proxy(const std::allocator<unsigned long>&,unsigned long*);
#endif
typedef NScript::CQ_BanditCampScript Quest;
namespace {
union Image { double align; unsigned char bytes[sizeof(Quest)]; } image;
Quest* owner=reinterpret_cast<Quest*>(image.bytes);
void* slots[656];
struct Game { void** table; } game={slots};
unsigned char state[64];
int polls,cancel,frames;
union Data { double align; unsigned char bytes[sizeof(NScript::CQ_SunnyvaleMasterData)]; } data;
NScript::CQ_SunnyvaleMasterData* master=reinterpret_cast<NScript::CQ_SunnyvaleMasterData*>(data.bytes);
void init(int at) {
    memset(image.bytes,0,sizeof(image.bytes));
    *reinterpret_cast<void**>(image.bytes+0x40)=&game;
    *reinterpret_cast<void**>(image.bytes+0x44)=master;
    *reinterpret_cast<void**>(image.bytes+0x2c)=state;
    polls=frames=0; cancel=at; state[5]=(at==1);
}
}
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating() {
    assert((void*)this==owner && ++polls<100);
    return polls==cancel || state[5];
}
#endif
CDefPointer<const CScriptDef> pGlobalScriptDef;
namespace {
union Store { double align; unsigned char bytes[sizeof(CScriptDef)]; } store;
CScriptDef* rules=reinterpret_cast<CScriptDef*>(store.bytes);
int strings;
const char* text(const CCharString& s) {return *reinterpret_cast<const char* const*>(&s);}
int loadedAt,last,fetches,checks,adds,updates,mask,observed;
void* methods[80];
Game hero={methods};
bool FABLE_FASTCALL loaded(Game* g,void*,const CCharString& region) {
    assert(g==&game && !strcmp(text(region),"BanditCampPathEntrance"));
    ++checks;
    return frames>=loadedAt;
}
void FABLE_FASTCALL advance(Game* g,void*) {
    assert(g==&game && ++frames<=last);
    state[5]=(frames==last);
}
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*) {
    assert(g==&game);
    return reinterpret_cast<CScriptThing*>(&hero);
}
bool FABLE_FASTCALL killed(Game* h,void*,std::vector<unsigned long>& out) {
    assert(h==&hero && out.empty() && frames>=loadedAt);
    ++fetches;
    if(!(mask & (1<<frames))) return false;
    for(unsigned int i=0;i<5;++i) {
        unsigned long v=(i+frames)&7;
        out.push_back(v);
        if(v&4) ++observed;
    }
    return true;
}
long FABLE_FASTCALL add(Game* g,void*,const CCharString& name,long quota,float value) {
    assert(g==&game && !adds++ && quota==(long)rules->BAC_BoastBanditKill && value==1.0f);
    assert(!strcmp(text(name),"HUD_QUEST_ICON_BANDIT"));
    return 17;
}
void FABLE_FASTCALL update(Game* g,void*,long index,long count,long sentinel) {
    assert(g==&game && !updates++ && !adds && index==-1 && sentinel==-1);
    assert(observed>=rules->BAC_BoastBanditKill && count==(long)(rules->BAC_BoastBanditKill-observed));
}
}
inline CCharString::CCharString(const char* value,long length):PStringData(0) {
    assert(length==-1);
    *reinterpret_cast<const char**>(this)=value;
    ++strings;
}
inline CCharString::~CCharString() { assert(strings>0); --strings; }

int main() {
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=rules;
    slots[7]=(void*)advance; slots[12]=(void*)loaded; slots[70]=(void*)getHero;
    slots[327]=(void*)add; slots[335]=(void*)update; methods[55]=(void*)killed;
    { CCharString temp("check"); }
    { std::vector<unsigned long> sample; sample.push_back(4); sample.erase(sample.begin(), sample.end()); assert(sample.empty()); }
    int cases=0;
    for(int flags=0;flags<8;++flags)
    for(int delay=0;delay<3;++delay)
    for(mask=0;mask<32;++mask)
    for(int quota=0;quota<=10;++quota) {
        bool begun=(flags&1)!=0, many=(flags&2)!=0, none=(flags&4)!=0;
        loadedAt=begun ? 0 : delay;
        last=5;
        init(0);
        fetches=checks=adds=updates=observed=0;
        rules->BAC_BoastBanditKill=(float)quota;
        owner->BoastBegun=begun;
        master->BanditCampKillManyBandits=many;
        master->BanditCampKillNoBandits=none;
        owner->CheckAnyBanditsKilled();
        assert(!strings && owner->BoastBegun && frames==last && fetches==last-loadedAt);
        assert(checks==(begun ? 0 : delay+1) && adds==(int)many && updates==(int)(!many && observed>=quota));
        assert(master->BanditCampKillManyBandits==(many || observed>=quota));
        assert(master->BanditCampKillNoBandits==(none && !observed));
        ++cases;
    }
    init(1);
    assert(owner->IsActiveThreadTerminating());
    init(1);
    owner->CheckAnyBanditsKilled();
    assert(!owner->BoastBegun && !frames);
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=0;
    printf("00d032f0_TEST PASS %d bandit scenarios plus cancellation\n",cases);
    return 0;
}
