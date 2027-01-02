// NScript::CQ_BreakSiegeScript::CDisplacedTrader::Alloc(CQ_BreakSiegeScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "DisplacedTrader" binding: new CDisplacedTrader(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, the members' constructors, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CDisplacedTrader@CQ_BreakSiegeScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D1FC30, 153 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CDisplacedTrader@CQ_BreakSiegeScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits (and the PDB ctor ??0CDisplacedTrader@CQ_BreakSiegeScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z takes the same three arguments).
//   CQ_BreakSiegeScript::Main stores this address as the factory of a CEntityScriptBinding<CQ_BreakSiegeScript> named "DisplacedTrader"
//   (site 0x00D1D4FD, then CScriptBase::AddEntityScriptBinding 0x00CB8230); that Main 0x00D1D100 is slot 2 of the script vtable 0x012CAB18, which the "Q_BreakSiege" script's Alloc stores (CScriptInfoManager registration).
//   Family F014 (15 bodies, one per entity class): the manifest label "CTriangleList::CTriangleList" is propagated and
//   wrong; the landed twins of this shape (0x00D62360 etc.) are named by vtable address (Create_CVtable_...).
// Option S thin row (owner ruling 2026-11-24) of 0x00D21B10: the PDB puts the functions of NScript::CQ_BreakSiegeScript::CDisplacedTrader (q_breaksiege.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d2/NScriptCQBreakSiegeScriptCDisplacedTrader_OnPersist_00d21b10.cpp"
