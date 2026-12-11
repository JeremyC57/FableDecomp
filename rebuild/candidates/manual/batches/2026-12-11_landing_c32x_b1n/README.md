# Landing c32x_b1n (2026-12-11): five new rows from the Codex pass 32 return, cleared by unit batch b1

Agent C32X; coordinator account A landed them with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates, after the in-place
batch `batches/2026-12-11_landing_c32x_b1` in the same working tree, and both go in one commit. Agent README: AGENT_README.md.

| address | row | grade | cleared by |
|---|---|---|---|
| 0x0091E270 | CAIStateGroup_HoverAttack::IsEnemyRunningAway (513 B) | RELOCATION_MATCH | U1 |
| 0x004112A0 | CPersistTraits<CActionInputControl>::TransferIn (705 B, `/d2inlT145 /d2inlS15`) | RELOCATION_MATCH | U2 |
| 0x007C0AD0 | NThingShot::CreateShot (938 B) | RELOCATION_MATCH | U4 |
| 0x006A64D0 | CThingPhysical::DrawPreparePrimitivesForRendering (865 B) | RELOCATION_MATCH | U5 |
| 0x00825E00 | CReplaceSerialise<Cell3, Cell2>::ConvertPreviousUnknownVersionUp (263 B) | RELOCATION_MATCH | U7 |

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on each row's own `// Flags:`; test PASS; purity genuine, no banned text; pk_all EQ and
  NOADDR only; full-definer /FORCE link with b1's six new objects 0 duplicates; objcheck9 0 bad once b1's table lines are in.
- **Coordinator landing (logs/):** vland --land strict 5 of 5 (no swept tag); objcheck 0 bad; catalog flags OK; manifest lines OK; multi-target
  20 -> 20. `keypayload.py` changed one text (retail class keys); every row graded and passed after it.
- **Tracker:** 0 moves on top of b1 (b1's replace lines already bound these targets), 0 new splits.

## Tests (bucket B ports)
Codex's tests for 0x0091E270, 0x004112A0 and 0x00825E00 did not link under the repo contract (test object + row object only). Each port adds
test models of the row's out-of-line callees; Codex's cases and checks are otherwise unchanged; 0x0091E270's `/alternatename` pragmas are removed.

## Table, bounds
- Four bindings: `??0CThingDrawInformation@@QAE@XZ` 0x006A4B30, `CTCCreatureGenerator::DrawDebugInfo` 0x0074BC20 (witness 0x006A64D0),
  `CCountedPointer<Cell3>::DeleteData` 0x00822DF0 and `CReplaceSerialise<Cell2, Cell1>::ConvertPreviousUnknownVersionUp` (witness 0x00825E00).
  GEnableShots / GDisplayPhysicsDebug come from b1's replace lines.
- BOUNDS: 0x006A6840 (49 B) and 0x00825F10 (14 B), the code after 0x006A64D0 / 0x00825E00.

## Debt
- 0x0091E270, 0x004112A0, 0x00825E00: **test models the callees** (ported link-subject tests); 0x006A64D0: **test model-only** (Codex's).
  R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5.

## Bookkeeping
The five rows leave UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; their pass 32 RESERVED.tsv lines read `landed`.
