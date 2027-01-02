// SetSupportLevel(unsigned long dwImeLevel) -- DXUT ImeUi.cpp: accept IME support level 2 or 3 (always 3 for Korean), cancel the current composition and recompute the composition colours
// Shape: a file static of ImeUi.cpp; VC7.1 picks the private register convention of Fable.exe itself. SetSupportLevel: dwImeLevel in EAX.
// Leaf: ?SetSupportLevel@@YIXK@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB2D90, 50 bytes. File-static in ImeUi.cpp (FableWin.pdb
// "SetSupportLevel"). The manifest label "ImeUI_OnModeChange" is descriptive.
// Callees: ImeUi_FinalizeString @ 0x00CB2C60 (bSend = false), SetCompStringColor @ 0x00CB2D20 (tail `jmp`).
// Globals: g_hklCurrent 0x0143E8B8, g_dwIMELevel 0x0143CD1C.
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
