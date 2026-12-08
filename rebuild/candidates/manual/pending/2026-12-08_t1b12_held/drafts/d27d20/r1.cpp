#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_EndGameScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/fable_script_def_global.h"
#include "engine/TRetVoid.h"     // pGlobalScriptDef 0x0143E90C
inline CScriptThing::~CScriptThing() { }
#define TE_T if (IsActiveThreadTerminating()) return _Fail_Val.Return()
void NScript::CQ_EndGameScript::DoTheCoolEffects()
{
    TRetVoid _Fail_Val;
    while (!ShowUndeadBar) {
        Game->NewScriptFrame();
        TE_T;
    }
    TE_T;
    CScriptThing effect1;
    CScriptThing effect2;
    CScriptThing effect3;
    CScriptThing effect4;
    CScriptThing teleporter_effect;
    float last_bar = 0.0f;
    CScriptThing particle1 = Game->GetThingWithScriptName("Particle1");
    CScriptThing particle2 = Game->GetThingWithScriptName("Particle2");
    CScriptThing particle3 = Game->GetThingWithScriptName("Particle3");
    CScriptThing particle4 = Game->GetThingWithScriptName("Particle4");
    CScriptThing centre_particle = Game->GetThingWithScriptName("CentreParticle");
    for (;;) {
        do { if (IsActiveThreadTerminating()) return _Fail_Val.Return(); } while (0);
        if (UndeadBar != last_bar) {
            TE_T;
            last_bar = UndeadBar;
            if (last_bar >= pGlobalScriptDef->EndGame_UpperBarLimit) {
                TE_T;
                if (!reinterpret_cast<const CScriptThing&>(effect1).IsAlive()) {
                    TE_T;
                    effect1 = Game->CreateEffect("GATEWAY_ACTIVE_01", particle1.GetPos(), "", particle1.GetAngleXY(), false, false);
                }
                if (!reinterpret_cast<const CScriptThing&>(effect2).IsAlive()) {
                    TE_T;
                    effect2 = Game->CreateEffect("GATEWAY_ACTIVE_01", particle2.GetPos(), "", particle2.GetAngleXY(), false, false);
                }
                if (!reinterpret_cast<const CScriptThing&>(effect3).IsAlive()) {
                    TE_T;
                    effect3 = Game->CreateEffect("GATEWAY_ACTIVE_01", particle3.GetPos(), "", particle3.GetAngleXY(), false, false);
                }
                if (!reinterpret_cast<const CScriptThing&>(effect4).IsAlive()) {
                    TE_T;
                    effect4 = Game->CreateEffect("GATEWAY_ACTIVE_01", particle4.GetPos(), "", particle4.GetAngleXY(), false, false);
                }
                if (teleporter_effect.IsAlive()) {
                    TE_T;
                    Game->Pause(3.0f);
                    Game->RemoveThing(teleporter_effect, false, true);
                }
                teleporter_effect = Game->CreateEffect("TELEPORTER1", centre_particle.GetPos(), "", 0.0f, false, false);
                for (;;) {
                    TE_T;
                    Game->NewScriptFrame();
                }
            } else if (last_bar > pGlobalScriptDef->EndGame_Stage3FX) {
                TE_T;
                if (!reinterpret_cast<const CScriptThing&>(effect1).IsAlive()) {
                    TE_T;
                    effect1 = Game->CreateEffect("GATEWAY_ACTIVE_01", particle1.GetPos(), "", particle1.GetAngleXY(), false, false);
                }
                if (!reinterpret_cast<const CScriptThing&>(effect2).IsAlive()) {
                    TE_T;
                    effect2 = Game->CreateEffect("GATEWAY_ACTIVE_01", particle2.GetPos(), "", particle2.GetAngleXY(), false, false);
                }
                if (!reinterpret_cast<const CScriptThing&>(effect3).IsAlive()) {
                    TE_T;
                    effect3 = Game->CreateEffect("GATEWAY_ACTIVE_01", particle3.GetPos(), "", particle3.GetAngleXY(), false, false);
                }
                if (effect4.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(effect4, false, true);
                }
                if (teleporter_effect.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(teleporter_effect, false, true);
                }
                teleporter_effect = Game->CreateEffect("GATEWAY_ACTIVE_TELEPORTER_03", centre_particle.GetPos(), "", 0.0f, false, false);
            } else if (last_bar > pGlobalScriptDef->EndGame_Stage2FX) {
                TE_T;
                if (!reinterpret_cast<const CScriptThing&>(effect1).IsAlive()) {
                    TE_T;
                    effect1 = Game->CreateEffect("GATEWAY_ACTIVE_01", particle1.GetPos(), "", particle1.GetAngleXY(), false, false);
                }
                if (!reinterpret_cast<const CScriptThing&>(effect2).IsAlive()) {
                    TE_T;
                    effect2 = Game->CreateEffect("GATEWAY_ACTIVE_01", particle2.GetPos(), "", particle2.GetAngleXY(), false, false);
                }
                if (effect3.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(effect3, false, true);
                }
                if (effect4.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(effect4, false, true);
                }
                if (teleporter_effect.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(teleporter_effect, false, true);
                }
                teleporter_effect = Game->CreateEffect("GATEWAY_ACTIVE_TELEPORTER_02", centre_particle.GetPos(), "", 0.0f, false, false);
            } else if (last_bar > pGlobalScriptDef->EndGame_Stage1FX) {
                TE_T;
                if (!reinterpret_cast<const CScriptThing&>(effect1).IsAlive()) {
                    TE_T;
                    effect1 = Game->CreateEffect("GATEWAY_ACTIVE_01", particle1.GetPos(), "", particle1.GetAngleXY(), false, false);
                }
                if (effect2.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(effect2, false, true);
                }
                if (effect3.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(effect3, false, true);
                }
                if (effect4.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(effect4, false, true);
                }
                if (teleporter_effect.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(teleporter_effect, false, true);
                }
                teleporter_effect = Game->CreateEffect("GATEWAY_ACTIVE_TELEPORTER_01", centre_particle.GetPos(), "", 0.0f, false, false);
            } else {
                TE_T;
                if (effect1.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(effect1, false, true);
                }
                if (effect2.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(effect2, false, true);
                }
                if (effect3.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(effect3, false, true);
                }
                if (effect4.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(effect4, false, true);
                }
                if (teleporter_effect.IsAlive()) {
                    TE_T;
                    Game->RemoveThing(teleporter_effect, false, true);
                }
            }
        }
        Game->NewScriptFrame();
    }
}
