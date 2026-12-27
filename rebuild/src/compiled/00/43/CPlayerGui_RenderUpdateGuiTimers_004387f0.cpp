// CPlayerGui::RenderUpdateGuiTimers(set) const -- advance the open/close fade timers of the GUI itself, of the seven stat bars (money, renown, morality, experience, crime, stat updates, auto pickups) and of the quest info (plus its mini-mode timer, always opening while the mini mode is on)
// Leaf: ?RenderUpdateGuiTimers@CPlayerGui@@ABEXABVCInterpolationInfoSet@CInterpolationInfo@@@Z
// Name: Ego_r.pdb and FableWin.pdb, private const; the landed caller 0x00439070 CPlayerGui::DrawPreparePrimitivesForEngine already calls it so.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004387F0, 406 bytes, `ret 4`. Callees: CPlayerGui::UpdateTimer 0x00437500, CCharString(const char*, long) 0x0099EBF0 /
//   ~CCharString 0x0099EAE0, CGameDefinitionManager::Get 0x0044C6B0, CDefinitionManager::GetDef<CPlayerGuiDef> 0x0043FF30.
// Data: CPlayerGui::PGuiDef 0x013B878C, "PLAYER_GUI_PC" 0x0123173C. Def members (Ego_r.pdb): SecondsForStatsBarsToAppear +0x4E4,
//   SecondsForStatsBarsToDisappear +0x4F0, QuestInfoSecondsToScroll +0x584.
// Shape: the definition through PeekGuiDef, expanded; the two stat-bar times are float locals; the mini-mode call passes a local mode set to PLAYER_GUI_OPENING.
// Unit: written in the file of CPlayerGui::PeekGuiDef (0x00438570); both PDBs have the two functions in player_gui.obj.
#include "../src/compiled/00/43/CPlayerGui_PeekGuiDef_00438570.cpp"
