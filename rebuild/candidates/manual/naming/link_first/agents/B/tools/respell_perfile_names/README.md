# respell_batch.py writes no reloc_bindings line for `_$E<n>`

Patch `perfile_names.patch` against c61d425515 (`patch -p1`): naming_batch/respell_batch.py and the new naming_batch/test_per_file_name.py. Full files in new/.

**Problem.** VC7.1 numbers its helper functions for a file's statics anew in each file (`_$E1`, `_$E2`). When a kit gives rows such a name, the builder wrote an `add` line for each into TABLE_CHANGES.tsv, so reloc_bindings.tsv had one name at several addresses. First case: B_PRIMHANDLE_4, `_$E1` at 0x0121F590 and 0x0121F5C0. The booking refused the kit after a full gate; since e8d88e9c40 the gate stops before the compiles.

**Change.** The new function `per_file` is true for `_$E` and a number, nothing else. The three places that make add lines leave such a name out: the renames of the kit (assemble), the lines for NUMBER_SYMBOL.tsv (number_adds) and the lines for a caller of a removed name (definer_check). The row's line in SELF_SYMBOLS.tsv is its record.

**Not changed.** Lines for the old spelling (`delete`, `rewitness`), SELF_SYMBOLS.tsv, OWNERS.tsv, RENAME.tsv, RENAMED.tsv, the proofs, the gate. `_$E<n>` lines that stand in reloc_bindings.tsv already (397 at HEAD) stay. Other per-file names (`$S<n>`, `?A0x` hashes) are handled as before.

**Tests.** test_per_file_name.py, 4 tests, no compiler. A kit with two rows that become `_$E1`, one call respelt to `_$E2` and one ordinary rename gets one add line, the ordinary one, and loses all four old lines. The two rows keep their self lines. The unpatched builder fails three of the four. All 17 test files of naming_batch pass with the patch, run in a full checkout.

The builder has not run on a kit with this patch yet.
