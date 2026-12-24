// NScript::CV_HauntedHouseScript::`scalar deleting destructor'(unsigned int flags) -- the destructor (expanded), then free the object when bit 0 is set
// Leaf: ??_GCV_HauntedHouseScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E96E10, 30 bytes, thiscall, `ret 4`; calls 00cbd510=CScriptBase::~CScriptBase ; 00bfe9bc=MSVCR71.DLL::operator_delete.
// Shape: the deleting destructor is emitted with the vtable, i.e. in the constructor's TU: the class model and the PDB constructor of
//   the landed row 0x00E93D50 (rebuild/src/compiled/00/e9/NScriptCVHauntedHouseScript_CVHauntedHouseScript_00e93d50.cpp), its own source with the FABLE_RETAIL_CLEVELSCRIPTBASE opt-in added. The constructor body is not part of this graded body.
// NF336 (2026-11-24): moved off the row-local class model onto the shared engine headers (acctB Gate 0 prerequisite). The family
//   preamble below is shared by the CV_HauntedHouseScript object-mate rows (a per-row departure is marked where it occurs).
// Unit (2026-12-24): the class's own unit, whose constructor 0x00E93D50 stores the class table. That object emits this function with retail's bytes; no code of its own.
#include "../src/compiled/00/e9/NScriptCVHauntedHouseScript_CVHauntedHouseScript_00e93d50.cpp"
