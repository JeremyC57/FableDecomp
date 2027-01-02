// ImeUi_FinalizeString(bool bSend) -- DXUT ImeUi.cpp: (non-reentrantly) optionally send the level-2 composition string to the app, then clear the composition data and cancel the IME composition and candidate list
// Leaf: ?ImeUi_FinalizeString@@YIX_N@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB2C60, 187 bytes (+ int3 padding). __fastcall (bSend in cl); FableWin.pdb
// ?ImeUi_FinalizeString@@YIX_N@Z. The manifest label "IME_ResetComposition" is descriptive.
// Callees: imm32 ImmGetContext / ImmNotifyIME / ImmReleaseContext (import thunks 0x00CB5540 / 0x00CB553A /
// 0x00CB5534), kernel32 lstrlenW (IAT 0x0143FE48), the _SendCompString pointer 0x0143E61C.
// Globals: g_bInitialized 0x0143E8AE, bProcessing 0x0143E8D4 (the function's static), g_hwndCurr 0x0143CF0C,
// g_dwIMELevel 0x0143CD1C, InitCompStringData's arrays/counters (0x0143CF10, 0x0143E518, 0x0143E894, 0x0143E898).
// Shape: the 2004/2005 SDK body: `lRet = lstrlen(g_szCompositionString)` survives as a call whose result is dead
// (the CHT trailing-space trim only changed lRet and folds away), InitCompStringData (landed out of line at
// 0x00CB27F0) is inlined in the DXUT order (counters first: inline they become immediate stores scheduled
// between the two `rep stosd`), there is no CloseCandidateList / UI-less branch yet.
// Model: DXUT ImeUi.cpp (DirectX SDK "ImeUi" IME library, UNICODE build) as linked into Fable.exe; FableWin.pdb
// names its functions (`?ImeUi_*@@YI...` = __fastcall: the game TU is /Gr, so every plain function and function-
// pointer type defaults to __fastcall, while the WINAPI ones stay __stdcall). The imm32 calls go through
// the linker import thunks (not dllimport).
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
