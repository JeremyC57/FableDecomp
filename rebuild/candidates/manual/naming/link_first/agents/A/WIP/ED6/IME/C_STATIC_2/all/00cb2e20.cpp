// ImeUi_SetAppearance(const IMEUI_APPEARANCE* pia) -- DXUT ImeUi.cpp: copy the caller's IME skin, strip the alpha byte of the symbol and composition colours, and recompute the composition colours
// Leaf: ?ImeUi_SetAppearance@@YIXPBUIMEUI_APPEARANCE@@@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB2E20, 81 bytes. __fastcall (pia in ecx); FableWin.pdb
// ?ImeUi_SetAppearance@@YIXPBUIMEUI_APPEARANCE@@@Z. The manifest label "SetCurrentInterpolateInfo" is propagated.
// Callee: SetCompStringColor @ 0x00CB2D20 (tail `jmp`).
// Globals: g_bInitialized 0x0143E8AE, gSkinIME 0x013AC708.
// Shape: the DXUT body verbatim -- the struct copy is `rep movsd` x0x10, each `&= 0xffffff` is a byte store of 0
// to the colour's top byte (sharing the zero eax of the two early-out tests).
// Model: DXUT ImeUi.cpp (DirectX SDK "ImeUi" IME library, UNICODE build) as linked into Fable.exe; FableWin.pdb
// names its functions (`?ImeUi_*@@YI...` = __fastcall: the game TU is /Gr, so every plain function and function-
// pointer type defaults to __fastcall, while the WINAPI ones stay __stdcall). The imm32 calls go through
// the linker import thunks (not dllimport).
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
