// SetCompStringColor() -- DXUT ImeUi.cpp: rebuild the five composition-string colours from the skin, opaque at IME level 2 and with the skin's composition translucence otherwise
// Leaf: ?SetCompStringColor@@YIXXZ
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB2D20, 97 bytes (+ int3 padding). No arguments (file-static in
// ImeUi.cpp, FableWin.pdb "SetCompStringColor"). The manifest label is right.
// Globals: g_dwIMELevel 0x0143CD1C, gSkinIME 0x013AC708 (compColorInput.. +0x20..+0x30, compTranslucence +0x34),
// gSkinCompStr 0x0143CD08.
// Shape: the DXUT body verbatim (`(DWORD)gSkinIME.compTranslucence << 24` is `movzx ; shl 18h`).
// Model: DXUT ImeUi.cpp (DirectX SDK "ImeUi" IME library, UNICODE build) as linked into Fable.exe; FableWin.pdb
// names its functions (`?ImeUi_*@@YI...` = __fastcall: the game TU is /Gr, so every plain function and function-
// pointer type defaults to __fastcall, while the WINAPI ones stay __stdcall). The imm32 calls go through
// the linker import thunks (not dllimport).
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
