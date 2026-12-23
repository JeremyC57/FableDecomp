// ?A0xe09fd86b::CCreatureAction_SummonerChargeSuccess::`scalar deleting destructor' @ 0x009704B0 -- the implicit destructor (a direct call to
// ~CCombatActionBase 0x0062E900, no own vtable store), then free the object when bit 0 of the flags is set.
// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Naming (NF191, 2026-11-20, q4411 / q6405): the base destructor call binds the PDB ??1CCombatActionBase@@UAE@XZ (Ego_r.pdb
//   0x00545CE0 + FableWin.pdb 0x01D8EF00, virtual) through the shared engine/CCombatActionBase.h; was the stand-in member
//   ?Dtor@CCreatureAction_SummonerChargeSuccess@@QAEXXZ. CCreatureAction_SummonerChargeSuccess (retail: in the anonymous namespace
//   ?A0xe09fd86b) has no header under rebuild/include: the row keeps its local (global-scope) class token and now sits on the shared
//   base CCombatActionBase (ghidra_out/rtti_bases.tsv: .?AVCCreatureAction_SummonerChargeSuccess@?A0xe09fd86b@@ direct base
//   CCombatActionBase@0). The member
//   name ScalarDeletingDestructor stays the landed stand-in for the compiler-emitted ??_G (not renamed here).
// Leaf: ??_GCCreatureAction_SummonerChargeSuccess@?A0x0ef6cb01@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?ScalarDeletingDestructor@CCreatureAction_SummonerChargeSuccess@@QAEPAXI@Z).
// TU: written by the compiler with the class table; thin row of 0x00970370 (Option S, the 0x004FB310 form).
#include "../src/compiled/00/97/CCreatureActionSummonerChargeSuccess_CCreatureActionSummonerChargeSuccess_00970370.cpp"
