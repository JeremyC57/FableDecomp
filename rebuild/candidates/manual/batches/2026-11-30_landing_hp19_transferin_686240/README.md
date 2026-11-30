# HP19 landing (2026-11-30): 0x00686240's TransferIn copy, the 0x0057D8BE binder, the CDrawStatUpdates destructor pair

The hand-back is in `pending/2026-11-30_hp19_handback/`, and rulings RHP19-1..3 are in BRIEF_NF_BATCH.md. No header changed.
`_hp19_renown_binder/` and `_hp19_dsu_dtor/` are the same landing. 4 rows, 0 held; agree_pdb 31,907 -> 31,909.

## hp19_transferin_686240 (this batch): 0x00686240
- **The copy:** the float TransferIn copy goes strong NEQ -> pick-any EQ at 0x0040F7E0, on CPersistContext.h / CSymbolMap.h with the
  landed HP18_DECLS (the hp18_transferin form). The linked test is respelled with the row.
- **Leaf line:** the row's `// Leaf:` was the prefix `?TransferIn@`, and the object holds two TransferIn functions. In the
  coordinator's run copy it was completed to the full self
  `?TransferIn@?$CPersistTraits@UCEntry@CAppearanceModifierGraphics@@@@QAEXPAVCPersistContext@@PAVCStringParser@@PAUCEntry@CAppearanceModifierGraphics@@@Z`
  (comment only).
- **Definer link:** the TransferIn duplicate is gone. The one duplicate left, `??1CCharString` (0x0099EAE0 v 0x0099F690), is between
  two callee objects and the same on both sides (HOLDS line).
- **T3:** nf420 is closed (`T3_CLOSED.tsv`).

## The coordinator's checks (all three batches)
- **Claim and staleness:** HP19's claim was closed and its 4 locks released. orig/ (rows and tests) equals HEAD, and the payloads equal
  fresh recheck.py payloads as parsed JSON.
- **Thin rows:** none. All four rows are standalone TUs (no `kind` column, no `../src/compiled` include), so s_unit_check stays at 245.
- **Lander grades:** 4 RELOCATION_MATCH. pk_all `--leaf` from each Leaf line: the `# leaf` lines name the selves. The only NEQ left is
  0x0057D8BE's pick-any, non-leaf-referenced `HasTC` (HEAD-identical).
- **`??_7` / `??_R`:** 0 defined in any of the four objects.
- **Tracker** against the dump after NF512: exactly 3 moves.
  - 0x00437920: split_fixable -> agree_pdb.
  - 0x00442CC0: standin -> agree_pdb.
  - 0x00443080: standin -> agree_unverified, a side effect (HOLDS line).
- **Re-witness** of the 4 rows: 4 RELOCATION_MATCH; 0 missing pairs; the control reproduces 5 of 5.
- **HOLDS closed:** 0x00686240 (RHP18-1), 0x0057D8BE (RHP18-4) and HP18's 0x0043B570 line, which HP19's carries on.
- **DEBT closed:** `strong_neq_copy_of_pdb_self`. HP18's held hp18_renown_binder is superseded.
