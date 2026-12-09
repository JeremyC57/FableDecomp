// NScript::CExpression_PicklockScript::Main() -- the hero "picklock" expression quest: register a conscious-hero predicate, mark the quest persistent, take the hero's targeted thing and quit unless it is pick-lockable and no movie is running; otherwise open a movie sequence and the picklock mini-game bar, scale the def's picklock time by the hero's skill level/max and the frame rate into a frame count, post a keep-searching-for-witnesses deed, start sneaking and face the lock, then each frame fail on releasing the d-pad button, being hit or being witnessed, update the bar with 1 - frames/time, finish when the bar is full (fail if the lock vanished) and count down; afterwards remove the deed, hide the bar and, unless failed, unlock the thing with progress% chance and apply the morality change; finally deactivate this quest later
// Leaf: ?Main@CExpression_PicklockScript@NScript@@UAEXXZ
// Naming wave 30 (family cst): the local VSLOTS CScriptThing stand-in (non-virtual ??1CScriptThing@@QAE@XZ) and its CScriptThingImplementation pointee are
//   replaced by engine/CScriptThing.h's retail class (virtual ~CScriptThing 0x004AA840, Ego_r.pdb / FableWin.pdb ??1CScriptThing@@UAE@XZ;
//   the pointee is CScriptThing, whose slot 75 IsAlive the inline alive test calls)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EEB7B0, length 1272 bytes (+ int3 padding), no EH frame.
// Callees: CScriptThing copy ctor 0x004ABE90 / dtor 0x004AA840 / IsAlive 0x004AB130 (virtual slot 75, called directly here once and
//   expanded inline once), CScriptBase::SetPredicate 0x00CB7920 / IsActiveThreadTerminating 0x00CB7940, CBaseObject ctor 0x0099A380,
//   movie object dtor 0x006E7B80, CCharString 0x0099EBF0 / 0x0099EAE0, rand 0x00BFEB16, __ftol2 0x00BFEA70; CGameScriptInterface slots below.
//   Literals "" 0x0122D70E, "EXPRESSION_PICKLOCK" 0x0124F520, 1.0f 0x0122DED8, 100.0f 0x01230A08.
// Data: pGlobalScriptDef 0x0143E90C (as the landed HTGood/HTEvil boast rows); the picklock time float at +0x101C.
// Layout: engine/CExpression_PicklockScript.h (base CLevelScriptNoMasterBase, Game +0x40).
// Shape: the first lock-alive test is CScriptThing::IsAlive expanded inline (PImp_Data && PImp_Data->IsThingAlive(), the 0x004AB130 body);
//   the second is the direct call. The movie handle lives in an inner block so its dtor runs before the final DeactivateQuestLater.
// Naming wave 35: identity CScriptInfoManager::RegisterScripts 00cd52d0 stores Alloc 00eebd70 at 00cd9e79 with name "Expression_Picklock"; Alloc news + stores script vtable 012f56d0; PDB ?Alloc@CExpression_PicklockScript@NScript@@SIPAVCScriptBase@@; script vtable slot 2 (slot 1 pushes "Main" 0x012C2F94); PDB Main; refs=1; was CExpression_PicklockScript::Main (namespace spelling) (wave3/labels_alloc.tsv); PDB ?Main@CExpression_PicklockScript@NScript@@UAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CExpression_PicklockScript@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
// Re-port (agent DEF65, run mainsb; PRIORITY beh71; the form of the landed twin CExpression_StealScript::Main 0x00EEBDF0): the row-local class on
//   a local CScriptBase / CQuestScriptBase replaced by the shared engine/CExpression_PicklockScript.h (base CLevelScriptNoMasterBase, the first
//   LF_BCLASS in Ego_r.pdb and FableWin.pdb); the local CIsThingConscious, CScriptGameResourceObject* models and the three one-enumerator enums
//   replaced by the shared headers (MINIGAME_PICKLOCK 4, HERO_STAT_SKILL_STEALTH 5, OPINION_DEED_TYPE_CRIME_LOCKPICKING 4). The movie dtor is the
//   header's plain inline body: retail calls 0x006E7B80. Same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_compiler.h"
#include <stdlib.h>
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/EHeroTrainableStatType.h"
#include "engine/EOpinionDeedType.h"
#include "engine/EMiniGameType.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingConscious.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CExpression_PicklockScript.h"
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }

