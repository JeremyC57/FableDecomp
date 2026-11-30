# NF513 landing (2026-11-30): 0x006AFDE0's self respelled to the const ?GetAirResistance@CTCPhysicsBase@@QBEMXZ

The hand-back is in `pending/2026-11-30_nf513_handback/`, and rulings R513-1..3 are in BRIEF_NF_BATCH.md. 3 rows, 0 held; agree_pdb
stays 31,932.

- **Self and binders:**
  - The self respell is `QAE` -> `QBE`, the spelling in both PDB sets.
  - It has two binders: 0x008E5670, and 0x008E5FB0, which only the compiled census found (R495-2).
  - The unit is all three rows.
- **Held (R513-2):** 0x00724010 stays on its stand-in `?GetAirResistance@CTCPhysicsStandard@@QAEMXZ`, unresolved before and after. It
  can reach the PDB spelling only through a new CTCPhysicsBase.h opt-in (HP21; HOLDS line).
- **Table:** 1 replace (witness 0x008E5670). `apply_table --dry` at HEAD gives replace 1, misses 0; multi-target stays 21.
  0x008E5FB0 binds the same (symbol, target) pair, so it needs no second line.

## The coordinator's checks
- **Claim and staleness:** NF513's claim was closed and its locks were already released. orig/ (rows and tests) equals HEAD, and the
  payload equals a fresh recheck.py payload as parsed JSON.
- **Lander:** landed 3, held 0. 0x006AFDE0 MATCH, and both binders RELOCATION_MATCH; behaviour PASS on all three.
- **Symbols (llvm-nm):** `T ?GetAirResistance@CTCPhysicsBase@@QBEMXZ` in the self, `U` in both binders. The old `QAE` spelling is left
  only in the generated reloc_audit.tsv record. The new spelling sits at no other address.
- **pk_all `--leaf`**, with each self taken from the rec dump (the binders have no `// Leaf:` line): 0 NEQ on all three.
- **Tests:** none of the 7 tests that name GetAirResistance includes a unit row.
- **Tracker** against the dump after the one-PDB commit: exactly 1 move, 0x006AFDE0 split_unknown -> split_fixable (T1).
- **Re-witness** of the 3 rows: 1 MATCH and 2 RELOCATION_MATCH; 0 missing pairs; the control reproduces 1 of 1.
- **Departure:** NF513 wrote no tracker expectation before its first run. Its rerun on both sides matched; accepted and recorded.
- **Tables filed:**
  - `CENSUS_CCA.tsv` goes to HP21 / NF514.
  - `R449D_NEQ.tsv` (10 of the 68 rows would become R502-2 holds) goes to `pending/2026-11-29_research/`.
