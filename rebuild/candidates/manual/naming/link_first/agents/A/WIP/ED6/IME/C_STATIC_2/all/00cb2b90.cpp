// ImeUi_IgnoreHotKey(const MSG* pmsg) -- DXUT ImeUi.cpp: for a VK_PROCESSKEY key-down, true when the real key is an IME hot key to swallow (VK_JUNJA, VK_RIGHT in a CHT candidate list, or a Ctrl/Shift/Alt + key from the hot-key table)
// Leaf: ?ImeUi_IgnoreHotKey@@YI_NPBUtagMSG@@@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB2B90, 208 bytes. __fastcall (pmsg in ecx), bool in al; FableWin.pdb
// ?ImeUi_IgnoreHotKey@@YI_NPBUtagMSG@@@Z. The manifest label "ImeUI_CheckCompositionKeyMatch" is descriptive.
// Callees: imm32 ImmGetVirtualKey (import thunk 0x00CB552E), user32 GetKeyState (IAT 0x014403C4, kept in esi).
// Globals: g_bInitialized 0x0143E8AE, g_bCandList 0x0143E8AF, g_hklCurrent 0x0143E8B8, aHotKeys 0x013AC760 (22
// entries of {bool m_bCtrl, m_bShift, m_bAlt; UINT m_uVk}: this SDK drop has no ATOK2005 Ctrl+Tab row).
// Shape: the DXUT body of the 2004/2005 SDK -- no VK_HANJA special case (ENABLE_HANJA_KEY), the `& 0x8000 ? true :
// false` modifier tests become `shr 0Fh ; and 1`, the table walk is a byte-offset loop to 0xb0.
// Model: DXUT ImeUi.cpp (DirectX SDK "ImeUi" IME library, UNICODE build) as linked into Fable.exe; FableWin.pdb
// names its functions (`?ImeUi_*@@YI...` = __fastcall: the game TU is /Gr, so every plain function and function-
// pointer type defaults to __fastcall, while the WINAPI ones stay __stdcall). The imm32 calls go through
// the linker import thunks (not dllimport).
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
