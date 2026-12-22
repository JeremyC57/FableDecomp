// _global::ReplaceDoubleApostrophes(const basic_string&) -- returns a copy of the string with every "''" collapsed to "'"
// Leaf: ?ReplaceDoubleApostrophes@?A0x11c2bc81@@YI?AV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@ABV23@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055ECB0, 353 bytes (0x161 + int3 padding), __fastcall: ecx = the hidden
//   basic_string result, edx = the input string; returns the result pointer.
// Identity: Ego_r.pdb ?ReplaceDoubleApostrophes@?A0xf010c0d0@@YI?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@ABV23@@Z
//   -- an anonymous-namespace free function of the LHNetworkLib crypto TU (with EncipherMorsel .. Explode).
// Callees: CCharString(const char*, long) 0x0099EBF0, CCharString() 0x0099E4B0, ~CCharString 0x0099EAE0,
//   CCharString::operator+=(const CCharString&) 0x0099F0A0, CCharString::operator=(const CCharString&) 0x0099EFB0,
//   strstr 0x00BFEB3A, basic_string<char>::_M_range_initialize(const char*, const char*, const forward_iterator_tag&)
//   0x005672D0; empty C string 0x0129AAF4, "'" 0x0124C630, "''" 0x0124C62C.
// Shape: the text CCharString outlives an inner block holding the replacement ("'"), the search ("''") and the
//   accumulated result: the block's destructors run result, search, replacement before the return string is built
//   from text.c_str() (STLport's inline const char* constructor: three zeroed pointers, the strlen intrinsic, then the
//   out-of-line range initialiser with the forward_iterator_tag temporary). The loop cuts the text at each match,
//   appends the head and the replacement, and restarts strstr past the match (strlen of the search re-run each time).
// B_LHSTRING_1 (2026-12-22): Ego_r.pdb and FableWin.pdb have this function in the object of LogOnToRegistrationServer (0x00560D00). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/56/CTCHeroOnlineScoreboard_LogOnToRegistrationServer_00560d00.cpp"
