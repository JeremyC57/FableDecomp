// NScript::CGlobal_OpenChestScript::Main() -- the global "open chest" quest script: if the hero is under player control and the last used target is an alive chest, either play the CHEST_OPEN_FAIL sound and show the locked message (not enough keys), or take scripted control of the hero, open the chest in a paused cutscene until it is open or cancelled (cancel/hit), wait for the reward when the chest had items, and re-draw the weapon the hero was wielding; then deactivate the quest
// Leaf: ?Main@CGlobal_OpenChestScript@NScript@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEC890, 1544 bytes, plain `ret`; quest-script Main.
// Callees: SetPredicate 0x00CB7920, IsActiveThreadTerminating 0x00CB7940, CScriptThing copy 0x004ABE90 / dtor 0x004AA840,
//   CCharString() 0x0099E4B0 / (const char*, long) 0x0099EBF0 / dtor 0x0099EAE0, scripted-thing handle ctor 0x007E72A0 /
//   ClearAllActionsIncludingLoopingAnimations 0x007E7410 / dtor 0x007E74D0, movie ctor 0x006E7B60 / dtor 0x006E7B80,
//   vector<CCharString> dtor 0x00414EA0; GameCalls slots 7, 8, 57, 58, 70, 183, 197, 198, 281, 290, 319, 370, 380, 383-385,
//   394, 416, 434, 435, 437, 438, 508, 509, 512, 588, 655, 689; CScriptThing slots 21, 42, 75 (IsAlive, inline).
// Layout: engine/CGlobal_OpenChestScript.h (base CLevelScriptNoMasterBase, Game +0x40).
// Naming wave 35: identity CScriptInfoManager::RegisterScripts 00cd52d0 stores Alloc 00eecea0 at 00cda176 with name "Global_OpenChest"; Alloc news + stores script vtable 012f5760; PDB ?Alloc@CGlobal_OpenChestScript@NScript@@SIPAVCScriptBase@@; script vtable slot 2 (slot 1 pushes "Main" 0x012C2F94); PDB Main; refs=1; was CGlobal_OpenChestScript::Main (namespace spelling) (wave3/labels_alloc.tsv); PDB ?Main@CGlobal_OpenChestScript@NScript@@UAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CGlobal_OpenChestScript@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
// Re-port (agent DEF65, run mainsb; PRIORITY beh71): the row-local class on a local CScriptBase / CQuestScriptBase replaced by the shared
//   engine/CGlobal_OpenChestScript.h (base CLevelScriptNoMasterBase, the first LF_BCLASS in Ego_r.pdb and FableWin.pdb); the local CCharString,
//   CScriptThing, CIsThingConscious, CScriptGameResourceObject*, CGameScriptInterface and std::vector<CCharString> models replaced by the shared
//   headers (scripted-thing constructor 0x007E72A0 / destructor 0x007E74D0, movie constructor 0x006E7B60 / destructor 0x006E7B80 and
//   ~vector<CCharString> 0x00414EA0 out of line: the _OUTOFLINE_ opt-ins). Same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/ECutsceneBehaviour.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingConscious.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGlobal_OpenChestScript.h"
inline bool CScriptThing::IsAlive() const { return PImp.Data && PImp.Data->IsAlive(); }
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }

void NScript::CGlobal_OpenChestScript::Main()
{
    {
        CIsThingConscious predicate(Game->GetHero());
        SetPredicate(predicate);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->SetQuestAsPersistent(Game->GetActiveQuestName(), false);
    if (Game->IsHeroControlledByPlayer()) {
        if (IsActiveThreadTerminating())
            return;
        CScriptThing chest = Game->GetMostRecentValidUsedTarget();
        if (chest.IsAlive()) {
            if (IsActiveThreadTerminating())
                return;
            CCharString keyName;
            long keysNeeded = Game->GetNumberOfKeysNeededToUnlockChest(chest, keyName);
            bool canOpen = true;
            if (keysNeeded > 0) {
                if (IsActiveThreadTerminating())
                    return;
                if (Game->GetNumberOfItemsOfTypeInInventory(keyName) < keysNeeded) {
                    if (IsActiveThreadTerminating())
                        return;
                    canOpen = false;
                }
            }
            if (canOpen) {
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
                bool wasMelee = Game->IsEntityWieldingMeleeWeapon(Game->GetHero());
                bool wasRanged = Game->IsEntityWieldingRangedWeapon(Game->GetHero());
                Game->SetToKeepHeroAbilitiesDuringCutscenes(true);
                Game->SetToDisplayTutorialsDuringCutscenes(true);
                hero.ClearAllActionsIncludingLoopingAnimations();
                CScriptGameResourceObjectMovieBase movie;
                Game->StartMovieSequence("", movie);
                Game->SetCutsceneMode(true, false);
                Game->EntitySetCutsceneBehaviour(chest, (ECutsceneBehaviour)2);
                Game->PauseAllEntities(true);
                std::vector<CCharString> items;
                Game->GetItemDefNamesFromContainer(chest, items);
                bool hadItems = !items.empty();
                bool cancelled = true;
                if (Game->OpenChest(chest, true)) {
                    if (IsActiveThreadTerminating())
                        return;
                    cancelled = Game->MsgOnChestOpeningCancelled();
                    while (!Game->IsChestOpen(chest) && !cancelled) {
                        Game->NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return;
                        cancelled = Game->MsgOnChestOpeningCancelled();
                        if (!cancelled) {
                            if (IsActiveThreadTerminating())
                                return;
                            cancelled = Game->GetHero().MsgIsHitBy("") || Game->GetHero().MsgIsHitByAnySpecialAbilityFrom("");
                        }
                    }
                    if (IsActiveThreadTerminating())
                        return;
                }
                Game->PauseAllEntities(false);
                Game->EntitySetCutsceneBehaviour(chest, (ECutsceneBehaviour)0);
                Game->SetCutsceneMode(false, true);
                Game->CameraDefault();
                if (hadItems && !cancelled) {
                    if (IsActiveThreadTerminating())
                        return;
                    CCharString giver;
                    while (!Game->MsgOnHeroRewardedWithItemsFrom(giver)) {
                        Game->NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return;
                    }
                    if (IsActiveThreadTerminating())
                        return;
                }
                Game->SetToKeepHeroAbilitiesDuringCutscenes(false);
                Game->SetToDisplayTutorialsDuringCutscenes(false);
                if (wasMelee) {
                    if (IsActiveThreadTerminating())
                        return;
                    Game->EntityUnsheatheMeleeWeapon(Game->GetHero(), false);
                } else if (wasRanged) {
                    if (IsActiveThreadTerminating())
                        return;
                    Game->EntityUnsheatheRangedWeapon(Game->GetHero(), false);
                }
            } else {
                if (IsActiveThreadTerminating())
                    return;
                Game->PlayCriteriaSoundOnThing(chest, "CHEST_OPEN_FAIL");
                Game->DisplayLockedChestMessage(chest);
            }
        }
    }
    Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
}