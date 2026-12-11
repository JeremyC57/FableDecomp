#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void require(bool ok) { if (!ok) { puts("fixture assertion failed"); exit(1); } }
struct Record {
    int frame,checks,stop,mode,registered,binds,starts,names,queries,shouts,returnLines,move,kill,follow,clears,acquired,released,handles;
};
static Record record;
struct CCharString {
    const char* s;
    bool operator!=(const char* rhs) const { return strcmp(s,rhs)!=0; }
};
struct C3DVector { int id; };
struct CScriptThing {
    int id;
    CScriptThing(int which=0):id(which) {}
    bool IsAlive() const { require(id==3); return record.mode!=1; }
    CCharString GetName() const { require(id==3); ++record.names; CCharString s={record.mode==2?"NoQuestRoute":"Route"}; return s; }
    C3DVector GetPos() const { require(id==3); C3DVector p={id}; return p; }
};
struct CIsThingAlive { CIsThingAlive(const CScriptThing& me) { require(me.id==1); } };
enum EScriptAIPriority { Priority4=4 };
enum EScriptEntityMoveType { Walk };
struct CScriptGameResourceObjectScriptedThingBase {
    bool valid;
    CScriptGameResourceObjectScriptedThingBase():valid(false) { ++record.handles; }
    ~CScriptGameResourceObjectScriptedThingBase() { if (valid) Release(); --record.handles; }
    bool IsValid() const { return valid; }
    void Release() { require(valid); ++record.released; valid=false; }
    void FollowThing(const CScriptThing& target,float distance,bool force) { require(valid && target.id==2 && distance==1 && force); ++record.follow; }
    void ClearCommands() { require(valid); ++record.clears; }
    bool IsPerformingScriptTask() const { return record.frame!=8; }
    void MoveToPosition(C3DVector pos,float range,EScriptEntityMoveType type,bool a,bool b) { require(valid && pos.id==3 && range==0 && type==Walk && !a && b); ++record.move; }
};
struct Parent {
    bool PartySuccessfullySetUp,BanditsFlee,PrisonerEscaping,MissionFailed;
    int HTG_State; CScriptThing Leader; const char* ReasonForFailing;
    Parent():PartySuccessfullySetUp(false),BanditsFlee(false),PrisonerEscaping(false),MissionFailed(false),HTG_State(0),Leader(2),ReasonForFailing("") {}
};
struct GameInterface {
    Parent& parent; explicit GameInterface(Parent& p):parent(p) {}
    void NewScriptFrame() { ++record.frame; require(record.frame<20); int f=record.frame; parent.HTG_State=f<3?0:f<5?2:f<12?5:7;parent.PartySuccessfullySetUp=f>=2; }
    bool StartScriptingEntity(const CScriptThing& me,CScriptGameResourceObjectScriptedThingBase& h,EScriptAIPriority p) { require(me.id==1 && p==Priority4 && !h.valid); ++record.starts; if (record.frame==0) return false; h.valid=true; ++record.acquired; return true; }
    void EntitySetAsHavingBoundHands(const CScriptThing& me,bool b) { require(me.id==1 && b);++record.binds; }
    void SetIsThingForcePushable(const CScriptThing& me,bool b) { require(me.id==1 && !b);++record.binds; }
    CScriptThing GetNearestWithDefName(const CScriptThing& me,const char* n) { require(me.id==1 && !strcmp(n,"REGION_EXIT_POINT")); ++record.queries; return CScriptThing(3); }
    CScriptThing GetHero() const { return CScriptThing(4); }
    long AddNewConversation(const CScriptThing& who,bool a,bool b) { require((who.id==1 || who.id==2) && !a && !b); return 50+who.id; }
    void AddPersonToConversation(long id,const CScriptThing& hero) { require(id==52 && hero.id==4); }
    void AddLineToConversation(long id,const char* text,bool b,const CScriptThing& a,const CScriptThing& hero) {
        require(!b && hero.id==4 && id==50+a.id);
        if (a.id==2) {require(!strcmp(text,"TEXT_QST_030_GUARD_PRISONER_ESCAPING"));++record.shouts;}
        else {require(!strcmp(text,"TEXT_QST_030_PRISONER_RETURNING"));++record.returnLines;}
    }
    void Pause(float f) { require(f==10); }
};
bool IsDistanceBetweenThingsOver(const CScriptThing& me,const CScriptThing& who,float distance) {
    require(me.id==1);
    if (who.id==2) {require(distance==12);return record.frame==7;}
    require(who.id==4 && distance==4);return record.frame>=11;
}
bool IsDistanceBetweenThingsUnder(const CScriptThing& me,const CScriptThing& who,float distance) {
    require(me.id==1);
    if (who.id==3) {require(distance==1.5f);return record.frame==9;}
    require(who.id==4 && distance==3);return record.frame==10;
}
void FadeOutAndKillEntity(const CScriptThing& me,float t,bool a,bool b) { require(me.id==1 && t==0.5f && a && b);++record.kill; }
namespace NScript {
struct CQ_HangingTreeGoodScript {
    struct CHTG_Prisoner {
        GameInterface& Game; CScriptThing Me; Parent& ParentClass; bool ReturningToParty,GuardsCalledAfterMe;
        CHTG_Prisoner(GameInterface& g,Parent& p):Game(g),Me(1),ParentClass(p),ReturningToParty(false),GuardsCalledAfterMe(false) {}
        void Main();
        void SetPredicate(const CIsThingAlive&) { ++record.registered; }
        bool IsActiveThreadTerminating() const { ++record.checks;return (record.stop && record.checks==record.stop) || record.frame==16; }
    };
};
}

