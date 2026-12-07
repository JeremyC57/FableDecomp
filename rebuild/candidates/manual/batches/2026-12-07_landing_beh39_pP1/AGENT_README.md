# runs/pP1 (agent BEH39, 2026-12-07): two pool Allocs (new rows) -- READY (batch form: `batches/p1/` holds the same rows.tsv / payload.json / vland.log)

| address | class | grade |
|---|---|---|
| 0x0090279B | CAIStateGroup_MazeTutorialBattleRespondToLightning::Alloc (0x24, inline R1 implicit ctor: `call ??0CAIStateGroup_MazeBase 0x00900720`, vftable 0x0128C314) | RELOCATION_MATCH PASS, strict headers + strict leaf |
| 0x00902A0E | CAIStateGroup_HoverHornetQueenTakeDamage::Alloc (0x28, inline R1 implicit ctor: `call ??0CAIStateGroup_EnemyCreatureBase 0x008FF720`, vftable 0x0128C7B4) | RELOCATION_MATCH PASS, strict headers + strict leaf |

- Why now: BEH7 / BEH8 held both for a vftable slot bound to a stand-in spelling (0x00954E30 IsRunnable, 0x0095B280 Update); both slots were respelt since. A fresh triage
  (tools/pooltri.py: every retail vftable slot's tracker status in the worktree HEAD) shows these two, and 0x009032BC, as the only CAIStateGroup pool rows with no non-agree slot.
- Sources: BEH7's drafts (`agentBEH7/scratch/ib/src/`), plus, for 0x0090279B, the landed sibling 0x0090270B's MazeBase preamble (`FABLE_RETAIL_MAZE_TUTORIAL_PASS29`,
  `FABLE_RETAIL_CINTELLIGENTPOINTER`, a `class CThing;` forward declaration): without it the base ctor relocation spelt `??0CAIStateGroupBase@@QAE@XZ` (RELOC_CONFLICT WARN);
  for 0x00902A0E the EnemyCreatureBase opt-in set of the landed siblings 0x0090295A / 0x009029C6 (without it vtgate2 BAD at slots 1/2/8/9/11/20 and a short table).
- Gates: vland strict headers + strict leaf, no WARN, no RELOC_IDENTITY; relocation-symbol check OK (operator new, the base ctor and the own vftable, all existing binding lines);
  vtgate2 GATE2 OK (every emitted table, incl. ??_7CAIStateGroup_EnemyCreatureBase / HoverMovementBase / MazeBase); pk_all EQ=5/4, NEQ=0 (nothing to symeq);
  ppcheck: 0 ctor declarations in both (R1: Ego_r + FableWin compiler-generated, R1_CTOR_FLAGS.tsv); no header touched.
- New rows: NEWFILES.tsv gives the landed paths (rows and tests); the worktree manifest already carries both pool rows (the coordinator adds the real manifest rows at landing).
  land_check pre: n/a (it needs orig/ = HEAD for every row; these rows have no HEAD source) -- graded and gated as the BEH9 b3 pool batch was.
- EXPECTED_MOVES: none, inferred (not simulated): both addresses are agree_pdb from their binding lines already and each self equals the bound spelling; trksim2 did not register the new rows (its shadow manifest carries only the worktree's 6-column pool lines, landed stayed n).
- 0x009032BC (CAIStateGroup_JackOfBladesStage3), the third clean-slot row, is not re-attempted: BEH8's NF532-4 hold is a gained pick-any `~vector<CIntelligentPointer<CThing>>`
  NEQ at 0x004406D0 (30 v 50 bytes) from the JackOfBladesBase header's std::vector member, not a slot (HELD).
- Derived `??_E` slot lines: not derived (slotderive / slotscreen not run; the emitted tables' slot 0 is `??_E<Class>`, which vtgate2 compared as ??_G bytes EQ); any such line would be a derived `??_E` line, never applied.
- Base check: every header these rows include is unchanged in /home/user/FableDecomp (read-only cmp); no pool row is landed in main.
