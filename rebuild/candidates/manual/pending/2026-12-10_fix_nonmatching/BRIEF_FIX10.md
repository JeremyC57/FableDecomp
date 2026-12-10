# Agent FIX10 (2026-12-10): 0x00BDC510 by debug-build differential and automated spelling search

Read BRIEF_FIX1.md (task, rules, environment, tools, hand-back layout), BRIEF_FIX2.md (ruling RN-FIX1-1), BRIEF_FIX6.md, BRIEF_FIX7.md and
BRIEF_FAB2.md next to this file first. Everything there holds except the points below. You are the only agent running.

## The row and what is known
0x00BDC510 CEngineLandscapeMap::UpdateForeground: DIFFER(1134v1134) against the true 1134-byte extent (catalog says 1131). One hunk: at
0x00BDC6F7 retail has `mov edi,[esi+10h] ; imul edi,[esi+0Ch]`, ours loads the two operands the other way round. FIX5, FIX6, FIX7 and FAB2
tried (read-only, copy: `$S/w23/agentFAB2/runs/ESCALATE_00bdc510/` first, then agentFIX7's and agentFIX6's ESCALATE_00bdc510). FAB2 measured:
the operands load through two address temps, kind-15 index 70 (&PatchGridHeight) and 71 (&PatchGridWidth); c2 loads the one with the larger
index mod 4 first, so retail needs one more kind-15 temp before them; the index counts temps for live code only; every code-neutral spelling
measured stays at 70; the two spellings that reach 71 add live code. FAB2/FIX7 have the c2 IL dump / probe tools that read these indices
without a grade.

## The owner's plan (2026-12-10: "Try 1 and 2")
1. **Debug-build differential against FableWin.** FableWin.exe is an /Od build of the same engine source (FableWin.pdb has its compiland
   options; confirm the flags there first and say what you found). Compile our row with the same flags and compare our /Od code for this
   function with FableWin's, statement by statement (the instruction stream, ignoring addresses). /Od code mirrors the source's statements,
   temporaries, inline calls and member-access paths, so every place where ours differs is a place where our source differs from the
   original. Use Ego_d.pdb line numbers for this function (statement count and positions before the multiply) as a second guide. Make our /Od
   body match FableWin's, then grade the release build. /Od comparisons cost no grades. Note that FableWin may be a slightly different source
   revision: report any difference that looks like a revision change rather than a spelling one.
2. **Automated equivalent-spelling search.** Alongside 1: write a generator of behaviour-preserving variants of the code before 0x00BDC6F7
   (statement order where independent, locals vs references vs direct member access, accessor calls vs member reads, temporaries, scopes,
   parenthesisation, the FableWin shapes) and measure each with the IL-dump probe (kind-15 index of the two temps; no grade). Target: Height's
   index mod 4 above Width's with no added live code. Grade only candidates that hit. Record how many variants were measured and the
   distribution; a large search with no hit is evidence for UNMATCHED.
Budget: 40 grades (probes and /Od comparisons are free). If it matches, hand back a landable run (verdict ACCEPT; REBOUNDS.tsv 1131 -> 1134;
the `?DAT_01436ea8@@3PAEA 01436ea8` delete with witness 00bdc510 if the row stops naming DAT_01436ea8; EXPECTED_MOVES `from` read from the
current status). If not, write ESCALATE.md with the evidence from both methods so the owner can decide on c2 reverse engineering.

## Environment
Worktree (read-only) `W=$S/w23/wt_BEH69`. Your dir `A=$S/w23/agentFIX10` (write only there, under 250 MB). Run no git command, not even inside
a compound command; never write in the repo or the worktree; leave no background process running when you hand back. Send the coordinator a
short note when a run is ready; finish with a report (verified vs inferred) and leave context for it.
