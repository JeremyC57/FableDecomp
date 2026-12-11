#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_GUILD_WOODS_WILL_MAIN_PASS32
// Leaf: ?Main@CQ_GuildTrainingWoodsWillScript@NScript@@UAEXXZ
// Original register_scripts.obj member, FableWin 03772EA0. Retail 00D67890, 3426 bytes.
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY

#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_GuildTrainingWoodsWillScript.h"
#include "engine/CEntityScriptBinding.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/fable_script_def_global.h"
#include "engine/EScriptAIPriority.h"
#include "engine/TRetVoid.h"

#pragma optimize("s",on)
typedef std::pair<const CCharString, CScriptGameResourceObjectScriptedThingBase> ScriptedHandleEntry;
typedef std::_Rb_tree<CCharString,ScriptedHandleEntry,std::_Select1st<ScriptedHandleEntry>,std::less<CCharString>,std::allocator<ScriptedHandleEntry> > ScriptedHandleTree;
template<> inline void ScriptedHandleTree::clear()
{
    if (_M_node_count != 0) {
        _M_erase(static_cast<std::_Rb_tree_node<ScriptedHandleEntry>*>(_M_header._M_data->_M_parent));
        _M_header._M_data->_M_left = _M_header._M_data;
        _M_header._M_data->_M_parent = 0;
        _M_header._M_data->_M_right = _M_header._M_data;
        _M_node_count = 0;
    }
}
#pragma optimize("",on)
template<> std::vector<CScriptGameResourceObjectScriptedThingBase>::~vector();
#ifdef _MSC_VER
#pragma optimize("s",on)
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE void std::vector<CScriptGameResourceObjectScriptedThingBase>::resize(size_type n) { resize(n, CScriptGameResourceObjectScriptedThingBase()); }
#ifdef _MSC_VER
#pragma inline_depth()
#pragma optimize("",on)
#endif
void NScript::CQ_GuildTrainingWoodsWillScript::Main()
{
    TRetVoid _Fail_Val;
    InitialiseVariables();
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_GuildTrainingWoodsWillScript>("WillWhisper", this, &CWillWhisper::Alloc, 1));
    PostAddScriptedEntities();
    Game.PostAddScriptedEntities();
    while (!Game.IsLevelLoaded("GuildWoods")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    Game.SetQuestCardObjective("Q_GuildTrainingWoodsWill", "TEXT_QUEST_GUILD_TRAINING_OBJECTIVE_06_OPTION_02", "", "");
    AddSpawnedFunction(new CSpawnedFunc<CQ_GuildTrainingWoodsWillScript>("WatchForTermination", 0, this, &CQ_GuildTrainingWoodsWillScript::WatchForTermination), CCharString(""));
    AddSpawnedFunction(new CSpawnedFunc<CQ_GuildTrainingWoodsWillScript>("DoMission", 0, this, &CQ_GuildTrainingWoodsWillScript::DoMission), CCharString(""));
    Game.GiveHeroQuestCardDirectly("OBJECT_QUEST_CARD_TRAINING_KILL_BANDITS", "Q_GuildTrainingWoodsWill", false);
    CScriptThing Whisper = Game.GetThingWithScriptName("WillWhisper");
    CScriptGameResourceObjectScriptedThingBase seh_Whisper;
    if (seh_Whisper.IsValid())
        seh_Whisper.Release();
    while (!Game.StartScriptingEntity(Whisper, seh_Whisper, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    std::vector<CScriptThing> AllBandits;
    Game.GetAllThingsWithScriptName("WillBandit", AllBandits);
    {
        std::vector<CScriptGameResourceObjectScriptedThingBase> BanditHandles;
        BanditHandles.resize(AllBandits.size());
        if (false) {} else for (long i = 0; i < AllBandits.size(); i++)
            Game.StartScriptingEntity(AllBandits[i], BanditHandles[i], SCRIPT_AI_PRIORITY_HIGHEST);
        CScriptGameResourceObjectScriptedThingBase seh_Hero;
        if (seh_Hero.IsValid())
            seh_Hero.Release();
        while (!Game.StartScriptingEntity(Game.GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_Hero;
        mymap["BAN1"] = BanditHandles[0];
        mymap["BAN2"] = BanditHandles[1];
        mymap["BAN3"] = BanditHandles[2];
        mymap["WHISPER"] = seh_Whisper;
        CScriptGameResourceObjectMovieBase speech_movie;
        Game.StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        Game.FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_GUILD_WILL_WOODS_INTRO", mymap, 0, 0, false, true);
        Game.FixMovieSequenceCamera(false);
    }
    if (false) {} else for (long i = 0; i < AllBandits.size(); i++) {
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        Game.GiveThingBestEnemyTarget(AllBandits[i], Game.GetHero());
        Game.ModifyThingHealth(AllBandits[i], 15.0f - Game.GetHealth(AllBandits[i]), false);
        AllBandits[i].SetToKillOnLevelUnload(false);
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    if (seh_Whisper.IsValid())
        seh_Whisper.Release();
    while (BanditsAlive) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        if (!Game.IsLevelLoaded("GuildWoods")) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            while (!Game.IsLevelLoaded("GuildWoods")) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
        }
        while (!AllBandits.empty())
            AllBandits.pop_back();
        Game.GetAllThingsWithScriptName("WillBandit", AllBandits);
        if (AllBandits.size() == 0) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            BanditsAlive = false;
        }
        if (Game.GetHealth(Game.GetHero()) < pGlobalScriptDef->GUI_MinHealth) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            long HLStyleConversationIndex = Game.AddNewConversation(Whisper, false, false);
            Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
            Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_028_TEEN_WHISPER_SKILL_WOODS_HEALTH", false, Whisper, Game.GetHero());
            if (Game.IsXbox()) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.DisplayGameInfo("TEXT_QST_028_ONSCREENHELP_STRAFE_HELP");
                while (!Game.MsgIsGameInfoClickedPast()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
            } else {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.DisplayGameInfo("TEXT_QST_028_ONSCREENHELP_STRAFE_HELP_PC");
                while (!Game.MsgIsGameInfoClickedPast()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            WhisperAnimate = true;
            Game.ChangeHeroHealthBy(1000.0f, true, false);
        }
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    if (seh_Whisper.IsValid())
        seh_Whisper.Release();
    while (!Game.StartScriptingEntity(Whisper, seh_Whisper, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    {
        CScriptGameResourceObjectScriptedThingBase seh_Hero;
        if (seh_Hero.IsValid())
            seh_Hero.Release();
        while (!Game.StartScriptingEntity(Game.GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_Hero;
        mymap["WHISPER"] = seh_Whisper;
        CScriptGameResourceObjectMovieBase speech_movie;
        Game.StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        Game.FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_GUILD_WILL_WOODS_OUTRO", mymap, 0, 0, false, true);
        Game.FixMovieSequenceCamera(false);
    }
    MissionSucceeded = true;
}
