// CCombatAction_GenericStrikeResponseKnockdownRecover::`scalar deleting destructor' @ 0x007F05F0 -- the implicit destructor (a direct call to
// ~CCombatActionBase 0x0062E900, no own vtable store), then free the object when bit 0 of the flags is set.
// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Naming (NF191, 2026-11-20, q4411 / q6405): the base destructor call binds the PDB ??1CCombatActionBase@@UAE@XZ (Ego_r.pdb
//   0x00545CE0 + FableWin.pdb 0x01D8EF00, virtual) through the shared engine/CCombatActionBase.h; was the stand-in member
//   ?Dtor@CCombatAction_GenericStrikeResponseKnockdownRecover@@QAEXXZ. CCombatAction_GenericStrikeResponseKnockdownRecover has no
//   header under rebuild/include: the row keeps its local class token and now sits on the shared base
//   CCombatAction_GenericStrikeResponseKnockdownRecoverBase (engine/, FABLE_RETAIL_CCOMBATACTION_KNOCKDOWNRECOVER; ghidra_out/rtti_bases.tsv:
//   .?AVCCombatAction_GenericStrikeResponseKnockdownRecover@@ direct base CCombatAction_GenericStrikeResponseKnockdownRecoverBase@0).
//   Retail's implicit destructor chain reaches ~CCombatActionBase directly (the RecoverBase destructor is implicit and empty). The member
//   name ScalarDeletingDestructor stays the landed stand-in for the compiler-emitted ??_G (not renamed here).
// Leaf: ??_GCCombatAction_GenericStrikeResponseKnockdownRecover@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?ScalarDeletingDestructor@CCombatAction_GenericStrikeResponseKnockdownRecover@@QAEPAXI@Z).
// TU: written by the compiler with the class table; thin row of 0x007F0660 (Option S, the 0x004FB310 form).
#include "../src/compiled/00/7f/CCombatActionGenericStrikeResponseKnockdownRecover_Clone_007f0660.cpp"
