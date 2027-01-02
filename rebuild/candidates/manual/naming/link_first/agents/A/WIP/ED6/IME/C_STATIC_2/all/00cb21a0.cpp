// _strtoul(const char* psz, char** ppEnd, int nBase) -- DXUT ImeUi.cpp: parse a "0x"-prefixed hexadecimal or a decimal unsigned number (the end pointer and base are ignored)
// Leaf: ?_strtoul@@YIKPBDPAPADH@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB21A0, 143 bytes, a file static of ImeUi.cpp; VC7.1 picks the private register convention itself
//   (psz in edx, the unused end pointer and base dropped). Its one caller is CheckInputLocale 0x00CB37A0.
// Identity: the FableWin.pdb and Ego_r.pdb name sets list ImeUi.cpp's statics CheckInputLocale, GetImeId and _strtoul.
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
