// ImeUi_SetCompStringAppearance(CImeUiFont_Base* pFont, unsigned long color, const RECT* prc) -- DXUT ImeUi.cpp: remember the composition-string font and margins, and take the candidate/composition text colours from the skin (or `color` when the skin leaves them 0)
// Leaf: ?ImeUi_SetCompStringAppearance@@YIXPAVCImeUiFont_Base@@KPBUtagRECT@@@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB2880, 96 bytes. __fastcall (pFont ecx, color edx, prc on the
// stack, `ret 4`); the FableWin.pdb name is ?ImeUi_SetCompStringAppearance@@YIXPAVCImeUiFont_Base@@KPBUtagRECT@@@Z.
// The manifest label is right.
// Globals: g_bInitialized 0x0143E8AE, g_CaretInfo 0x0143CD2C (pFont +8, colorComp +0x0c, colorCand +0x10,
// margins +0x14), gSkinIME 0x013AC708 (candColorText +0x1c, compColorText +0x38).
// Shape: the DXUT body verbatim; each `if (0 == skin) colour = color; else colour = skin;` becomes a store of color
// followed by a conditional store of the skin value.
// Model: DXUT ImeUi.cpp (DirectX SDK "ImeUi" IME library, UNICODE build) as linked into Fable.exe; FableWin.pdb
// names its functions (`?ImeUi_*@@YI...` = __fastcall: the game TU is /Gr, so every plain function and function-
// pointer type defaults to __fastcall, while the WINAPI ones stay __stdcall). The imm32 calls go through
// the linker import thunks (not dllimport).
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
