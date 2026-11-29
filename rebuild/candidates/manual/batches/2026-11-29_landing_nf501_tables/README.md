# NF501 table lines (2026-11-29): 79 witnessed relocations that surface hidden splits

Two table-only batches from NF501's witness pass, applied with the stock apply_table.py (79 `add`, 0 misses, no new multi-target
symbol). The hand-back is in `pending/2026-11-29_nf501_handback/`: BLINDSPOT.md, FOLD.md, NOTES.md, the tools.

| Batch | Lines | From |
|---|---:|---|
| w1 (`w1_HAND_TABLE_CHANGES.tsv`) | 9 | the 253 open `_$E` rows |
| w3 (`w3_HAND_TABLE_CHANGES.tsv`) | 70 | a random 1,000-row sample of landed rows |

## What the lines do: they lower the done count, on purpose (R495-2)
The table recorded none of these (symbol, target) pairs. Each line is a call or data reference that a landed row's compiled leaf
actually makes. Where that spelling differs from the target's agreed one, the address was counted as agreed while two spellings
existed. The table hid the split.

**Tracker** (against the status after the sidecar commit; `MOVES.tsv` lists every address): 42 addresses change status. This is
exactly NF501's dry run, address for address.

| Before -> after | Addresses |
|---|---:|
| agree_pdb -> split_fixable | 17 |
| standin -> split_unknown | 8 (the target gains a second spelling) |
| agree_std -> split_unknown | 7 |
| agree_descriptive -> split_unknown | 5 |
| agree_unverified -> split_unknown | 2 |
| agree_std -> standin | 2 (`_$E` rows 0x0121A770 / 0x0121EC60 reopen: their datums show stand-in spellings, so R498-2 reopens them correctly) |
| agree_descriptive -> split_fixable | 1 |

`SURFACED_KINDS.tsv` gives the kind of each w3 split:
- most are stand-in or made-up helper names, such as `?CTCBattleCharge_dtor@@YIX..` and `?Dtor@CThingMap@@` where the self is `??1X`;
- 1 differs only in access/const letters (0x0064A37B);
- 0x00519970 and 0x00990A10 are one STL member under two instantiations: fold candidates to compile;
- 0x0066ECBE, 0x006924B0 and 0x00800020 bind a different function name: identity questions.

## The coordinator's checks
- **Reproduced:** each of the 34 lines that surface a split was re-derived by compiling its witness row (33 rows) with NF501's
  `witness501.py one` (reloc_identity, under the coordinator's own locks). 34 of 34 pairs reproduce.
- **Address-level compare:** the tracker's per-address changes equal NF501's TRKCMP lists exactly; no address is outside them.
- **Held by NF501:** 202 lines, not applied (HELD_LINES in the hand-back).
  - `_$E<n>` thunk references and file-static datums at many targets: R501-4 / R501-5 keep them out of the table.
  - Untracked targets.
  - Stand-in symbols the table binds at another target (they would be new RELOC_CONFLICTs).

## What this means for the done figure
- **The sample:** in NF501's 1,000-row sample, compiling surfaced 27 addresses counted as agreed that are really split, 17 of them
  agree_pdb.
- **Scaled:** that is up to about 1,500 catalog-wide. Targets repeat, so this is an upper bound. No corrected percentage is published.
- **The full witness pass** (about 23 compile-hours) waits until BLINDSPOT.md's 85 sample rows are read for what predicts a miss.
