// SGroupMemberPair_008132d0::SGroupMemberPair_008132d0(const SGroupMemberPairMutable_008132d0&) -- pair<const unsigned __int64, CGroupMemberData> converting constructor from pair<unsigned __int64, CGroupMemberData>: copy the 64-bit key and the member data
// Leaf: ??$?0_KVCGroupMemberData@@@?$pair@$$CB_KVCGroupMemberData@@@std@@QAE@ABU?$pair@_KVCGroupMemberData@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008132D0, length 79 bytes, thiscall `ret 4`, returns this.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::GetPItem @ 0x00A01B50,
//          CBaseIntelligentPointer::SetPItem @ 0x00A01B90; CIntelligentPointer vtable 0x01264BAC.
// instantiated for the map value_type (the catalog's argument is `pair<unsigned __int64,CGroupMemberData>`). The key
// moves as two words, then CGroupMemberData's implicit copy constructor inlines through re-based pointers (esi =
// &this->second, ebx = &p.second): the CIntelligentPointer copy constructor (base ctor, vtable store,
// SetPItem(other.GetPItem())), the flag byte (+8) and two words (+0xC, +0x10).
// The sibling 0x00812840 is a byte-identical instantiation. CGroupMemberData member names are descriptive.
// TU: VC7.1 emits ??$?0_KVCGroupMemberData@@@?$pair@$$CB_KVCGroupMemberData@@@std@@QAE@ABU?$pair@_KVCGroupMemberData@@@1@@Z as a pick-any COMDAT in the landed row 0x00813010 (CTCCreatureGroup_AddNewMember_00813010.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/81/CTCCreatureGroup_AddNewMember_00813010.cpp"
