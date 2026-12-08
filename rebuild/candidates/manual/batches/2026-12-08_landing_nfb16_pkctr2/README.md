# Landing nfb16_pkctr2 (2026-12-08): 15 PKCTRRedblackTree destructor binders onto libpk/PKCTRRedblackTree.h (R-NFB13-1, part 1 of the binders)

Agent NFB16 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB16.md`, queue `PRIORITY nfb16`), coordinator account A. Agent README: AGENT_README.md.

## Rows (15 binder ports, 0 held)
- Each row's local non-virtual tree model is replaced by libpk/PKCTRRedblackTree.h, so it calls the destructor as `??1PKCTRRedblackTree@@UAE@XZ`
  (0x00C19250, landed by `_nfb16_pkctr1`). Selves unchanged. No header change.
- Lands non-strict under R-NFB11-3: the strict-leaf grade is identical at HEAD and after.

## Landing
- Lander: 15 landed, 0 held. Multi-target lines: 21 -> 21. Tracker: 0 moves (as expected).
- reloc_bindings: 1 hand rewitness (HAND_TABLE_CHANGES.tsv), applied by hook after land. `??1PKCTRRedblackTree@@QAE@XZ 00c19250` moves its witness
  from 0x00C0A160 (this run, now UAE) to B's 0x00C2CC60, the last object calling QAE (R-NFB16-1, asked in COORDINATION_LOG).
- pk: 0 leaf-referenced NEQ, 0 debt lines.
- Witness: 60 of 61 control lines reproduced; the post stage FAILs on one line, accepted as HEAD debt by the coordinator:
  - `??1CSoundEventManager@@UAE@XZ 00c13470` names 0x00C09380 (~CSoundSystem) as witness. Its object calls the QAE spelling through a local
    non-virtual model, and so does HEAD's object (logs/head_00c09380_nm.txt). Not this run's. Follow-up F-NFB16-8: port 0x00C09380 onto
    libpk/CSoundEventManager.h.
  - The derived QAE add for it is other_spelling, so it is skipped (DERIVED_skipped.tsv).
