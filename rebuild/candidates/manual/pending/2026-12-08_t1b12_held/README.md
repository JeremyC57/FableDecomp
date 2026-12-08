# T1B12 held rows (2026-12-08)

Agent T1B12 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B12.md`). It landed three rows: b1 0x00F1CCE0, b2 0x00CE1C90 and
b3 0x00D45DD0 (`batches/2026-12-08_landing_t1b12_*`). Of the 15 rows in `T1B12_ROWS.tsv`, these are left:

- **Retried and still held on frame-slot residue** (HELD.tsv has what was tried):
  - 0x00D27D20 CQ_EndGameScript::DoTheCoolEffects: 36 slot pairs (drafts/d27d20).
  - 0x00D767F0 CQ_HangingTreeGoodScript::DoConversations: same size; only the string-temp / talkingPoint slot order differs (drafts/d767f0).
  - 0x00E8D2D0 CV_GhostGrannyNecklaceScript::GhostGrannyHints: 27 slot pairs (drafts/e8d2d0).
- **Not attempted (context):** 0x00D109F0 and 0x00D0FE80 (the CQ_BanditCampBossBattleScript movie-dtor TU). The drafts are in
  `pending/2026-12-08_t1b11_held` and `pending/2026-12-08_t1b10_held`.
- **Still held from T1B3:** the seven rows in `pending/2026-12-08_t1b3_held`.

DEBT.tsv lists the inferred statements of the three landed rows. FLAGS.tsv holds 0x00D45DD0's vtgate2 note on `??_7CScriptThing`, which was
there before this row. NOTES.md is the agent's log.
