// std::__find_if(pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus>* first, last, CFindDangerThing pred, random_access_iterator_tag) -- first danger entry whose thing is the predicate's
// Leaf: ??$__find_if@PAU?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@std@@VCFindDangerThing@?A0xae0dd725@@@std@@YIPAU?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@0@PAU10@0VCFindDangerThing@?A0xae0dd725@@ABUrandom_access_iterator_tag@0@@Z
// Name: FableWin.pdb has the predicate as `?A0xae0dd725`::CFindDangerThing; the hash follows the compile path, so each build writes its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x007485F0, 159 bytes, `ret 8`. Caller: SetAsInDanger 0x00747B80.
// Callee: CBaseIntelligentPointer::GetPItem 0x00A01B50 (the inlined predicate).
// TU: one retail compiland (tc_stealth.obj in Ego_r.pdb and FableWin.pdb). The unit is the landed row 0x00747B80, included below with no code of its own here (Option S).
#include "../src/compiled/00/74/CTCStealth_SetAsInDanger_00747b80.cpp"
