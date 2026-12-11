#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "engine/TRetVoid.h"
static void check(bool value) { if (!value) std::exit(1); }
struct CScriptThing {
    int id;bool alive;int code;
    CScriptThing(int i=0,bool a=false,int c=0):id(i),alive(a),code(c) {}
    bool IsAlive() const { return alive; }
    int GetDataString() const { return code; }
};
struct Line { const char* key; int from,to; };
struct Scenario {
    int guards,code,stop,checks,frames,queries,nearest,distanceChecks,removed,created,people,lineCount;
    bool setup,pointAlive,allDead,allAlive,delay;
    Line lines[4];
};
static Scenario* run;
static bool AreAllThingsInVectorDead(const std::vector<CScriptThing>&) { return run->allDead || run->removed; }
static bool AreAllThingsInVectorAlive(const std::vector<CScriptThing>&) { return run->allAlive; }
static bool IsDistanceBetweenThingsUnder(const CScriptThing& prisoner,const CScriptThing& point,float range) {
    check(prisoner.id==3 && point.id==5 && range==7);++run->distanceChecks;return !run->delay || run->distanceChecks>1;
}
static long GFCharStringToInt(int code) { return code; }
struct GameInterface {
    void NewScriptFrame() { check(++run->frames<10);run->setup=true; }
    void GetAllThingsWithScriptName(const char* name,std::vector<CScriptThing>& v) {
        check(!std::strcmp(name,"HTG_Guard") && v.empty());
        int n=(++run->queries==1 && !run->allAlive)?2:run->guards;
        for(int i=0;i<n;++i)v.push_back(CScriptThing(i+1,true));
    }
    CScriptThing GetThingWithScriptName(const char* n) {check(!std::strcmp(n,"HTG_Prisoner"));return CScriptThing(3,true);}
    CScriptThing GetNearestWithScriptName(const CScriptThing& g,const char* n) {
        check(!std::strcmp(n,"HTG_TalkingPoint") && g.id==1);++run->nearest;return CScriptThing(5,run->pointAlive,run->code);
    }
    CScriptThing GetHero() {return CScriptThing(4,true);}
    long AddNewConversation(const CScriptThing& g,bool a,bool b) {
        check(g.id==1 && !a && !b);++run->created;return 19;
    }
    void AddPersonToConversation(long c,const CScriptThing& p) {
        check(c==19 && (p.id==3 || p.id==2));++run->people;
    }
    void AddLineToConversation(long c,const char* key,bool f,const CScriptThing& from,const CScriptThing& to) {
        check(c==19 && !f && run->lineCount<4);Line l={key,from.id,to.id};run->lines[run->lineCount++]=l;
    }
    void RemoveThing(const CScriptThing& p,bool a,bool b) {check(p.id==5 && !a && b);++run->removed;}
};
namespace NScript {
struct CQ_HangingTreeGoodScript {
    GameInterface* Game; bool& PartySuccessfullySetUp; long HTG_State;
    CQ_HangingTreeGoodScript(GameInterface& g,bool& setup,long state):Game(&g),PartySuccessfullySetUp(setup),HTG_State(state){}
    bool IsActiveThreadTerminating() { return ++run->checks==run->stop; }
    void DoConversations();
};
}
void NScript::CQ_HangingTreeGoodScript::DoConversations()
{
    TRetVoid _Fail_Val;
    while (!PartySuccessfullySetUp) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    }
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    std::vector<CScriptThing> TalkingGuardVec;
    Game->GetAllThingsWithScriptName("HTG_Guard", TalkingGuardVec);
    CScriptThing Prisoner = Game->GetThingWithScriptName("HTG_Prisoner");
    CScriptThing NearestTalkingPoint;
    NearestTalkingPoint = Game->GetNearestWithScriptName(TalkingGuardVec[0], "HTG_TalkingPoint");
    while (!AreAllThingsInVectorDead(TalkingGuardVec)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        if (NearestTalkingPoint.IsAlive()) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            while (!IsDistanceBetweenThingsUnder(Prisoner, NearestTalkingPoint, 7.0f)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            }
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        } else {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            return;
        }
        if (!AreAllThingsInVectorAlive(TalkingGuardVec)) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            TalkingGuardVec.clear();
            Game->GetAllThingsWithScriptName("HTG_Guard", TalkingGuardVec);
        }
        if (TalkingGuardVec.size() >= 2) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            switch (GFCharStringToInt(NearestTalkingPoint.GetDataString())) {
            case 1: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, TalkingGuardVec[1]);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_BSJ_CONVERSATION_GUARD1_1", false, TalkingGuardVec[0], TalkingGuardVec[1]);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_BSJ_CONVERSATION_GUARD2_1", false, TalkingGuardVec[1], TalkingGuardVec[0]);
                if (HTG_State == 4) return;
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_BSJ_CONVERSATION_GUARD1_2", false, TalkingGuardVec[0], TalkingGuardVec[1]);
                break;
            }
            case 2: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, TalkingGuardVec[1]);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFO_CONVERSATION_GUARD1_1", false, TalkingGuardVec[0], Game->GetHero());
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFO_CONVERSATION_PRISONER_1", false, Prisoner, TalkingGuardVec[0]);
                if (HTG_State == 4) return;
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFO_CONVERSATION_GUARD1_2", false, TalkingGuardVec[0], TalkingGuardVec[1]);
                break;
            }
            case 3: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, TalkingGuardVec[1]);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFT_CONVERSATION_GUARD1_1", false, TalkingGuardVec[0], TalkingGuardVec[1]);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFT_CONVERSATION_GUARD2_1", false, TalkingGuardVec[1], TalkingGuardVec[0]);
                if (HTG_State == 4) return;
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFT_CONVERSATION_GUARD1_2", false, TalkingGuardVec[0], TalkingGuardVec[1]);
                break;
            }
            case 4: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, TalkingGuardVec[1]);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_GW_CONVERSATION_GUARD2_1", false, TalkingGuardVec[1], TalkingGuardVec[0]);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_GW_CONVERSATION_GUARD1_1", false, TalkingGuardVec[0], TalkingGuardVec[1]);
                if (HTG_State == 4) return;
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_GW_CONVERSATION_GUARD2_2", false, TalkingGuardVec[1], TalkingGuardVec[0]);
                break;
            }
            }
        } else if (TalkingGuardVec.size() >= 1) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            switch (GFCharStringToInt(NearestTalkingPoint.GetDataString())) {
            case 1: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_BSJ_CONVERSATION_GUARDSOLO_1", false, TalkingGuardVec[0], Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_BSJ_CONVERSATION_PRISONERSOLO_1", false, Prisoner, TalkingGuardVec[0]);
                break;
            }
            case 2: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFO_CONVERSATION_GUARDSOLO_1", false, TalkingGuardVec[0], Game->GetHero());
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFO_CONVERSATION_PRISONERSOLO_1", false, Prisoner, TalkingGuardVec[0]);
                break;
            }
            case 3: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFT_CONVERSATION_GUARDSOLO_1", false, TalkingGuardVec[0], Game->GetHero());
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFT_CONVERSATION_PRISONERSOLO_1", false, Prisoner, TalkingGuardVec[0]);
                break;
            }
            case 4: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_GW_CONVERSATION_GUARDSOLO_1", false, TalkingGuardVec[0], Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_GW_CONVERSATION_PRISONER_1", false, Prisoner, TalkingGuardVec[0]);
                break;
            }
            }
        }
        Game->RemoveThing(NearestTalkingPoint, false, true);
        NearestTalkingPoint = Game->GetNearestWithScriptName(TalkingGuardVec[0], "HTG_TalkingPoint");
    }
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
}
static const char* prefix[]={"","BSJ","DFO","DFT","GW"};
static const char* pairLines[][3]={{"","",""},{"GUARD1_1","GUARD2_1","GUARD1_2"},{"GUARD1_1","PRISONER_1","GUARD1_2"},{"GUARD1_1","GUARD2_1","GUARD1_2"},{"GUARD2_1","GUARD1_1","GUARD2_2"}};
static int pairActors[][6]={{0,0,0,0,0,0},{1,2,2,1,1,2},{1,4,3,1,1,2},{1,2,2,1,1,2},{2,1,1,2,2,1}};
static int exercise(int guards,int code,int state,int stop,bool alive,bool allDead,bool refresh) {
    Scenario s={}; s.guards=guards;s.code=code;s.stop=stop;s.pointAlive=alive;s.allDead=allDead;s.allAlive=!refresh;s.delay=true;run=&s;
    GameInterface game;NScript::CQ_HangingTreeGoodScript script(game,s.setup,state);script.DoConversations();
    if(stop) {check(s.checks==stop);return s.checks;}
    if(allDead || !alive) {check(!s.created && !s.removed);return s.checks;}
    bool pair=guards>=2, valid=code>=1&&code<=4;
    int expected=valid?(pair?(state==4?2:3):2):0;
    check(s.created==(valid?1:0) && s.lineCount==expected && s.people==(valid?(pair?2:1):0));
    check(s.removed==((valid && pair && state==4)?0:1));
    check(s.nearest==1+s.removed && s.distanceChecks==2 && s.queries==(refresh?2:1));
    for(int i=0;i<expected;++i) {
        char key[100];const char* suffix=pair?pairLines[code][i]:(i==0?"GUARDSOLO_1":code==4?"PRISONER_1":"PRISONERSOLO_1");
        std::sprintf(key,"TEXT_QST_030_%s_CONVERSATION_%s",prefix[code],suffix);check(!std::strcmp(key,s.lines[i].key));
        int from=pair?pairActors[code][2*i]:(i==0?1:3);
        int to=pair?pairActors[code][2*i+1]:(i==1?1:(code==2 || code==3?4:3));
        check(from==s.lines[i].from && to==s.lines[i].to);
    }
    return s.checks;
}
int main() {
    for(int guards=1;guards<=2;++guards) for(int code=0;code<=5;++code) for(int state=3;state<=4;++state)
        for(int refresh=0;refresh<=1;++refresh) {
            int n=exercise(guards,code,state,0,true,false,refresh!=0);
            for(int stop=1;stop<=n;++stop)exercise(guards,code,state,stop,true,false,refresh!=0);
        }
    for(int x=0;x<2;++x) {
        int n=exercise(1,1,0,0,x!=0,x!=0,false);
        for(int stop=1;stop<=n;++stop)exercise(1,1,0,stop,x!=0,x!=0,false);
    }
    std::puts("00d767f0_TEST PASS");
    return 0;
}
