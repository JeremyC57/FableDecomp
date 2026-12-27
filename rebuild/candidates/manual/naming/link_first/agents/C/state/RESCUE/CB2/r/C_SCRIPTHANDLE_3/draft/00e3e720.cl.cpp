// Leaf: ?PlayCutscene@CV_BordelloScript@NScript@@QAEXVCCharString@@_N@Z
// CV_BordelloScript::PlayCutscene(CCharString name, bool skippable) -- cast the hero and the bordello's boss, guard, madam and whore and run the named cut-scene with the movie camera fixed (optionally skippable while paused), then clear the cut-scene arguments
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E3E720, length 995 bytes, `ret 8`.
// Callees: CBaseObject ctor / operator= / dtor 0x0099A380 / 0x0099A3B0 / 0x0099A430, CCharString 0x0099EBF0 / 0x0099EAE0,
//   CRT malloc 0x00BFEA0E / free 0x00BFEA14, operator delete 0x00BFE9BC, the cast map's operator[] 0x00CD3D2E, _M_erase
//   0x00CD344A and destructor 0x00CDBFB0 (out of line on the terminating exit), the handle destructor 0x007E74D0 (same), the
//   __fastcall cut-scene runner 0x00CBFB7D, the argument map's clear 0x009AACE0, CScriptBase::IsActiveThreadTerminating
//   0x00CB7940; GameCalls slots 8 StartScriptingEntity, 70 GetHero, 371 FixMovieSequenceCamera, 388
//   SetCutsceneSkippableWhilePaused. Strings "HERO", "BOSS", "GUARD", "MADAM", "WHORE".
// Layout: Ego_r.pdb CV_BordelloScript minus 0x14 (retail CScriptBase): CutscenePlaying +0x4b, seh_Boss +0x74, seh_Guard
//   +0x84, seh_Madam +0x94, seh_Whore +0xa4, csargs +0xb4 (STLport map, 12 bytes). Cast map = local STLport map (12 bytes,
//   0x24-byte nodes).
// Shape: the cut-scene recipe of the landed CQ_WizardBattleScript::CutsceneScreamers 0x00E1CD40 (implicit handle destructor,
//   plain inline map destructor: VC7.1 expands both at the normal exit and calls them on the terminating returns).
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (struct->class; already NScript). Same bytes.
// Pick-any: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ (the cast map's tree clear() (home 0x00CD3699, a size copy)) is emitted here but not referenced; the copy is the one the landed 0x00D32630 emits (PK_DEBT).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_map.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CV_BordelloScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
template<> void std::map<CCharString, CCharString>::clear();   // 0x009AACE0

void NScript::CV_BordelloScript::PlayCutscene(CCharString name, bool skippable)
{
    CutscenePlaying = true;
    CScriptGameResourceObjectScriptedThingBase seh_hero;
    Game->StartScriptingEntity(Game->GetHero(), seh_hero, (EScriptAIPriority)4);
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
    mymap["HERO"] = seh_hero;
    mymap["BOSS"] = seh_Boss;
    mymap["GUARD"] = seh_Guard;
    mymap["MADAM"] = seh_Madam;
    mymap["WHORE"] = seh_Whore;
    Game->FixMovieSequenceCamera(true);
    if (skippable) {
        if (IsActiveThreadTerminating()) return;
        Game->SetCutsceneSkippableWhilePaused(true);
    }
    RunCutsceneMacro(name, mymap, 0, &csargs, false, true);
    if (skippable) {
        if (IsActiveThreadTerminating()) return;
        Game->SetCutsceneSkippableWhilePaused(false);
    }
    Game->FixMovieSequenceCamera(false);
    CutscenePlaying = false;
    csargs.clear();
}
