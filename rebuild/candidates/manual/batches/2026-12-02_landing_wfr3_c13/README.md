# wfr3 landing (2026-12-02): closure pool C13, 2 binder rows, 2 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C13/` (27 units: 1 ported, 11 header_lane, 15 held; VERDICTS one reason each).

## Rows

- 0x005546F0: the global CChangingStateComponent stand-in is replaced by the engine header; it calls the target by its PDB spelling.
- 0x0054E640 `?Initialise@CViewport@NUISystem@@UAEXXZ`: a partial of u11 (ruling C13-R1, yes). It narrows 0x0052C730 from 3 to 2 spellings; u11 waits for C13-F4.

## Moves

- 0x0052C920 and 0x0054E640: split_fixable -> agree_pdb.
- agree_pdb is now 32,968.

## Not handed

- 0x00AA4CA0 (u17) and 0x00A98AF0 (u18) probed RELOCATION_MATCH. They were not handed because other landed rows still emit the same old pairs, so neither would move a record.

## Bookkeeping

- T3: nf294 0x0052C920 closed. nf384 0x00547360 kept, matched by content.
- The stale line numbers and the census file name in the hand-back are noted by the verifier; the census itself was verified.

## Gates

- land_all OK: lander 2/2, tracker exactly 2 moves, pk 0 NEQ, witness OK.
- purity genuine.
- multi-target lines 21 -> 21.
