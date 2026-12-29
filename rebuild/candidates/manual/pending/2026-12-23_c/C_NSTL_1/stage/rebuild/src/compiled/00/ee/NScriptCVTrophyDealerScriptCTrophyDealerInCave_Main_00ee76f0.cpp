// private: virtual void __thiscall NScript::CV_TrophyDealerScript::CTrophyDealerInCave::Main(void)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EE76F0.
// CTrophyDealerInCave::Main() -- entity script: holds an alive filter on the trophy dealer, makes it unkillable and undamageable, takes the hero and the dealer under scripted control and plays CS_TROPHY_DEALER in a paused movie sequence, then re-enables the Witchwood2 creature generators and completes and retires the active quest
// Leaf: ?Main@CTrophyDealerInCave@CV_TrophyDealerScript@NScript@@EAEXXZ
// Naming wave 27 (family main, DECISIONS_W26 D1): Ego_r.pdb / FableWin.pdb nest the entity in its script class and spell
//   Main a private virtual (?Main@CTrophyDealerInCave@CV_TrophyDealerScript@NScript@@EAEXXZ); CEntityScriptBase is the shared class of engine/CEntityScriptBase.h. Was: ?Main@CTrophyDealerInCave@NScript@@QAEXXZ (not nested, public non-virtual).
// Naming wave 26 (family pred): CEntityScriptBase is the global PDB class (Ego_r.pdb / FableWin.pdb) with
//   ?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z 0x00F35B10 and the const
//   ?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ 0x00F35B30; the predicate parameter is an NScript::CPredicateBase.
//   Was: NScript::CEntityScriptBase with SetPredicate on the local CIsThingAlive and a non-const
//   IsActiveThreadTerminating.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31   // ~CCountedPointer<MovieBase> declared only: 0x006E7AB0, called out of line
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_PHASE1_GUARD_PASS29                       // EScriptAIPriority.h: the five enumerators
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/fable_script_cutscene.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) {}

namespace NScript {

class CV_TrophyDealerScript { public:
    struct CTrophyDealerInCave;                         // Ego_r.pdb / FableWin.pdb: nested entity script
};
class CQ_SunnyvaleMasterData;
struct CV_TrophyDealerScript::CTrophyDealerInCave : CEntityScriptBase {
    CV_TrophyDealerScript*  ParentClass;                // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    virtual void Main();                                // private virtual (Ego_r / FableWin EAEXXZ)
};

}
void NScript::CV_TrophyDealerScript::CTrophyDealerInCave::Main()
{
    CScriptGameResourceObjectScriptedThingBase trophy;
    SetPredicate(NScript::CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->EntitySetAsKillable(Me, false, true);
    Game->EntitySetAsDamageable(Me, false);
    {
        CScriptGameResourceObjectScriptedThingBase hero;
        Game->StartScriptingEntity(Game->GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
        if (trophy.IsValid())
            trophy.Release();
        while (!Game->StartScriptingEntity(Me, trophy, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
        cast["Hero"] = hero;
        cast["Trophy"] = trophy;
        {
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CGameScriptInterfaceBase* game = Game;
            game->PauseAllNonScriptedEntities(true);
            RunCutsceneMacro("CS_TROPHY_DEALER", cast, 0, 0, false, true);
            game->PauseAllNonScriptedEntities(false);
        }
    }
    Game->SetCreatureGeneratorsEnabled("Witchwood2", true);
    Game->SetQuestAsCompleted(Game->GetActiveQuestName(), true, false, false);
    Game->FadeScreenIn();
    Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
}