void NScript::CQ_HangingTreeGoodScript::CHTG_Prisoner::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase prisoner;
    if (prisoner.IsValid())
        prisoner.Release();
    while (!Game.StartScriptingEntity(Me, prisoner, (EScriptAIPriority)4)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptThing exitPoint;
    Game.EntitySetAsHavingBoundHands(Me, true);
    Game.SetIsThingForcePushable(Me, false);
    while (!ParentClass.PartySuccessfullySetUp) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (ParentClass.HTG_State != 7) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (ParentClass.HTG_State == 2) {
            if (IsActiveThreadTerminating())
                return;
            prisoner.FollowThing(ParentClass.Leader, 1.0f, true);
            while (ParentClass.HTG_State == 2) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
        } else if (ParentClass.HTG_State == 5) {
            if (IsActiveThreadTerminating())
                return;
            exitPoint = Game.GetNearestWithDefName(Me, "REGION_EXIT_POINT");
            GuardsCalledAfterMe = false;
            prisoner.ClearCommands();
            if (exitPoint.IsAlive() && exitPoint.GetName() != "NoQuestRoute") {
                if (IsActiveThreadTerminating())
                    return;
                while (ParentClass.HTG_State == 5) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                    if (!GuardsCalledAfterMe && !ReturningToParty
                        && IsDistanceBetweenThingsOver(Me, ParentClass.Leader, 12.0f)) {
                        long conversation = Game.AddNewConversation(ParentClass.Leader, false, false);
                        Game.AddPersonToConversation(conversation, Game.GetHero());
                        Game.AddLineToConversation(conversation, "TEXT_QST_030_GUARD_PRISONER_ESCAPING", false, ParentClass.Leader, Game.GetHero());
                        GuardsCalledAfterMe = true;
                    } else if (!prisoner.IsPerformingScriptTask()) {
                        prisoner.MoveToPosition(exitPoint.GetPos(), 0.0f, (EScriptEntityMoveType)0, false, true);
                        ParentClass.PrisonerEscaping = true;
                        ReturningToParty = false;
                    } else if (IsDistanceBetweenThingsUnder(Me, exitPoint, 1.5f)) {
                        FadeOutAndKillEntity(Me, 0.5f, true, true);
                        ParentClass.BanditsFlee = true;
                        Game.Pause(10.0f);
                        ParentClass.ReasonForFailing = "TEXT_QST_030_FAILURE_PRISONER_ESCAPED";
                        ParentClass.MissionFailed = true;
                    } else {
                        bool closeToHero = IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 3.0f);
                        if (closeToHero && !ReturningToParty) {
                            prisoner.ClearCommands();
                            prisoner.FollowThing(ParentClass.Leader, 1.0f, true);
                            if (GuardsCalledAfterMe) {
                                long conversation = Game.AddNewConversation(Me, false, false);
                                Game.AddLineToConversation(conversation, "TEXT_QST_030_PRISONER_RETURNING", false, Me, Game.GetHero());
                                GuardsCalledAfterMe = false;
                            }
                            ReturningToParty = true;
                            ParentClass.PrisonerEscaping = false;
                        } else if (ReturningToParty && IsDistanceBetweenThingsOver(Me, Game.GetHero(), 4.0f)) {
                            prisoner.ClearCommands();
                            ReturningToParty = false;
                        }
                    }
                }
                if (IsActiveThreadTerminating())
                    return;
                prisoner.ClearCommands();
            }
        } else {
            if (IsActiveThreadTerminating())
                return;
            prisoner.ClearCommands();
            while (ParentClass.HTG_State != 2 && ParentClass.HTG_State != 7) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
        }
    }
    if (IsActiveThreadTerminating())
        return;
    prisoner.ClearCommands();
    if (prisoner.IsValid())
        prisoner.Release();
    for (;;) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
}
static int run(int mode,int stop) {
    memset(&record,0,sizeof record);record.frame=-1;record.mode=mode;record.stop=stop;
    Parent parent; GameInterface game(parent);NScript::CQ_HangingTreeGoodScript::CHTG_Prisoner prisoner(game,parent);
    prisoner.Main();
    require(record.registered==1 && record.handles==0 && record.acquired==record.released);
    if (stop) require(record.checks==stop);
    else {
        require(record.binds==2 && record.starts==2 && record.acquired==1 && record.follow>=1);
        require(record.queries>0 && record.names==(mode==1 ? 0:record.queries));
        if (!mode) {
            require(record.shouts==1 && record.returnLines==1 && record.kill==1 && record.move==1);
            require(parent.BanditsFlee && parent.MissionFailed && !strcmp(parent.ReasonForFailing,"TEXT_QST_030_FAILURE_PRISONER_ESCAPED"));
        } else require(!record.shouts && !record.returnLines && !record.kill && !record.move && !parent.MissionFailed);
    }
    return record.checks;
}
int main() {
    int count=0;
    for (int mode=0;mode<3;++mode) {
        int calls=run(mode,0); ++count;
        for (int stop=1;stop<=calls;++stop) { run(mode,stop); ++count; }
    }
    printf("00D71B30 PASS (%d scenarios, GetName and all encountered cancellation checkpoints)\n",count);return 0;
}
