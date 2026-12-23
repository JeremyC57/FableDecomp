# respell_batch.py: retired_copy also takes a row without a line for the name

Patch `retired_wide.patch` against d9be0fb1ba (`patch -p1`): naming_batch/respell_batch.py and naming_batch/test_retired_copy.py. Full files in new/.

**Problem.** pk_all compares a pick-any copy with the address its name has at HEAD. When that address is wrong and the kit takes the name away from it, the copy is no debt. The rule retired_copy skipped it only if the row itself respells the name. A row that never bound the name could not meet that.
First case: B_TREE_DTOR_1, row 0x004E0A1F, the compiler-generated ~CFireEffectCreationSet. It expands ~map of ContainmentMap and calls the tree's destructor 0x004DD470, as retail does. Its object keeps the 5-byte ~map as a copy (retail: 0x004DF98D, not landed). At HEAD the table has ~map wrongly at 0x004DD470, from one row, 0x004E59E1, which the kit respells.

**Change.** A row without any line for the name can pass now. Conditions:
- (a) Every row that gives the name the old address (census, table witness, or the function there under its own name) respells it in the same kit. Function handed_over, unchanged. If the row itself is one of them, its line must have been applied.
- (b) Nothing in the object refers to the copy: no relocation of any section, label, alias or linker directive. Function self_contained, unchanged. The second form (a reference that retail has too) is not in the patch; no case needs it.
- (c) No landed row outside the kit binds the name at the old address. This is the same test as (a): such a row is a giver without a line.
- As before, a row that has a line for the name but keeps it, or moves it from another address, is refused. The build still stops when a giver does not prove or the table keeps the line (retired_open).

**Not changed.** pk_all, the --pk-debt path, the proofs, the gate.

**Shown for the first case.** self_contained returns '' for ~map in the objects of 0x004E0A1F and 0x004E59E1. The call in 0x004E0A1F (offset 7) names `~_Rb_tree`, the name of 0x004DD470 after the kit.

**Tests.** New test R7 in test_retired_copy.py: 2 passing cases, 7 refusals for (a) and (c) with a giver in or outside the kit, 1 for the row's own unapplied line, 2 for (b), 1 when nobody gives the name that address. The unpatched builder fails R7 and passes the other six. All tests of naming_batch pass with the patch.

The builder has not run on a kit with this patch yet.
