#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <new>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/NScript_CQR_EscortTraderScript.h"
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"


typedef NScript::CQR_EscortTraderScript Quest;
namespace {
union Image { double align; unsigned char bytes[sizeof(Quest)]; } image;
Quest* owner=reinterpret_cast<Quest*>(image.bytes);
void* slots[656];
struct Game { void** table; } game={slots};
unsigned char state[64];
int polls,cancel,frames;
void init(int at) {
    memset(image.bytes,0,sizeof(image.bytes));
    owner->Game=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    *reinterpret_cast<void**>(image.bytes+0x2c)=state;
    polls=frames=0; cancel=at; state[5]=(at==1);
}
}
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating() {
    assert((void*)this==owner && ++polls<100);
    return polls==cancel;
}
#endif
CDefPointer<const CScriptDef> pGlobalScriptDef;
namespace {
union Store { double align; unsigned char bytes[sizeof(CScriptDef)]; } store;
CScriptDef* rules=reinterpret_cast<CScriptDef*>(store.bytes);
int strings,wide,route,removed,awards,failed,completed,requests;
const char* text(const CCharString& s) {return *reinterpret_cast<const char* const*>(&s);}
void FABLE_FASTCALL allow(Game* g,void*,const CCharString& from,const CCharString& to,bool value) {
    assert(g==&game && !route++ && value && !strcmp(text(from),"GreatwoodEntrance") && !strcmp(text(to),"OrchardFarm"));
}
CCharString* FABLE_FASTCALL name(Game* g,void*,CCharString* out) {
    assert(g==&game && route==1 && requests++<2);
    return new(out) CCharString("escort");
}
void FABLE_FASTCALL removeCard(Game* g,void*,const CCharString& quest) {
    assert(g==&game && !removed++ && requests==1 && !strcmp(text(quest),"escort"));
}
void FABLE_FASTCALL renown(Game* g,void*,long value) {
    assert(g==&game && removed==1 && !owner->MissionFailed && !awards++ && value==rules->EscortTraderRenown);
}
void FABLE_FASTCALL complete(Game* g,void*,const CCharString& quest,bool a,bool b,bool c) {
    assert(g==&game && !completed++ && !a && !b && !c && awards==1 && owner->MissionSucceeded);
    assert(!strcmp(text(quest),"escort") && requests==2);
}
void FABLE_FASTCALL fail(Game* g,void*,const CCharString& quest,bool a,const CWideString&,bool b) {
    assert(g==&game && !failed++ && !a && !b && removed==1 && wide==1 && owner->MissionFailed);
    assert(!strcmp(text(quest),"escort") && requests==2);
}
}
inline CCharString::CCharString(const char* value,long length):PStringData(0) {
    assert(length==-1);
    *reinterpret_cast<const char**>(this)=value;
    ++strings;
}
inline CCharString::~CCharString() { assert(strings>0); --strings; }
inline CWideString::CWideString(const wchar_t* value) { assert(value && !*value); ++wide; }
inline CWideString::~CWideString() { assert(wide==1); --wide; }
int main() {
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=rules;
    slots[354]=(void*)allow; slots[655]=(void*)name; slots[294]=(void*)removeCard;
    slots[161]=(void*)renown; slots[288]=(void*)complete; slots[289]=(void*)fail;
    init(0);
    assert(!owner->IsActiveThreadTerminating());
    { CWideString empty(L""); CCharString quest("escort"); }
    int runs=0;
    for(int flags=0;flags<8;++flags)
    for(int points=-128;points<128;++points) {
        bool lost=(flags&1)!=0, prior=(flags&2)!=0, stopped=(flags&4)!=0;
        init(stopped);
        rules->EscortTraderRenown=points;
        owner->MissionFailed=lost;
        owner->MissionSucceeded=prior;
        route=removed=awards=failed=completed=requests=0;
        owner->EndMission();
        assert(!strings && !wide && route==1 && removed==1);
        assert(awards==(!lost && !stopped) && completed==awards && failed==(lost && !stopped));
        assert(owner->MissionFailed==lost && owner->MissionSucceeded==(prior || awards));
        assert(requests==1+!stopped);
        ++runs;
    }
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=0;
    printf("00e1e670_TEST PASS %d end-mission paths\n",runs);
    return 0;
}
