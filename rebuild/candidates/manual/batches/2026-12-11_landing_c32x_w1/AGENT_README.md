# C32X run w1: owner fix for 0x008F0B20 CTCTavernGameCardBase::GetCardDef (unit OWN:008f0b20, ruling R-LNK2005-HEADER form)

One landed row, re-authored in place (`rows/008f0b20.cpp` replaces `00/8f/CTCTavernGameCardBase_GetCardDef_008f0b20.cpp`; path unchanged).
Leaf unchanged: `?GetCardDef@CTCTavernGameCardBase@@QAEXPAV?$CDefPointer@$$CBVCTavernGameCardBaseDef@@@@@Z` (Ego_r + FableWin).

## Why
- Codex pass 32 rows 0x008F12D0 ProcessInput (w1n) and 0x008F18C0 UpdateHighlightedCard (w2n) define GetCardDef as a row-local `inline`
  (c2 keeps it as an out-of-line call, so their objects emit it as a pick-any COMDAT, selection 2).
- The HEAD owner defines it strongly (selection 1, NODUPLICATES), so each Codex row links with LNK2005 against it (own_dups=1 in both
  new-row runs at HEAD).
- **The change:** the owner now carries the same `inline` body verbatim, on the define / include set of the held row 0x008F12D0, plus an
  anonymous-namespace helper that takes its address (`Fidelity: scaffolding, not retail`), so the object emits the one pick-any COMDAT like the
  Codex rows (the form of the C32W h-units; GOTCHAS nf86 / nf88; 0x008C7A70). Bytes unchanged.

## Gates
| | plain (head / new) | strict (head / new) | test |
|---|---|---|---|
| 0x008F0B20 | RELOCATION_MATCH / RELOCATION_MATCH | RELOCATION_MATCH / RELOCATION_MATCH | PASS (landed test, unchanged) |

- pk: 1 EQ / 20 NOADDR, no NEQ. Purity genuine. No banned text. PDB sets egor, fablewin.
- objcheck9 on the new object: 0 bad (evidence/OBJCHECK9_new.txt).
- inplace: no self-symbol change, so there is no SELF_SYMBOLS.tsv (relabel.tsv header only).
- evidence/LINK_batch.txt: the w1 / w1n / w2n objects link with 0 duplicates.

## TU-mate caveat (R-TUMATE, before this batch)
- Six landed TU-mates carry their own same-TU strong copy of GetCardDef, selection 1: 0x008F0B80, 0x008F0BD0, 0x008F0EB0, 0x008F10B0,
  0x008F1E30, 0x008F2280. All six sources define it without `inline`. Selection 1 was checked by compiling 0x008F0B80 and 0x008F0BD0
  (work/tum).
- At HEAD they already clash with each other and with the HEAD owner (evidence/LINK_batch.txt, last block: the HEAD owner and 0x008F0B80 /
  0x008F0BD0, 1 duplicate). This batch does not add a clash among the new objects, and it does not remove the TU-mates' clash.
- Follow-up I can build if wanted: port the six TU-mates' copies to the same `inline` body (pick-any), to clear the duplicate.

## Landing files
TABLE_CHANGES, CATALOG_CHANGES, DESCRIPTIVE_CHANGES, DEBT: header only. EXPECTED_MOVES: none.

## Tracker
evidence/TRACKER_SIM.tsv: no move (0x008F0B20 stays agree_pdb). Base: trk/rec.json at a851b52337. The combined sim with every landing since
then (t1 / t1n / u1 / u1n / v1 / v1n) plus w1 / w1n / w2n is runs/w2n/evidence/TRACKER_SIM_combined_since_a851b52337.tsv.

## Base / T3
- orig/ matches a851b52337. None of my landed runs since then (t1 / t1n / u1 / u1n / v1 / v1n) touches 0x008F0B20; not re-checked against 713fa0f5a2.
- T3_PORT_QUEUE: no line for 0x008F0B20 / 0x008F12D0 / 0x008F18C0 (my UNITS line OWN:008f0b20).

## Landing order
w1 first, then w1n and w2n (either order).
