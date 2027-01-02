// DrawCaret(unsigned long x, unsigned long y, unsigned long height) -- DXUT ImeUi.cpp: when the caret blink is on, draw it as a caretWidth-wide rectangle through ImeUiCallback_DrawRect
// Shape: a file static of ImeUi.cpp; VC7.1 picks the private register convention of Fable.exe itself. DrawCaret: x in ECX, y in ESI, height in EBX.
// Leaf: ?DrawCaret@@YIXKKK@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB2820, 50 bytes (+ int3 padding). File-static in ImeUi.cpp
// (FableWin.pdb "DrawCaret"); callers 0x00CB3C4D / 0x00CB3CD7. The manifest label "Graphics_DrawRectConditional" is
// descriptive.
// Callee: the ImeUiCallback_DrawRect pointer 0x0143CD64 (no convention in this SDK drop: /Gr __fastcall, x1/y1 in
// ecx/edx).
// Shape: the 2004/2005 SDK body has no `&& ImeUiCallback_DrawRect` test; caretWidth/caretYMargin are read as one
// dword (`movzx dl/dh`).
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
