# Landing c32x_tp1 (2026-12-11): two test-only Codex pass 32 rows, 0x008722D0 and 0x008E8E50 (tests ported)

Agent C32X (test-only batch 1 of the 19 Codex rows whose only gate was the test); coordinator account A landed it with
`session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates. Codex's row sources are used unchanged. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x008722D0 | NCameraModes::CStringAndCageBase::UpdateStringLength (Ego_r + FableWin) | RELOCATION_MATCH |
| 0x008E8E50 | NCreatureMode::GetStrafingAnimationName (Ego_r + FableWin) | RELOCATION_MATCH |

## Test ports
Both tests are ported to the repo contract (FABLE_TEST_LINK_SUBJECT, Codex's linker aliases removed) and link the row; their counters equal
Codex's linked runs.

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on each row's own `// Flags:`, no warnings; tests PASS; purity genuine (source and
  test), no banned text; pk_all 0x008722D0 11 NOADDR, 0x008E8E50 2 EQ / 11 NOADDR, 0 NEQ, gained-copy check 0 holds; objcheck9 0 bad;
  full-definer link 0 duplicates with every definer compiled; strong-copy check clean (template index plus a grep of rebuild/src/compiled and
  rebuild/include for out-of-class non-inline definitions of the 19 non-template symbols the two objects define).
- **Coordinator landing (logs/):** vland --land strict 2 of 2; objcheck 0 bad; manifest relabels (`_global ParticleMorph_UpdatePositionWithVelocity`
  -> `NCameraModes::CStringAndCageBase UpdateStringLength`; `_global GetStrafeAnimationName` -> `NCreatureMode GetStrafingAnimationName`, the label
  that held nf439's 0x008E9110 on RELOC_NAME); multi-target 20 -> 20.
- **Tracker:** 0 moves (both already agree_pdb through their callers' spellings), 0 new splits.

## Table
No change.

## Debt
- **Test models** (R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5): 0x008722D0's test defines the two slot-31 bodies
  (0x00873480, 0x0069DDE0) and models 0x0084F1B0, 0x0084D080, 0x004C73D0; 0x008E8E50's test models C3DVector::AccurateNormalise 0x00A14440.

## Bookkeeping
Both rows leave UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; their pass 32 RESERVED.tsv lines read `landed`.
