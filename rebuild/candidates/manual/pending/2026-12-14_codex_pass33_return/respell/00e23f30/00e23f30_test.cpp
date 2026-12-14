#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
struct TraderProbe;
#define private private: friend struct TraderProbe; private
#define protected protected: friend struct TraderProbe; protected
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
#define FABLE_RETAIL_ESCORT_TRADER_INIT_PASS29
#define FABLE_RETAIL_CQR_ESCORTTRADERSCRIPT_TRADERTOESCORT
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
#include <stdlib.h>
#include "engine/NScript_CQR_EscortTraderScript.h"
#undef protected
#undef private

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

typedef Quest::CTraderToEscort Trader;
struct TraderProbe {
    static CCharString speech(Trader& entity) { return entity.GetRandomSpeech(); }
};
namespace {
Storage<Trader> entity;
Storage<CCharStringData> records[15];
int live, checks, cancel, frames;
void FABLE_FASTCALL advance(GameImage* self, void*)
{
    assert(self==&game && ++frames<64);
}
}

CCharString::CCharString() : PStringData(0) { ++live; }
CCharString::CCharString(const CCharString& from) : PStringData(from.PStringData) { ++live; }
CCharString::~CCharString() { assert(--live>=0); }
const CCharString& CCharString::operator=(const CCharString& from)
{
    PStringData=from.PStringData;
    return *this;
}
bool CEntityScriptBase::IsActiveThreadTerminating() const
{
    assert(this==entity.get() && ++checks<128);
    return checks==cancel;
}

int main()
{
    entries[7]=(void*)advance;
    GameImage* iface=&game;
    for (int i=0;i<4096;++i) {
        memset(image.bytes,0,sizeof(image.bytes));
        memset(entity.bytes,0,sizeof(entity.bytes));
        memcpy(entity.bytes+4,&iface,sizeof(iface));
        memcpy(entity.bytes+0x14,&quest,sizeof(quest));
        bool follows=(i%2==0);
        int limit=follows?10:5;
        int base=follows?0:10;
        int offset=follows?0x1c:0x24;
        quest->QuestStage=follows?Quest::QUEST_STAGE_HIRED_FOLLOWING:Quest::QUEST_STAGE_HIRED_WAITING;
        for (int j=0;j<15;++j) {
            CCharStringData* token=records[j].get();
            CCharString* dest=j<10?quest->RandomSpeechFollow+j:quest->RandomSpeechWait+j-10;
            memcpy(dest,&token,sizeof(token));
        }
        long first=(i/2)%limit,second=(first+1)%limit;
        memcpy(entity.bytes+offset,&first,4);
        memcpy(entity.bytes+offset+4,&second,4);
        srand(i+5);
        int retries=0, selected;
        do {
            selected=rand()%limit;
            if (selected==first || selected==second) ++retries;
        } while (selected==first || selected==second);
        srand(i+5);
        cancel=(i>>4)%8;
        checks=frames=0;
        int total=4+retries*2;
        bool cancelled=cancel>0 && cancel<=total;
        bool changed=!cancelled || cancel==total;
        {
            CCharString value=TraderProbe::speech(*entity.get());
            CCharStringData* got;
            memcpy(&got,&value,sizeof(got));
            if (got!=(cancelled?0:records[base+selected].get())) return 1;
        }
        long last, prior;
        memcpy(&last,entity.bytes+offset,4);
        memcpy(&prior,entity.bytes+offset+4,4);
        if (last!=(changed?selected:first) || prior!=(changed?first:second)) return 2;
        if (live || checks!=(cancelled?cancel:total)) return 3;
        if (frames!=(cancelled && (cancel-1)/2 < retries ? (cancel-1)/2 : retries)) return 4;
    }
    puts("00e23f30_TEST PASS");
    return 0;
}
