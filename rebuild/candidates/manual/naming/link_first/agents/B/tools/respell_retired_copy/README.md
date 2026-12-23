# respell_batch.py skips an unused copy under a name the kit takes away

Patch `retired_copy.patch` against 75e5b6b11f (`patch -p1`): naming_batch/respell_batch.py and the new naming_batch/test_retired_copy.py. Full files in new/.

**Problem.** When a caller moves from `~list<T>` to `~_List_base<T>`, its object can keep a 5-byte `jmp ~_List_base` copy of `~list<T>` that nothing calls.
Step 5 compares that copy with the home, because the old binding lines still give `~list<T>` the home's address. The kit deletes those lines. The row is refused for a
comparison that is gone once the kit has landed. First cases: 0x005FBD90 (home 0x006153C0) and 0x00936C70 (home 0x00936910).

**Change.** Step 5 skips a gained copy only when all of these hold:
1. The row itself respells the name at that address.
2. Every row that gives the name that address at HEAD respells it in the same kit: census binders, the table's witness, and the function there if the name is its own (`handed_over`, already in the builder).
3. The copy is a pick-any COMDAT and nothing leads into its section except its own .debug$F and associated sections. Counted: relocations to the name, to a label in it or to the
   section symbol; a weak external; a second name in the section; a linker directive.

After the proofs the build stops if one of those rows did not prove, or if the kit writes no delete line for the name while the table has one (a rewitness is not enough).
The copy stays in the object, so a link could still take it for another object that calls `~list<T>`. It is only `jmp ~_List_base`, so it would do the right thing there too.
Each skipped copy is printed and listed under **Copies.** in the builder's README.md. A refused copy prints the reason.

**Not changed.** The gate, pk_all.py, and the --pk-debt route, which runs afterwards on what is left.

**Tests.** test_retired_copy.py, 6 tests: all conditions hold (skipped); another giver stays; code or data refers to the copy; the name is not respelled in that row; the stop after the proofs; the wiring.
The other tests of naming_batch still pass.

**Real pairs.** pk_all on the new objects of 0x005FBD90 and 0x00936C70: with HEAD's tables the ~list copy reads NEQ (5 bytes against 62). With the three table changes of the kit made by hand in a copy of the oracles (two
binding lines replaced, the self of 0x00936910 respelt) it reads NOADDR, and ~_List_base reads EQ. The builder itself has not run with this patch yet.

Proven: kit B_SH_LISTBASE_2 (23 rows) was built with it and passed the merged gate. Apply after respell_test_note and respell_kit_flags (it then applies with line offsets only).
