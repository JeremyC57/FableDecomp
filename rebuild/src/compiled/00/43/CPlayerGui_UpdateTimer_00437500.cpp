// CPlayerGui::UpdateTimer(set, opening_time, closing_time, mode, timer) const -- step one fade timer by the time since the last rendered frame and end the opening or closing
// Leaf: ?UpdateTimer@CPlayerGui@@ABEXABVCInterpolationInfoSet@CInterpolationInfo@@MMAAW4EPlayerGuiMode@@AAM@Z
// Name: Ego_r.pdb and FableWin.pdb, private const. The body does not use `this`; its only caller, RenderUpdateGuiTimers 0x004387F0, sets ecx to the CPlayerGui
//   before each call (0x00438816, 0x00438885).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00437500, 106 bytes, `ret 14h`. No callees.
// Shape: a switch over the two moving modes (`sub eax,2 ; je ; dec eax ; jne`), then the clamp: at or below 0.0f (0x0122DEDC) the mode is closed and the timer 0,
//   at or above 1.0f (0x0122DED8) the mode is open and the timer 1.
// Unit: written in the file of CPlayerGui::PeekGuiDef (0x00438570); both PDBs have the two functions in player_gui.obj.
#include "../src/compiled/00/43/CPlayerGui_PeekGuiDef_00438570.cpp"
