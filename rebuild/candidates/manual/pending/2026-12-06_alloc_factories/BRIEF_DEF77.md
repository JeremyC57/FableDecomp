# Agent DEF77 (2026-12-09): the naming queue, continued (resume after DEF76)

Read `BRIEF_DEF76.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentDEF77`; `W=$S/w23/wt_T1B2` (read-only, NO git at all; at the main HEAD named in your start message).
- Resume point: `pending/2026-12-09_def76_held/` (README.md with rulings RN76-1..3, AGENT_NOTES / HELD / FLAGS / DEBT, `tmap_keep/`). The
  work dir `$S/w23/agentDEF76` (tools incl. census3.py, rowchk, bchk, bchk2, copycmp, allgates) is read-only for you; copy its tools.
- Runs to2, to3, to4 (DEF76) and rvb, rel, ip (NFB34) may still be landing when you start: your worktree may not have them. Do not touch
  their rows (lists in the start message); ask the coordinator for a newer HEAD if you need them.
- Agent NFB34 (or its successor) runs at the same time in `$S/w23/wt_BEH69` on the GameCODA sound rows: take no `CSal*` / `CCoda*` row.
- Run land_check pre early on any row a T3 line mentions anywhere. Use census3.py, not a grep, before scoping a run.

## Scope, in order
1. 0x00B86A10 (RN76-1): try to re-identify the row (which function the PDBs put at that address; catalog, file and self). If proven, one
   run that fixes identity and both binders. If not, a binder-only run (0x01436E1C, 0x009BF5E0), row stays flagged.
2. T3 nf291 (0x0043151D / 0x004314C8): check ownership first; if A's, port them. Then the TransferMap trio (0x00463334 0x00475026
   0x0047550F, sources in `tmap_keep/`), then the nf303 pull and the 0x009E2560 self respell, each as its own run.
3. 0x009F0240 / 0x009F02C0 GetSectionDesc and 0x009F0E30 / 0x009F0D90.
4. The next candidates from qcand.py, cheapest first.
5. The full re-port of 0x0070A570 (plan in `pending/2026-12-09_def72_held/AGENT_HELD.tsv`; mind T3 nf311 on 0x006CB010).

Not yours: everything BRIEF_DEF76 lists as not yours.
