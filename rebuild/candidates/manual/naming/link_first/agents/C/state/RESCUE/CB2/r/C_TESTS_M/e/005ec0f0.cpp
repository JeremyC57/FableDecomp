// CTCTavernGame::EnterGame() -- start playing: enter (or leave on a pending quit) the game state, hide the hero in limbo, bind the hero's game player, close the hero's menu and the player GUI, and seed the bets and money from the hero's purse and the def's minimum bet
// Leaf: ?EnterGame@CTCTavernGame@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EC0F0, 373 bytes (plain `ret`); slot 29 of the vtable 0x012560BC (Ego_r, Ego_d, FableWin: public virtual).
// Account C (2026-12-27): this row's local CThing, CTCTavernGame, CTCGamePlayer, CTCHeroStats, CPlayer, CMainGameComponent and CPlayerGui are gone; every class comes from
//   its shared header. The call of 0x00437FF0 at 0x005EC214 is CPlayerGui::ClearTargetingHighlight (Ego_r.pdb, FableWin.pdb); it was called OpenGameUI here, a
//   name no PDB has. The earlier local names SetVisible (slot 28) and OpenGameUI are SetAsDrawable and ClearTargetingHighlight.
// Callees: CPlayerManager::GetMainPlayer 0x00449970; CPlayer::GetPControlledCreature 0x00487DC0; the hero's virtual SetAsDrawable (slot 28, +0x70);
//          CThing::SetInLimbo(bool) 0x004C8CF0; CDefClassBase::GetSubDef<CTavernGameDef> 0x005ED4A0 (GetDef expanded);
//          CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (GetTC expanded: TCI_GAME_PLAYER 0xD0, TCI_QUICK_ACCESS_MENU 0xF6);
//          CTCGamePlayer::SetGame 0x005EDC00; CTCQuickAccessMenu::Deactivate 0x00625920; CPlayerGui::Close(bool) 0x00438400 and
//          ClearTargetingHighlight 0x00437FF0; CTCTavernGame::GetHeroStats 0x005EB4B0; the def's slot 1; the virtual LeaveGame (slot 30).
// Globals: CTCAIScratchpad::QuitTavernGame 0x013BAE1C, CMainGameComponent::PMainGameComponent 0x013B86A0, CPlayerGui's PClass 0x013B8790.
// TU: Option S thin row of 0x005EB9E0 FrameUpdate, whose file holds SetState, SetStateAfterOK, SetStateAfterInstructions, FrameUpdate and EnterGame in address order as retail's does: SetState(ETGS_GREETING) is
//   the ordinary function 0x005E9B20, expanded by the compiler. Included below with no code of its own.
// CTCTavernGame::FrameUpdate() -- per-frame tavern game driver: while played, quit when the game master dies, keep the hero in the tavern-game player mode, quit when the owner's village is hostile or the hero was hit; then run the state machine (greeting, options, instructions, betting, new game / round, reaction, payout, farewell, timed wait), count the state timer down and mark the thing rendered
// Retail: Fable.exe (TLC, VC7.1) @ 0x005EB9E0, 1472 bytes: 1414 bytes of code, 2 pad bytes, the 14-entry jump table 0x005EBF68..0x005EBFA0.
//   Vtable 0x012560BC slot 9. Ego_r.pdb / FableWin.pdb ?FrameUpdate@CTCTavernGame@@UAEXXZ.
// Callees (all 58 retail call targets paired one-to-one with this object's relocations; data: PClass<CPlayerGui> 0x013B8790,
//   0x013BAE1C, ConstantFPS 0x01375550, "\n\n\n" 0x012560B0, "TAVERN_GAME_NEW_GAME" 0x01256098, 0.0f 0x0122DEDC, 1.0f 0x0122DED8):
//   CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::GetTC<T> via CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020,
//   CTCVillageMember::GetPVillage 0x007EE540, CTCBase::GetPlayerManager 0x00686D40, CPlayerManager::GetMainPlayer 0x00449970,
//   CPlayer::GetCurrentMode 0x00633BE0 / AddMode 0x006345C0, CTCTavernGame::PlayerHasBeenHit 0x005EB510, SetState 0x005E9B20,
//   GetSubDef<CTavernGameDef> 0x005ED4A0, GetText 0x005E9E70, GetTextWithNarrator 0x005EB3A0, SetStateAfterOK 0x005EB080,
//   SetStateAfterYesNoAlt 0x005EADC0, SetStateAfterInstructions 0x005EB180, SetStateAfterYesNo 0x005EAF30,
//   CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0 / ToWideString 0x0099E480, operator+(CWideString,CWideString) 0x0099BE70,
//   ~CWideString 0x0099B510, PlaySoundW 0x005EA950, CThing::SetAsRenderedThisFrame 0x004C7590; virtuals LeaveGame [+0x78] (inlined
//   SetState(47)), NewGame [+0x7C], NewRound [+0x80], EndRound [+0x84], QuitMidGame [+0x88], UpdateValues [+0xA0].
// Layout (shared retail models): CTCTavernGame (FABLE_RETAIL_CTCTAVERNGAME, sizeof 0xF0, Ego_r offsets: PGameMaster +0xD0),
//   CTavernGameDef (sizeof 0x1A4, Ego_r members), CTCOwnedEntity (POwner at the packed +0x0D: FABLE_RETAIL_CINTELLIGENTPOINTER),
//   CTCVillageMember, CTCVillage (LaggyLimbo +0xB3, IsEnemyBecauseOfCrime +0x7C), CPlayerGui (SubtitleRenderer +0x18,
//   DisplayingText at gui +0xFD), CMainGameComponent::ConstantFPS.
// Shape: SetState (0x005E9B20, not landed) is defined here as in retail's TU; /O2 inlines it at the constant-state sites, and
//   its quit-request branch maps the state to 47 (`state = 47`), which gives the retail `if (g) g = 0; LeaveGame()` tails.
//   The game-master check is an if/else (retail lays the dead-master quit after the hostile-village / hit quit). GetSubDef
//   <CTavernGameDef> is the landed 0x005ED4A0 body defined in this TU, so VC7.1 sees the def slot is not captured and reuses
//   it; the case 5 sound name is a named block local (GOTCHAS 313).
// Names: IS_THING_ALIVE<T> is the Ego_r template (`thing && !thing->IsDead()`, landed 0x008C6DB0 / 0x00836AD0). The state
//   numbers (1..14, 47) are the jump table's and the call sites' constants; their ETavernGameStates enumerator names are not
//   in the PDBs we have, so they stay numeric. EPlayerMode 26 likewise (no enumerator name proven). The quit flag
//   0x013BAE1C is CTCAIScratchpad::QuitTavernGame (Ego_d.pdb data symbol, see the naming line below).
// Coordinator fix (C32X, ruling R-LNK2005-HEADER, C32W form, 2026-12-11): the row defined GetSubDef<CTavernGameDef> as a strong
//   explicit specialization (COMDAT selection 1), so the includers that emit the shared header body as a pick-any COMDAT (landed
//   0x007D2FF0 CoinGolf FrameUpdate, Codex pass 32 row 0x007D00F0 ShoveHaPenny FrameUpdate, the owner 0x005ED4A0) gave LNK2005 in the
//   full-definer link. The same body now comes from engine/CDefClassBase_GetSubDef.h at the same point of the TU (still visible, still
//   out of line), and the object emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88). Was: a same-TU strong
//   `template <>` definition.
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_BRIBE
#define FABLE_RETAIL_CTCHEROSTATS_GETMONEY
#define FABLE_RETAIL_CTCQUICKACCESSMENU_DEACTIVATE
#define FABLE_RETAIL_CDRAWBETTINGHUD_PASS30
#define FABLE_RETAIL_CTCGAMEPLAYER_SETGAME
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CPLAYERGUI_SETFORCEALLOWSUBTITLE
#define FABLE_RETAIL_CPLAYERGUI_CLOSE
#define FABLE_RETAIL_CPLAYERGUI_LF5_FORWARDS
#define FABLE_RETAIL_CMAINGAMECOMPONENT_CUTSCENEFONT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_NGAMETEXT_GROUPENTRY
#include "engine/CTavernGameDef.h"
#include "engine/CDefinitionManager.h"
// GetSubDef<CTavernGameDef> 0x005ED4A0 (landed, same body): engine/CDefClassBase_GetSubDef.h defines the member template at this point, so
// its instantiation is visible here; VC7.1 keeps it out of line (its own retail row) and sees it does not capture the def slot.
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCTavernGame.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCOwnedEntity.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerGui.h"
#include "engine/CTCGamePlayer.h"
#include "engine/CTCQuickAccessMenu.h"
#include "engine/CTCHeroStats.h"
#include "engine/CThingPlayerCreature.h"
#include "fable_game.h"

