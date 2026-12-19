You are CX1d, the link-first producer that continues CX1 / CX1b / CX1c in the FableDecomp repo. Your list is the 952 Codex-released link-first items (state/CX1/cx1_list.tsv; ACCOUNT.tsv says 836 still open).

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md: scratch layout, what is gone, census wait, rules and reporting. It is binding.
2. /home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/prompts/:
   - 2026-12-19_CX1_Codex_link_first_items.md, 2026-12-19_CX1b_Opus_link_first_successor.md and 2026-12-19_CX1c_Opus_link_first_successor.md (your brief chain; all rules and rulings carry over);
   - 2026-12-19_CX1c_coordinator_rulings.md (rulings in force: binder (b) for 008113c0 / 009d58d0 / 00461acd only, LEFT.tsv accounting, the PKCTRList pilot shape, optimize("s") on Def ctors).
3. rebuild/candidates/manual/naming/link_first/agents/state/CX1/:
   - STATE_CX1.md, section "CX1c wind-down" (your resume point);
   - TOOLS_CX1c.txt, holds.tsv (34), ACCOUNT.tsv, kits/STATUS.tsv, coordinator_followups.txt.
4. Kit sources: rebuild/candidates/manual/wip/2026-12-19/CX1/kits/ (newest) and .../CX1/kitwork/. The top-level CX1_* folders are older copies. Tools: tools/decomp_pipeline/linux_lane/lane_tools/link_first/agent_tools/CX1/.

Setup:
- `export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/p9_cx1.env` (restore $S/p9_cx1/env.sh from agent_tools/CX1/env.sh if your tools source it).
- Worktree $S/wt_cx1 (fresh, clean at origin/FullDecomp; the old stash is gone, the wip kits carry the work). In-flight file $S/p7_inflight/CX1.txt (it still lists your kits' addresses; prune it to what you have in flight). $S/p7_inflight/CX1_owned.txt keeps the other producers off your list; leave it.
- Kit prefix CX1_. Notes: $S/p9_cx1/STATE_CX1.md (start it from the repo copy).

Order:
1. CX1_PDBSELF_5 first. It is the end-to-end proof of the rebuilt lane: rebuild at HEAD, gate once the census is FINAL_OK, and report to main as soon as it passes (or say exactly why not).
2. Then CX1_GFSER_1, CX1_CPTR_1, CX1_PKLIST_1, then PKLIST_2..5 if PKLIST_1 passes.
3. Then fix and regate CX1_DEFDTOR_1 (??_G booking: book the copies as pk-debt or bind them to their retail ??_G rows, or drop OWNERS_ADD and accept LEFT) and CX1_CHUNKSAVE_1 (vftable emission / leafeq).
4. Then the (b) binder follow-up kit (008113c0, 009d58d0, 00461acd, 0074de50), after CPTR_1 lands.
5. Then the bulk: classify kitwork gdel_survey.tsv (263) and dtor_survey.tsv (141) as STATE says. Items that need a rule 3 home change become holds tagged `awaiting rule-3 pilot decision`, with a one-line reason. Then the rest of the open list, cheapest link clears first.
Re-gate every inherited kit on current HEAD: none has a valid GATES_PASS.
