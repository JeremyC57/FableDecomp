// CheckToggleState() -- DXUT ImeUi.cpp: refresh the input locale, decide whether a (Chinese) IME is active and read its conversion/open status into g_dwState (ON / ENGLISH / OFF)
// Leaf: ?CheckToggleState@@YIXXZ
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB47C0, 216 bytes (+ int3 padding). No arguments (file-static in
// ImeUi.cpp, FableWin.pdb "CheckToggleState"). The manifest label
// "ImeUi_QueryInputStatus" is descriptive.
// Callees: CheckInputLocale @ 0x00CB37A0 (no arguments), imm32 ImmIsIME / ImmGetContext / ImmGetConversionStatus /
// ImmGetOpenStatus / ImmReleaseContext (import thunks 0x00CB5558 / 0x00CB5540 / 0x00CB5552 / 0x00CB554C / 0x00CB5534).
// Globals: g_hklCurrent 0x0143E8B8, the IME flag 0x0143CD28 (written here and re-read after ImmGetContext, so a
// static, not a local -- descriptive name g_bIme), g_bChineseIME 0x0143CD29, g_hwndCurr 0x0143CF0C, g_dwState
// 0x0143E8B0.
// Shape: the 2004/2005 SDK body (no UI-less branch, bIme = ImmIsIME() != 0 without the TIP hack); the ternaries
// become `and dl,1 ; neg ; sbb ; add 2` and a store pair around the open-status test.
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
