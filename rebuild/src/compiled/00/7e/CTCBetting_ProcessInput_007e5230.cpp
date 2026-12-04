// Leaf: ?ProcessInput@CTCBetting@@UAEXABVCInputEvent@@AAVCProcessedInput@@PAVCInputProcessBetting@@@Z
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SERVERFRAME_OUTOFLINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#include "engine/EGameAction.h"
#define FABLE_RETAIL_BETTING_PROCESS_INPUT
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CINPUTPROCESSGAMEBASE_ISEVENTBUTTON
#define FABLE_RETAIL_INPUTPROCESS_GAMEACTIONS
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CPROCESSEDINPUT
#define FABLE_RETAIL_CPROCESSEDINPUT_PERFORMED
#define FABLE_RETAIL_CINPUTEVENT
#define FABLE_RETAIL_KEYBOARD_MAINTAINED_TIME_PASS30
#define FABLE_RETAIL_CMAINGAMECOMPONENT_CURRENT_SERVER_FRAME
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_CLEAR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_BRIBE
#define FABLE_RETAIL_CTCHEROSTATS_GETMONEY
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PEEKPLAYER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CBETTINGDEF
#define FABLE_RETAIL_CTCBETTING
#define FABLE_RETAIL_CTCAISCRATCHPAD_BETTING
#include "fable_string.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCHeroStats.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCBetting.h"
#include "engine/CBettingDef.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCAIScratchpad.h"

// Original GetHeroStats0279ae70 uses the const player-manager accessor and GetTC.
inline void CTCBetting::GetHeroStats(CTCHeroStats** ptc_hero_stats)
{
 CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().GetPControlledCreature()->GetTC(ptc_hero_stats);
}
// Original 007E5820 specialization, from the same betting module.
#include "engine/CDefinitionManager.h"
template<class T>
#ifdef _MSC_VER
__declspec(noinline)
#endif
bool CDefClassBase::GetSubDef(CDefPointer<const T>* def) const
{
    const CSubDefInfo* info = GetPSubDefInfo(T::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> subdef = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        def->SetDynamicCast(subdef);
        return true;
    }
    return false;
}
#include "engine/CInputProcessBetting.h"
#include "engine/CInputEvent.h"
#include "engine/CProcessedInput.h"
#include "engine/CPlayerGui.h"
#include "engine/C2DVector.h"

namespace {
long BET_CHANGE_FIRST_DELAY = 6;
long BET_CHANGE_REPEAT_DELAY_1 = 2;
long BET_CHANGE_REPEAT_DELAY_2 = 1;
long BET_CHANGE_INCREASE = 30;
}
void CTCBetting::ProcessInput(const CInputEvent& event, CProcessedInput& processed, CInputProcessBetting* input)
{
    CTCHeroStats* stats = 0;
    GetHeroStats(&stats);
    CDefPointer<const CBettingDef> def;
    if (CTCAIScratchpad::BettingActive && GetParentThing().PeekBaseDef().GetSubDef(&def)) {
    C2DVector stick;
    if (input->GetControlMovementFromGameActionEvent(GAME_ACTION_BETTING, event, stick) && FrameToStart <= CMainGameComponent::Get()->GetCurrentServerFrame()
        && event.GetType() == IE_KEY_HELD) {
        long held = CMainGameComponent::Get()->GetCurrentServerFrame() - FrameBetChangeStarted;
        bool change = false;
        if (FrameBetWasLastChanged == CMainGameComponent::Get()->GetCurrentServerFrame() - 1) {
            held -= BET_CHANGE_FIRST_DELAY;
            if ((held >= 0 && held % BET_CHANGE_REPEAT_DELAY_1 == 0) || (held >= BET_CHANGE_FIRST_DELAY && held % BET_CHANGE_REPEAT_DELAY_2 == 0))
                change = true;
            if (held != 0 && held % BET_CHANGE_INCREASE == 0)
                Mult *= 2;
        } else {
            FrameBetChangeStarted = CMainGameComponent::Get()->GetCurrentServerFrame();
            change = true;
            Mult = 1;
        }
        if (stick.Y > 0.2f) {
            FrameBetWasLastChanged = CMainGameComponent::Get()->GetCurrentServerFrame();
            if ((CTCAIScratchpad::BettingAmount < def->MaxBet || def->MaxBet == 0) && change && CTCAIScratchpad::BettingAmount < stats->GetMoney()) {
                PlaySoundW("TAVERN_GAME_BET_INCREMENT");
                CTCAIScratchpad::BettingAmount += def->BetIncrement * Mult;
            }
            processed.SetAsPerformedEvent();
        } else if (stick.Y < -0.2f) {
            FrameBetWasLastChanged = CMainGameComponent::Get()->GetCurrentServerFrame();
            if (CTCAIScratchpad::BettingAmount != def->MinBet && change) {
                PlaySoundW("TAVERN_GAME_BET_DECREMENT");
                CTCAIScratchpad::BettingAmount -= def->BetIncrement * Mult;
                if (CTCAIScratchpad::BettingAmount < def->MinBet)
                    CTCAIScratchpad::BettingAmount = def->MinBet;
            }
            processed.SetAsPerformedEvent();
        }
        if (stick.X < -0.2f)
            CTCAIScratchpad::BettingAmount = 1;
        else if (stick.X > 0.2f)
            CTCAIScratchpad::BettingAmount = PreviousDonation;
        if (CTCAIScratchpad::BettingAmount > stats->GetMoney())
            CTCAIScratchpad::BettingAmount = stats->GetMoney();
    }
    if (input->IsEventButtonPressed(event)) {
        if (input->IsEventGameAction(GAME_ACTION_ANSWER_QUESTION_YES, event)) {
            CPlayerGui::Get().GetSubtitleRenderer().Clear(false);
            processed.SetAsPerformedEvent();
            CTCAIScratchpad::BettingActive = false;
            CTCAIScratchpad::BettingAccept = true;
            PreviousDonation = CTCAIScratchpad::BettingAmount;
        } else if (input->IsEventGameAction(GAME_ACTION_ANSWER_QUESTION_NO, event)) {
            CPlayerGui::Get().GetSubtitleRenderer().Clear(false);
            processed.SetAsPerformedEvent();
            CTCAIScratchpad::BettingActive = false;
            CTCAIScratchpad::BettingAccept = false;
        }
    }
    }
}
