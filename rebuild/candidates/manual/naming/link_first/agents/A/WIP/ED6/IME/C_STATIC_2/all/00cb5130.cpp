// ImeUi_EnableIme(bool bEnable) -- DXUT ImeUi.cpp: attach (or detach) the original input context to the main window, record the enabled flag and refresh the toggle state when enabling
// Leaf: ?ImeUi_EnableIme@@YIX_N@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB5130, 80 bytes. __fastcall (bEnable in cl); FableWin.pdb
// ?ImeUi_EnableIme@@YIX_N@Z. The manifest label is right.
// Callees: imm32 ImmAssociateContext (import thunk 0x00CB5564), CheckToggleState @ 0x00CB47C0 (tail `jmp`).
// Globals: g_bInitialized 0x0143E8AE, g_hwndCurr 0x0143CF0C, g_bDisableImeCompletely 0x0143E89C (a DWORD),
// g_hwndMain 0x0143E510, g_himcOrg 0x0143E634, g_bImeEnabled 0x0143E890.
// Shape: the 2004/2005 SDK body (no TSF EnableUiUpdates call); `bEnable ? g_himcOrg : NULL` is `neg ; sbb ; and`.
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
