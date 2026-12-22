// void std::vector<std::pair<unsigned long, CAnimationEntry>, std::allocator<std::pair<unsigned long, CAnimationEntry>>>::push_back(std::pair<unsigned long, CAnimationEntry> const &) -- STLport vector push_back of a CRC-keyed animation entry: copy-construct at the end when there is room, else grow through _M_insert_overflow
//   Was the stand-in label: vector<pair<unsigned long, CAnimationEntry> >::push_back(const pair<unsigned long, CAnimationEntry>& x) -- STLport vector push_back of a CRC-keyed animation entry: cop...
// Leaf: ?push_back@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAEXABU?$pair@KVCAnimationEntry@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E36B0, 83 bytes, `ret 4` (__fastcall).
// Callees: 0x005E31F0 _M_insert_overflow(pos, x, __false_type(), 1, true) (landed as CTargetPointVectorReserveAndCopy).
// Callers: 0x005DD346 (CAnimationSet) and 0x005E38FD.
// Label: catalogued as `std_Vector_PushBack_Inline`.
// TU: VC7.1 emits ?push_back@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAEXABU?$pair@KVCAnimationEntry@@@2@@Z as a pick-any COMDAT in the landed row 0x005E38C0 (CVectorMapunsignedlongCAnimationEntryCKeyPairCompareLessunsignedlongCAnimationEn_Insert_005e38c0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/5e/CVectorMapunsignedlongCAnimationEntryCKeyPairCompareLessunsignedlongCAnimationEn_Insert_005e38c0.cpp"
