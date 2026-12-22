// std::operator<(const pair<CCharString, CCharString>& x, const pair<CCharString, CCharString>& y) -- STLport lexicographic pair compare of two string pairs: first strings, then (when neither first sorts before the other) the second strings, each through the inline CCharString::operator<
// Leaf: ??$?MVCCharString@@V0@@std@@YA_NABU?$pair@VCCharString@@V1@@0@0@Z
// Flags: /Oa
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A40250, 110 bytes, plain `ret` (__cdecl, both references on the stack),
// result 0/1 in eax. Callee: CBasicString<char>::operator< @ 0x00429950 (the string-data compare behind the inline
// CCharString::operator<; the landed 0x00AF3000 model).
// `other.PData == PData` (false), a null left (true), a null right (false), then calls the data compare; VC7.1 threads
// the equal-pointer exit of the first test straight to the second-string compare. /Oa (assume no aliasing): retail keeps
// both first-string data pointers in edi/esi across the data-compare call for the reversed test; without it VC7.1 reloads
// them (`mov eax,[edi] ; mov ecx,[esi]`) and the pair pointers do not need ebx/ebp.
// Label correction: catalogued as `_Med3<pair<CCharString,CCharString>*, CKeyPairCompareLess<CCharString,CCharString> >`
// (propagated over a family of bodies); this one is the out-of-line pair operator< (no third argument, cdecl).
// TU: VC7.1 emits ??$?MVCCharString@@V0@@std@@YA_NABU?$pair@VCCharString@@V1@@0@0@Z as a pick-any COMDAT in the landed row 0x00A40F50 (STL_linearinsert_00a40f50.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/a4/STL_linearinsert_00a40f50.cpp"
