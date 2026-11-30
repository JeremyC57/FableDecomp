# NF512 landing (2026-11-30): 0x00CA3EF0 joins the lsp.c unit (S2) and 0x0049E740's self respell to CWorld (R1)

The hand-back is in `pending/2026-11-30_nf512_handback/`, and rulings R512-1..3 are in BRIEF_NF_BATCH.md. `_nf512_r1/` is the same
landing. 2 rows, 0 held; agree_pdb 31,906 -> 31,907.

## S2 (this batch): 0x00CA3EF0 `@vorbis_invsq2explook@4`, the fifth thin row of owner 0x00CA4570
- **Catalog:** CompilerFlags `/O2 /Oy /W3 /O2 /Oy /QIfist` (the owner's), applied before the lander. The owner is not edited.
- **Lander:** landed 1, `s_members` 1. pk_all `--leaf` gives 0 NEQ (the `# leaf` line names the self).
- **s_unit_check:** 245 checked, 0 failed, 0 unchecked; owner 0x00CA4570 with five members, DEF checked (`s_unit_check.log`).
- **purity, HEAD v new:** 0 moves over the six rows of the unit.
- **Portable twins:** no row driver exists for 0x00CA3EF0 and the row has no FABLE_PORTABLE path, so no rerun.
- **F512-3:** the `@floor0_inverse2@16` duplicate in NF512's link is 0x00CA36E0 against 0x00CA39C0. Both files are unchanged since
  2026-11-15, so it is not a regression from the NF511 landing. It gets a HOLDS line (a floor0.c Option S unit).

## The coordinator's checks (both batches)
- **Claim and staleness:** NF512's claim was closed and its locks were already released. orig/ (rows and tests) equals HEAD, and the
  payloads equal fresh recheck.py payloads as parsed JSON.
- **Tracker** against the dump after HP18: exactly 1 move, 0x0049E740 split_fixable -> agree_pdb. Multi-target stays 21.
- **Re-witness** of both rows: 2 RELOCATION_MATCH; 0 missing pairs; the control reproduces 3 of 3.
- **T3 and hash lists:** T3_PULL.tsv is empty. R1's datum line replaces line 55 (below).
