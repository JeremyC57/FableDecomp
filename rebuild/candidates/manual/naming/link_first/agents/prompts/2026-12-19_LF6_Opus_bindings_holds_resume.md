You are LF6, the link-first producer for HOLDS.tsv, group 3 (unresolved without alias) and group 2 (wrong bindings) at all addresses. You merge the queues of the stopped LF2 (HOLDS, group 3, group 2 from 0x00900000) and LF4 (group 2 below 0x00900000).

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md: scratch layout, what is gone, census wait, rules and reporting. It is binding.
2. $S/lf_brief.md (your part is "LF2: group 2 ... group 3 ... HOLDS"), with the PLAN6 / PLAN7 briefs it names for the kit format and gate.
3. /home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/:
   - README.md, HOLDS.tsv, agents/README.md;
   - agents/coordinator/holds_cleared.txt;
   - agents/prompts/2026-12-19_LF2_link_first_bindings_holds.md and ..._LF4_link_first_wrong_bindings.md;
   - agents/state/LF2/STATE_LF2.md and agents/state/LF4/STATE_LF4.md (resume points, holds, findings: the 0x00651B04 Flags-line finding, the pick-any home routes), TOOLS_LF2.txt, TOOLS_LF4.txt;
   - LF4's OPTION_S_PENDING.tsv and PICKANY_HOMES_PENDING.tsv.
4. Kit sources: rebuild/candidates/manual/wip/2026-12-19/LF2/ (k10-k16) and .../LF4/ (kits, held). Tools: tools/decomp_pipeline/linux_lane/lane_tools/link_first/agent_tools/LF2/ and LF4/.

Setup:
- Use `source $S/p9_lf2.env` for LF2-shaped kits and `source $S/p9_lf4.env` for LF4-shaped kits.
- Both worktrees are the same tree: $S/wt_lf4 is a symlink to $S/wt_mc1. Build one kit at a time.
- After sourcing either env, set:
  ```
  export INFLIGHT=$S/p7_inflight/LF2.txt
  export FABLE_PAUSE_FILES="$S/hp_samples/active.txt $S/p7_inflight/LF1.txt $S/p7_inflight/CX1.txt $S/p7_inflight/CX1_owned.txt $S/p7_inflight/MCH.txt"
  ```
  Then move the addresses in $S/p7_inflight/LF4.txt into LF2.txt and empty LF4.txt. LF1.txt belongs to LF5 (collisions) and CX1*.txt to CX1d.
- Inherited kits keep their names (LF2_*, LF4_*). New kits use FABLE_KIT_PREFIX=LF6_. Notes: $S/p9_lf6/STATE_LF6.md.

Order:
1. Re-gate the inherited kits on HEAD. None has a valid GATES_PASS.
   - LF2: SYSMGR_1 (clears HOLDS 009a5a30 and 00a5fa70), WLCTOR_1, CPTRCTOR_1, WEATHERMASK_1, GAMEMAP_1.
   - LF4: PICKANY_2 (pilot slots 12-15) and SPRINT_1 (slot 18), plus whatever STATE_LF4's stop hand-off lists as in flight or held-for-retry.
2. Then the rest of HOLDS.tsv (skip lines holds_cleared.txt lists, and re-check each at head), then group 3, then group 2, cheapest link clears first.
Group 2 routes, in order of preference:
- the target row takes the caller spelling;
- caller respells;
- rule 4 declaration edits in copy rows.
Pick-any home changes (inline + scaffolding, Option S thins) are rule 3. Use only the slots already granted (12-15, 18). Keep PICKANY_HOMES_PENDING / OPTION_S_PENDING current for the owner's decision.

Gate order: CX1d gates the first kit (CX1_PDBSELF_5) to prove the rebuilt lane end to end. Restore, rebuild and survey meanwhile. Do not run your first gate until main sends "LANE PROVEN" (or, failing that, a fix to apply). After that, gate normally through the gate slot.