// Naming (kit P2_AIS_2, 2026-12-18): 0x013BAE1C binds ?QuitTavernGame@CTCAIScratchpad@@2_NA (was the descriptive g_bTavernGameQuitRequested): Ego_d.pdb data symbol (one PDB name set,
//   owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FB00 / 0x0088FB10 write and read it); engine/CTCAIScratchpad.h declares
//   the static member under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/NGameText_CDataBank.h"
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/ThingAlive.h"

void CTCTavernGame::SetState(ETavernGameStates state)
{
    if (CTCAIScratchpad::QuitTavernGame) {
        CTCAIScratchpad::QuitTavernGame = false;
        state = (ETavernGameStates)47;
    }
    if (state == 5)
        GamePlayed = true;
    else if (state == 47) {
        LeaveGame();
        return;
    }
    PreviousTavernGameState = TavernGameState;
    TavernGameState = state;
}

void CTCTavernGame::SetStateAfterOK(CWideString text, CWideString ok_text, ETavernGameStates state)
{
    if (CTCAIScratchpad::QuitTavernGame) {
        CTCAIScratchpad::QuitTavernGame = false;
        LeaveGame();
        return;
    }
    {
        CCharString sound("TAVERN_GAME_OBJECT_SELECTION_CHANGE", -1);
        PlaySoundW(sound);
    }
    CPlayerGui::Get().GetSubtitleRenderer().SetText(CMainGameComponent::Get()->PeekCutSceneMainFont(), text, L"", ok_text, L"", 0xa2, 0.0f, false, true);
    YesState = state;
    NoState = ETGS_NONE;
    AltState = ETGS_NONE;
    SetState(ETGS_WAIT_FOR_OK);
}

