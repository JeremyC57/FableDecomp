# respell_batch.py keeps identity lines out of the rename lists

Patch `identity_lines.patch` against 037d36bd34 (`patch -p1`): naming_batch/respell_batch.py and the new naming_batch/test_identity_lines.py. Full files in new/.

**Problem.** A row that is edited but keeps its name has a HAND.tsv line with the same name twice, so that the builder proves it. The builder wrote that line into RENAME.tsv and RENAMED.tsv too.
Gate step 3b then took the kept name for an old one, found the row's own table line and stopped. First case: B_PRIMHANDLE_3, 22 such rows, "residual binders: 16".

**Change.** The new function `real_renames` drops lines whose old and new name are equal, for three uses: RENAME.tsv, RENAMED.tsv and the question to `residual_ok`, which writes RESIDUAL_OK.tsv.
A row with an identity line and a respelt call keeps the entry for the call. RESIDUAL_OK.tsv lines for table deletes stay.

**Not changed.** The proofs, LEAFEQ.tsv, OWNERS.tsv, SELF_SYMBOLS.tsv and TABLE_CHANGES.tsv. The gate.

**Tests.** test_identity_lines.py, 3 tests, no compiler. A kit with one real rename and one identity line writes only the real one to both lists. The identity row keeps its self pair for the leaf proof and its lines in LEAFEQ.tsv, OWNERS.tsv and SELF_SYMBOLS.tsv.
With the unpatched builder two of the three fail. The other tests of naming_batch still pass.

The builder itself has not run on a kit with this patch yet.
