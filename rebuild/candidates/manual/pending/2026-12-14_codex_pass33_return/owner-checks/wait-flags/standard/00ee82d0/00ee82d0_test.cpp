#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "rebuild_abi.h"
#include "engine/CCS_OakValeRevisitedScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace {
typedef NScript::CCS_OakValeRevisitedScript Script;
union ScriptImage { double align; unsigned char data[sizeof(Script)]; };
ScriptImage script;
unsigned long active[16];
void* slots[917];
void** game=slots;
int ready, cancel, phase, queries, frames, strings, exits;
const CCharString* region;
void check(bool result) { if (!result) abort(); }
void setStop(bool stop)
{
    reinterpret_cast<unsigned char*>(active)[5]=stop;
}
void FABLE_FASTCALL Post(void* receiver, void*)
{
    check(receiver==&game && phase++==1);
}
void FABLE_FASTCALL Frame(void* receiver, void*)
{
    check(receiver==&game && phase==2 && strings==0);
    check(++frames==queries && frames<=ready);
    setStop(cancel==frames);
}
bool FABLE_FASTCALL Loaded(void* receiver, void*, const CCharString& name)
{
    check(receiver==&game && phase==2 && &name==region && strings==1);
    check(frames==queries);
    bool loaded=queries++==ready;
    if (loaded) setStop(cancel==queries);
    return loaded;
}
}
inline CCharString::CCharString(const char* name, long length) : PStringData(0)
{
    check(length==-1 && !strcmp(name,"OakBay") && strings++==0);
    region=this;
}
inline CCharString::~CCharString()
{
    check(this==region && --strings==0);
    region=0;
}
inline void CScriptBase::PostAddScriptedEntities()
{
    check(static_cast<void*>(this)==script.data && phase++==0);
}
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating()
{
    check(static_cast<void*>(this)==script.data && phase==2 && !strings);
    return ++exits==cancel;
}
#endif
inline void FABLE_FASTCALL AddLogbookStoryEntry(long entry)
{
    check(entry==100 && phase++==2);
}
inline void NScript::CCS_OakValeRevisitedScript::OakVale()
{
    check(static_cast<void*>(this)==script.data && phase++==3);
}
int main()
{
    // Exercise the isolated hooks separately so their inline definitions
    // are available to the production object in this two-object link.
    Script* setup = reinterpret_cast<Script*>(script.data);
    setup->PostAddScriptedEntities();
    phase=2;
    { CCharString name("OakBay"); check(region==&name); }
#ifndef FABLE_TEST_WITH_THREAD_OWNER
    cancel=1;
    check(setup->IsActiveThreadTerminating());
#endif
    AddLogbookStoryEntry(100);
    setup->OakVale();
    check(phase==4 && !strings);
    slots[7]=reinterpret_cast<void*>(&Frame);
    slots[12]=reinterpret_cast<void*>(&Loaded);
    slots[64]=reinterpret_cast<void*>(&Post);
    Script* owner=reinterpret_cast<Script*>(script.data);
    void* interfacePtr=&game;
    memcpy(script.data+64,&interfacePtr,4);
    int cases=0;
    for (ready=0; ready<96; ++ready) {
        for (cancel=0; cancel<=ready+1; ++cancel) {
            owner->PActiveThread=cancel ? reinterpret_cast<CSpawnedFuncBase*>(active) : 0;
            phase=queries=frames=strings=exits=0;
            setStop(false);
            owner->Script::Main();
            check(phase==(cancel ? 2 : 4) && !strings);
            check(queries==(cancel ? cancel : ready+1));
            check(frames==(cancel && cancel<=ready ? cancel : ready));
#ifndef FABLE_TEST_WITH_THREAD_OWNER
            check(exits==queries);
#endif
            ++cases;
        }
    }
    printf("00ee82d0_TEST PASS (%d cases)\n",cases);
    return 0;
}
