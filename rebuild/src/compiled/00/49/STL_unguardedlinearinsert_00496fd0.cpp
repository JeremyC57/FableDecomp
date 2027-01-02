// std::__unguarded_linear_insert(last, value, comp) of the CWideString sort 0x004977D0 -- the strings before `last` go up one place until the one before it is not greater than the value; the value goes there
// Leaf: ??$__unguarded_linear_insert@PAVCWideString@@V1@VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@std@@YIXPAVCWideString@@V1@VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00496FD0, 106 bytes, fastcall, `ret 8`.
// Name: descriptive (no PDB has STLport); template types as in the unit.
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x004977D0; it has no code of its own.
#include "../src/compiled/00/49/STL_sort_004977d0.cpp"
