// CancelCompString(HWND hwnd, bool bUseBackSpace, int iNewStrLen) -- DXUT ImeUi.cpp (level 3): move the caret to the end of the composition, backspace over it (down to iNewStrLen in overwrite mode) and move the caret back left
// Shape: a file static of ImeUi.cpp; VC7.1 picks the private register convention of Fable.exe itself. SendControlKeys' body sits in the TU so each call passes num in EAX and vk in EDI; CancelCompString itself takes its arguments on the stack (ret 0Ch).
// Leaf: ?CancelCompString@@YIXPAUHWND__@@_NH@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB2710, 215 bytes (+ int3 padding). File-static in ImeUi.cpp
// (FableWin.pdb "CancelCompString"); callers 0x00CB4AFD / 0x00CB4B4E / 0x00CB4CC8. The manifest label
// "ImeUi_ProcessComposition" is descriptive.
// Callees: kernel32 lstrlenW (IAT 0x0143FE48; GetCharCount was lstrlen in this SDK drop), SendControlKeys
// @ 0x00CB26B0, the _SendMessage pointer 0x0143E8C4.
// Globals: g_dwIMELevel 0x0143CD1C, g_szCompositionString 0x0143CF10, g_IMECursorChars 0x0143E898,
// g_bInsertMode 0x013AC749, bIsSendingKeyMessage 0x0143E8AD.
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
