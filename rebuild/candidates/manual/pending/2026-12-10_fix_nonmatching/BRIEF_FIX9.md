# Agent FIX9 (2026-12-10): finish 0x00BF4570 CEngineLandscapePatch::RenderForeground

Read BRIEF_FIX1.md (task, rules, environment, tools), BRIEF_FIX2.md (ruling RN-FIX1-1, hand-back format), BRIEF_FIX3.md, BRIEF_FIX4.md,
BRIEF_FIX6.md, BRIEF_FIX7.md and BRIEF_FIX8.md next to this file first. Everything there holds except the points below.

## Where things stand
25 of the 27 FIX rows are fixed (0x00BDC510 stays escalated after FAB2). Yours is the last: FIX8 escalated it at the context limit after 7 of 50 grades.
Start from `$S/w23/agentFIX8/runs/ESCALATE_00bf4570/` (read-only; copy): ESCALATE.md, rows/00bf4570.cpp (DIFFER(4896v4880) at the true extent),
three header opt-ins, TABLE_CHANGES (11 adds), REBOUNDS.tsv (catalog 4431 -> 4880; grade with QLEN=4880), GRADES.log, HUNKS_best_g6.txt.
Ruling RN-FIX8-1 holds: the switch default is the guarded portable `__assume(0)` / `__builtin_unreachable()` form 68 landed rows use.
Leads from FIX8: (1) the loop register roles: probe l2 (current_render_mode declared just above mesh) gives retail's `cmp ebx,ebp` but grows the
frame to 0x2F4; (2) the fused capture-block RMW `inc dword ptr [ecx] ; shl dword ptr [eax+0x2814],1`; (3) switch-case registers and stack slots.
Methods that closed similar residues: agentFAB1 (c2 inline cost/frequency tracer tools/binl; FableWin loop shapes `if (0) ; else for`,
`while (ptr)`), agentFAB2 / agentFIX7 (c2 symbol-number ordering, IL dump tools), GOTCHAS line 466 and the kit in
rebuild/candidates/manual/pending/2026-11-20_c2_symbol_order/. FableWin's debug build of this function gives the source shape.
Check FIX8's FLAGS (reloc_bindings rows for 0x00BF44A0 and 0x00B46C80 carry other names) before handing back.
Your worktree `W=$S/w23/wt_BEH69` is at main f140c088f9 (everything landed, incl. fix8_r1 and fab2_r1).

Fragile neighbour: 0x00BE6F70 (fab2_r1) matches by c2 symbol numbering about 4 numbers inside its window. If you change a header it
includes (engine/CEngineLandscapeRenderer.h, CRenderManagerCore.h, ...), regrade 0x00BE6F70 too and report the result.

Budget: the 43 grades FIX8 left. If it matches, hand back a landable run (verdict ACCEPT; REBOUNDS.tsv; EXPECTED_MOVES `from` read from the
current status). If not, say plainly what is left and why. Send the coordinator a short note when a run is ready; finish with the report.

## Environment
Your dir `A=$S/w23/agentFIX9` (write only there, under 250 MB). Run no git command, not even inside a compound command. Leave no background
process running when you hand back.
