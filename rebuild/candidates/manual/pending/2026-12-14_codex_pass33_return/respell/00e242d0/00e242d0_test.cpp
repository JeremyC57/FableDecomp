#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CBASEOBJECT_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTRESOURCE_ORIGINAL_ACCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER_ORIGINAL_COMPLETE_MEMBERS_PASS22
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CTIMER_ORIGINAL_ACCESS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/NScript_CQR_EscortTraderScript.h"

typedef NScript::CQR_EscortTraderScript Quest;
namespace {
template<class T> union Storage {
    double alignment;
    unsigned char bytes[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(bytes); }
};
struct GameImage { void** slots; };
void* entries[656];
GameImage game = { entries };
Storage<Quest> image;
Quest* quest = image.get();
}

typedef CScriptGameResourceObjectScriptedThingBase Handle;
namespace {
Storage<Handle> handle;
Storage<CScriptThing> trader, hero;
void* functions[16];
int frames, checks, cancel, failures, starts, releases, stopped;
bool running, following, valid;
char events[24];
int count;
void record(char code) { assert(count < 23); events[count++] = code; events[count] = 0; }
void setValid(bool value)
{
    valid = value;
    void* pointer = value ? handle.bytes : 0;
    memcpy(handle.bytes+8,&pointer,sizeof(pointer));
}
void FABLE_FASTCALL frame(GameImage* self, void*) { assert(self==&game && ++frames < 12); }
CScriptThing& FABLE_FASTCALL getHero(GameImage* self, void*) { assert(self==&game); return *hero.get(); }
bool FABLE_FASTCALL start(GameImage* self, void*, const CScriptThing& actor, Handle& resource, EScriptAIPriority priority)
{
    assert(self==&game && &actor==trader.get() && &resource==handle.get() && priority==SCRIPT_AI_PRIORITY_HIGHEST);
    assert(!valid && starts < 8);
    setValid(++starts > failures);
    return valid;
}
bool FABLE_FASTCALL active(Handle* self, void*, const CScriptThing& player)
{
    assert(self==handle.get() && &player==hero.get() && valid);
    return running;
}
void FABLE_FASTCALL stop(Handle* self, void*, const CScriptThing& player)
{
    assert(self==handle.get() && &player==hero.get() && valid);
    ++stopped;
}
void FABLE_FASTCALL marker(GameImage* self, void*, const CScriptThing& actor)
{ assert(self==&game && &actor==trader.get()); record('M'); }
void FABLE_FASTCALL information(GameImage* self, void*, const CScriptThing& actor, bool on, bool a, bool b)
{ assert(self==&game && &actor==trader.get() && !a && !b && on!=following); record('I'); }
void FABLE_FASTCALL follow(GameImage* self, void*, const CScriptThing& actor, const CScriptThing& player, float range, bool on)
{ assert(self==&game && &actor==trader.get() && &player==hero.get() && range==1.f && on); record('F'); }
void FABLE_FASTCALL waitForHero(GameImage* self, void*, const CScriptThing& actor)
{ assert(self==&game && &actor==trader.get()); record('W'); }
void FABLE_FASTCALL emote(GameImage* self, void*, const CScriptThing& actor, bool on)
{ assert(self==&game && &actor==trader.get() && on==following); record('E'); }
void FABLE_FASTCALL region(GameImage* self, void*, const CScriptThing& player, const CScriptThing& actor, bool on)
{ assert(self==&game && &actor==trader.get() && &player==hero.get() && on==following); record('R'); }
}

#ifndef FABLE_TEST_REAL_VALID
bool Handle::IsValid() const { assert(this==handle.get()); return valid; }
#endif
#ifndef FABLE_TEST_SHARED_ACTIONS
void Handle::Release() { assert(this==handle.get() && valid); setValid(false); ++releases; }
bool CScriptBase::IsActiveThreadTerminating() { assert(this==quest); return ++checks==cancel; }
#endif

int main()
{
    entries[7]=(void*)frame; entries[8]=(void*)start; entries[70]=(void*)getHero;
    entries[229]=(void*)follow; entries[230]=(void*)waitForHero; entries[352]=(void*)marker;
    entries[360]=(void*)information; entries[480]=(void*)region; entries[530]=(void*)emote;
    functions[8]=(void*)stop; functions[9]=(void*)active;
    GameImage* pointer=&game;
    void** table=functions;
    following=true;
    for (int i=0;i<4096;++i) {
        memset(image.bytes,0,sizeof(image.bytes));
        memset(handle.bytes,0,sizeof(handle.bytes));
        memcpy(handle.bytes,&table,sizeof(table));
        memcpy(image.bytes+0x40,&pointer,sizeof(pointer));
        quest->QuestStage=Quest::QUEST_STAGE_SETUP;
        quest->ExpressionDetectedWait=quest->ExpressionDetectedFollow=true;
        quest->RegionChangeDetected=true;
        quest->TraderFollowing=!following;
        quest->TraderHitCount=i;
        frames=checks=starts=stopped=releases=count=0;
        events[0]=0;
        setValid((i&1)!=0);
        running=(i&2)!=0;
        failures=(i>>2)%5;
        cancel=(i>>5)%10;
        bool needsStop=valid && running;
        int total=needsStop ? failures+4 : 2;
        bool cancelled=cancel>0 && cancel<=total;
        quest->ExpressionEnableFollow(*trader.get(),*handle.get());
        if (checks!=(cancelled?cancel:total) || quest->TraderHitCount!=i) return 1;
        if (cancelled) {
            if (count || quest->QuestStage!=Quest::QUEST_STAGE_SETUP ||
                !quest->ExpressionDetectedFollow || !quest->ExpressionDetectedWait ||
                quest->TraderFollowing==following || !quest->RegionChangeDetected) return 2;
        } else {
            if (strcmp(events,following?"MIFER":"IWER") || quest->TraderFollowing!=following) return 3;
            if (quest->QuestStage!=(following?Quest::QUEST_STAGE_HIRED_FOLLOWING:Quest::QUEST_STAGE_HIRED_WAITING)) return 4;
            if (quest->ExpressionDetectedFollow || quest->ExpressionDetectedWait || quest->RegionChangeDetected==following) return 5;
            if (frames!=(needsStop?failures+2:2) || starts!=(needsStop?failures+1:0)) return 6;
            if (releases!=(needsStop?2:0) || stopped!=(needsStop?1:0)) return 7;
        }
    }
    puts("00e242d0_TEST PASS");
    return 0;
}
