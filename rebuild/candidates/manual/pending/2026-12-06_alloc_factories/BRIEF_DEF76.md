# Agent DEF76 (2026-12-09): the naming queue, continued (resume after DEF75)

Read `BRIEF_DEF75.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply to you unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentDEF76`; `W=$S/w23/wt_T1B2` (read-only, NO git at all, not even read-only commands; at the main HEAD named in
  your start message; it has all five `batches/2026-12-09_landing_def75_*` landed).
- Resume point: `pending/2026-12-09_def75_held/` (README.md with rulings RN75-1..3, AGENT_NOTES.md, AGENT_HELD / FLAGS / DEBT / NAME_FIXES,
  QUEUE_PARTIAL_LEAF_ARTIFACT.tsv). The work dir `$S/w23/agentDEF75` (tools incl. qcand.py, rowchk.sh, bchk.sh, bchk2, allgates.sh, the
  copy-compare and compile-census tools; runs) is read-only for you; copy its tools and repoint them.
- **Agent NFB33 (or its successor) runs at the same time** in `$S/w23/wt_BEH69` on the GameCODA sound rows: do not touch it, and take no
  queue line on a `CSal*` / `CCoda*` row.
- Census rule: for an access / virtual / type respell use a compile census (every landed source that names the member, compiled at HEAD,
  symbol read from the object), not an identifier grep. Ship evidence/CENSUS_compile.txt and evidence/COPYCMP_head_new.txt in every run.
- In EXPECTED_MOVES.tsv an address that leaves the tracker has end state `None`.
- A row that is the target of an open T3 line stays held (RN75-3).
- Keep reading short; hand each closed run back by message at once; stop starting runs at about two thirds of your context.
- Disk is tight (about 1.5 GB free): delete every sandbox when its gate pass ends; keep your dir under 300 MB.

## Scope, in order
1. Tools hand-back, no rows (RN75-2): the one-line change to `tools/decomp_pipeline/.../naming_status.py` so QUEUE_STATUS uses the resolved
   self symbol instead of the raw `// Leaf:` text. Hand back a patch file, the full before / after diff of the queue status over all lines
   (how many go partial -> closed, and that none goes the other way), and the tracker totals before / after (they must not move).
2. The remaining NEngineInternal binders: GPDisplayManager (0x00BEA110 0x00B2CB40 0x00B5AF80 0x00B5A160 0x00B99D90; 0x00B86A10 is a
   mis-identified stand-in row: flag, do not respell blindly) and GPEngineWorldMap (0x00B77E20 0x00B63010 plus the six rows on the
   header-default spelling).
3. The 0x009E2560 TransferOut family (about 35 rows: split by caller into runs of at most 8).
4. 0x009F0240 / 0x009F02C0 GetSectionDesc (a port of both rows) and 0x009F0E30 / 0x009F0D90.
5. The next candidates from qcand.py, cheapest first.
6. The full re-port of 0x0070A570 (plan in `pending/2026-12-09_def72_held/AGENT_HELD.tsv`; mind T3 nf311 on 0x006CB010); then the
   CTCFineDialogue header only if a PDB layout exists, and 0x0093D580's two declarations.

Not yours: everything BRIEF_DEF75 lists as not yours, plus 0x005D97F0 / 0x005D98B0 (T3 nf303).
