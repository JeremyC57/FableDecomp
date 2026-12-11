# Landing c32x_g1n (2026-12-11): 0x0062CBB0 CWorld::EATempWorldEventForWhateverYouWant from the Codex pass 32 return (Tier-1b row)

Agent C32X; coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates, after the in-place unit
`batches/2026-12-11_landing_c32x_g1` in the same working tree, and both go in one commit. Codex's source and test are used unchanged.
Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x0062CBB0 | CWorld::EATempWorldEventForWhateverYouWant (Ego_r + FableWin) | RELOCATION_MATCH |

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:`; test PASS; purity genuine; pk_all 18 EQ, 77 NOADDR,
  0 NEQ; full-definer /FORCE link 0 duplicates against HEAD's definers and with g1's new 0x0062E840 object (evidence/LINK_with_g1.txt); objcheck9
  0 bad once g1 + g1n's table lines and g1's self are in (`?GDummyBool@@3_NA` is an Ego_d-only name).
- **Coordinator landing (logs/):** vland --land strict 1 of 1 (no swept tag); objcheck 0 bad; manifest line OK (relabel `_t1b sub_0062cbb0` ->
  `CWorld EATempWorldEventForWhateverYouWant`); multi-target 20 -> 20. The extent ends in padding (no BOUNDS).
- **Tracker:** exactly the 1 expected move on top of g1 (0x013B83C4 `-` -> agree_pdb), 0 new splits.

## Table
`?GDummyBool@@3_NA` 0x013B83C4 (Ego_d, one PDB set) and the new GetAllThings spelling 0x0062E840 (witness 0x0062CBB0), written by vland.

## Debt
- **Test model-only** (R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5).

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
