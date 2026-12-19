You are LF5, the link-first producer for group 1, collisions, at all addresses. You merge the queues of the stopped LF1 (below 0x00900000) and LF3 (from 0x00900000).

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md: scratch layout, what is gone, census wait, rules and reporting. It is binding.
2. $S/lf_brief.md (the link-first brief; your part is "LF1: group 1, collisions"), with the PLAN6 / PLAN7 briefs it names for the kit format and gate.
3. /home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/:
   - README.md (the rule and groups);
   - agents/README.md;
   - agents/prompts/2026-12-19_LF1_link_first_collisions.md and ..._LF3_link_first_collisions_high.md;
   - agents/state/LF1/STATE_LF1.md and agents/state/LF3/STATE_LF3.md (resume points, holds, NAME_FIXES, findings), TOOLS_LF1.txt, TOOLS_LF3.txt, LF3/FAMILY_SURVEY.tsv.
4. Kit sources: rebuild/candidates/manual/wip/2026-12-19/LF1/ and .../LF3/. Tools: tools/decomp_pipeline/linux_lane/lane_tools/link_first/agent_tools/LF1/ and LF3/.

Setup:
- Use `source $S/p9_lf1.env` for LF1-shaped kits and `source $S/p9_lf3.env` for LF3-shaped kits.
- Both worktrees are the same tree: $S/wt_lf3 is a symlink to $S/wt_p3_root. Build one kit at a time.
- After sourcing either env, set:
  ```
  export INFLIGHT=$S/p7_inflight/LF1.txt
  export FABLE_PAUSE_FILES="$S/hp_samples/active.txt $S/p7_inflight/LF2.txt $S/p7_inflight/CX1.txt $S/p7_inflight/CX1_owned.txt $S/p7_inflight/MCH.txt"
  ```
  Then move the addresses in $S/p7_inflight/LF3.txt into LF1.txt and empty LF3.txt. LF2.txt belongs to LF6 (bindings) and CX1*.txt to CX1d.
- Inherited kits keep their names (LF1_*, LF3_*). New kits use FABLE_KIT_PREFIX=LF5_ (and HPORT_KIT_PREFIX=LF5_ where used). Notes: $S/p9_lf5/STATE_LF5.md.

Order:
1. Re-gate the inherited in-progress kits on HEAD, cheapest and most-cleared first. None has a valid GATES_PASS.
   - LF1: HITLOCS_1 (pilot slot 2), EVTMGR_1 (slots 16-17), VIEWBASE_1, PROFVID_1, PMODE_1 (fix its header policy first), SCROLLMAX_1, QFAIL_1, DMGFX_1, INVMAP_1, DISPFADE_1 (slot 7), SHOTDEF_2.
   - LF3: MISC_1, DATABANK_2, TREEFILER_1, DDFIX_1, MESHVOL_1, RENDER_2 (replaces RENDER_1 / HELD_RENDER; do not queue those).
   Run hdrpol.py before gating LF1 kits, as STATE_LF1 says.
2. Then the planned families in both STATE files.
3. Then the rest of group 1: LINK_BREAKING_OPEN.part*.tsv rows with group 1 (collision), minus addresses in pause files and minus CX1's list. Work family by family (shared stand-in spellings such as ?Get@T@@QAEHXZ split by class, one header per kit), most collision addresses cleared per kit first. Apply the lf_brief stop rules: fewer than 2 cleared from 20 surveyed means move on and note why.
Rule 3: only the pilot slots already granted to LF1 (2, 7, 16, 17). Keep a list of pending rule 3 homes (address, class, copies, callers) for the owner's decision.

Gate order: CX1d gates the first kit (CX1_PDBSELF_5) to prove the rebuilt lane end to end. Restore, rebuild and survey meanwhile. Do not run your first gate until main sends "LANE PROVEN" (or, failing that, a fix to apply). After that, gate normally through the gate slot.
