# runs/cb: 0x005BFAC6 NInventory::CTCInventoryBase::ConfiscateAllItemsOfType (T3 nf303 key)

One full port, strict headers + strict leaf, RELOCATION_MATCH PASS: complete methods PASS22 + CONFISCATED (the 0x005BFA8E form), `~vector<CItem>`
explicit specialization. Self from the stand-in `?ConfiscateAllItemsOfType@CTCInventoryBase_Retail@@QAEXJ@Z` to Ego_r + FableWin
`?ConfiscateAllItemsOfType@CTCInventoryBase@NInventory@@QAEXJ@Z`. No header change (needs only runs/ca's table add; land after ca).

- **T3 nf303 re-key (line 851):** replace `T3_REKEY_OLD.tsv` (verbatim, no header) with `T3_REKEY_NEW.tsv` (key 0x005C00A0, the
  NInventory::CTCInventoryBase destructor: the new table witness of `??1CItemVector@@QAE@XZ` and, after ca / cb / cw, its last referencing
  emitter; no other 0x address in the line). 0x005C00A0 then carries two nf303 lines (709 and 851): R43-1. Stock pre
  holds the row on nf303; `land_check_rest_release_nf303.txt` (REL=nf303) PASS.
- **HAND_TABLE_CHANGES.tsv:** rewitness `??1CItemVector@@QAE@XZ` 005bfac6 -> 005c00a0 (evidence/REWITNESS.txt: 0x005C00A0's HEAD object
  references it, as 0x005C99BE's does until runs/cw; 0x005BF77D only defines a same-named inline copy).
- **TABLE_CHANGES.tsv:** delete the made-up `?GetAllInventoryItemsOfType@CTCInventoryBase_Retail@@QAEXJAAUCItemVector@@@Z` (its two emitters,
  0x005BFAC6 and 0x005BFC90, are both ported by ca + cb).
- Gates: relsym 0 problems; pk 9 NOADDR, no NEQ (HEAD 1 NOADDR); ppcheck same; WITNESS: only the rewitnessed line is lost.
- Tracker (ca then cb): 6 moves, 1 from this run (EXPECTED_MOVES.tsv).