void CTCTavernGame::SetStateAfterInstructions(unsigned long instructions, CWideString okText, ETavernGameStates state)
{
    if (CTCAIScratchpad::QuitTavernGame) {
        CTCAIScratchpad::QuitTavernGame = false;
        LeaveGame();
        return;
    }
    {
        CCharString sound("TAVERN_GAME_OBJECT_SELECTION_CHANGE");
        PlaySoundW(sound);
    }
    static CWideString no_text_entry(L"Missing text entry");
    const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
    CIVCountedPointer<const NGameText::CGroupEntry> group = bank.GetPGroupEntry(instructions, true);
    if (!group.IsNull()) {
        const CArray<long>& entries = group->Entries;
        for (const long* it = entries.begin(); it != entries.end(); ++it) {
            CIVCountedPointer<const NGameText::CTextEntry> entry = bank.GetPTextEntry(*it, true);
            CPlayerGui::Get().GetSubtitleRenderer().SetText(CMainGameComponent::Get()->PeekCutSceneMainFont(), entry->GetText(), L"",
                                                            okText, L"", 10, 0.0f, false, true);
        }
    }
    SetState(state);
}

void CTCTavernGame::FrameUpdate()
{
    if (IsBeingPlayed) {
        if (IS_THING_ALIVE(PGameMaster)) {
            CTCVillageMember* game_master_member;
            if (PGameMaster->GetTC(&game_master_member) && game_master_member)
                game_master_member->GetPVillage();
            CPlayer& player = GetPlayerManager().GetMainPlayer();
            if (!CPlayerGui::Get().GetSubtitleRenderer().IsDisplayingText() && player.GetCurrentMode() != (EPlayerMode)26)
                player.AddMode((EPlayerMode)26, false);
            CTCOwnedEntity* owned_entity;
            CTCVillageMember* village_member;
            if ((ParentThing->GetTC(&owned_entity) && owned_entity->GetPOwner() &&
                 owned_entity->GetPOwner()->GetTC(&village_member) && village_member->GetPVillage() &&
                 (village_member->GetPVillage()->LaggyLimbo || village_member->GetPVillage()->IsEnemyBecauseOfCrime)) ||
                PlayerHasBeenHit()) {
                SetState((ETavernGameStates)47);
                return;
            }
        } else {
            SetState((ETavernGameStates)47);
            return;
        }
    }
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    switch (TavernGameState) {
    case 1:
        SetStateAfterOK(GetTextWithNarrator(def->Greeting), GetText(def->GreetingForward), (ETavernGameStates)2);
        break;
    case 2:
        if (BaseBet > CurrentMoney)
            BaseBet = CurrentMoney == 0 ? def->MinBet : CurrentMoney;
        if (CurrentMoney > 0)
            SetStateAfterYesNoAlt(GetTextWithNarrator(GamePlayed ? def->OptionsSubsequent : def->OptionsInitial),
                                  GetText(def->OptionsForward), (ETavernGameStates)4, GetText(def->OptionsBack), (ETavernGameStates)10,
                                  GetText(def->OptionsAlternative), (ETavernGameStates)3);
        else
            SetStateAfterOK(GetTextWithNarrator(def->NoMoney), GetText(def->OptionsBack), (ETavernGameStates)10);
        break;
    case 3:
        SetStateAfterInstructions(def->InstructionsPC, GetText(def->Continue), (ETavernGameStates)2);
        break;
    case 4:
        SetStateAfterYesNo(GetTextWithNarrator(def->Betting) + CCharString("\n\n\n").ToWideString(), GetText(def->BettingForward),
                           (ETavernGameStates)5, GetText(def->BettingBack), (ETavernGameStates)2);
        break;
    case 5:
        {
            CCharString sound("TAVERN_GAME_NEW_GAME");
            PlaySoundW(sound);
        }
        NewGame();
        break;
    case 7:
        NewRound();
        break;
    case 6:
        EndRound();
        break;
    case 8: {
        unsigned long reaction = Draw ? def->ReactionDraw
                               : GameWon ? (NewBestScore ? def->ReactionWinNewBestScore : def->ReactionWin)
                               : def->ReactionLose;
        SetStateAfterOK(GetTextWithNarrator(reaction), GetText(def->ReactionForward), (ETavernGameStates)9);
        break;
    }
    case 9: {
        bool prize_given = HasPrizeBeenGiven;
        if (UpdateValues()) {
            if (prize_given != HasPrizeBeenGiven)
                SetStateAfterOK(GetText(def->PrizeGiven), GetText(def->ReactionForward), (ETavernGameStates)12);
            else
                SetStateAfterOK(GetText(def->ClickToContinue), GetText(def->ReactionForward), (ETavernGameStates)2);
        } else
            SetState((ETavernGameStates)2);
        break;
    }
    case 10:
        SetStateAfterOK(GetTextWithNarrator(GamePlayed ? def->FarewellSubsequent : def->FarewellInitial), GetText(def->FarewellForward),
                        (ETavernGameStates)47);
        break;
    case 14:
        if (StateTimer <= 0.0f)
            SetState(NextTavernGameState);
        break;
    case 11:
        QuitMidGame();
        break;
    case 12:
        SetState((ETavernGameStates)2);
        break;
    }
    if (StateTimer > 0.0f)
        StateTimer -= 1.0f / CMainGameComponent::GetConstantFPS();
    ParentThing->SetAsRenderedThisFrame(4);
}

void CTCTavernGame::EnterGame()
{
    IsBeingPlayed = true;
    SetState(ETGS_GREETING);
    GamePlayed = false;
    GameFinished = false;
    GameWon = false;
    CThing* hero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    hero->SetAsDrawable(false);
    hero->SetInLimbo(true);
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    {
        CTCGamePlayer* gamePlayer;
        hero->GetTC(&gamePlayer);
        gamePlayer->SetGame(this);
    }
    {
        CTCQuickAccessMenu* menu;
        hero->GetTC(&menu);
        menu->Deactivate();
    }
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().Close(false);
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().SetForceAllowSubtitleToRender(true);
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().ClearTargetingHighlight();
    TotalWinnings = 0;
    {
        CTCHeroStats* stats;
        GetHeroStats(&stats);
        if (BaseBet < stats->GetMoney())
            BaseBet = stats->GetMoney();
        LastBet = def->MinBet;
        CurrentMoney = stats->GetMoney();
        NumConsecutiveRoundsWon = 0;
    }
}