// Leaf: ?DoTheCoolEffects@CQ_EndGameScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#define FABLE_RETAIL_ENDGAME_HANDLE_ASSIGN_PASS32
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_EndGameScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/fable_script_def_global.h"     // pGlobalScriptDef 0x0143E90C
inline bool CScriptThing::IsDead() const { return !IsAlive(); }
#include "engine/TRetVoid.h"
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
