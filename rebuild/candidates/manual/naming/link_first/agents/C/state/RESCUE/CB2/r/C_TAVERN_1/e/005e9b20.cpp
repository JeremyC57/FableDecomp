// CTCTavernGame::SetState(ETavernGameStates state) -- change the tavern game's state: a pending quit request turns any new state into the quit state 47; state 5
//   marks the game as played; 47 leaves the game (virtual LeaveGame) without storing.
// Leaf: ?SetState@CTCTavernGame@@QAEXW4ETavernGameStates@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E9B20, 74 bytes, thiscall, `ret 4`. Name and signature: Ego_r.pdb, FableWin.pdb.
// Callees: virtual LeaveGame [+0x78] (vtable slot 30, 0x005EC650). Data: CTCAIScratchpad::QuitTavernGame 0x013BAE1C.
// TU: Option S thin row of 0x005EB9E0 FrameUpdate, whose file holds SetState, SetStateAfterOK, SetStateAfterInstructions, FrameUpdate and EnterGame in address order as retail's does; the compiler expands SetState
//   there at the constant states. This row had its own copy of the body, a second strong definition beside that file's. Included below with no code of its own.
// Pick-any: ?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ (home 0x00485033), a speed-mode copy of the unit that nothing calls; the landed 0x005EB9E0 emits the same one.
// Pick-any: ??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ (home 0x0048550C), a speed-mode copy of the unit that nothing calls; the landed 0x005EB9E0 emits the same one.
#include "../src/compiled/00/5e/CTCTavernGame_FrameUpdate_005eb9e0.cpp"
