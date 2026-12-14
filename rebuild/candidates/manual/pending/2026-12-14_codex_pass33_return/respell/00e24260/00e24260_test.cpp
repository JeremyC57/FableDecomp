#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#ifndef FABLE_TEST_REAL_COMPARE
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#endif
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

#ifndef FABLE_TEST_REAL_COMPARE
template long FABLE_FASTCALL CBasicString<char>::Compare(const char*, const char*);
#endif
int main()
{
    struct Text { const char* data; unsigned long length, capacity; long count; };
    Text current = { "Farm", 4, 5, 1 }, alternate = { "Farm", 4, 5, 1 };
    Text changed = { "Gate", 4, 5, 1 }, shorter = { "Oak", 3, 4, 1 };
    Text* options[] = { &current, &alternate, &changed, &shorter, 0 };
    for (int i=0; i<4096; ++i) {
        memset(image.bytes, 0, sizeof(image.bytes));
        int route = i % 3;
        int a = i/3%5, b = i/15%5;
        int stage = i/75%4;
        bool arrived = i/300%2 != 0;
        quest->TradeRoute = static_cast<Quest::ETradeRoutes>(route);
        quest->QuestStage = static_cast<Quest::EscortTraderQuestStage>(stage);
        quest->TraderAtDestination = arrived;
        memcpy(&quest->CurrentLoadedRegion, options+a, sizeof(Text*));
        Text* names[3] = { options[(b+1)%5], options[(b+2)%5], options[b] };
        Text** bounds[] = { names, names+3, names+3 };
        memcpy(&quest->RouteStatic[route], bounds, sizeof(bounds));
        bool same = (a == b) || (a <= 1 && b <= 1);
        unsigned char before[sizeof(image.bytes)];
        memcpy(before,image.bytes,sizeof(before));
        if (quest->GetTraderRandomSpeechEnabled() != (!same && stage >= 2 && !arrived)) return 1;
        if (memcmp(before,image.bytes,sizeof(before))) return 2;
    }
    puts("00e24260_TEST PASS");
    return 0;
}
