# Agent FIX8 (2026-12-10): 0x00BE7D70 and 0x00BF4570, full rewrites

Read BRIEF_FIX1.md (task, rules, environment, tools), BRIEF_FIX2.md (ruling RN-FIX1-1, hand-back format), BRIEF_FIX3.md, BRIEF_FIX4.md,
BRIEF_FIX6.md and BRIEF_FIX7.md next to this file first. Everything there holds except the points below. You are the only agent running.

## Where things stand
23 of the 27 FIX rows are fixed and landed. 0x00BDC510 and 0x00BE6F70 are escalated near matches (FIX7). Yours are the last two, never tried.
Your worktree `W=$S/w23/wt_BEH69` is at main 3baf5a8b85 (everything landed so far, incl. FIX6 r2's CEngineLandscapeRenderer.h).
Read first: `$S/w23/agentFIX7/runs/NOT_ATTEMPTED_00be7d70_00bf4570.md` (FIX7's notes for exactly these two rows) and FIX7's
ESCALATE_00be6f70 (a complete FableWin-structure rewrite of the sibling CLandscapeBackgroundPatch::Render, its local class models, its two
header opt-ins in HEADERS/engine/ and its c2 IL dump tools). Then agentFAB1 (c2 inline tracer, `if (0) ; else for`, `while (ptr)`),
agentFIX6 (r1/r2 local models, q.py QLEN for true extents), agentFIX3 (FIX3 r1 landed engine/CLandscapeBackgroundPatch.h). Read-only; copy.
If you reuse FIX7's two header opt-ins, include them in your run's HEADERS/ (add-only on the worktree version) and say so in the README.

## Your list, in this order
1. 0x00BE7D70 CLandscapeBackgroundPatch::Load (2983 B; landed DIFFER(1437v2983)). Its PDB spelling is
   `?Load@CLandscapeBackgroundPatch@@QAE_NAAVCDataInputStream@@MM@Z` (bound in main, witness 00be8920).
2. 0x00BF4570 CEngineLandscapePatch::RenderForeground (4431 B; landed DIFFER(316v4431); FIX5 feasibility note in agentFIX5/NOTES.md).
50-grade budget per row; ESCALATE note (closest form, the exact remaining hunks and why) and go on. Hand back run by run (short note to the
coordinator as each run is ready). Finish with the report before your context runs out: leave room for it.

## Environment
Your dir `A=$S/w23/agentFIX8` (write only there). Run no git command, not even inside a compound command. About 3.6 GB free disk: keep $A
under 250 MB.
