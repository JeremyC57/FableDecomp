// CIntelligentPointer<CVillageTaskTorch>::CIntelligentPointer(const CIntelligentPointer<T>&) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??$?0VCVillageTaskTorch@@@?$CIntelligentPointer@VCVillageTaskTorch@@@@QAE@AAV0@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/93/CIntelligentPointer_CIntelligentPointer_0093e800.cpp: the constructor stores vtable 0x0128B088, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCVillageTaskTorch@@@@` = CIntelligentPointer<CVillageTaskTorch>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(other.GetPItem()) @ 0x00A01B50/0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093E800, 37 bytes.
// TU: VC7.1 emits ??$?0VCVillageTaskTorch@@@?$CIntelligentPointer@VCVillageTaskTorch@@@@QAE@AAV0@@Z as a pick-any COMDAT in the landed row 0x0093EA90 (CAIStateGroupVillageTaskTorch_Update_0093ea90.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/93/CAIStateGroupVillageTaskTorch_Update_0093ea90.cpp"
