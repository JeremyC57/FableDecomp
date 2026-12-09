# Agent DEF72 (2026-12-09): DEF71's leftovers (re-ports), then the naming queue (resume after DEF71)

Read `BRIEF_DEF71.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply to you unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentDEF72`; `W=$S/w23/wt_T1B2` (read-only, no git at all, at the main HEAD named in your start message).
- Resume point: `pending/2026-12-09_def71_held/` (AGENT_NOTES.md, AGENT_DEBT / FLAGS / HELD / NAME_FIXES, RULINGS with answers) and the batch
  READMEs `batches/2026-12-09_landing_def71_{nymph,ctex,sbdir,lhhttp,lhopen,stlsel}`. The work dir `$S/w23/agentDEF71` (tools, runs) is
  read-only for you; copy its tools and repoint them.
- **Agent NFB29 runs at the same time** in `$S/w23/wt_BEH69` / `$S/w23/agentNFB29` on the GameCODA sound rows: do not touch either, and take
  no queue line on a `CSal*` / `CCoda*` row.
- **Account B** still lands rows. Before each run, rowchk every row (UNMATCHED_ROWS.tsv, the B pools, `batches/*acctB*/rows.txt`, T3, claims).
- Rulings in force: RN71-1 (b) (0x0055F710 is left alone until B answers), RN71-2 (0x00638540 Init held behind T3 def60_bq409), RN71-3
  (0x00561980 / 0x005621B0 held behind T3 nf373). Run lstpb (0x007C5080) is held by the coordinator behind B's T3 line: do not redo it.
- A header that includes siblings by bare name (LHHttpHeaderStatus.h form) cannot be graded through `HEADERS/` alone: ship a `GRADE_OVERLAY/`
  and say so at the top of the README.
- Census before every table delete; RESULTS.tsv `old` / `new` always full symbols; when a delete is refused by the safety check, leave the
  directory and report it, do not route the delete through another tool.
- Budget: hand each closed run back by message at once; stop starting runs at about two thirds of your context. Small runs first.

## Scope, in order (one run each)
1. Small model ports DEF71 left in DEBT: 0x0055E850 / 0x0055EA80 onto the shared GetScoreboardImageCacheDir declaration; 0x00840070 /
   0x00563410 LHHttp2 models onto engine/LHHttp2.h (fix the stale `SetConnectionDetails // 0x0083FB20` comment only through an add-only-safe
   comment edit proven by ppid, or flag it); the duplicate SetConnectionDetails line in reloc_bindings.tsv (flag it with the exact line
   numbers; the coordinator removes it).
2. The five rows with the generated self `@OnDie@4`: 0x004A9B50, 0x004A9B70, 0x004BB990, 0x00566150, 0x009C1E70 (find each real name: PDBs,
   vtable slot, callers; one run per proven name or family).
3. Header ports of 0x0091D930 / 0x0093D580 (add-only opt-in on engine/CAIStateGroup_EnemyCreatureBase.h declaring
   IsInRangeOfHiddenPosition), then 0x0080F270's row-local class models, then the full re-port of 0x0070A570 (DEBT says what it must reproduce).
4. Then the next open lines of `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv` after the PRIORITY blocks, cheapest first, A rows only.

Not yours: T3 debts 0x009E6530 / 0x00C25860 / 0x004C3090 and the pick-any half of 0x007C5080 (the differing copies are emitted by B's rows:
asked of B in the log), 0x00698840 (T3 nf300), 0x00C46860 (R-NFB16-2, owner), and every owner question listed in BRIEF_DEF64.
