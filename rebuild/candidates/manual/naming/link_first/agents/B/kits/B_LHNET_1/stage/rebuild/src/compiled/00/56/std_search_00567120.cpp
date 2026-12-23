// std::search(const char* first1, const char* last1, const char* first2, const char* last2, _Eq_traits pred) -- STLport predicate search: the first position in [first1,last1) where [first2,last2) occurs
// Leaf: ??$search@PBDPBDU?$_Eq_traits@V?$char_traits@D@std@@@std@@@std@@YIPBDPBD000U?$_Eq_traits@V?$char_traits@D@std@@@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00567120, 160 bytes, /Gr `__fastcall` (first1 in ecx, last1 in edx, first2 /
//   last2 / the empty predicate on the stack: `ret 0Ch`). Six callers, all STLport `basic_string<char>::find(
//   const char*, size_type, size_type)` bodies (0x0056096A, 0x00567A0C, 0x00568060, 0x0083F75D, ...), which
//   call `search(start + pos, finish, s, s + n, _Eq_traits<char_traits<char> >())`. The catalog label
//   "StringSearch_FindPattern" is descriptive.
// Callees: none.
// Shape: STLport 4.x `search(.., _BinaryPred)` as written: empty-range test, the one-character pattern loop,
//   then the general loop with its two consecutive scans for *first2 (the second one re-tests the match the
//   first already found: retail's second `cmp byte ptr [eax],cl` loop), `__p = __p1` with __p1 spilled to the
//   `push ecx` word and reloaded after a partial match. The predicate never reaches memory (its stack word
//   is never read).
#define FABLE_RETAIL_STLP_STRING_FIND
#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_SEARCH
#include "stlport/fable_string.h"

template const char* __fastcall std::search<const char*, const char*, std::_Eq_traits<std::char_traits<char> > >(
    const char*, const char*, const char*, const char*, std::_Eq_traits<std::char_traits<char> >);
