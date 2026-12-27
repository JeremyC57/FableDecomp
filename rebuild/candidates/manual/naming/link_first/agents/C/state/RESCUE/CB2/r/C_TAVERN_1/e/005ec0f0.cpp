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
#include "../src/compiled/00/5e/CTCTavernGame_FrameUpdate_005eb9e0.cpp"
