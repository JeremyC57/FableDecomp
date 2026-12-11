# Landing c32x_o7 (2026-12-11): 0x007D00F0 CTCTavernGameShoveHaPenny::FrameUpdate from the Codex pass 32 return (new test)

Agent C32X; coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates, after the in-place
units `batches/2026-12-11_landing_c32x_o7own` (previous commit: GetSubDef<CTavernGameShoveHaPennyDef> to the pick-any form) and
`batches/2026-12-11_landing_c32x_gdown` (same commit: GetSubDef<CTavernGameDef> to the pick-any form), with `c32x_gdef` alongside. Codex's
source is used unchanged. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x007D00F0 | CTCTavernGameShoveHaPenny::FrameUpdate (Ego_r + FableWin) | RELOCATION_MATCH |

## Test
Codex supplied none; the agent wrote a linked behaviour test (`tests/007d00f0_test.cpp`, hostmodel links-row): 6912 cases PASS, and a change to
the fixture's def `Rounds` value makes it fail (it checks the row's behaviour).

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:` (graded in a sandbox carrying o7own's owner); test PASS;
  purity genuine; pk_all 4 EQ, 39 NOADDR, 0 NEQ, gained-copy check 0 holds; objcheck9 0 bad. Full link over every definer of both sub-def getters
  the row emits (25 objects: 7 copies of the ShoveHaPenny getter, 16 of the CTavernGameDef getter, plus the row): 0 duplicates, 0 selection-1
  copies (evidence/LINK_o7.txt).
- **Coordinator landing (logs/):** vland --land strict 1 of 1; objcheck 0 bad; manifest line OK; multi-target 20 -> 20.
- **Tracker:** exactly the 1 expected move (0x007D00F0 `-` -> agree_pdb), 0 new splits. The gate's split pair `...@007cf860<>CalcScores` comes
  from the landed row's short leaf (no name error, no new split).

## Table
One add, witness 0x007D00F0: `?CalcScores@CTCTavernGameShoveHaPenny@@QAEXXZ` at 0x007CF860.

## Debt
None.

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
