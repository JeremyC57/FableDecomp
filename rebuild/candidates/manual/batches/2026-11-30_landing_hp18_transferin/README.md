# HP18 landing (2026-11-30): CPersistTraits<float>::TransferIn on the shared headers, the owner 0x0040F7E0 with rows 0x00816000 / 0x00816150

The hand-back is in `pending/2026-11-30_hp18_handback/`, and rulings RHP18-1..5 are in BRIEF_NF_BATCH.md. The headers landed in the
commit before this one: two add-only HP18_DECLS opt-ins (CSymbolMap.h FindSymbol, CPlayerGui.h AddRenownChange), 17 lines added and 0
removed. `_hp18_dsu/` and `_hp18_renown/` are the same landing. This unit supersedes HP17's held hp17_r502_00816000 / _00816150.

## Landed (land_scripted, 3 rows, 0 held)
- **Owner 0x0040F7E0:**
  - It now uses the header body `FABLE_RETAIL_CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY`, pick-any.
  - Its self is respelled from the stand-in `QBE..PAM` to the PDB
    `?TransferIn@?$CPersistTraits@M@@QAEXAAVCPersistContext@@AAVCStringParser@@AAM@Z`.
  - Strict goes HEADER_POLICY -> RELOCATION_MATCH. Its linked test is respelled.
- **Rows 0x00816000 / 0x00816150:**
  - Their copy is on the shared CPersistContext.h / CSymbolMap.h, pick-any under the PDB name, and EQ at 0x0040F7E0 (135 v 135).
  - The strict lists are unchanged, so the CPersistContext / CSymbolMap lines of HP17's units do not appear.
  - Each row's letter changes. HP18 reran the census and the `??_7` definer link at its HEAD: VC7.1 over the 27 namers plus the 3
    table definers; HEAD 2 -> new 1 duplicates, added 0, control +1.
- **PersistError** is 0x009BAA90 (the retail call site, Ego_r object order, and the landed Leaf row).
- **Table:** 1 delete (`QAE..PAM`, witness 0x00816000). `apply_table` gives delete 1, misses 0; multi-target stays 21.

## The coordinator's checks (all three batches)
- **Claim and staleness:** HP18's claim was closed and its 7 locks released. orig/ (rows and tests) equals HEAD. The payloads equal fresh
  recheck.py payloads as parsed JSON. No HEAD row, test or header defined either HP18_DECLS macro.
- **RHP18-1, the three reads:**
  - pk_all `--leaf` on 0x00686240's HEAD object shows its PDB-named copy NEQ, strong, col 8 = y.
  - HP18's census has no other NEQ emitter: 0x009E81E0 / 0x009E84D0 / 0x00678760 are pick-any EQ, and the other namers are UND only.
  - The link's one remaining duplicate is that symbol, 0x00686240 v 0x00678760.

  0x00686240 gets a HOLDS line (HP19 item 1).
- **RHP18-2, the recall control:**
  - Both reloc_bindings witnesses at 0x0040F7E0 (0x0040F7B0, 0x00816000) are clang-screen hits.
  - The only header that defines the primary CPersistTraits template is engine/CPersistTraits.h, which is in the closure seed.
- **pk_all `--leaf`** from each row's own Leaf line, on all 6 lander objects:
  - The TransferIn copy is EQ, pick-any, col 8 = y in both rows. In the owner it is the self.
  - The NEQ copies left are pick-any and not leaf-referenced: `~list<CStringParserCommentBoundaries>` (HEAD-identical) and 0x00439070's
    `IsScreenFullyFadedOut`.
- **Tracker** against the dump after NF511: exactly 4 moves, agree_pdb 31,903 -> 31,906.
  - 0x0040F7E0: split_fixable -> agree_pdb.
  - 0x00816000 / 0x00816150: agree_unverified -> agree_pdb.
  - 0x00437920: split_unknown -> split_fixable (renown).
- **Re-witness** of the 6 rows: 5 RELOCATION_MATCH and 1 MATCH; 0 missing pairs; the control reproduces 42 of 42.
- **T3 and hash lists:** no line names any of the six. nf420 (0x00686240) stays.
- **HOLDS closed:** the R506-4 lines for 0x00816000 / 0x00816150, HP17's 0x0040F7E0 follow-on and the RHP17-2 line. TransferIn leaves
  the HP15 family line.
