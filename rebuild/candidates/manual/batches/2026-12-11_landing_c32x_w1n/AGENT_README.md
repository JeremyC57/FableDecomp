# C32X run w1n: new row 0x008F12D0 CTCTavernGameCardBase::ProcessInput (Codex pass 32, held by OWN:008f0b20)

Leaf `?ProcessInput@CTCTavernGameCardBase@@UAEXABVCInputEvent@@AAVCProcessedInput@@PAVCInputProcessTavernGame@@@Z` (Ego_r + FableWin).
Source: Codex's, unchanged (its row-local `inline` GetCardDef stays). Test: Codex's. The only change is the pass line, respelt to the
lowercase address the verifier's pass pattern wants (`008f12d0_TEST PASS`).

## Gates
| | plain | strict | test |
|---|---|---|---|
| 0x008F12D0 | RELOCATION_MATCH | RELOCATION_MATCH | PASS (includes-row) |

- Warning RELOC_UNCHECKED (multi-block TU). pk: 8 EQ / 48 NOADDR, no NEQ. Purity genuine / genuine. No banned text. objcheck9: 0 bad.
- **Link:** at HEAD, 1 duplicate (GetCardDef against the HEAD owner's selection-1 copy, evidence/LINK_008f12d0.txt). With w1's new owner
  object: 0 duplicates (evidence/LINK_with_w1.txt). The TU-mate caveat is in runs/w1/README.md.

## Landing files
- TABLE_CHANGES / CATALOG_CHANGES / BOUNDS / NAME_FIXES / DESCRIPTIVE_CHANGES: none.
- **DEBT:** R-HOSTMODEL. The test models the out-of-line callees.

## Tracker
- evidence/TRACKER_SIM.tsv: no move. 0x008F12D0 is already agree_pdb as a table target.
- Combined with the landings since a851b52337 and w1: no move (runs/w2n/evidence/TRACKER_SIM_combined_since_a851b52337.tsv).

## T3
T3_PORT_QUEUE: no line for 0x008F0B20 / 0x008F12D0 / 0x008F18C0 (my UNITS line OWN:008f0b20).

## Landing order
After w1.
