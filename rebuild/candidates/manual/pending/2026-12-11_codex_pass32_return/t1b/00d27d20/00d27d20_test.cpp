#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "engine/TRetVoid.h"
static void check(bool v) { if (!v) std::exit(1); }
static bool alive[6];
struct CScriptThing {
    int id;
    CScriptThing(int value=0):id(value){}
    bool IsAlive() const {return id>=1 && id<=5 && alive[id];}
    bool IsDead() const {return !IsAlive();}
    int GetPos() const {check(id>=11 && id<=15);return id-10;}
    float GetAngleXY() const {return (float)(GetPos()*5);}
};
struct ScriptDef {float EndGame_Stage1FX,EndGame_Stage2FX,EndGame_Stage3FX,EndGame_UpperBarLimit;};
static ScriptDef values={10,20,30,40};static ScriptDef* pGlobalScriptDef=&values;
struct GameInterface {
    int reads,created,removed,pauses,frame,checks,stop;
    int effects[32],masks[32];const float* levels;int count;
    CScriptThing GetThingWithScriptName(const char* name) {
        const char* names[]={"Particle1","Particle2","Particle3","Particle4","CentreParticle"};
        check(reads>=0 && reads<5 && !std::strcmp(name,names[reads]));return CScriptThing(11+reads++);
    }
    CScriptThing CreateEffect(const char* name,int pos,const char* unused,float angle,bool a,bool b) {
        check(!*unused && !a && !b && pos>=1 && pos<=5);
        if(pos<5){check(!std::strcmp(name,"GATEWAY_ACTIVE_01") && angle==pos*5 && !alive[pos]);}
        else {
            const char* names[]={"GATEWAY_ACTIVE_TELEPORTER_01","GATEWAY_ACTIVE_TELEPORTER_02","GATEWAY_ACTIVE_TELEPORTER_03","TELEPORTER1"};
            int k;for(k=0;k<4 && std::strcmp(name,names[k]);++k) {}
            check(k<4 && angle==0 && !alive[pos]);effects[frame]=k+1;
        }
        ++created;alive[pos]=true;return CScriptThing(pos);
    }
    void RemoveThing(CScriptThing thing,bool a,bool b){check(thing.IsAlive() && !a && b);++removed;alive[thing.id]=false;}
    void Pause(float seconds){check(seconds==3 && alive[5]);++pauses;}
    void NewScriptFrame();
};
namespace NScript { struct CQ_EndGameScript {
    bool ShowUndeadBar;float UndeadBar;GameInterface* Game;
    bool IsActiveThreadTerminating(){return ++Game->checks==Game->stop || Game->frame>=Game->count;}
    void DoTheCoolEffects();
}; }
static NScript::CQ_EndGameScript* script;
void GameInterface::NewScriptFrame(){
    int mask=0;for(int i=1;i<=5;++i)if(alive[i])mask|=1<<(i-1);masks[frame]=mask;
    check(frame<count+1);++frame;script->ShowUndeadBar=true;if(frame<count)script->UndeadBar=levels[frame];
}
#define TE_T if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
void NScript::CQ_EndGameScript::DoTheCoolEffects()
{
    TRetVoid _Fail_Val;
    while (!ShowUndeadBar) {
        Game->NewScriptFrame();
        TE_T;
    }
    TE_T;
    CScriptThing ParticleStage1;
    CScriptThing ParticleStage2;
    CScriptThing ParticleStage3;
    CScriptThing ParticleStage4;
    CScriptThing CentreParticle;
    float LastUsedValue = 0.0f;
    CScriptThing Particle1Here = Game->GetThingWithScriptName("Particle1");
    CScriptThing Particle2Here = Game->GetThingWithScriptName("Particle2");
    CScriptThing Particle3Here = Game->GetThingWithScriptName("Particle3");
    CScriptThing Particle4Here = Game->GetThingWithScriptName("Particle4");
    CScriptThing ParticleCentreHere = Game->GetThingWithScriptName("CentreParticle");
    if (false) {} else for (;; Game->NewScriptFrame()) {
        TE_T;
        if (UndeadBar != LastUsedValue) {
            TE_T;
            LastUsedValue = UndeadBar;
            if (LastUsedValue >= pGlobalScriptDef->EndGame_UpperBarLimit) {
                TE_T;
                if (ParticleStage1.IsDead()) {
                    TE_T;
                    ParticleStage1 = Game->CreateEffect("GATEWAY_ACTIVE_01", Particle1Here.GetPos(), "", Particle1Here.GetAngleXY(), false, false);
                }
                if (ParticleStage2.IsDead()) {
                    TE_T;
                    ParticleStage2 = Game->CreateEffect("GATEWAY_ACTIVE_01", Particle2Here.GetPos(), "", Particle2Here.GetAngleXY(), false, false);
                }
                if (ParticleStage3.IsDead()) {
                    TE_T;
                    ParticleStage3 = Game->CreateEffect("GATEWAY_ACTIVE_01", Particle3Here.GetPos(), "", Particle3Here.GetAngleXY(), false, false);
                }
                if (ParticleStage4.IsDead()) {
                    TE_T;
                    ParticleStage4 = Game->CreateEffect("GATEWAY_ACTIVE_01", Particle4Here.GetPos(), "", Particle4Here.GetAngleXY(), false, false);
                }
                if (CentreParticle.IsAlive()) {
                    TE_T;
                    Game->Pause(3.0f);
                    Game->RemoveThing(CentreParticle, false, true);
                }
                CentreParticle = Game->CreateEffect("TELEPORTER1", ParticleCentreHere.GetPos(), "", 0.0f, false, false);
                break;
            } else if (LastUsedValue > pGlobalScriptDef->EndGame_Stage3FX) {
                TE_T;
                if (ParticleStage1.IsDead()) {
                    TE_T;
                    ParticleStage1 = Game->CreateEffect("GATEWAY_ACTIVE_01", Particle1Here.GetPos(), "", Particle1Here.GetAngleXY(), false, false);
                }
                if (ParticleStage2.IsDead()) {
                    TE_T;
                    ParticleStage2 = Game->CreateEffect("GATEWAY_ACTIVE_01", Particle2Here.GetPos(), "", Particle2Here.GetAngleXY(), false, false);
                }
                if (ParticleStage3.IsDead()) {
                    TE_T;
                    ParticleStage3 = Game->CreateEffect("GATEWAY_ACTIVE_01", Particle3Here.GetPos(), "", Particle3Here.GetAngleXY(), false, false);
                }
                if (ParticleStage4.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(ParticleStage4, false, true);
                }
                if (CentreParticle.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(CentreParticle, false, true);
                }
                CentreParticle = Game->CreateEffect("GATEWAY_ACTIVE_TELEPORTER_03", ParticleCentreHere.GetPos(), "", 0.0f, false, false);
            } else if (LastUsedValue > pGlobalScriptDef->EndGame_Stage2FX) {
                TE_T;
                if (ParticleStage1.IsDead()) {
                    TE_T;
                    ParticleStage1 = Game->CreateEffect("GATEWAY_ACTIVE_01", Particle1Here.GetPos(), "", Particle1Here.GetAngleXY(), false, false);
                }
                if (ParticleStage2.IsDead()) {
                    TE_T;
                    ParticleStage2 = Game->CreateEffect("GATEWAY_ACTIVE_01", Particle2Here.GetPos(), "", Particle2Here.GetAngleXY(), false, false);
                }
                if (ParticleStage3.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(ParticleStage3, false, true);
                }
                if (ParticleStage4.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(ParticleStage4, false, true);
                }
                if (CentreParticle.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(CentreParticle, false, true);
                }
                CentreParticle = Game->CreateEffect("GATEWAY_ACTIVE_TELEPORTER_02", ParticleCentreHere.GetPos(), "", 0.0f, false, false);
            } else if (LastUsedValue > pGlobalScriptDef->EndGame_Stage1FX) {
                TE_T;
                if (ParticleStage1.IsDead()) {
                    TE_T;
                    ParticleStage1 = Game->CreateEffect("GATEWAY_ACTIVE_01", Particle1Here.GetPos(), "", Particle1Here.GetAngleXY(), false, false);
                }
                if (ParticleStage2.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(ParticleStage2, false, true);
                }
                if (ParticleStage3.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(ParticleStage3, false, true);
                }
                if (ParticleStage4.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(ParticleStage4, false, true);
                }
                if (CentreParticle.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(CentreParticle, false, true);
                }
                CentreParticle = Game->CreateEffect("GATEWAY_ACTIVE_TELEPORTER_01", ParticleCentreHere.GetPos(), "", 0.0f, false, false);
            } else {
                TE_T;
                if (ParticleStage1.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(ParticleStage1, false, true);
                }
                if (ParticleStage2.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(ParticleStage2, false, true);
                }
                if (ParticleStage3.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(ParticleStage3, false, true);
                }
                if (ParticleStage4.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(ParticleStage4, false, true);
                }
                if (CentreParticle.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(CentreParticle, false, true);
                }
            }
        }
    }
    TE_T;
    while (true) {
        Game->NewScriptFrame();
        TE_T;
    }
    TE_T;
}

