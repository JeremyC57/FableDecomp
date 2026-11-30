# HP19 renown binder (2026-11-30): 0x0057D8BE binds ?AddRenownChange@CPlayerGui@@QAEXJ@Z, closing 0x00437920

The shared checks are in `2026-11-30_landing_hp19_transferin_686240/README.md`. This supersedes HP18's held hp18_renown_binder.

- **The change:** HP18's respell to `AddRenownChange`, plus the landed opt-in `FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26`,
  with CVectorMap.h moved above the row's size pragmas.
- **The copy:** the leaf-referenced LowerBound copy goes NEQ (64 v 60) -> EQ (60 v 60) at 0x0040F020, so R502-2 is met.
- **Table:** 1 replace, `?SetRenownChange_00437920@CPlayerGui@@QAEXJ@Z` -> `?AddRenownChange@CPlayerGui@@QAEXJ@Z`. `apply_table --dry`
  at HEAD gives replace 1, misses 0, and the stand-in name has 0 table lines left.
- **Tracker:** 0x00437920 -> agree_pdb.
- **Untested:** 0x0056FAD7 has the same LowerBound copy, so the same route may apply (HP20 item 3).
