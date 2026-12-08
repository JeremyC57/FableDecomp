# NFB12 held work (2026-12-08)

Agent NFB12 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB12.md`) landed all eight runs (`batches/2026-12-08_landing_nfb12_*`):
- sort829, vlong, cam, shape2, binders303 and fillnav1;
- nfb9b and pkdtor, each on its second hand-back.

Its answer to B on 0x00616580 is at `pending/2026-12-08_nfb12_answers/B_ANSWERS.md`. The agent's root files are here as AGENT_*.tsv; the
landing order is in AGENT_NOTES.md and all 45 tracker moves in EXPECTED_MOVES_ALL.tsv.

## Held (AGENT_HELD.tsv)
- **0x00A25530** (acctB_b12b13 line 2): waits on its T3 lines access1 / access2 / nf317 / nf321.
- **0x00697E20 / 0x0069C2F0** (cam): their drafts grade RELOCATION_MATCH. They wait on T3 nf314 / nf295, the stand-in binders 0x00698D10 /
  0x00699970 / 0x00698F50 (F-NFB12-1).
- **0x007624E0** (shape2, F-NFB11-1): waits on T3 nf303's EShape line.
- **def58it** (13 iterator / distance selves): triaged and held, because there are no call sites and no PDB names (DEF58IT_TRIAGE.tsv).
- **Seven fills:** 0x0085D6C0 needs a CThingMapCell model first. The rest are in `batches/2026-12-08_landing_nfb12_fillnav1` evidence/TRIAGE.tsv.
- **0x00C2C6E0 / 0x00C2C6B0 / 0x00C38550** (pkdtor): the first two wait on B's libpk ~CFlagOverride opt-in. The third's class is unidentified.

## Follow-ups (AGENT_FLAGS.tsv)
- F-NFB12-1: the cam stand-in binders.
- F-NFB12-2: shape2's stand-in bindings under 0x00762E10.
- F-NFB12-3: the CSymbolMap header port of 0x006F9BE0 / 0x006FD400 (row-local models today, R-NFB11-3).
- F-NFB12-4: F-NFB11-4 / -5 (0x00C36340, 0x00AD3720).
- D-NFB12-1: 0x00B97A80 binds 0x00B97250 by a stand-in name.
- Also seen in pkdtor's witness table:
  - 0x00C2C8F0's self is a made-up spelling while the table binds `?HandleEvent@CEventScript@@`;
  - 0x00C19250's self is `??1CListNode_00c19250@@QAE@XZ` while the table binds ??1PKCTRRedblackTree.

## Rulings (AGENT_RULINGS_NEEDED.tsv)
- R-NFB12-1 is informational (0x00829950 is Sort, 0x00829970 is Update).
- R-NFB12-2 / -3 need edits in B's 0x0069A2A0. They are logged for B.
