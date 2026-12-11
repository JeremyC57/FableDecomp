# C32X run w2n: new row 0x008F18C0 CTCTavernGameCardBase::UpdateHighlightedCard (Codex pass 32, held by OWN:008f0b20)

Leaf `?UpdateHighlightedCard@CTCTavernGameCardBase@@UAEXXZ` (Ego_r + FableWin). Source: Codex's, unchanged (its row-local `inline`
GetCardDef stays).

## Test port
Codex's test did not compile in the verifier (TCC_FAIL): it included a Codex-local `respell/004bffc0/004bffc0.cpp`. The port
(`tests/008f18c0_test.cpp`) makes three changes:
- It defines FABLE_TEST_LINK_SUBJECT, so it links the row object.
- It drops the Codex-local include and models ClearHighlighted 0x004BFFC0 as a forward to the test's ClearMeshEffect model. Retail
  0x004BFFC0 is one `jmp` to 0x004BFE20 ClearMeshEffect.
- It prints the pass line with the lowercase address the verifier's pass pattern wants.

The cases are unchanged: 5544 cases, PASS.

## Gates
| | plain | strict | test |
|---|---|---|---|
| 0x008F18C0 | RELOCATION_MATCH | RELOCATION_MATCH | PASS (links-row) |

- pk: 6 EQ / 43 NOADDR, no NEQ. Purity genuine / genuine. No banned text. objcheck9: 0 bad.
- **Warning RELOC_NAME:** `?ClearHighlighted@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z` is bound to 0x004BFFC0 already. The landed
  0x004BFFC0 row's catalog label is `_global::TailJmp_ClearMeshEffect_004bffc0` and its self symbol is `_Forward`, but the name is in Ego_r and
  FableWin (`egor_pdb_names.tsv`, `fablewin_pdb_names.tsv`, exact match). Queued as unit RESPELL:004bffc0 (later, own small run). The table also
  binds the namespace-less `?ClearMeshEffect@CTCGraphicAppearance@@QAEXPAX@Z` to 0x004BFFC0 (witness 0x00646709; reloc_audit RELOC_CONFLICT),
  which that run must settle.
- **Link:** at HEAD, 1 duplicate (GetCardDef against the HEAD owner's selection-1 copy, evidence/LINK_008f18c0.txt). With w1's new owner
  object: 0 duplicates (evidence/LINK_with_w1.txt). The TU-mate caveat is in runs/w1/README.md.

## Landing files
- TABLE_CHANGES / CATALOG_CHANGES / BOUNDS / NAME_FIXES / DESCRIPTIVE_CHANGES: none.
- **DEBT:** R-HOSTMODEL. The test models the callees, including the ClearHighlighted forward.

## Tracker
- evidence/TRACKER_SIM.tsv: 0x008F18C0 `-` -> agree_pdb. Base: a851b52337.
- **evidence/TRACKER_SIM_combined_since_a851b52337.tsv:** the sim with the t1 / u1 / v1 respells and self fixes, the t1 / t1n / u1 / u1n / v1n table
  changes, the new rows t1n / u1n / v1n (0x006A03A0 / 0x007DB5C0 / 0x009C5170), w1's source, and w1n + w2n.
  - It shows the landed runs' own moves, including 0x006A03A0 and 0x009C5170 -> agree_pdb, plus 0x008F18C0 -> agree_pdb as the only new move.
  - 0x007DCAD0 reads agree_std there only because the coordinator's descriptive line is not simulated.

## T3
T3_PORT_QUEUE: no line for 0x008F0B20 / 0x008F12D0 / 0x008F18C0 (my UNITS line OWN:008f0b20).

## Landing order
After w1.