FABLE_FORCEINLINE bool IsThingHandleAlive(const CScriptThing& thing)
{
    return thing.PImp.Data != 0 && thing.PImp.Data->IsAlive();
}

// agentNF60: the local CScriptDef model named these members descriptively; engine/CScriptDef.h (Ego_r / FableWin names at the
//   retail offsets) names them: PicklockTime -> PicklockDurationSeconds (+0x101c).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)

void NScript::CExpression_PicklockScript::Main()
{
    {
        CIsThingConscious predicate(Game->GetHero());
        SetPredicate(predicate);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->SetQuestAsPersistent(Game->GetActiveQuestName(), false);
    CScriptThing chest = Game->GetHeroTargetedThing();
    if (!Game->IsEntityPickLockable(chest)) {
        if (IsActiveThreadTerminating())
            return;
        Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
        return;
    }
    if (Game->IsInMovieSequence()) {
        if (IsActiveThreadTerminating())
            return;
        Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
        return;
    }
    {
        CScriptGameResourceObjectMovieBase movie;
        Game->StartMovieSequence("", movie);
        Game->DisplayMiniGameInfo(true, MINIGAME_PICKLOCK);
        bool done = false;
        bool failed = false;
        float time = pGlobalScriptDef->PicklockDurationSeconds;
        time /= (Game->GetHeroStatLevel(HERO_STAT_SKILL_STEALTH) + 1.0f) / (Game->GetHeroStatMax(HERO_STAT_SKILL_STEALTH) + 1.0f);
        time *= Game->GetConstantFPS();
        long count = (long)time;
        long deed = Game->EntityPostOpinionDeedKeepSearchingForWitnesses(Game->GetHero(), OPINION_DEED_TYPE_CRIME_LOCKPICKING, chest);
        Game->StartSneaking();
        Game->EntitySetFacingAngleTowardsThing(Game->GetHero(), chest, true);
        float progress;
        while (!done) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
            if (!Game->IsDPadButtonHeldForExpression("EXPRESSION_PICKLOCK")) {
                if (IsActiveThreadTerminating())
                    return;
                done = true;
                failed = true;
            }
            if (Game->GetHero().MsgIsHitBy("")) {
                if (IsActiveThreadTerminating())
                    return;
                done = true;
                failed = true;
            }
            if (Game->IsDeedWitnessed(deed)) {
                if (IsActiveThreadTerminating())
                    return;
                done = true;
                failed = true;
            }
            progress = 1.0f - count / time;
            if (progress > 1.0f) {
                if (IsActiveThreadTerminating())
                    return;
                progress = 1.0f;
            }
            Game->UpdateMiniGameInfoBar(progress);
            if (IsThingHandleAlive(chest)) {
                if (IsActiveThreadTerminating())
                    return;
                if (progress >= 1.0f) {
                    if (IsActiveThreadTerminating())
                        return;
                    done = true;
                }
            } else {
                if (IsActiveThreadTerminating())
                    return;
                failed = true;
                done = true;
            }
            if (count > 0) {
                if (IsActiveThreadTerminating())
                    return;
                --count;
            }
        }
        if (IsActiveThreadTerminating())
            return;
        Game->RemoveOpinionDeedStillSearchingForWitnesses(Game->GetHero(), deed);
        Game->DisplayMiniGameInfo(false, MINIGAME_PICKLOCK);
        if (!failed) {
            if (IsActiveThreadTerminating())
                return;
            if (chest.IsAlive()) {
                if (IsActiveThreadTerminating())
                    return;
                if (rand() % 100 < progress * 100.0f) {
                    if (IsActiveThreadTerminating())
                        return;
                    Game->EntitySetAsPickLocked(chest);
                    Game->ChangeHeroMoralityDueToPicklock();
                }
            }
        }
    }
    Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
}