# wfr3 landing (2026-12-02): closure pool C11, 2 binder rows, 3 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C11/` (30 units: 3 ported, 7 header_lane, 20 held; VERDICTS one reason each).

## Rows

- 0x0043A2A0: calls GFACoordToVCoord through its header declaration (engine/SubtitleDrawGlobals.h). This is a rename-only proof (R521-1). Its row-local carriers are HEAD debt C11-D2.
- 0x0096A250 `CAIStateGroup_WhisperRetreat::Initialise`: the stand-in struct C / base_init are replaced by engine/CAIStateGroup_WhisperRetreat.h.

## Moves

- 0x009E21D0 and 0x0091D820: split_fixable -> agree_pdb.
- 0x0096A250: rtti_identified -> agree_pdb.
- agree_pdb is now 32,959.

## Pulled at landing (verifier block; ruling C11-R2 = hold)

- 0x005580B0 bridged row-local long stand-ins with `(EGameAction)` casts. That is stand-in debt (NF105, T3 nf312), and the engine headers exist, so it needs a header-lane port.
- The batch was edited per the porter's recipe: rows / RESULTS / UNITS / SELF_SYMBOLS / RENAME_MAP, the AreAllowedToCoexist replace, the 0x005578A0 move and T3 1297 were all dropped. The edited copy is batches/C11h.

## Rulings

- C11-R1: the targets 0x00C3D970 / 0x00C3F760 go to identity research (queued).

## Debt

- C11-D2: row-local carriers.
- C11-D3: mock tests.
- C11-D4: pre-existing non-self callee spellings.

## Gates

- land_all OK: lander 2/2, tracker exactly 3 moves, pk 0 NEQ, witness 1/1.
- purity genuine.
- T3: nf386 closed, 5 lines pulled and restored.
- multi-target lines 21 -> 21.
