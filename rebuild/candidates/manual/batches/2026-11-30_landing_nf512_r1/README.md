# NF512 R1 (2026-11-30): 0x0049E740's self respelled to ?DeleteCheckPointSave@CWorld@@SIXXZ

The shared checks are in `2026-11-30_landing_nf512_s2/README.md`.

- **Rename:** `?DeleteCheckPointSave@CWorld_Methods@@SIXXZ` -> `?DeleteCheckPointSave@CWorld@@SIXXZ`, the spelling in both Ego_r and
  FableWin.
  - The row defines `FABLE_RETAIL_CWORLD` plus the landed `FABLE_RETAIL_CWORLD_QUEST_COMPLETION_SAVE_PASS26` opt-in. No header changed.
  - The row's local CWideString / `operator+` copies are replaced by fable_string.h's.
- **R512-1, the census recall control:**
  - CWorld.h:150 is a declaration only.
  - The coordinator's grep finds the identifier in exactly 0x0049E740, 0x004A0CD0 and 0x004B1D30, which is NF512's namer list.
  - The one reloc_bindings witness (0x004A0CD0) is in it.
- **R512-2:** a static member (`SI`, no `this`), and the object is ALL_EQ under the rename. NF512 measured 0 of 109 shared fields moved
  and sizeof equal (408). The count of one-branch-only fields is in its NOTES.
- **Symbols:**
  - llvm-nm on the lander object shows `T ?DeleteCheckPointSave@CWorld@@SIXXZ` and no CWorld_Methods spelling.
  - The old spelling has 0 hits in rebuild/src and rebuild/oracles.
  - self_symbols has one line for the row.
  - The new spelling sits at no other address in self_symbols or functions.tsv.
- **datum_witnesses:** the 0049e740 line is replaced in place (line 55). `row_sha1` with the catalog Source path equals NF512's
  8769c837... hash.
- **Callers:** 0x004A0CD0 and 0x004B1D30 bound the new spelling UND at HEAD and now resolve to it. Definer link 0 duplicates, plant +1.
