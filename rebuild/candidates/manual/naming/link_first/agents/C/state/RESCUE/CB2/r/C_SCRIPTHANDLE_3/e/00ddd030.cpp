// NScript::CQ_PrisonRaceScript::CPrisonRaceWarden::Main() -- the prison race warden: take Me under scripted control, stand at GuardPosition facing its angle, wait until the race is over and the hero is within 5 units, then mark the hero's win and play the race-end cut-scene (the repeat version once the race was ever won before) with the hero and guard cast inside a paused movie sequence, mark the race ended and idle until the script ends
// Leaf: ?Main@CPrisonRaceWarden@CQ_PrisonRaceScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DDD030, length 1019 bytes (padded to 1024), plain `ret`.
// Callees: scripted-thing handle (vtable 0x0127094C) inline ctor over CBaseObject 0x0099A380, IsValid 0x00CD23B9,
// Release 0x00CD2770, out-of-line ctor 0x007E72A0 / dtor 0x007E74D0 / operator= 0x008ABD10, inline-once dtor (vtable
// 0x0126008C, ~CBaseObject 0x0099A430, operator delete 0x00BFE9BC); IsActiveThreadTerminating 0x00F35B30; ~CScriptThing
// 0x004AA840; CCharString 0x0099EBF0 / 0x0099EAE0; cast map ctor 0x00CDBF70 / dtor 0x00CDBFB0 / operator[] 0x00CD3D2E;
// movie handle ctor 0x006E7B60 / dtor 0x006E7B80; IsDistanceBetweenThingsUnder 0x00CBE2FF and RunCutsceneMacro 0x00CBFB7D
// (both __fastcall); CScriptThing slot 10 GetAngleXY; CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity,
// 70 GetHero, 77 GetNearestWithScriptName, 370 StartMovieSequence, 371 FixMovieSequenceCamera, 379
// PauseAllNonScriptedEntities, 472 EntityTeleportToThing, 474 EntitySetFacingAngle, 500 EntityForceToLookAtNothing, 506
// EntitySheatheWeapons, 697 StopOverrideMusic. Literals "GuardPosition" 0x012DC9D8, "HERO" 0x01255174, "GUARD"
// 0x012CB384, "" 0x0122D70E, "CS_PRISON_RACE_END" 0x012DCADC, "CS_PRISON_RACE_END_REPEAT" 0x012DCAC0.
// Layout: Ego_r.pdb CPrisonRaceWarden (28 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData
// +0x18. CQ_PrisonRaceScript HeroWonRace / RaceEnded PDB +0x5c / +0x5e = retail +0x48 / +0x4a (quest-script base 0x14
// smaller, as the parked sibling CPrisonRaceWinningPostGuard::Main 0x00DDC070); CQ_SunnyvaleMasterData
// WasPrisonRaceEverWonByHero +0xed (PDB, unshifted).
// Shape: the landed CBowerstoneIntroGuard::Main 0x00D246C0 model (destructor-less handle views destroyed by hand at every
// exit, the guard handle's destructor inline only at the first loop's return); the hero handle is built out of line, so it
// is a storage view with an out-of-line Construct; Game is cached in a local for the paired PauseAllNonScriptedEntities;
// the terminate test duplicated in both cut-scene arms is hoisted by VC; the final idle loop is a do-while.
// Naming wave 35: identity reg 00ddaf6b "PrisonRaceWarden" in 00ddae40; Alloc 00ddc2d0; vtable 012dca10 slot 1; PDB ?Main@CPrisonRaceWarden@CQ_PrisonRaceScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CPrisonRaceWarden::Main (wave3/labels_alloc.tsv); PDB ?Main@CPrisonRaceWarden@CQ_PrisonRaceScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CPrisonRaceWarden@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_PrisonRaceScript moved into NScript); same bytes.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_MAIN
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_PrisonRaceScript.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/TRetVoid.h"
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF

void NScript::CQ_PrisonRaceScript::CPrisonRaceWarden::Main()
{
    TRetVoid _Fail_Val;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if (seh_me.IsValid()) seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, (EScriptAIPriority)4)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    Game.EntitySheatheWeapons(Me, false);
    Game.EntityTeleportToThing(Me, Game.GetNearestWithScriptName(Me, "GuardPosition"), false);
    Game.EntitySetFacingAngle(Me, Game.GetNearestWithScriptName(Me, "GuardPosition").GetAngleXY(), true);
    Game.EntityForceToLookAtNothing(Me);
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    while (ParentClass.RaceEnded || !IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 5.0f)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    bool firstTime = !PMasterData->WasPrisonRaceEverWonByHero;
    ParentClass.HeroWonRace = true;
    Game.StopOverrideMusic(false);
    {
        CScriptGameResourceObjectScriptedThingBase seh_hero;
        Game.StartScriptingEntity(Game.GetHero(), seh_hero, (EScriptAIPriority)4);
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_hero;
        mymap["GUARD"] = seh_me;
        CScriptGameResourceObjectMovieBase speech_movie;
        Game.StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        Game.FixMovieSequenceCamera(true);
        if (firstTime) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            RunCutsceneMacro("CS_PRISON_RACE_END", mymap, 0, 0, false, true);
        } else {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            RunCutsceneMacro("CS_PRISON_RACE_END_REPEAT", mymap, 0, 0, false, true);
        }
        Game.FixMovieSequenceCamera(false);
    }
    ParentClass.RaceEnded = true;
    while (true) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
}
