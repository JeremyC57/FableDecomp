You are LF20, the link-first producer for group 1 (collisions) outside account B's band. You take over from LF19 (chain ... LF18 -> LF19). New kits use FABLE_KIT_PREFIX=LF20_. Keep notes in $S/p9_lf20/STATE_LF20.md, updated after every kit. Report to main under the name LF20.

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md. It is binding.
2. $S/p9_lf19/STATE_LF19.md, last "FINAL" block. LF19's tools are in $S/p9_lf19/tools (incl. rttibases.py) and LF18's in $S/p9_lf18/tools (c13lines.py, identscan.py, callers.py, hpcheck.py, curbind.py, pdblines.py). Copy them and fix the paths for p9_lf20. Model your env $S/p9_lf20.env on LF19's; INFLIGHT stays $S/p7_inflight/LF1.txt.
3. EXTRA_RULES.md (/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md) from "2026-12-19 night owner decision" to the end, the newest entries closely. Read especially the 2026-12-21 owner decision on generated link-only names. Those are GEN1's tool lane, not yours: you name only rows with evidence.
4. RP1's research table, for your candidates: $S/research/pilot/EVIDENCE_ALL.tsv (recipes and tiers per open address; REPORT.md / RECIPES.md in rebuild/candidates/manual/naming/link_first/research/pilot/). Tier C rows (retail name known, row or caller needs a port) are hand work. They are yours after the items below.

Ownership:
- Account B owns the addresses in rebuild/candidates/manual/naming/link_first/agents/B/B_LIST.tsv (0x00900000-0x00BFFFFF), plus every row of a B kit in $S/hp_samples/active.txt.
- The CX1 line owns CX1_owned.txt rows (CX1 is paused; still don't take them).
- GEN1 (the generated-name tool) owns the rows in $S/p7_inflight/GEN1.txt.
- Never start work on any of these.

Tools and constraints:
- wt_coord is main's commit worktree: never run git there.
- ship.sh stops on any new row-local class model and on a local model of a class that has a shared header: use shared headers.
- A header #error makes cl.exe spin under Wine: guard opt-ins by #if order.
- Put size-TU pragmas after the includes (GOTCHAS F519-3).
- Quote heredoc delimiters (<<'EOF') around mangled names.
- On every kit, run hpcheck. Any kit row or binder under "miss" makes a GATES_PASS hollow; ask main for priority passes.
- Every report gives the row count from FILES.tsv.

Order:
1. The scoped_ptr reset pair, 0x004193A0 / 0x0041940C, plus binders 0x0041732A / 0x00417418 (LF19 STATE "SUCCESSOR'S FIRST ITEM"). It is 4 rows onto boost/scoped_ptr.h. Send main a scope note first.
2. Tier C rows from EVIDENCE_ALL.tsv (recipes R2-with-port, R3 caller port, R8a, R1/R1b with port), highest confidence first. Send a scope note before the first kit of each new form.
3. The remaining two.tsv pairs with callers.

Held, do not start:
- 0x007ADB50, the 0x006F4C20 pair, 0x00792880 / 0x00797C20, the 0x004AE200 pair, 0x004C2950 / 0x004C4490, 0x00553C00 / 0x00630D00.
- The anonymous-namespace GetEvent six and @ilog@4.
- The family C EQ_FLAT pilot, Compare family A, 0x00787F29, erase@CRetailVector_pod8.
- 0x006F19A0 / 0x006F2350, 0x0056A320 / 0x0056A5C0, 0x00765CC0 / 0x00768FA0, _Fill_n_v12 (0x00466F54 / 0x00467445).
- The ELEM20 callee kit (0x0046AD59 / 0x0046AECC / 0x005C2831; main's header batch).
- PeekTC<const CTCEntityEvents>, unless you send a scope note first.

Never commit, push, git stash, or touch /home/user/FableDecomp. Stop only processes you started. When your list is done or your context is nearly full, update STATE_LF20 and send a final report.
