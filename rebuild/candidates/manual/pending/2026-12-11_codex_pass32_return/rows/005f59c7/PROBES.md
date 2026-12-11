# CTCInventoryAbilities::ConstructPCExpressionsList

The selected group now matches all 2,652 bytes and all 169 relocation fields, including the two native EBX sentinel materializations. See grouped/PROBES.md, grouped/PRIMARY.tsv and grouped/CONTEXT.tsv. The trials below describe the earlier standalone source.

The selected source builds to 2,649 bytes and 865 instructions under VC7.1 RTM. Retail has 2,652 bytes and 869 instructions. The leaf has 169 COFF relocation fields. Its 638 aligned instructions and section hash agree with the prior pass. The row remains open.

FableWin 01EC9345, Ego_r 0058465D and the Ego_d tc_inventory_abilities.obj procedure supply the method, parameter and local names. The editor uses the original negative GetTC guard, success assertion on GetDef, four distinct category pushes plus a default social push, separate null-initialized list pointers, and the checked sprite pointer and assignment before setting its graphic. The staged source restores the pointer declaration in editor order and the explicit result check on psprite_in_child_real. FableWin-callees.txt records the direct editor calls by decorated name.

The retail PE was decompiled in the read-only FableTLC Ghidra project. At 005F5A47 the compiler stores ptc_inventory at [ebp+5Ch]. At 005F619C it reuses that location for rTextBank. Four GetTextBySymbol calls reload that reference. The sentinel used as the default CCharString length is materialized into EBX on the two edges out of the quick-access loop, with six immediate pushes elsewhere. Both measurements are recorded in 005f59c7.grade. The present source retains the four title assignments, both temporary string destructors after each category and the five separate vector frees.

| Experiment | Compiled result |
|---|---|
| Packet baseline, pass 26 baseline and the reconstructed negative guard and sprite check | Same 2,649-byte leaf. |
| Two console predecessors from the original TCInventoryAbilities module, or the PC item-list successor, or both | Same leaf. |
| The real dynamic TITLE_NAME initializer and full PC magic-list sibling with the recovered class helpers | Same leaf in a single group containing 11 concrete CTCInventoryAbilities members. GROUP_MEMBERS.tsv records the emitted members and their associated templates. |
| Visible CAction constructor and its AddParam owner, and external counted-component release | Same leaf. |
| Explicit guarded action-parameter upcast at the slot and a reference upcast on the already-checked slot | Same leaf. An explicit conditional at the icon conversion gives 632 aligned instructions. |
| While and entry-guarded do-while formulations of each catalog loop | 2,645 bytes and 637 aligned instructions for the item loop. The slot loop has 2,649 bytes and 616 aligned instructions. |
| Equivalent early inventory exits using true and false edges | The negative edge retains the selected leaf. Positive-edge forms produce 2,658 bytes, 792 aligned instructions and one additional relocation. A common result variable lowers alignment to 544. |
| Diagnostic optimizer assumptions at the editor's checked points | The GetDef success alone retains the selected leaf. Assuming the list cast or thing handle succeeds produces 2,665 bytes, 714 aligned instructions and an additional relocation. |

A fresh debugger trace of the normal RTM compiler under Wibo records a priority of 56 for rTextBank, all from basic block 87, and 48 for constant zero. The allocator assigns EDI to rTextBank and EBX to zero. ALLOCATOR.txt records the decision. GRADES.tsv contains the individual successful builds. The accumulated same-TU context and initializer preserve the allocation. The observed editor source and retail operand lifetimes have yet to yield the native allocation in a normal build.

## Inventory guard and counted-pointer follow-up

The editor's GetTextBank at 0187B450 calls CCountedPointer<NGameText::CDataBank>::operator* at 0188D130. It checks Data for null and then verifies the Data/Info invariant before returning *Data. The three compiler traces in STARTUP_ALLOCATION.tsv identify an independent source of register priority in the block that constructs the five local vectors. The fifteen zero stores receive a weight of 4, 5 or 7 depending on the inventory guard and whether the bank dereference is assumed nonnull. On the positive guard, the second change raises the zero priority from 63 to 94. Thirty of the 31 additional points come from those same fifteen earlier vector stores. The bank priority stays at 56 in all three builds.

The 2,645-byte positive-guard diagnostic matches all 869 instruction counts, all 169 relocation-field counts, the [EBP+5Ch] bank home, the six immediate sentinel pushes and both EBX sentinel materializations. Its zero register is ESI, the early cleanup moves, and it requires an unproven release assumption. The source-only crossed const-pointer checks reproduce the original 2,649-byte class or the 2,658-byte positive-guard class. Seventy-two variants crossed the output of the original GetTC lookup, the map comparator and the outer inventory/counted-pointer guards. They produce six section hashes. The recorded best source still has the editor's original early return.
