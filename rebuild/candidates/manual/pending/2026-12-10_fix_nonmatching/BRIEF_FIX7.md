# Agent FIX7 (2026-12-10): 0x00BDC510 symbol-order pass, then the three full rewrites

Read BRIEF_FIX1.md (task, rules, environment, tools), BRIEF_FIX2.md (ruling RN-FIX1-1, hand-back format), BRIEF_FIX3.md, BRIEF_FIX4.md and
BRIEF_FIX6.md (hand-back reminders: ACCEPT verdict, EXPECTED_MOVES `from` read from the current status, not guessed) next to this file first.
Everything there holds except the points below. You are the only agent running.

## Where things stand
23 of the 27 FIX rows are fixed (FIX6 r2_buildthemes is landing now: its engine/CEngineLandscapeRenderer.h is in
`$S/w23/agentFIX6/runs/r2_buildthemes/HEADERS/`; build on that version if you touch that header; it also rebounds 0x00B687D0 to 1483 bytes).
Your worktree `W=$S/w23/wt_BEH69` is at main b0290e1e5c (everything else landed). Read-only references, copy what you need:
- `$S/w23/agentFAB1` (c2 inline tracer tools/binl, FableWin-shape method: `if (0) ; else for`, `while (ptr)`),
- `$S/w23/agentFIX6` (NOTES.md, ESCALATE_00bdc510, the r1/r2 runs and their local Ego_r class models, q.py QLEN for true extents),
- `$S/w23/agentFIX5` and `$S/w23/agentFIX3` (landscape background classes: FIX3 r1 landed engine/CLandscapeBackgroundPatch.h).

## Your list, in this order
1. 0x00BDC510 CEngineLandscapeMap::UpdateForeground: FIX5+FIX6 near match (DIFFER(1134v1134) against the true 1134-byte extent; the catalog
   says 1131, so hand back a REBOUNDS.tsv like FIX6 r2's). The one defect is the operand order of the new[] count `imul` at 0x00BDC6F7.
   Untried lever: docs/pipeline/GOTCHAS.md line 466 (c2 orders commutative operands by a key whose low part is the frame SYMBOL NUMBER;
   symbol numbers come from one pool shared by locals and inlined callees' locals/params), kit in
   rebuild/candidates/manual/pending/2026-11-20_c2_symbol_order/. Cap: 15 grades. If it matches, the run needs the delete of
   `?DAT_01436ea8@@3PAEA 01436ea8` (witness 00bdc510) if the row stops naming DAT_01436ea8 (see ESCALATE.md). If not, write plainly that it
   is unmatched within budget (the coordinator moves it to UNMATCHED_ROWS).
2. 0x00BE6F70 CLandscapeBackgroundPatch::Render (2654 B, 37 calls; landed row is a 44-line stub; FableWin 0x02CDD710, Ego_r 0x009C8030):
   full rewrite on the landed CLandscapeBackgroundPatch.h.
3. 0x00BE7D70 CLandscapeBackgroundPatch::Load (2983 B; landed DIFFER(1437v2983)).
4. 0x00BF4570 CEngineLandscapePatch::RenderForeground (4431 B; FIX5 feasibility note).
50-grade budget per row for 2-4; ESCALATE note and go on. Hand back run by run (short note to the coordinator as each run is ready).
Finish with the report before your context runs out: leave room for it.

## Environment
Your dir `A=$S/w23/agentFIX7` (write only there). Run no git command, not even inside a compound command. About 3.6 GB free disk: keep $A
under 250 MB.
