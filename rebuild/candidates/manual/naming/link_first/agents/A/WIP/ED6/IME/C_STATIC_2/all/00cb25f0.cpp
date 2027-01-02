// SendCompString() -- DXUT ImeUi.cpp: hand the finished composition string to the application, one character at a time, through the OnChar hook
//   when one is installed, else as WM_CHAR messages to the current window (SendKeyMsg, which flags bIsSendingKeyMessage around the send)
// Flags: /O2 /Oy /W3 /Gr /GS
// Leaf: ?SendCompString@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB25F0, 115 bytes, `__fastcall` (ImeUi.cpp is a /Gr TU), `ret`. Callees: lstrlenW (IAT 0x0143FE48),
//   ImeUiCallback_OnChar (0x0143E630, `__fastcall`, the character in cx), _SendMessage (0x0143E8C4); data g_szCompositionString 0x0143CF10,
//   g_hwndCurr 0x0143CF0C, bIsSendingKeyMessage 0x0143E8AD.
// New manifest row (missing-code inventory, kit MC3_CALLBACK_2): no manifest line held it; the landed ImeUi_Initialize 0x00CB5180 stores it in the
//   _SendCompString hook (Unicode window). Name: the ImeUi.cpp function (DirectX SDK DXUT source); Ego_r.pdb 0x00C937F0 and FableWin.pdb
//   0x0357F9E0 name it (an undecorated file-static there). Shape: the SDK body with SendKeyMsg as the landed 0x00CB2710 spells it.
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
