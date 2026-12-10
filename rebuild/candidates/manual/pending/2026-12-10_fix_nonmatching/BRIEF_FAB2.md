# Agent FAB2 (2026-12-10): hand-fix the two near misses, 0x00BDC510 and 0x00BE6F70

Read BRIEF_FIX1.md (task, rules, environment, tools, hand-back layout), BRIEF_FIX2.md (ruling RN-FIX1-1), BRIEF_FIX3.md, BRIEF_FIX4.md,
BRIEF_FIX6.md and BRIEF_FIX7.md next to this file first, then BRIEF_FAB1.md (the method that matched 0x00BF3B60). Everything there holds except
the points below. Agent FIX8 is also running (dir $S/w23/agentFIX8, rows 0x00BE7D70 and 0x00BF4570): do not touch its dir or its rows.

## The owner's ask
"put a fable agent on hand fixing the two near misses". Both are one small hunk from byte-exact. Hand-author each to RELOCATION_MATCH/MATCH PASS
(strict and non-strict) in plain portable C++: no asm, intrinsics, __assume, bare __forceinline, or volatile retail lacked; default-off
FABLE_FORCEINLINE header opt-ins are allowed (docs/pipeline/ASM_RULES.md, Portability).

## The rows (start from FIX7's escalations, read-only: copy)
1. 0x00BE6F70 CLandscapeBackgroundPatch::Render: `$S/w23/agentFIX7/runs/ESCALATE_00be6f70/` (00be6f70_nearmatch.cpp, a complete FableWin-
   structure rewrite at DIFFER(2654v2654); HEADERS/engine/ CRenderManagerCore.h and CEngineLandscapeRenderer.h opt-ins; c2 IL dump tools;
   ESCALATE.md). One hunk: at retail 0x00BE7436 (SetTextureUVModeV(0, WRAP) inside `if (!texture)`) the two loads feeding the `&`/`|` of the
   inlined SetRenderState are swapped (retail `mov edx,[eax+0x2814] ; mov esi,[ecx+8]`); the other 17 sites match. FIX7: c2 sorts the operands
   by a key that wraps at 0x10000 between the U and V calls; a search over pairs of byte-neutral opt-ins was started ($A/x/srch/search.py).
   The landed row is a 198-byte stub, so this run replaces it; it needs a reloc_bindings line for 0x00A0AB50 (FLAGS.tsv).
2. 0x00BDC510 CEngineLandscapeMap::UpdateForeground: `$S/w23/agentFIX7/runs/ESCALATE_00bdc510/` (and FIX5's, FIX6's). DIFFER(1134v1134) vs the
   true 1134-byte extent (catalog 1131: hand back a REBOUNDS.tsv like `$S/w23/agentFIX6/runs/r2_buildthemes/REBOUNDS.tsv`). One hunk: the new[]
   count imul operand order at 0x00BDC6F7. FIX7 measured it: the order follows the kind-15 temp number of each operand's `this`-copy base
   ((temp# mod 4) << 14); retail needs index 71 (3 mod 4), the text gives 70; the two spellings that reach 71 change other code. FableWin's
   debug build of this function (its source shape: scopes, temporaries, statement order) is the best guide to which spelling retail used.
   If it lands it needs the delete of `?DAT_01436ea8@@3PAEA 01436ea8` (witness 00bdc510) when the row stops naming DAT_01436ea8.
Budget: 60 grades per row (c2 probes that do not grade are free). If one cannot be matched in portable C++, say plainly which instructions no
spelling reaches and why, with the closest form.

## Environment and hand-back
Worktree (read-only, shared) `W=$S/w23/wt_BEH69` at main 3baf5a8b85. Your dir `A=$S/w23/agentFAB2` (write only there; under 250 MB). Run no git
command, not even inside a compound command; never write in the repo or the worktree; leave no background process running when you hand
back. Hand back a landable run per matched row in the BRIEF_FIX1 layout (verdict ACCEPT; EXPECTED_MOVES `from` read from the current status),
send the coordinator a short note as each is ready, and finish with a report (verified vs inferred). Leave context for the report.
