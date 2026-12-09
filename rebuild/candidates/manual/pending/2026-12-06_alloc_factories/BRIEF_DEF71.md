# Agent DEF71 (2026-12-09): DEF70's leftovers, B's queued name fixes, then the next naming-queue lines (resume after DEF70)

Read `BRIEF_DEF70.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply to you unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentDEF71`; `W=$S/w23/wt_T1B2` (read-only, no git at all, at the main HEAD named in your start message).
- Resume point: `pending/2026-12-09_def70_held/` (AGENT_NOTES.md, AGENT_DEBT / FLAGS / HELD / NAME_FIXES) and the six batch READMEs
  `batches/2026-12-09_landing_def70_{evfun,tmap,tag2,ora2,glr,img}`. The work dir `$S/w23/agentDEF70` (tools, runs) is read-only for you; copy its tools.
- **Agent NFB28 runs at the same time** in `$S/w23/wt_BEH69` / `$S/w23/agentNFB28` on the GameCODA sound rows: do not touch either.
- **Account B** still lands rows. Before each run, rowchk every row (UNMATCHED_ROWS.tsv, the B pools, `batches/*acctB*/rows.txt`, T3, claims).
- Two rules learned from DEF70's landings (both cost a relanding or a fix commit):
  1. **Census before every table delete**: grep / compile-check the landed sources for any other row binding the spelling
     (`evidence/CENSUS_only_binder.txt` form). The table keeps one witness per symbol and no gate rechecks other rows after a delete. If another
     row binds it, move the witness instead of deleting, and leave the T3 line open.
  2. **RESULTS.tsv columns `old` and `new` always hold full symbols**, also for calls-only rows (old = new = the self) and funclet rows (the
     parent's self). Never `(unchanged)` or `(parent self)`: the lander compares the object's symbol with `new` and holds the row.
- Rulings answered: RN70-1 (a stand-in self at a pick-any owner does not block a scaffolding opt-in; queue the self respell), RN70-2 (a
  SELF_SYMBOLS line for a row that had none is the wanted form).
- When a delete is refused by the safety check, leave the directory and report it; do not route the delete through another tool.
- Budget: hand each closed run back by message at once; stop starting runs at about two thirds of your context. Small runs first.

## Scope, in order (one run each)
1. 0x0080F270 CTCNymph::PickNewTargetPos: the parameter port DEF70 did for 0x0091D930 (closes T3 nf308 0x0074A5D0 and its stand-in line).
2. Stand-in self respells flagged by DEF70: 0x0042913A (`ShareData<CTexture>`), 0x005669C0; the made-up `?GetSaveDir@@YI...` binder line at
   0x0041A5B0 (witness 0x0055EA80; real name `NResourceDirectoryNames::GetScoreboardImageCacheDir`); 0x00638540 Init (`AAVCWorld` in both PDBs).
3. B's queued lines for A: `NAME_FIXES_QUEUE.tsv` lines `acctB_b13*`, and T3_PORT_QUEUE debt 0x009E6530, 0x007C5080, 0x00C25860, 0x004C3090
   (read B's newest COORDINATION_LOG lines first; A rows only).
4. 0x0070A570 (full re-port; DEBT says what it must reproduce) and the header port of 0x0091D930 / 0x0093D580.
5. Then the next open lines of `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv` after the PRIORITY blocks, cheapest first, A rows only.

Not yours: 0x00698840 (T3 nf300), 0x00C46860 (R-NFB16-2, owner), 0x008FCF90 (T3 nf315) unless its line is resolved by your port, and every owner
question listed in BRIEF_DEF64.
