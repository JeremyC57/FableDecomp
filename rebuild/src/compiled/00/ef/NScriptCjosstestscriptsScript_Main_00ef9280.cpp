#define FABLE_RETAIL_JOSS_HERO_ENTITY_PASS33
// Flags: /O2 /Oy /W3
// Leaf: ?Main@Cjoss_test_scriptsScript@NScript@@UAEXXZ
// Inline-budget: the original assignment expands for fire_heart and jim. Five other
// assignments call 008AB980. Default stock flags and five depth-zero statement
// regions keep these calls and the independent temporary destructors in their retail form.
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#define FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#define FABLE_RETAIL_JOSS_HIT_MESSAGE_WRAPPERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/Cjoss_test_scriptsData.h"
#include "engine/Cjoss_test_scriptsScript.h"
#define FABLE_RETAIL_CENTITYSCRIPTBINDING_CTOR_DECL_PASS33
#include "engine/CEntityScriptBinding.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/EScriptAIPriority.h"
#include "engine/TRetVoid.h"
#include "stlport/fable_containers.h"

inline bool CScriptThing::IsDead() const { return !IsAlive(); }

void NScript::Cjoss_test_scriptsScript::Main()
{
    TRetVoid _Fail_Val;
    CScriptThing straw_bob;
    CScriptThing jim;
    CScriptThing generator;
    CScriptThing camera;
    CScriptThing pinky;
    CScriptThing perky;
    bool depleted = false;
    bool bandits_done = false;
    CScriptThing summoner;
    CScriptThing fire_heart;
    CScriptGameResourceObjectScriptedThingBase sum_stuff;
    Game.ActivateQuest("guy_script");
    Game.ActivateQuest("bandit_level_cutscene");
    if (false) {} else for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (!fire_heart.IsAlive()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            fire_heart = Game.GetThingWithScriptName("fireh");
        } else {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (!summoner.IsAlive()) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();

#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                summoner = Game.GetThingWithScriptName("summoner");
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            } else if (!sum_stuff.IsValid()) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.StartScriptingEntity(summoner, sum_stuff, SCRIPT_AI_PRIORITY_HIGHEST);
            } else {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (!sum_stuff.IsPerformingScriptTask()) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    sum_stuff.SummonerLightningOrbAttackTarget(fire_heart);
                }
            }
        }
        if (!jim.IsAlive()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            jim = Game.GetThingWithScriptName("jim");
        } else {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            bool flourish_hit = jim.MsgIsHitByWithFlourish("SCRIPT_NAME_HERO");
            float pwr = 0.0f;
            bool projectile_hit = jim.MsgIsHitByWithProjectileWeapon("SCRIPT_NAME_HERO", pwr);
        }
        bool performed_flourish = Game.GetHero().MsgPerformedFlourish();
        bool succ_flourish = Game.GetHero().MsgPerformedSuccessfulFlourish();
        if (!straw_bob.IsAlive()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();

#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            straw_bob = Game.GetThingWithScriptName("bob");
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        } else {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.EntitySetAsToAddToComboMultiplierWhenHit(straw_bob, true);
        }
        if (!generator.IsAlive()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();

#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            generator = Game.GetThingWithScriptName("my_generator");
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        } else {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            depleted = Game.CreatureGeneratorIsDepleted(generator);
        }
        bool cock_flap = false;
        if (cock_flap) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.CameraUseCameraPoint("test_roll_cam", 0, 0, -1.0f, 1, 2);
        }
        bool cock_flapd = false;
        if (cock_flapd) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.CameraUseCameraPoint("cock_camd", Game.GetHero(), -1.0f, 0, -1);
        }
        if (!pinky.IsAlive()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();

#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            pinky = Game.GetThingWithScriptName("pinky");
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
        if (!perky.IsAlive()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();

#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            perky = Game.GetThingWithScriptName("perky");
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
        bool attack_one_another = false;
        bool repel_one_another = false;
        if (pinky.IsAlive() && perky.IsAlive()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (attack_one_another) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.GiveThingBestEnemyTarget(pinky, perky);
                Game.GiveThingBestEnemyTarget(perky, pinky);
            }
            if (repel_one_another) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.CreatePhysicalBarrier(2.0f, pinky.GetPos(), &perky.GetPos(), "");
            }
        }
        if (!bandits_done) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            std::vector<CScriptThing> sthings;
            Game.GetAllThingsWithScriptName("dan_bandit", sthings);
            if (false) {} else for (long n = 0; n < sthings.size(); ++n) {
                bandits_done = true;
                Game.GiveThingBestEnemyTarget(sthings[n], Game.GetHero());
            }
        }
        bool cock_tastic = false;
        if (cock_tastic) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.CreateExplosion("THING_EXPLOSION_THROWING_ORB_BOMB", Game.GetHero().GetPos(), 0, "");
        }
        bool fuck_rat = false;
        if (fuck_rat) {
            AddEntityScriptBinding(new CEntityScriptBinding<Cjoss_test_scriptsScript>("SCRIPT_NAME_HERO", this, &CSCRIPT_NAME_HERO::Alloc, 0));
            PostAddScriptedEntities();
            Game.PostAddScriptedEntities();
            fuck_rat = false;
        }
        bool nonse_arse = false;
        if (nonse_arse) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            CScriptThing zerny_turny = Game.GetThingWithScriptName("cock");
            bool immediate = true;
            Game.EntitySetFacingAngle(zerny_turny, 0.0f, immediate);
        }
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}
