// CCharString::SetString(const char*, long) -- drop the old text and, for a text that is not empty, take a block with its first characters
// Leaf: ?SetString@CCharString@@IAEXPBDJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A0880, 45 bytes, thiscall, `ret 8`; no caller and no stored address in Fable.exe.
// Name: FableWin.pdb, protected. SetAsSubString 0x0099EF40, whose name this address had before, is a call of it in FableWin.exe; VC7.1 expands the call, so the two have the same bytes.
// Inline: the ordinary functions of lib_char_string.obj stand in one block, 0x0099E480 to 0x0099FB60, also those written behind SetString in the .cpp (UnassignString, AllocStringData).
//   SetString stands behind that block, after the members of CBasicString<char> and the constructors of CCharStringData and before GFFloatToCharString 0x009A08B0, which is inline too.
//   VC7.1 writes a model of the file in this order when SetString is inline. Callees: UnassignString 0x0099E9B0, AllocStringData 0x0099EA60.
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x0099EC70; it has no code of its own.
#include "../src/compiled/00/99/CCharString_GetSubString_0099ec70.cpp"
