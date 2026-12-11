# 007A76F0 CTCBattleCharge::CreateStartUpEffect

VC7.1 RTM /O2 /Oy produces all 1,239 retail bytes and 371 instructions. Each of the 80 COFF relocation fields resolves to its original target, with 25 distinct targets. PRIMARY_OPERANDS.tsv identifies the fields. The final ret at 007A7BC6 is followed by nine INT3 bytes before OnKill.

FableWin constructs pspecial_effects at 026C81FB and initializes effect next at 026C8207. Its initial parent-creature cast at 026C81BD is GFDebugDynamicCast. The three particle scopes each declare ptc_emitter. In each case the editor writes zero to its own pointer slot before invoking CThing::GetTC. Restoring those initializers and the original declaration order reproduces both the early parent-creature spill and the three retail component lookup paths. The listing extracts are in FableWin-locals.txt and the local names in PDB_LOCALS.txt. The release path uses the project's existing headers.

Primary and operand checks are complete. Caller, selectable-owner, linker and behavior checks remain open.
