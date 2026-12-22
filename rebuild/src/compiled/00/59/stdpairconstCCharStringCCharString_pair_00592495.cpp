// std::pair<const CCharString, CCharString>::pair(const pair<const char*, const char*>& p) -- build a string-pair map entry from a pair of literals
// Leaf: ??$?0PBDPBD@?$pair@VCCharString@@V1@@std@@QAE@ABU?$pair@PBDPBD@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00592495, 37 bytes, `ret 4` (returns `this`).
// Callee: CCharString::CCharString(const char*, long = -1) @ 0x0099EBF0 (twice: first at +0, second at +4).
// Callers: 23 sites 0x0058CC86 .. 0x0058D1F3 in one CTCInventory routine, each storing two string literals into a
// frame `pair<const char*, const char*>` (`mov [ebp+4Ch],lit ; mov [ebp+50h],lit`), converting it here and passing
// the result to a map insert (0x00593ADE) -- the inline `m.insert(make_pair("A", "B"))` of a string -> string table.
// Label: the catalog "CCharString_Construct_Pair" is descriptive: the body is STLport's converting member-template
// constructor `template <class _U1, class _U2> pair(const pair<_U1, _U2>& __p) : first(__p.first),
// second(__p.second) {}`, emitted out of line by the size TU; each member is the implicit `const char*` ->
// CCharString conversion with the defaulted length.
// TU: VC7.1 emits ??$?0PBDPBD@?$pair@VCCharString@@V1@@std@@QAE@ABU?$pair@PBDPBD@1@@Z as a pick-any COMDAT in the landed row 0x0058AF10 (CTCInventory_OpenPCOptionsMenu_0058af10.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/58/CTCInventory_OpenPCOptionsMenu_0058af10.cpp"
