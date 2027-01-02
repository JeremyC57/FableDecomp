// SendCompString_Ansi() -- DXUT ImeUi.cpp's SendCompString for an ANSI window: the OnChar hook gets the wide composition string character by
//   character when one is installed; otherwise the string is converted to the input code page and each byte is sent as WM_CHAR (SendKeyMsg)
// Leaf: ?SendCompString_Ansi@@YIXXZ
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB2230, 209 bytes, `__fastcall` (ImeUi.cpp, /Gr /GS: security cookie 0x0139C8A8, __security_check_cookie
//   0x00BFE9F9), `ret`. Callees: ImeUiCallback_OnChar (0x0143E630), WideCharToMultiByte (IAT 0x0143FD98) with g_uCodePage (0x0143E8BC), _SendMessage
//   (0x0143E8C4); data g_szCompositionString 0x0143CF10, g_hwndCurr 0x0143CF0C, bIsSendingKeyMessage 0x0143E8AD; a 512-byte frame buffer.
// New manifest row (missing-code inventory, kit MC3_CALLBACK_2): no manifest line held it; the landed ImeUi_Initialize 0x00CB5180 stores it in the
//   _SendCompString hook for an ANSI window. Name: the landed caller's descriptive spelling (the Unicode twin is SendCompString 0x00CB25F0);
//   no PDB names it. Shape: the SDK body's non-UNICODE branch, SendKeyMsg as the landed 0x00CB2710 spells it.
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
