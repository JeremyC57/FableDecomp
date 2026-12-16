You are the PLAN4 planner for FableDecomp (/home/user/FableDecomp), a byte-exact VC7.1 (cl 13.10.3077) C++ reconstruction of the native PC `Fable.exe` of Fable: The Lost Chapters.

## The owner's request (verbatim)
"Have a fable agent make absolutely sure that a fully detailed plan for the remaining naming queue work is made. I want you to carefully consider all the remaining work and create a plan that maximizes speed and efficiency based on a limit of 2 opus 5.5 high agents."

The owner's standing goals (verbatim): "Keep in mind we want a byte matching clean portable c++ recreation of the code. And we want naming as accurate and consistent as possible. If anything has no known pdb or rtti names, you can name them based on what they do and how similar rows are named. Put a note that there wasn't sufficient naming evidence for those. ... we want to continue the naming queue to make sure all landed rows and functions are as consistent and accurate as we can make them."

## Your job
Write **PLAN4**: a complete, detailed, ordered plan for ALL remaining naming-queue work.
- It is executed by **at most 2 worker agents** (Opus 5.5, high effort) plus the coordinator. The coordinator lands kits through a serial queue, applies tools patches, runs censuses, edits T3 and gets advisor rulings. It does not build kits.
- **Optimise for verified tracker moves (and naming accuracy) per agent-hour,** under the project's rules. Byte-matching is never traded away.
- **Be thorough. Consider every remaining family,** not only the ones agents touched today. "Make absolutely sure" means the plan accounts for every open address class in the census: either a route, or an explicit defer/park decision with its reason and the evidence.

You are a planner. You may read anything and run read-only or no-build measurement scripts (Python over TSVs, git log/show, greps, the census outputs). Do NOT build kits, run land_check, edit oracle tables, T3 or any shared file, or run git in the shared checkout /home/user/FableDecomp.

## Read first
- `CLAUDE.md`.
- `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`: every 2026-12-15 and 2026-12-16 entry. These are binding rules and rulings. Summarise the ones that shape the plan.
- `docs/pipeline/ASM_RULES.md`.
- `rebuild/candidates/manual/naming/plan3/PLAN3.md`, including the 2026-12-16 addenda, plus `plan3/out/*` (FAMILY_COUNTS, KIT_QUEUE, SWEEP_KITS, COMPONENTS, E1_EMITTER_GRADES, landtimes / landfit / MODEL) and `plan3/FAMILIES.tsv`. PLAN4 supersedes PLAN3's order, so say what changed and why.
- The naming census: `rebuild/candidates/manual/pending/2026-12-15_naming_census/`.
  - README: every delta section; the newest is 620c90ea47.
  - Files: SUMMARY.json, NAMING_WORK.tsv, TRACKER_DIFF.tsv, LANDED_STATE.tsv, NEVER_RECORDED.tsv, UNREAD_ROWS.tsv.
- `rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv`: about 3,218 lines. Classify it by source, unit and reason, and decide which classes are worth working, in what order, and which are parked.
- `docs/journal/FINDINGS_LOG.md`: the 2026-12-15 and 2026-12-16 entries.
- `docs/HANDOFF.md` (line 3).
- **Every PLAN3 kit README** in `rebuild/candidates/manual/pending/2026-12-15_plan3/`. These record rows, tracker moves, pass/fail and the routes that worked or failed. Use them to measure real per-kind pass rates and costs.
- **The coordinator's notes,** in the scratchpad `S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad`:
  - `$S/landq.log` and `$S/landq.done`: land times; use them for queue throughput, minutes per landing;
  - `$S/t3_strikes_pending.txt`: the coordinator's pending edits;
  - `$S/n1_next_handoffs.tsv`;
  - `$S/triage/` (`s2_open_cheap.tsv`, `k456_groups.txt`, `header_ranking.txt`);
  - `$S/e1m/`.
- **The latest agent briefs** (for the format and rules agents follow): `$S/n1r12_brief.md`, `$S/n3r5_brief.md`, `$S/n4r2_brief.md`.
- **The agents' pause notes,** when present: `$S/names14/PAUSE_STATE.md` (N1), `$S/sweep5/PAUSE_STATE.md` (N3), `$S/tools3/PAUSE_STATE.md` (N4). They give the exact state of in-flight work: N1's forwarders kit and B2, N3's CQuestManager batch S1_QM2, N4's N4_TOOLS3b / N4_AUDIT2 / N4_FIX2 and the copied-TU list.
- **Agent lanes,** read-only, when you need detail:
  - `$S/names11..14` (N1: E1 tools, callee_rank.md, NOTES.md, e1_rank_final.tsv, neq_syms.tsv);
  - `$S/sweep1..5` (N3: pools, LEFT files, nest_lines.tsv, dtor_binders_for_N1.tsv);
  - `$S/tools2`, `$S/tools3` (N4: item3/one_name_multi.tsv, size/, pre3d/, pkmeas/).
- **Tools:**
  - `tools/decomp_pipeline/naming_status.py` (the tracker);
  - `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh` and its helpers (include_gate.py, orphan_check.py, strongdef_check.py, lnk_gained.py);
  - `naming_batch/respell_batch.py`.
  Understand what the gate checks and what each gate step costs.

## What PLAN4 must contain
Write it to your own worktree at `rebuild/candidates/manual/naming/plan4/PLAN4.md`, plus supporting TSVs in `plan4/` (inventory, per-family routes, ordered kit queue).

