//@ /O2 /Oy /W3 
// NScript::CV_TravellingHeroesScript::CTH_ThunderGirl::Main() -- Thunder's girl in the travelling-heroes village visit: alive filter on Me, keep Me persistent (removed once the gameflow is past 900), take scripted control through the quest's girl handle, stand at TH_ThunderGirlMarker2 looking at Thunder; until Thunder's scene starts, chat to the hero inside a paused movie sequence whenever he talks to Me; after the scene walk to MK_TH_EXIT and vanish once the hero is 10 units away and Me is off screen
// Leaf: ?Main@CTH_ThunderGirl@CV_TravellingHeroesScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EDFA00, 1387 bytes (+ int3 padding); entity-script vtable 0x012F4208 slot 1 (Main);
//   PDB ?Main@CTH_ThunderGirl@CV_TravellingHeroesScript@NScript@@EAEXXZ (factory 0x00EDF910, 0x1c bytes; the catalog labels this row CTH_ThunderBoy::Main -- the +0x58 handle is seh_Girl).
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840, ~CBaseClass 0x0099A2E0, ~CIsThingAlive 0x00E241B0 (predicate
//   vtable 0x012C32F0), SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, CBaseIntelligentPointer 0x0099A380 /
//   0x0099A430, handle IsValid 0x00CD23B9 / Release 0x00CD2770, movie handle dtor 0x006E7B80 (its counted-pointer member
//   dtor 0x006E7AB0), CCharString 0x0099EBF0 / 0x0099EAE0, operator delete 0x00BFE9BC, IsDistanceBetweenThingsOver 0x00CBE3EA
//   (__fastcall), the inline GetMasterData accessor; CScriptThing slots 6 GetPos, 27 MsgIsTalkedToBy; scripted-thing handle slots 5 MoveToThing, 12 GetScriptThing,
//   13 Speak, 26 IsPerformingScriptTask; GameCalls slots 7, 8, 70, 72, 108, 264, 370, 379, 421, 472, 475, 477, 498, 529, 844, 847.
// Strings: "TH_Thunder" 0x012F416C, "TH_ThunderGirlMarker2" 0x012F4244, "SCRIPT_NAME_HERO" 0x0125D1C8, "" 0x0122D70E,
//   "TEXT_QST_B14_THUNDER_GIRLCHAT" 0x012F4224, "MK_TH_EXIT" 0x012F41C4.
// Layout: Ego_r.pdb CTH_ThunderGirl (0x1c): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18
//   (CQ_SunnyvaleMasterData: PostSavePosition +4). CV_TravellingHeroesScript sits 0x14 below the Ego_r.pdb offsets: seh_Girl
//   +0x58, ThunderKidsTalking +0x78, ThunderSceneStarted +0x79, ThunderSceneDone +0x7a.
// Shape: the landed CScytheNearOracle::Main 0x00E2A320 / CDF_ThunderHelmet::Main 0x00E6F1C0 handle and movie models; the
//   girl handle is reached through ParentClass (virtual calls), its scripted-control reset is an inline helper taking it by
//   reference. Twin: CTH_ThunderBoy::Main 0x00EDF3A0 (seh_Boy +0x68).
// Identity: slot 1 of the class table 0x012F4208, which the class's own Alloc 0x00EDF910 stores; virtual and private in Ego_r.pdb and FableWin.pdb.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_HAUNTED_THING_MEMBERS_PASS31
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE
#define FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_THUNDERGIRL_GETMASTERDATA
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "stlport/fable_map.h"
#include "engine/CV_TravellingHeroesScript.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/TRetVoid.h"
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
#pragma inline_depth(1)
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
#pragma inline_depth()
bool FABLE_FASTCALL IsDistanceBetweenThingsOver(const CScriptThing& a, const CScriptThing& b, float distance);    // 0x00CBE32F

void NScript::CV_TravellingHeroesScript::CTH_ThunderGirl::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Me));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    Game.SetThingPersistent(Me, true);
    if (GetMasterData()->PostSavePosition > 900) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.RemoveThing(Me, false, true);
    }
    Game.EntitySetAsUseMovementInActions(Me, false);
    Game.SetIsPushableByHero(Me, false);
    {
        CScriptGameResourceObjectScriptedThingBase& handle = ParentClass.seh_Girl;
        if (handle.IsValid()) handle.Release();
    }
    while (!Game.StartScriptingEntity(Me, ParentClass.seh_Girl, (EScriptAIPriority)4)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptThing thunder = Game.GetThingWithScriptName("TH_Thunder");
    Game.EntityTeleportToThing(Me, Game.GetThingWithScriptName("TH_ThunderGirlMarker2"), false);
    Game.EntityForceToLookAtThing(Me, thunder);
    Game.SetLookForFiniteTime(Me, false);
    while (!ParentClass.ThunderSceneStarted) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            ParentClass.ThunderKidsTalking = true;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            if (Game.GetHealth(ParentClass.seh_Girl.GetScriptThing()) > 0.0f) {
                ParentClass.seh_Girl.Speak(Game.GetHero(), "TEXT_QST_B14_THUNDER_GIRLCHAT", GROUP_SELECT_RANDOM_NO_REPEAT, false, true, false);
                while (ParentClass.seh_Girl.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            Game.EntitySetFacingAngleTowardsThing(Me, thunder, false);
            ParentClass.ThunderKidsTalking = false;
        }
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    while (!ParentClass.ThunderSceneDone) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    ParentClass.seh_Girl.MoveToThing(Game.GetThingWithScriptName("MK_TH_EXIT"), 1.0f, ENTITY_MOVE_RUN, false, true, false, true);
    while (true) {
        if (IsDistanceBetweenThingsOver(Me, Game.GetHero(), 10.0f) && !Game.IsCameraPosOnScreen(Me.GetPos())) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.RemoveThing(Me, false, true);
            return _Fail_Val.Return();
        }
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
}
