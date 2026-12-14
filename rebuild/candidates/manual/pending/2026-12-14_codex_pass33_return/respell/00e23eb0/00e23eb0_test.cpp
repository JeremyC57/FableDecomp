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

namespace {
Storage<CScriptThing> actor, hero;
int step;
void FABLE_FASTCALL stopped(GameImage* self, void*, const CScriptThing& trader)
{
    assert(self == &game && &trader == actor.get() && step++ == 0);
}
void FABLE_FASTCALL emote(GameImage* self, void*, const CScriptThing& trader, bool on)
{
    assert(self == &game && &trader == actor.get() && !on && step++ == 1);
}
CScriptThing& FABLE_FASTCALL getHero(GameImage* self, void*)
{
    assert(self == &game && step++ == 2);
    return *hero.get();
}
void FABLE_FASTCALL region(GameImage* self, void*, const CScriptThing& player, const CScriptThing& trader, bool on)
{
    assert(self == &game && &trader == actor.get() && &player == hero.get() && !on && step++ == 3);
}
}

int main()
{
    game.slots[70] = (void*)getHero;
    game.slots[230] = (void*)stopped;
    game.slots[480] = (void*)region;
    game.slots[530] = (void*)emote;
    GameImage* interfacePointer = &game;
    for (int i=0; i<4096; ++i) {
        memset(image.bytes, 0, sizeof(image.bytes));
        memcpy(image.bytes+0x40, &interfacePointer, sizeof(interfacePointer));
        quest->QuestStage = Quest::QUEST_STAGE_HIRED_FOLLOWING;
        quest->TraderFollowing = true;
        quest->ExpressionDetectedFollow = (i & 1) != 0;
        quest->ExpressionDetectedWait = (i & 2) != 0;
        quest->TraderHitCount = i;
        step = 0;
        quest->ForceEnableWait(*actor.get());
        if (quest->TraderFollowing || quest->QuestStage != Quest::QUEST_STAGE_HIRED_WAITING ||
            quest->ExpressionDetectedFollow != ((i & 1) != 0)) return 2;
        if (step != 4 || quest->TraderHitCount != i ||
            quest->ExpressionDetectedWait != ((i & 2) != 0)) return 1;
    }
    puts("00e23eb0_TEST PASS");
    return 0;
}