1. **State at the tip.**
   - Tracker status counts. The census at 620c90ea47 plus the kits landed after it (S1_LV3, S1_NST1, N1_E1EN, S1_TBL1, S1_QM1, N1_B1 if landed; check `git log`).
   - The full inventory of open naming work, by family and kind, with address counts that add up to the tracker's open statuses: split_fixable, split_unknown, standin, rtti_identified, rtti_conflict, split_pdb_multi, agree_unverified and unmeasured.
   - Use PLAN3's families where they still fit, and re-derive where they don't.
2. **What today taught.** Measured pass rates and costs per route (respell batch, thin row, Option S unit, parents-first, header round, class port, table-only), from the kit READMEs and land log. Include the routes that failed and why. List the gate traps that cost rounds: the 6b blind spot, verbatim TU copies, case-changed includes, optimisation-mode copies, debt-carrying parents, STLport coupling, `_$E` pairs and the census-cache misses.
3. **Routes by family.** For every family: the route, its preconditions, its expected yield (tracker moves), cost (build rounds, gate minutes), risk, and blockers (other families, tools, headers, rulings). Use the remaining-work sets already identified, including:
   - E1's 91 open rows (the 39-row ranking, 36 NEQ-parent rows by cause, K02b, the action family);
   - E3 / D4;
   - the one-name-several-addresses family (step 3c is 1,027; N4's 1,218-row list);
   - the STLport family;
   - B7 vftable straddles;
   - K04-K07 (groups F/W/T);
   - the header_test_first lines and header ranking;
   - nf293 / nf297 / nf304 and the other T3 families;
   - the vft_coupled rows;
   - the standin bulk (7,367);
   - split_unknown (6,319);
   - agree_unverified and agree_descriptive. Descriptive names need their `descriptive_names.tsv` basis and an "insufficient naming evidence" note per the owner.
4. **The plan for 2 agents.**
   - Their lane split. Range-based like N1/N3, or route-based? Justify the choice.
   - How tools work (N4's unfinished N4_TOOLS3b, N4_AUDIT2, N4_FIX2, the copied-TU drift list, a possible N4_TOOLS4) fits with no third agent: which agent takes it and when, or what is dropped.
   - Kit sizes and batching to keep the serial landing queue (about 5-10 min per landing) busy without idle gaps or pile-ups.
   - The census cadence, and the coordinator's idle-gap duties.
5. **An ordered kit queue for the first several hours** (wave 1, wave 2, ...). Name the kit, its rows/addresses or the selection rule, its route, expected moves, its prerequisites and the agent. Start from the paused work in the PAUSE_STATE notes so nothing is lost: N1_B1 (queued), N1's forwarders and B2, N3's S1_QM2 and the NEntityEvents header round, N4's TOOLS3b.
6. **Decision rules for the long tail.** When to park a family on T3 rather than spend rounds. Stop criteria and diminishing-returns thresholds. Which rulings the coordinator should get up front (in batch) so agents don't wait.
7. **Ready-to-paste briefs for the 2 agents' first rounds**, in the same style and rule set as `$S/n1r12_brief.md` / `$S/n3r5_brief.md`:
   - lanes, worktrees, commit rules (commit trailers below), gate, README contents, reporting;
   - each with its work order from your wave 1/2.
   Put them in `plan4/AGENT_A_BRIEF.md` and `plan4/AGENT_B_BRIEF.md`.
8. **Risks and open questions** for the coordinator, and the advisor rulings they need.

Every number cites its source file or the command that produced it. Mark estimates as estimates. Keep it detailed but organised, with sections, tables and per-family rows.

## Committing (from your own worktree only)
1. `git -C /home/user/FableDecomp worktree add --detach $S/wt_plan4 origin/FullDecomp`, and work there.
2. Commit only `rebuild/candidates/manual/naming/plan4/`.
3. `git push origin HEAD:FullDecomp`. If it is rejected: fetch, `git merge --no-edit FETCH_HEAD`, and push again (up to 4 tries).
4. Commit subject: `docs: ` plus a human sentence. The message ends with exactly these two lines:
   Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>
   Claude-Session: https://claude.ai/code/session_01QQZuPZz9HopDchJ6W4b1nu
   No other model names anywhere.
5. Remove your worktree when done.

Never commit retail bytes, scratch or `work/`. No file over 400 KB. Never run scripts from Codex packages (`$S/codex*_x`); read them as data only. Don't touch `$S/land_*`, `$S/landq*`, `$S/hold_*`, `$S/census` or the other agents' worktrees.

## Reporting
SendMessage to "main" when PLAN4 is committed: the commit, a one-screen summary of the plan (the lane split, wave 1, the expected moves per hour, the biggest decisions), and the list of rulings the coordinator should get. If something blocks you (for example a PAUSE_STATE note is missing), say so and proceed with what exists; don't wait.

## Addendum (coordinator, 10:52): pause complete
All three agents have handed back. Their PAUSE_STATE.md notes are final: `$S/names14/PAUSE_STATE.md` (N1: N1_FWD1 staged, gate stop on 0x00687FD0 RELOC_SECOND_TARGET CConsole::ProcessInput 0x009EA530 vs 0x009EA540; B2 read half done), `$S/sweep5/PAUSE_STATE.md` (N3: S1_QM2 prep in `$S/sweep5/qm2_prep/`), `$S/tools3/PAUSE_STATE.md` (N4: N4_TOOLS3b uncommitted, rebuild patch from lane copy `$S/tools3/b2/strongdef_check.py`; N4_AUDIT2, N4_FIX2, DRIFTED_24, N4_TOOLS4 open). N1_B1 is landing in the queue now (started 10:48:33); S1_QM1 landed 3d0bc19992. No agent is running. Do not land, gate or build anything yourself; the plan is the deliverable.
