# respell_batch.py: a kit row without a staged file no longer keeps a dead table line

Patch for `respell_batch.py` (`residual_ok`), one line in `test_identity_lines.py`, and a new test. By account C, builder CB2, 27 December 2026.

**Why.** Before the builder deletes a line of `reloc_bindings.tsv`, `residual_ok` greps the landed sources for `Class::member`. It took only files in the stage for files of the kit. A kit row that changes only through a shared header has no staged file. It binds the old name at HEAD, so it was read as an outside row that still needs the line, and the delete was dropped. Nothing was printed, and the build still ended with "0 lines left". First case: C_STATICS_2, the list at 0x013D2834, with 0x006CE670 and 0x00A47D10.

**What changes**
1. `residual_ok` gets the rows whose binding of that name at that address the kit respells (`done` of `assemble`). Such a row is no reason to keep the line. This is narrower than "all rows of the kit": a kit row that still binds the name, or binds it at another address, keeps the line as before.
2. A delete that is left out is printed: `residual_ok: DELETE LEFT OUT <name> @ <address>: ...` with up to five files.
3. The RESIDUAL_OK text names such rows and does not count them as other landed rows.
4. `test_identity_lines.py` replaces `residual_ok` by a function of its own, which needs the new argument.

**Test.** `python3 test_residual_kit_rows.py`, beside `respell_batch.py`. 8 cases, no compiler, no Fable.exe, no census. On the file before the patch 5 of them fail: the kit row without a staged file, and four that look for the printed line.

**Not covered.** The patch was not run in a whole kit build. A delete that goes in now can also change the tracker's status of its address; the builder predicts that itself from the table changes, and this was not tried here.

**Run again by account C's coordinator** with the patch applied to the tools of adb55be442 and the landed sources beside them: test_residual_kit_rows 8 of 8, and test_identity_lines, test_anon_name and test_per_file_name OK, as before the patch. These three need the landed sources; without them they fail with "No such file or directory", with and without the patch.
