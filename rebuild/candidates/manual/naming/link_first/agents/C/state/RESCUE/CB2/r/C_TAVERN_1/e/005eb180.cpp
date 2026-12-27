// CTCTavernGame::SetStateAfterInstructions(unsigned long instructions, CWideString okText, ETavernGameStates state) -- play the selection sound, show every text of the instruction group as an OK subtitle, then move to the requested state (or leave the game when a quit is pending)
// Leaf: ?SetStateAfterInstructions@CTCTavernGame@@IAEXKVCWideString@@W4ETavernGameStates@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005EB180, 536 bytes, thiscall `ret 0Ch` (the CWideString argument is destroyed here).
//   Ego_r.pdb ?SetStateAfterInstructions@CTCTavernGame@@IAEXKVCWideString@@W4ETavernGameStates@1@@Z (protected); the function-local
//   static is Ego_r's `CTCTavernGame::SetStateAfterInstructions'::`5'::`dynamic atexit destructor for 'no_text_entry''.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, PlaySoundW 0x005EA950, CWideString(const wchar_t*)
//   0x0099B6B0 / ~CWideString 0x0099B510, atexit 0x004012BC (no_text_entry 0x013B8C50, guard 0x013B8C54),
//   NGameText::CDataBank::GetPGroupEntry 0x009C8890 / GetPTextEntry 0x009C9070, NGameText::CTextEntry::GetText 0x009C7A40,
//   CSubtitleRenderer::SetText (four texts) 0x00492F69; virtual LeaveGame (slot 30, +0x78), also through the inline SetState.
// Data: the quit-request flag 0x013BAE1C, CMainGameComponent::PMainGameComponent 0x013B86A0 (PTextBank +0x14, PCutSceneMainFont
//   +0x1614C), CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass 0x013B8790 (SubtitleRenderer +0x18).
// Shape: SetState (0x005E9B20) stands in the same file, as in retail's, and expands at the tail (quit -> LeaveGame, state 5 -> GamePlayed, state 47 -> LeaveGame, else the
//   previous / current state stores).
// TU: Option S thin row of 0x005EB9E0 FrameUpdate, whose file holds SetState, SetStateAfterOK, SetStateAfterInstructions, FrameUpdate and EnterGame in address order. Included
//   below with no code of its own; that file also defines the function-local static no_text_entry and its exit destructor 0x01229150.
// Pick-any: ?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ (home 0x00485033), a speed-mode copy of the unit that nothing calls; the landed 0x005EB9E0 emits the same one.
// Pick-any: ??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ (home 0x0048550C), a speed-mode copy of the unit that nothing calls; the landed 0x005EB9E0 emits the same one.
#include "../src/compiled/00/5e/CTCTavernGame_FrameUpdate_005eb9e0.cpp"
