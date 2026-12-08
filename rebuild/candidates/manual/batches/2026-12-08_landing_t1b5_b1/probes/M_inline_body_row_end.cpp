// NScript::CQ_EndGameBossBattleScript::JackOfBladesPhaseWatcher() -- wait until Jack of Blades reaches boss phase 1, then take the
// hero under scripted control inside a movie sequence and play CS_JOB_BOSS_PHASE_1 with the hero cast as "Hero"
// Inline-budget: the MovieBase dtor is expanded at the hero-wait thread-exit pads and called out of line (0x006E7B80) at the
//   normal end; `#pragma inline_depth(0)` round the closing `return` (the landed 0x00D73F40 / 0x00D33280 device) reproduces that split
//   (without it VC7.1 expands the end too and merges it into the exit pad: 638 v 656 bytes).
// Leaf: ?JackOfBladesPhaseWatcher@CQ_EndGameBossBattleScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D32630, 656 bytes, plain `ret` (two epilogues).
// Identity: Ego_r.pdb 0x00D3D6A0 + FableWin.pdb 0x036F43B0 ?JackOfBladesPhaseWatcher@CQ_EndGameBossBattleScript@NScript@@QAEXXZ (self
//   bound at 0x00D32630, witness 0x00D30030, the spawn by address in JackOfBladesBossBattle); FableWin.pdb source order Main,
//   JackOfBladesBossBattle, JackOfBladesBossFightCutscene (0x00D321C0, landed), JackOfBladesPhaseWatcher: this body follows it.
// Model: the landed sibling JackOfBladesBossFightCutscene 0x00D321C0 (defines, includes, declared-only specialisations).
// Callees: CBaseObject() 0x0099A380 / ~CBaseObject 0x0099A430, STB IsValid 0x00CD23B9 / Release 0x00CD2770 / operator= 0x008ABD10 /
//   dtor 0x007E74D0 (expanded at the first wait exit), CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0,
//   IsActiveThreadTerminating 0x00CB7940, cast map operator[] 0x00CD3D2E / dtor 0x00CDBFB0 (ctor and first-exit dtor expanded),
//   RunCutsceneMacro 0x00CBFB7D, ~CCountedPointer<MovieBase> 0x006E7AB0, ~CScriptGameResourceObjectMovieBase 0x006E7B80.
//   Interface (+0x40) slots: EntityGetBossPhase 522, NewScriptFrame 7, StartMovieSequence 370, GetHero 70, StartScriptingEntity 8.
// Strings: "", "Hero", "CS_JOB_BOSS_PHASE_1".
// Pick-any: ??1CScriptGameResourceObjectMovieBase@@UAE@XZ (25 B, leaf-called, NEQ to retail 0x006E7B80's 66 B) is identical (bytes,
//   relocation symbols, COMDAT select-any) to the HEAD copies of landed 0x00D321C0 (same compiland) and 0x00D62480 (symeq 7e8ec4a9cd4b);
//   the copy-EQ texts move this leaf (declared-only ~CCountedPointer<MovieBase> dropped: copy EQ 66 but leaf 621 v 656;
//   FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR: leaf 621 v 656). Landed as debt under EXTRA_RULES 2026-11-24
//   (T3 nf340 0x006E7B80). The non-leaf ?clear@?$_Rb_tree<CCharString,STB> copy (51 v 41 at 0x00CD3699, bound at HEAD) is identical
//   to 0x00D321C0's (symeq 2ee94e55a56a); FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE (copy-free) moves the leaf (658 v 656): debt.
// Opt-ins: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY (as the 34 cast-map rows): retail calls _M_erase 0x00CD344A out of line here, so the
//   TU references the owner row's COMDAT instead of emitting a NEQ copy (and its ~pair copy). FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
//   (the owner row 0x007E70E0's form): the ReleaseData<STB> copy that the ??4CCountedPointer<STB> copy (EQ 0x008AB1E0) calls is EQ
//   0x007E70E0. Leaf EQ 656 with and without both.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
// Fidelity: scaffolding, not retail (as 0x00D321C0): map::operator[] declaration-only; the owner row 0x00CD3D2E defines it.
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
template <> inline CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();   // 0x006E7AB0 (out of line in retail)
#include "engine/CQ_EndGameBossBattleScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/fable_script_cutscene.h"
#include "stlport/fable_map.h"
inline CScriptThing::~CScriptThing() { }
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };

void NScript::CQ_EndGameBossBattleScript::JackOfBladesPhaseWatcher()
{
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
    CScriptGameResourceObjectScriptedThingBase seh_Hero;
    while (Game->EntityGetBossPhase(Jack) != 1) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectMovieBase speech_movie;
    Game->StartMovieSequence("", speech_movie);
    if (seh_Hero.IsValid())
        seh_Hero.Release();
    while (!Game->StartScriptingEntity(Game->GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    mymap["Hero"] = seh_Hero;
    RunCutsceneMacro("CS_JOB_BOSS_PHASE_1", mymap, 0, 0, false, false);
    seh_Hero.Release();
    {
#pragma inline_depth(0)
        return;
#pragma inline_depth()
    }
}
template <> inline CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
