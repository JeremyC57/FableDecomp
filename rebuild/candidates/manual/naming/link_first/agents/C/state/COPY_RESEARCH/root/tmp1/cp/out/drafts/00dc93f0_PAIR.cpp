// NScript::CQ_OpeningGraveyardSecretPassageScript::CSecretPassageSkeleton::Main() -- handle artifact collection and skeleton reminders
// Leaf: ?Main@CSecretPassageSkeleton@CQ_OpeningGraveyardSecretPassageScript@NScript@@EAEXXZ
// Flags: /d2inlT75
// Inline-budget: /d2inlT75 (per-row flag, smallest N: stock T74 = DIFFER(4269v4507)) -- the three implicit CScriptGameResourceObjectScriptedThingBase::operator= sites (collected_all block x2, else block x1) score exactly the default threshold (c1 72, f .7910, sc 74; expand iff sc < T) and stay called; retail expands them (c2 inline trace + 3-site override proof, b24b/b9). Second device: row-local inline_depth(0) FABLE_FORCEINLINE CSpawnedFunc1 ctor (nested Par1 copy called, outgoing argument copy expanded; dropping it under T75 = DIFFER(4590v4507)).
// Retail: 0x00DC93F0, 4507 bytes, thiscall.
// Identity: both original PDB name sets; native entity vtable012DA494 slot1.
// Pick-any: this object emits ??1CScriptGameResourceObjectMovieBase@@UAE@XZ (25 bytes, call form), which differs from retail 0x006E7B80
//   and which this function calls (helmet arm; retail calls 0x006E7B80 once and the CCountedPointer<MovieBase> dtor 0x006E7AB0 four times),
//   so the dtor cannot be declaration-only. The copy equals the one landed 0x00D62480 already emits, at object level (bytes, relocation
//   symbols, COMDAT select-any; 2026-11-24 advisor decision, as 0x00ED8680). Both NF343 copy-EQ texts measured (B12A r9): D (the
//   out-of-line declaration removed: copy EQ 66 bytes) and M (inline declaration + body at row end): this function DIFFER(4536v4507) in both.
//   The out-of-line declaration is the header's FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50. The map operator[] 0x00CD3D2E and _M_erase 0x00CD344A copies are
//   declaration-only (FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY / FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY): retail calls both.
// Inferred: FableWin.exe / FableWin.pdb (later VC10 build of the same source; structure evidence): both loops are `if (false) {} else for` (VC6 for-scope prolog `xor r,r; je; jmp` at FableWin 0x03840793 / 0x03840B88; without it c2 rates the code after each loop hotter and the ~MovieBase call map differs from retail), `bool cut_scene` (FableWin.pdb local, stores at 0x0384078F / 0x03840B66; dead and byte-neutral: without it RELOCATION_MATCH too) and the `int count` loop counters (FableWin.pdb).
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY   // ??1CSpawnedFuncBase calls 0x00CDD4F0 as its home 0x00CDD4C0
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_OpeningGraveyardSecretPassageScript.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_def_global.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
// Inline-budget device 2 (see line 4): the nested Par1 copy is called in retail, while the outgoing argument copy expands.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CQ_OpeningGraveyardSecretPassageScript,CScriptThing>::CSpawnedFunc1(const CCharString& name, unsigned long id, NScript::CQ_OpeningGraveyardSecretPassageScript* pclass, void (NScript::CQ_OpeningGraveyardSecretPassageScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
void NScript::CQ_OpeningGraveyardSecretPassageScript::CSecretPassageSkeleton::Main()
{
    TRetVoid _Fail_Val;
    bool first_time=true;
    bool Triggered=false;
    Game.SetThingAsUsable(Me,true);
    while (!collected_all) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (!Triggered) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            while (!IsDistanceBetweenThingsUnder(Game.GetHero(),Game.GetThingWithScriptName("CryptCutsceneMarker"),2.0f)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Triggered=true;
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            Game.StartScriptingEntity(Game.GetHero(),seh_hero,SCRIPT_AI_PRIORITY_HIGHEST);
            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
            mymap["HERO"]=seh_hero;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("",speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            Game.FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_OPENGRAVE_CRYPT_ENTER",mymap,0,0,false,true);
            Game.FixMovieSequenceCamera(false);
            Game.SetQuestCardObjective(Game.GetActiveQuestName(),"TEXT_QUEST_GRAVEYARD_SECRET_PASSAGE_OBJECTIVE_03","","Graveyard");
        }
        ParentClass.skeleton_visited=true;
        while (!Me.MsgIsUsedBy("SCRIPT_NAME_HERO")) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        bool cut_scene=false;
        if (false) {} else for (int count=0; count<LAST; ++count) {
            if (Game.IsObjectInThingsPossession(ParentClass.hero_object[count],Game.GetHero())) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                returned[count]=true;
                CScriptThing new_item=Game.CreateObjectOnEntity(skeleton_object[count],Me,"");
                Game.SetThingPersistent(new_item,true);
                Game.EntitySetAlpha(new_item,0.0f,true);
                Game.TakeObjectFromHero(ParentClass.hero_object[count]);
                ParentClass.AddSpawnedFunction(new CSpawnedFunc1<CQ_OpeningGraveyardSecretPassageScript,CScriptThing>(CCharString("ParentClass.")+CCharString("FadeObjectUp"),0,&ParentClass,&CQ_OpeningGraveyardSecretPassageScript::FadeObjectUp,new_item),CCharString(""));
                if (!first_time) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    cut_scene=true;
                }
            }
        }
        collected_all=true;
        if (false) {} else for (int count=0; count<LAST; ++count) {
            ParentClass.SkeletonStuff[count]=!returned[count];
            if (!returned[count]) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                collected_all=false;
            }
        }
        if (collected_all) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.GiveHeroExperience(pGlobalScriptDef->EXPERIENCE_GRANT_LARGE);
            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("",speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            ParentClass.DoorChange=true;
            {
                CScriptGameResourceObjectScriptedThingBase seh_Demon;
                CScriptGameResourceObjectScriptedThingBase seh_hero;
                Game.StartScriptingEntity(Game.GetThingWithScriptName("GraveyardDemon"),seh_Demon,SCRIPT_AI_PRIORITY_HIGHEST);
                Game.StartScriptingEntity(Game.GetHero(),seh_hero,SCRIPT_AI_PRIORITY_HIGHEST);
                mymap["HERO"]=seh_hero;
                mymap["DOOR"]=seh_Demon;
                Game.FixMovieSequenceCamera(true);
                RunCutsceneMacro("CS_OPENGRAVE_SKELETON_COMPLETE",mymap,0,0,false,true);
                Game.FixMovieSequenceCamera(false);
                CScriptThing door=Game.GetThingWithScriptName("DemonDoorGate");
                Game.SetThingAsUsable(Game.GetThingWithScriptName("DemonDoorGate"),true);
                Game.OpenDoor(door);
                Game.SetThingPersistent(door,true);
            }
            ParentClass.finished_quest=true;
            Game.SetQuestCardObjective(Game.GetActiveQuestName(),"TEXT_QUEST_GRAVEYARD_SECRET_PASSAGE_OBJECTIVE_04","GraveyardCircle","Graveyard");
        }
        else {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            Game.StartScriptingEntity(Game.GetHero(),seh_hero,SCRIPT_AI_PRIORITY_HIGHEST);
            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
            mymap["HERO"]=seh_hero;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("",speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            Game.FixMovieSequenceCamera(true);
            if (!Game.IsObjectInThingsPossession(ParentClass.hero_object[SWORD],Game.GetHero()) && !returned[SWORD]) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                RunCutsceneMacro("CS_OPENGRAVE_SKELETON_REMIND_SWORD",mymap,0,0,false,true);
            }
            else if (!Game.IsObjectInThingsPossession(ParentClass.hero_object[SHIELD],Game.GetHero()) && !returned[SHIELD]) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                RunCutsceneMacro("CS_OPENGRAVE_SKELETON_REMIND_SHIELD",mymap,0,0,false,true);
            }
            else if (!Game.IsObjectInThingsPossession(ParentClass.hero_object[ARMOUR],Game.GetHero()) && !returned[ARMOUR]) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                RunCutsceneMacro("CS_OPENGRAVE_SKELETON_REMIND_ARMOUR",mymap,0,0,false,true);
            }
            else if (!Game.IsObjectInThingsPossession(ParentClass.hero_object[HELMET],Game.GetHero()) && !returned[HELMET]) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                RunCutsceneMacro("CS_OPENGRAVE_SKELETON_REMIND_HELMET",mymap,0,0,false,true);
            }
            Game.FixMovieSequenceCamera(false);
            Game.SetQuestCardObjective(Game.GetActiveQuestName(),"TEXT_QUEST_GRAVEYARD_SECRET_PASSAGE_OBJECTIVE_03","","Graveyard");
        }
        first_time=false;
    }
    while (!IsActiveThreadTerminating()) Game.NewScriptFrame();
}