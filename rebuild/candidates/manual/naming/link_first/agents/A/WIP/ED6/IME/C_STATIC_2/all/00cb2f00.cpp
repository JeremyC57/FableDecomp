// _PumpMessage() -- DXUT ImeUi.cpp: drain the thread's message queue (PeekMessage/GetMessage/TranslateMessage/DispatchMessage), posting WM_QUIT again when GetMessage returns 0
// Leaf: ?_PumpMessage@@YIXXZ
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB2F00, 127 bytes. No arguments (file-static in ImeUi.cpp,
// FableWin.pdb "_PumpMessage"; external in the unit, since nothing calls it there). The manifest label "ProcessAllMessages" is
// descriptive.
// Callees: user32 PeekMessageA / GetMessageA / TranslateMessage / DispatchMessageA / PostQuitMessage (IAT 0x014403D4 /
// 0x014403CC / 0x0144036C / 0x014403D0 / 0x014403C8; the four loop imports are cached in esi/ebp/edi/ebx).
// Shape: the DXUT body verbatim (MSG is 0x1c bytes, PM_NOREMOVE = 0).
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
