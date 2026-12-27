// NScript::CExpression_DigScript::Main() -- the hero "dig" expression quest: register a conscious-hero predicate, mark the quest persistent, wait until the hero is player-controlled, take the hero under scripted control, then inside a cutscene/movie sequence fade out, sheathe weapons, give the hero the spade, play the digging idle loop, look for the nearest enabled digging spot within 3m (face it if found), dig, play the success or failure animation, fade, restore the weapon the hero was wielding, reset the camera, hand over the spot's contents if found and deactivate this quest later
// Leaf: ?Main@CExpression_DigScript@NScript@@UAEXXZ
// Plan phase 4 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line, as retail calls them here). Also: engine/CCountedPointer.h included first (the header's PImp is a by-value CCountedPointer<CScriptThing>, Data +0x04 / Info +0x08; the row never expands its members). Spellings unified: 004ab130: ?IsAlive@CScriptThing@@QBE_NXZ -> ?IsAlive@CScriptThing@@UBE_NXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EEA7C0, length 1506 bytes (+ int3 padding), no EH frame.
// Callees: CScriptThing copy ctor 0x004ABE90 / dtor 0x004AA840 / IsAlive 0x004AB130, Is2DDistanceBetweenThingsUnder 0x00CBE371 (__fastcall),
//   CScriptBase::SetPredicate 0x00CB7920 / IsActiveThreadTerminating 0x00CB7940, CBaseObject ctor 0x0099A380, scripted-thing dtor 0x007E74D0,
//   ClearCommands 0x007E7360 / PlayAnimation 0x007E73D0 / PlayLoopingAnimation 0x007E73F0 / ClearAllActionsIncludingLoopingAnimations 0x007E7410,
//   movie object ctor 0x006E7B60 / dtor 0x006E7B80 (both out of line here), CCharString 0x0099EBF0 / 0x0099EAE0; CGameScriptInterface slots as listed below.
//   Literals "" 0x0122D70E, "OBJECT_SPADE" 0x012F5674, "ST_DIGGING_IDLE" 0x012F5664, "ST_DIGGING_SUCCESS" 0x012F5650, "ST_DIGGING_FAILURE" 0x012F563C.
//   Manifest labels 0x006E7B60 (CCarriedReadableDef), 0x004AA840 (~C3DClothPrimitive), 0x007E74D0 are propagated and wrong for this row.
// Layout: engine/CExpression_DigScript.h (base CLevelScriptNoMasterBase, Game +0x40).
// Shape: the found flag is ONE bool initialised from the && chain and tested by if (found); an if/else assigning true/false places the
//   found = false block inline instead of after the success arm. The discarded GetPos/GetAngleXY calls stay (virtual), the float result popped.
// Naming wave 35: identity CScriptInfoManager::RegisterScripts 00cd52d0 stores Alloc 00eeae70 at 00cd9d47 with name "Expression_Dig"; Alloc news + stores script vtable 012f5628; PDB ?Alloc@CExpression_DigScript@NScript@@SIPAVCScriptBase@@; script vtable slot 2 (slot 1 pushes "Main" 0x012C2F94); PDB Main; refs=1; was CExpression_DigScript::Main (namespace spelling) (wave3/labels_alloc.tsv); PDB ?Main@CExpression_DigScript@NScript@@UAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CExpression_DigScript@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
// Re-port (agent DEF65, run mainsb; PRIORITY beh71): the row-local class on a local CScriptBase / CQuestScriptBase replaced by the shared
//   engine/CExpression_DigScript.h (base CLevelScriptNoMasterBase, the first LF_BCLASS in Ego_r.pdb and FableWin.pdb); the local CCharString,
//   CRGBColour, CIsThingConscious, CScriptGameResourceObject* models replaced by the shared headers (the scripted-thing destructor 0x007E74D0 and
//   the movie constructor 0x006E7B60 / destructor 0x006E7B80 out of line: the three _OUTOFLINE_ opt-ins). Same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CRGBCOLOUR_CTOR_FORCEINLINE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CRGBColour.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingConscious.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CExpression_DigScript.h"
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }

bool __fastcall Is2DDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE371

namespace NGlobalConsole { extern bool GDefaultToUsingPhysicsInCutsceneAnimations; }   // 0x01375748 (established spelling; naming wave 35: was g_bScriptAnimationFlag)

void NScript::CExpression_DigScript::Main()
{
    {
        CIsThingConscious predicate(Game->GetHero());
        SetPredicate(predicate);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->SetQuestAsPersistent(Game->GetActiveQuestName(), false);
    while (!Game->IsHeroControlledByPlayer()) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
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
    Game->SetCutsceneMode(true, false);
    CScriptGameResourceObjectMovieBase movie;
    Game->StartMovieSequence("", movie);
    Game->PauseAllEntities(true);
    Game->FadeScreenOut(0.25f, 0.25f, CRGBColour(0, 0, 0, 255));
    Game->Pause(0.5f);
    Game->EntityForceToLookAtNothing(Game->GetHero());
    Game->GetHero().GetPos();
    Game->GetHero().GetAngleXY();
    Game->GetHero().GetPos();
    bool melee = Game->IsEntityWieldingMeleeWeapon(Game->GetHero());
    bool ranged = Game->IsEntityWieldingRangedWeapon(Game->GetHero());
    Game->SheatheHeroWeapons();
    hero.ClearAllActionsIncludingLoopingAnimations();
    Game->MakeHeroCarryItemInHand("OBJECT_SPADE");
    Game->FadeScreenIn();
    Game->Pause(0.5f);
    hero.PlayLoopingAnimation("ST_DIGGING_IDLE", 2, false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
    CScriptThing spot = Game->GetNearestEnabledDiggingSpot(Game->GetHero());
    bool found = spot.IsAlive() && Is2DDistanceBetweenThingsUnder(Game->GetHero(), spot, 3.0f);
    if (found) {
        if (IsActiveThreadTerminating())
            return;
        Game->EntitySetFacingAngleTowardsThing(Game->GetHero(), spot, true);
    }
    Game->HeroGoDigging();
    Game->Pause(0.25f);
    if (found) {
        if (IsActiveThreadTerminating())
            return;
        hero.ClearCommands();
        hero.PlayAnimation("ST_DIGGING_SUCCESS", false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
        Game->Pause(0.55f);
    } else {
        if (IsActiveThreadTerminating())
            return;
        hero.ClearCommands();
        hero.PlayAnimation("ST_DIGGING_FAILURE", false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
        Game->Pause(1.5f);
    }
    Game->Pause(2.0f);
    Game->HeroStopDigging();
    Game->FadeScreenOut(0.25f, 0.25f, CRGBColour(0, 0, 0, 255));
    Game->Pause(0.25f);
    Game->MakeHeroCarryItemInHand("");
    if (melee) {
        if (IsActiveThreadTerminating())
            return;
        Game->EntityUnsheatheMeleeWeapon(Game->GetHero(), false);
    } else if (ranged) {
        if (IsActiveThreadTerminating())
            return;
        Game->EntityUnsheatheRangedWeapon(Game->GetHero(), false);
    }
    Game->EntityResetForceToLookAt(Game->GetHero());
    Game->Pause(0.25f);
    Game->FadeScreenIn();
    Game->SetCutsceneMode(false, true);
    Game->CameraDefault();
    if (found) {
        if (IsActiveThreadTerminating())
            return;
        Game->GiveHeroItemsFromContainer(spot, false);
    }
    Game->PauseAllEntities(false);
    Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
}