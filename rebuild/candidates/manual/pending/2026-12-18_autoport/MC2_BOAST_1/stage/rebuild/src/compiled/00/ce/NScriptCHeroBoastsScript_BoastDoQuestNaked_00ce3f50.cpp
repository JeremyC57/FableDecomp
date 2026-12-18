// NScript::CHeroBoastsScript::BoastDoQuestNaked(CCharString) 0x00CE3F50: the boast 1 watch thread (missing-code kit MC2_BOAST_1; new manifest row)
// Identity (proven, two sources): Ego_r.pdb and FableWin.pdb `?BoastDoQuestNaked@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z`;
//   CHeroBoastsScript::ControlNewBoast 0x00CE1C90 stores this address (0x00CE1D64, the row's only reference) in the
//   CSpawnedFunc1<CHeroBoastsScript, CCharString> it builds for boast 1, next to the thread-name literal "BoastDoQuestNaked" 0x012C3BA4.
//   reloc_bindings.tsv already binds that symbol at 0x00CE3F50 from 0x00CE1C90 (no table change).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, ~CCharString 0x0099EAE0, CCharString(const char*, long) 0x0099EBF0;
//   CGameScriptInterfaceBase (vtable 0x01260F0C) slots 7 NewScriptFrame (+0x1C); 28 MsgOnQuestCompletedBeforeScreenShown (+0x70); 29 MsgOnQuestFailedBeforeScreenShown (+0x74); 40 MsgIsGameInfoClickedPast (+0xA0); 70 GetHero (+0x118); 115 DisplayGameInfo (+0x1CC); 188 IsHeroNaked (+0x2F0); 189 RemoveHeroClothing (+0x2F4); 305 SetBoastAsFailed (+0x4C4); 306 SetBoastAsCompleted (+0x4C8); 398 CancelUsingAbility (+0x638).
//   CScriptThing: MsgPerformedSpecialAbility (CScriptThing slot 37, +0x94)
//   Literal TEXT_QST_BOAST_STATE_FAILED_NAKED.
// Layout: retail NScript headers (FABLE_RETAIL_NSCRIPT: CLevelScriptBase<CQ_SunnyvaleMasterData> = CScriptBase 0x40, Game +0x40,
//   MasterScriptData +0x44); the shared engine/CQ_SunnyvaleMasterData.h (Ego_r TPI 0x11e3a) gives no field this thread reads.
// Shape: the sibling boast threads' rotated watch loop (landed 0x00CE5050 BoastBreakSiegeNoAssistance); every report is guarded by
//   a fresh IsActiveThreadTerminating() and the by-value quest name is destroyed on each exit.
// Leaf: ?BoastDoQuestNaked@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26     // the real EHeroAbility enumerators (Ego_r enum 0x289a)
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"

namespace NScript {

enum { BOAST_DO_QUEST_NAKED = 1 };

class CHeroBoastsScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    void BoastDoQuestNaked(CCharString questName);
};

void CHeroBoastsScript::BoastDoQuestNaked(CCharString questName)
{
    Game->RemoveHeroClothing();
    Game->CancelUsingAbility(HERO_ABILITY_PHYSICAL_SHIELD_SPELL);
    while (!IsActiveThreadTerminating()) {
        if (!Game->IsHeroNaked() || Game->MsgOnQuestFailedBeforeScreenShown(questName) ||
            Game->GetHero().MsgPerformedSpecialAbility(HERO_ABILITY_PHYSICAL_SHIELD_SPELL)) {
            if (IsActiveThreadTerminating())
                return;
            if (!Game->MsgOnQuestFailedBeforeScreenShown(questName)) {
                if (IsActiveThreadTerminating())
                    return;
                Game->DisplayGameInfo("TEXT_QST_BOAST_STATE_FAILED_NAKED");
                while (!Game->MsgIsGameInfoClickedPast()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (IsActiveThreadTerminating())
                    return;
            }
            Game->SetBoastAsFailed(BOAST_DO_QUEST_NAKED, questName);
            return;
        }
        if (Game->MsgOnQuestCompletedBeforeScreenShown(questName)) {
            if (IsActiveThreadTerminating())
                return;
            Game->SetBoastAsCompleted(BOAST_DO_QUEST_NAKED, questName);
            return;
        }
        Game->NewScriptFrame();
    }
}
}   // namespace NScript
