// CTCTavernGame::SetStateAfterOK(CWideString text, CWideString ok_text, ETavernGameStates state) -- play the selection-change sound, show an OK subtitle prompt, remember
//   the state to enter on OK and enter ETGS_WAIT_FOR_OK
// Leaf: ?SetStateAfterOK@CTCTavernGame@@IAEXVCWideString@@0W4ETavernGameStates@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005EB080, 256 bytes, `ret 0Ch` (the two CWideString arguments are destroyed here). Name, signature and access (protected): Ego_r.pdb,
//   Ego_d.pdb. The row had QAE and a plain long for the state.
// Callees: CCharString(const char*, long) 0x0099EBF0 ("TAVERN_GAME_OBJECT_SELECTION_CHANGE" 0x0125603C), CTCTavernGame::PlaySoundW 0x005EA950, ~CCharString 0x0099EAE0,
//   CWideString(const wchar_t*) 0x0099B6B0 (L"" 0x0122D70C), CSubtitleRenderer::SetText 0x00492F69, ~CWideString 0x0099B510 (x4), the virtual LeaveGame (slot 30).
// Data: CTCAIScratchpad::QuitTavernGame 0x013BAE1C, CPlayerGui's PClass 0x013B8790, CMainGameComponent::PMainGameComponent 0x013B86A0.
// Shape: the quit test runs before the prompt and again inside the expanded SetState(ETGS_WAIT_FOR_OK); VC7.1 merges the two equal exits into the first block.
// TU: Option S thin row of 0x005EB9E0 FrameUpdate, whose file holds SetState, SetStateAfterOK, SetStateAfterInstructions, FrameUpdate and EnterGame in address order as retail's does. Its local
//   classes are gone. Included below with no code of its own.
// Pick-any: ?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ (home 0x00485033), a speed-mode copy of the unit that nothing calls; the landed 0x005EB9E0 emits the same one.
// Pick-any: ??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ (home 0x0048550C), a speed-mode copy of the unit that nothing calls; the landed 0x005EB9E0 emits the same one.
#include "../src/compiled/00/5e/CTCTavernGame_FrameUpdate_005eb9e0.cpp"
