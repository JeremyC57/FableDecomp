// NScript::CQ_BowerstoneTownLifeIntroScript::CBowerstoneIntroGuardToPosh::Main() -- the guard at the posh-district gate: take scripted control, wait for DoneGuardSpeech, face M_BTLI_GuardPoshFaceMe when it is alive; then each frame wait for the hero to come within BowerstoneIntroPoshGuardProximity: before the arena is finished cast HERO and Guard in CS_BOWERSTONE_INTRO_POSH_LEAVE; after it, the first time cast them in CS_BOWERSTONE_INTRO_POSH_ENTER, set PoshGuardComplete, release the guard, drop both alliances and the information marker; once complete, when talked to retake control and say TEXT_QST_037_GUARD_POSH_REMINDER under a paused speech movie
// Grade: RELOCATION_MATCH (2403 bytes) with /d2inlS15
// Leaf: ?Main@CBowerstoneIntroGuardToPosh@CQ_BowerstoneTownLifeIntroScript@NScript@@EAEXXZ
// Flags: /d2inlS15
// Inline-budget: /d2inlS15 -- the implicit ~CScriptGameResourceObjectMovieBase is expanded at every retail site (0x00D24EF9 ENTER end, 0x00D250E9 REMINDER end, 0x00D25359 the REMINDER exit pad, 0x00D252DD LEAVE end: `call 0x006E7AB0; mov [esp+..],0x0126008C; call 0x0099A430`); without the flag VC7.1 calls ??1..@@UAE@XZ at all seven sites (DIFFER(2340v2403), 63 hunks). c2 trace: the dtor's c1 = 19 and its site frequencies are 0.0003-0.0013 (score 2172-138007, never < 74), so no control-flow spelling reaches it; /d2inlS12, 13, 14 leave all seven called, 15 is the smallest that expands them (same flag as the landed 0x00D18DF0 CBH_GangDeputy2::Main for the same dtor).
// Shape: FableWin.pdb (module register_scripts.obj, S_GPROC32 Main): locals sehMe, faceMe at function scope and three S_BLOCK32 scopes, each opening after the arm's terminate check (ENTER: mymap, seh_Hero, speech_movie, PauseMyEntitiesPlease; REMINDER: speech_movie, PauseMyEntitiesPlease; LEAVE: as ENTER); FableWin's one `for` is the main loop, `for (;; NewScriptFrame())`. The record draft's do { } while (0) devices are gone; FableWin's for-scope prolog is not needed (a plain `for` gives the same RELOCATION_MATCH).
// Pick-any: this object emits three COMDATs no code here calls (only .debug$F refers): ??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z (33 bytes: ~CBaseObject::operator= call + the declared-only CCountedPointer assign 0x008AB1E0), NEQ to retail 0x008ABD10 but byte-identical to the implicit copy the landed 0x00D29880 (CHookCoastTeleporter::Main, CCOUNTEDPOINTER_ASSIGN_DECL_ONLY) emits (compiled both ways, cmp/A.obj = cmp/B.obj); ??1CScriptGameResourceObjectMovieBase@@UAE@XZ (25 bytes, call form, FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50), NEQ to 0x006E7B80, the copy the landed 0x00D62480 / 0x00ED8680 / 0x00F0A960 already emit (2026-11-24 decision); the tree clear copy is gone (FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY + STLP_TREE_DTOR_DECL_ONLY) and the IsAlive copy uses the header spelling (EQ 0x004AB130).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D24A40, 2403 bytes, thiscall, plain `ret`.
// Identity (proven): slot 1 (Main) of the RTTI-less vtable 0x012CB5E0 stored by the landed Alloc 0x00D24330 (Init 0x00D243E0,
//   GetParentScript 0x00D243D0 landed); Ego_r.pdb ?Main@CBowerstoneIntroGuardToPosh@CQ_BowerstoneTownLifeIntroScript@NScript@@EAEXXZ.
// Callees: CBaseObject 0x0099A380 / operator= 0x0099A3B0 / ~ 0x0099A430, ScriptedThingBase ctor 0x007E72A0 (seh_hero; seh_me's
//   expanded) / IsValid 0x00CD23B9 / Release 0x00CD2770 / dtor 0x007E74D0 / GetScriptThing 0x007E7490 / Speak 0x007E7390 /
//   IsPerformingScriptTask 0x007E7450, CCountedPointer<ScriptedThingBase>::operator= 0x008AB1E0, the cast map
//   std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> ctor 0x00CDBF70 / dtor 0x00CDBFB0 / operator[] 0x00CD3D2E,
//   RunCutsceneMacro 0x00CBFB7D, IsDistanceBetweenThingsUnder 0x00CBE2FF (__fastcall), the MovieBase PImp dtor
//   CCountedPointer<MovieBase>::~ 0x006E7AB0 (movie ctor and dtor expanded), ~CScriptThing 0x004AA840, CCharString 0x0099EBF0 /
//   ~ 0x0099EAE0, operator delete 0x00BFE9BC, pGlobalScriptDef 0x0143E90C (BowerstoneIntroPoshGuardProximity +0xB80);
//   CGameScriptInterfaceBase slots 7, 8, 70 GetHero, 72 GetThingWithScriptName, 264 GetHealth, 361 ClearThingHasInformation, 370
//   StartMovieSequence, 371 FixMovieSequenceCamera, 379 PauseAllNonScriptedEntities, 475 EntitySetFacingAngleTowardsThing, 600
//   EntityUnsetThingAsAllyOfThing; CScriptThing slots 27 MsgIsTalkedToBy, 75 IsAlive (expanded over PImp).
// Layout: Ego_r.pdb CBowerstoneIntroGuardToPosh (28 bytes = retail new size): ParentClass +0x14, PMasterData +0x18; parent
//   CQ_BowerstoneTownLifeIntroScript ArenaFinished / DoneGuardSpeech / PoshGuardComplete Ego_r +0x5c/+0x5d/+0x5e = retail
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#define FABLE_RETAIL_CQ_BOWERSTONETOWNLIFEINTROSCRIPT_GUARDTOPOSH
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_BowerstoneTownLifeIntroScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/fable_script_cutscene.h"
#include "stlport/fable_map.h"
#include "engine/fable_script_def_global.h"
#include "engine/fable_script_distance.h"
#include "engine/ETextGroupSelectionMethod.h"
template <> std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::map();                       // 0x00CDBF70
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }

void NScript::CQ_BowerstoneTownLifeIntroScript::CBowerstoneIntroGuardToPosh::Main()
{
    CScriptGameResourceObjectScriptedThingBase sehMe;
    if (sehMe.IsValid())
        sehMe.Release();
    while (!Game->StartScriptingEntity(Me, sehMe, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (!ParentClass.DoneGuardSpeech) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptThing faceMe = Game->GetThingWithScriptName("M_BTLI_GuardPoshFaceMe");
    if (faceMe.IsAlive()) {
        if (IsActiveThreadTerminating())
            return;
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        Game->EntitySetFacingAngleTowardsThing(Me, faceMe, true);
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating())
            return;
        while (!IsDistanceBetweenThingsUnder(Game->GetHero(), Me, pGlobalScriptDef->BowerstoneIntroPoshGuardProximity)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        if (ParentClass.ArenaFinished) {
            if (IsActiveThreadTerminating())
                return;
            if (!ParentClass.PoshGuardComplete) {
                if (IsActiveThreadTerminating())
                    return;
                {
                std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                CScriptGameResourceObjectScriptedThingBase seh_Hero;
                while (!Game->StartScriptingEntity(Game->GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (IsActiveThreadTerminating())
                    return;
                mymap["HERO"] = seh_Hero;
                mymap["Guard"] = sehMe;
                CScriptGameResourceObjectMovieBase speech_movie;
                Game->StartMovieSequence("", speech_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                Game->FixMovieSequenceCamera(true);
                RunCutsceneMacro("CS_BOWERSTONE_INTRO_POSH_ENTER", mymap, 0, 0, false, true);
                Game->FixMovieSequenceCamera(false);
                ParentClass.PoshGuardComplete = true;
                if (sehMe.IsValid())
                    sehMe.Release();
                Game->EntityUnsetThingAsAllyOfThing(Me, Game->GetHero());
                Game->EntityUnsetThingAsAllyOfThing(Game->GetHero(), Me);
                Game->ClearThingHasInformation(Me);
                }
            }
            else if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating())
                    return;
                {
                CScriptGameResourceObjectMovieBase speech_movie;
                Game->StartMovieSequence("", speech_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                if (sehMe.IsValid())
                    sehMe.Release();
                while (!Game->StartScriptingEntity(Me, sehMe, SCRIPT_AI_PRIORITY_HIGHEST)) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (IsActiveThreadTerminating())
                    return;
                if (Game->GetHealth(sehMe.GetScriptThing()) > 0.0f) {
                    sehMe.Speak(Game->GetHero(), "TEXT_QST_037_GUARD_POSH_REMINDER", GROUP_SELECT_RANDOM_NO_REPEAT, false, true, false);
                    while (sehMe.IsPerformingScriptTask()) {
                        Game->NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return;
                    }
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (sehMe.IsValid())
                    sehMe.Release();
                }
            }
        }
        else {
            if (IsActiveThreadTerminating())
                return;
            {
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
            CScriptGameResourceObjectScriptedThingBase seh_Hero;
            while (!Game->StartScriptingEntity(Game->GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            mymap["HERO"] = seh_Hero;
            mymap["Guard"] = sehMe;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game->StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            Game->FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_BOWERSTONE_INTRO_POSH_LEAVE", mymap, 0, 0, false, true);
            Game->FixMovieSequenceCamera(false);
            }
        }
    }
}