static int run(const float* values,int count,int stop,bool visible,bool terminal){
    GameInterface g={0};g.levels=values;g.count=count;g.stop=stop;
    NScript::CQ_EndGameScript s={visible,values[0],&g};script=&s;
    for(int i=0;i<6;++i)alive[i]=false;
    s.DoTheCoolEffects();
    if(stop){check(g.checks==stop);return stop;}
    check(g.reads==5 && g.frame==count);bool finished=false;int mask=0,effect=0;
    for(int i=0;i<count;++i){
        if(i<1 && !visible){check(g.masks[i]==0);continue;}
        if(!finished && (i==0?values[i]!=0:values[i]!=values[i-1])){
            int n=values[i]>=40?4:values[i]>30?3:values[i]>20?2:values[i]>10?1:0;
            effect=n;mask=n?((1<<n)-1)|16:0;if(n==4)finished=true;
            check(g.effects[i]==effect);
        }
        check(g.masks[i]==mask);
    }
    check(finished==terminal);return g.checks;
}
int main(){
    const float first[]={0,0,10,11,12,20,21,22,30,31,32,30,20,10,0,11,40,0};
    const float second[]={0,12,25,30,39,40,39};
    const float third[]={40,0};
    const float fourth[]={0,0,0};
    const float* paths[]={first,second,third,fourth};const int counts[]={18,7,2,3};
    for(int i=0;i<4;++i){int calls=run(paths[i],counts[i],0,i!=1,i!=3);for(int j=1;j<=calls;++j)run(paths[i],counts[i],j,i!=1,i!=3);}
    std::puts("00d27d20_TEST PASS");return 0;
}
