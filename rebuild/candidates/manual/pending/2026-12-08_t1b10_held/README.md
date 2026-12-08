# T1B10 held rows (2026-12-08)

Agent T1B10 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B10.md`) landed run fist, b1 0x00E83D50 and b2 0x00E4E800
(`batches/2026-12-08_landing_t1b10_{fist,b1,b2}`). Held, with drafts here (HELD.tsv, NOTES.md):
- 0x00E8D2D0 CV_GhostGrannyNecklaceScript::GhostGrannyHints: size 3275 EQ and the call sequence EQ; 27 stack-slot positions differ in the three
  loop-body if-blocks and the BanditKilled block. None of 13 source variants (loop guards, return v break, else-wrap, scope braces, declaration
  order, tail at function scope) moved them. Draft: e8d2d0/ (head.inc + body.inc).
- 0x00D0FE80 CQ_BanditCampBossBattleScript::ProcessHostageCutscenes (retry of T1B9's v4, 2870 v 2921): stack slots 0x48 / 0x58 swapped and one
  more out-of-line movie dtor call in retail. b2's for(;;) head does not apply (guarding the main loop gives 2741). Draft: d0fe80/.
- Not attempted (context): 0x00D109F0 (same TU and movie-dtor problem as 0x00D0FE80; survey in NOTES.md), 0x00E06440, 0x00D27D20, the 0x00D767F0
  retry, 0x00F1CCE0, 0x00CE1C90, 0x00D45DD0. The seven T1B3 rows stay held. Remaining list: `pending/2026-12-06_alloc_factories/T1B11_ROWS.tsv`
  (17 rows), queue `PRIORITY t1b11`.
- Tool note: T1B10's `t2/vrun.sh` printed stale diff counts on a match until it cleared its scratch files before each compile.
