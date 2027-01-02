// NScript::CQ_BreakSiegeScript::CDisplacedTrader::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CDisplacedTrader (its members' destructors, then ~CEntityScriptBase), then free the entity when bit 0 is set
// Leaf: ??_GCDisplacedTrader@CQ_BreakSiegeScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D1FD00, 40 bytes, thiscall, `ret 4`; calls 00cd4470=CTimer::~CTimer ; 00f35b40=CEntityScriptBase::~CEntityScriptBase ; 00bfe9bc=MSVCR71.DLL::operator_delete.
// Naming wave 33 (family esb): slot 0 of vtable 0x012CB070 (no RTTI: NScript TU), the vtable the landed Alloc 0x00D1FC30 stores
//   (?Alloc@CDisplacedTrader@CQ_BreakSiegeScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z, Ego_r.pdb / FableWin.pdb); FableWin.pdb ??_GCDisplacedTrader@CQ_BreakSiegeScript@NScript@@UAEPAXI@Z; FableWin.pdb ??1CDisplacedTrader@CQ_BreakSiegeScript@NScript@@UAE@XZ.
//   Ego_r.pdb (release) has no out-of-line ??1 for the entity, and retail calls ~CEntityScriptBase directly: the entity destructor is implicit.
// Option S thin row (owner ruling 2026-11-24) of 0x00D21B10: the PDB puts the functions of NScript::CQ_BreakSiegeScript::CDisplacedTrader (q_breaksiege.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d2/NScriptCQBreakSiegeScriptCDisplacedTrader_OnPersist_00d21b10.cpp"
