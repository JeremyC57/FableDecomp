# C32X run u1n: Codex pass 32 row 0x007DB5C0 CTCTavernGameCardBlackjack::Split (new row; cleared by run u1)

Row: 0x007DB5C0 `?Split@CTCTavernGameCardBlackjack@@QAEXXZ`, 224 bytes. New row, C32V run form.
- Codex's source and test are unchanged (byte-identical to the return); the test is Codex's bucket-A includes-row form.
- PDB sets: egor, fablewin. No BOUNDS line.
- STATUS before: HELD on TRK:007dcb10 (on HEAD, the row's insert call would split 0x007DCB10). Run u1 clears it.

## Gates
- **Grade:** RELOCATION_MATCH PASS, strict and plain. Purity genuine. No banned text.
- **pk_all:** 11 EQ, 68 NOADDR, no EQ_AMBIG, no NEQ.
- **objcheck9:** 0 bad with u1's self symbols and the u1 + u1n tables applied (evidence/OBJCHECK9_after_u1.txt); that is the result that counts, since the row's insert spelling is bound only by this run's add.
- **Link:** 11 definers, 0 own duplicates at HEAD. Relinked with u1's four new objects in place of their HEAD definers: 0 duplicates (evidence/LINK_with_u1.txt).

## Table (TABLE_CHANGES.tsv: three adds, witness 0x007DB5C0)
- vector<vector<CCard*> >::insert (allocator spelling) -> 0x007DCB10 (u1's new self spelling).
- `?insert@?$vector@JV?$allocator@J@std@@@std@@QAEPAJPAJABJ@Z` -> 0x007DC750 (its own self spelling).
- `?ReorderCards@CTCTavernGameCardBlackjack@@QAEXXZ` -> 0x007DA810 (its own self spelling).

## Tracker
- evidence/TRACKER_SIM.tsv (read by the lander): the increment on top of u1 is empty. 0x007DB5C0 is already agree_pdb at a851b52337, and with u1 landed 0x007DCB10 stays agree_std.
- evidence/TRACKER_SIM_combined_u1_u1n.tsv: u1 + u1n together, the six u1 moves and nothing else.
- evidence/TRACKER_SIM_without_u1.tsv: this row on HEAD alone, for reference: 0x007DCB10 agree_std -> split_unknown. That is why u1 lands first.
- EXPECTED_MOVES.tsv: header only.

## DEBT
None (no EQ_AMBIG, the test is Codex's includes-row form). DEBT.tsv is header only.

## T3_PORT_QUEUE lines settled
None. T3_PULL.tsv is empty.

## Landing order
After u1.
