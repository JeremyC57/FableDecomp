// Leaf: ?PostAttackStuff@CQ_NewOakValeIntroScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#include "engine/EMusicSetType.h"
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_NewOakValeIntroScript.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_distance.h"
#include "engine/CWideScreenMagicPauseEntities.h"
void FABLE_FASTCALL AddLogbookStoryEntry(long entry);
template<> std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::map();
inline CScriptThing::~CScriptThing() {}

void NScript::CQ_NewOakValeIntroScript::PostAttackStuff()
{
    while (!Game.GetThingWithScriptName("M_PostAttackStart").IsAlive()) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game.CacheMusicSet(MUSIC_SET_CUTSCENE_DEAD_DAD);
    Game.EntityTeleportToThing(Game.GetHero(), Game.GetThingWithScriptName("M_PostAttackStart"), false);
    Game.SetVillageLimbo(Game.GetThingWithScriptName("V_OakVale"), true);
    Game.DisplayMoneyBag(false);
    Game.TakeObjectFromHero("OBJECT_TEDDY_BEAR_UNGIVEABLE");
    AddLogbookStoryEntry(20);
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game.CameraResetToViewBehindHero(0.0f);
    Game.CameraDefault();
    Game.CacheMusicSet(MUSIC_SET_CUTSCENE_GUILD_ARRIVAL);
    Game.FadeScreenIn();
    CScriptThing dadTrigger = Game.GetThingWithScriptName("MK_OVI_DADTRIGGER");
    while (!IsDistanceBetweenThingsUnder(Game.GetHero(), dadTrigger, 5.0f)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    DadFound = true;
    {
        CScriptGameResourceObjectScriptedThingBase hero;
        Game.StartScriptingEntity(Game.GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
        cast["HERO"] = hero;
        CScriptGameResourceObjectMovieBase movie;
        Game.StartMovieSequence("", movie);
        CWideScreenMagicPauseEntities pause(Game);
        Game.FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_OAKVALEINTRO_HESDEADJIM", cast, 0, 0, false, true);
        Game.FixMovieSequenceCamera(false);
    }
    Game.SetVillageLimbo(Game.GetThingWithScriptName("V_OakVale"), false);
    Game.SetTimeAsStopped(false, StopTimeIndex);
    Game.DeactivateQuest("Q__OakValeIntro_PostAttack", 0);
    Game.ResetToDefaultTheme(0.0f);
    Game.StopOverrideMusic(false);
}
