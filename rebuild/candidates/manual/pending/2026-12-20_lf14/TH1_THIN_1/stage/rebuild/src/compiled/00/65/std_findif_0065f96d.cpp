// std::__find_if(std::list<CCountedPointer<CVillageTaskHorn> >::iterator first, std::list<CCountedPointer<CVillageTaskHorn> >::iterator last, CIsHornTaskWithThisHorn pred, const std::input_iterator_tag&) -- finds the first horn task bound to a given horn thing (out-of-line by-value predicate)
// Leaf: ??$__find_if@U?$_List_iterator@V?$CCountedPointer@VCVillageTaskHorn@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@VCIsHornTaskWithThisHorn@@@std@@YI?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskHorn@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@0@U10@0VCIsHornTaskWithThisHorn@@ABUinput_iterator_tag@0@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pInfo->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F96D, 62 bytes, `ret 10h`. Caller: the STLport find_if front end 0x0065FFCA
// (by-value predicate copied with 0x004A9730, destroyed with 0x00A01C10; called from CTCVillage::UpdateHornTasks). Callees: CCountedPointer
// copy ctor @ 0x0065D89B (argument built in its slot), CIsHornTaskWithThisHorn::operator()(CCountedPointer<CVillageTaskHorn>) @
// 0x0065F116 (manifest), ~CBaseIntelligentPointer @ 0x00A01C10 (the by-value predicate's CIntelligentPointer member, destroyed
// after the result store). Size TU (`#pragma optimize("s", on)`); VC picks the ebp frame itself here (many [ebp+N] parameter
// references are shorter than [esp+N]). Model: STLport 4.x _List_node/_List_iterator (the one-argument iterator model of
// the landed sibling __find_if 0x0065EA75 / IsThingInTaskList 0x0065FF5E); the earlier Dinkumware SListNode/CListIterator
// stand-ins were wrong (FINDINGS chunk 383) -- retail STL is STLport.
// TU: VC7.1 emits ??$__find_if@U?$_List_iterator@V?$CCountedPointer@VCVillageTaskHorn@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@VCIsHornTaskWithThisHorn@@@std@@YI?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskHorn@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@0@U10@0VCIsHornTaskWithThisHorn@@ABUinput_iterator_tag@0@@Z as a pick-any COMDAT in the landed row 0x0065FFCA (std_findif_0065ffca.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/65/std_findif_0065ffca.cpp"
