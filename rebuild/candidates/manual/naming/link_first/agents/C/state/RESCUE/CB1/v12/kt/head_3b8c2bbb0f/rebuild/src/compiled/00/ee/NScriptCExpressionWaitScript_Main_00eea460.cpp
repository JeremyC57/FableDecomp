// NScript::CExpression_WaitScript::Main() -- the hero "wait" expression quest: register a conscious-hero predicate, run a frame, take the hero under scripted control (retrying a frame at a time), then inside an empty movie sequence fade out, pause, kill the follow thread, deactivate the Expression_Follow quest, reset the camera, pause, fade back in and deactivate this quest later
// Leaf: ?Main@CExpression_WaitScript@NScript@@UAEXXZ
// Plan phase 4 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line, as retail calls them here). Also: engine/CCountedPointer.h included first (the header's PImp is a by-value CCountedPointer<CScriptThing>, Data +0x04 / Info +0x08; the row never expands its members).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EEA460, length 0x218 bytes (+ int3 padding), no EH frame.
// Callees: CScriptThing copy ctor 0x004ABE90 / dtor 0x004AA840, CScriptBase::SetPredicate 0x00CB7920 /
//   IsActiveThreadTerminating 0x00CB7940 / KillSpawnedFunction 0x00CB7AA0, CBaseObject ctor 0x0099A380 / dtor 0x0099A430,
//   the scripted-thing handle's out-of-line dtor 0x007E74D0, the movie handle's PImp dtor 0x006E7AB0,
//   CCharString(const char*, long) 0x0099EBF0 / dtor 0x0099EAE0; CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity,
//   70 GetHero, 280 DeactivateQuest, 281 DeactivateQuestLater, 370 StartMovieSequence, 373 FadeScreenOut, 374 FadeScreenIn,
//   376 Pause, 416 CameraDefault, 655 GetActiveQuestName. Literals "" 0x0122D70E, "FollowThread" 0x012F55E8,
//   "Expression_Follow" 0x01259170. Manifest labels for 0x00CB7920 / 0x0099EAE0 / 0x004AA840 are propagated.
// Layout: engine/CExpression_WaitScript.h (base CLevelScriptNoMasterBase, Game +0x40).
// Shape: the predicate (NScript::CIsThingConscious, vtable 0x012C2FE8) is a scoped object; the hero handle's dtor is out of line (both
//   exits share one call), the movie handle's compiler-generated dtor is expanded inline; the CRGBColour argument is built in its
//   stack slot in R +2, G +1, B +0, A +3 order; string literals convert into a CCharString temporary before the pushes.
// Re-port (agent DEF65, run mainsa; PRIORITY beh71): the row-local class on a local CScriptBase / CQuestScriptBase replaced by the shared
//   engine/CExpression_WaitScript.h (base CLevelScriptNoMasterBase, the first LF_BCLASS in Ego_r.pdb and FableWin.pdb); the local CCharString,
//   CRGBColour, CIsThingConscious, CScriptGameResourceObject* models replaced by the shared headers. Same bytes.
// Naming wave 35: identity Anniversary wave 2026-11-04 (high): vtable 0x012F55F8 slot 2; Anniversary RTTI NScript::CExpression_WaitScript (string-literal match, validated 257/258); PDB name set has the Main member of NScript::CExpression_WaitScript; slot layout from named TLC siblings; function referenced by this vtable only (2026-11-04_anniversary/labels_high.tsv); PDB ?Main@CExpression_WaitScript@NScript@@UAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CExpression_WaitScript@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50
#define FABLE_RETAIL_CRGBCOLOUR_CTOR_FORCEINLINE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CRGBColour.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingConscious.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CExpression_WaitScript.h"
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }

void NScript::CExpression_WaitScript::Main()
{
    {
        CIsThingConscious predicate(Game->GetHero());
        SetPredicate(predicate);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase hero;
    while (!Game->StartScriptingEntity(Game->GetHero(), hero, (EScriptAIPriority)4)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectMovieBase movie;
    Game->StartMovieSequence("", movie);
    Game->FadeScreenOut(0.5f, 0.5f, CRGBColour(0, 0, 0, 255));
    Game->Pause(1.0f);
    KillSpawnedFunction("FollowThread", 0);
    Game->DeactivateQuest("Expression_Follow", 0);
    Game->CameraDefault();
    Game->Pause(1.0f);
    Game->FadeScreenIn();
    Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
}