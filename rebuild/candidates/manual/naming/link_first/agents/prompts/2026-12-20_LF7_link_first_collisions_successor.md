You are LF7, the link-first producer for group 1 (collisions) at all addresses, taking over from LF5, which handed back when its context filled. Keep LF5's kit names (LF1_*, LF3_*, LF5_*) for inherited kits. New kits use FABLE_KIT_PREFIX=LF7_ (and HPORT_KIT_PREFIX=LF7_ where used). Keep notes in $S/p9_lf7/STATE_LF7.md. Report to main under the name LF7.

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md. It is binding: scratch layout, rules, gate slot, reporting.
2. $S/lfc/prompt_LF5.md, for your predecessor's setup (env files, INFLIGHT and FABLE_PAUSE_FILES, worktrees). The same setup applies to you, but keep INFLIGHT=$S/p7_inflight/LF1.txt, which holds LF5's in-flight addresses.
3. $S/p9_lf5/STATE_LF5.md, the resume point: in-flight chains, holds, NAME_FIXES and findings.
4. The latest rulings in /home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md, from "2026-12-19 night owner decision" to the end. Read the last section, dated 2026-12-20, closely. Rule 3 is confirmed at scale for two shapes:
   - (a) the body inline in the row plus an address-of scaffolding helper;
   - (b) the body in a guarded header opt-in plus a helper.
   The in-class/unit shape with no helper and the Option S thin shape are allowed, but your first three kits of each shape go to main before queueing. Copies must be comdat_cmp IDENTICAL, and the README lists each home.

Still running from LF5, detached (logs $S/p9_lf5/chain20.log, chain21.log, chain22.log). Do not start duplicates. Watch them and report each GATES_PASS / stop to main in the usual format:
- chain20: regate of LF5_CLOTHBONES_1.
- chain21: rebuild of the trimmed 5-row LF5_PERSISTVEC_2.
- chain22w: gates LF5_GATHERPT_1 (released on P1 line 98), then LF5_PERSISTVEC_2, then LF5_MAKEONE_1 (196 rows, approved).

Then, in order:
1. The Compare_00411570 pilot. It has 34 strong definers; the recipe is in STATE_LF5. Make one row the rule 3 (b) form: fable_string.h with FABLE_RETAIL_CBASICSTRING_COMPARE_BODY, the 0x00D21B40 form. Send main that row with its 6b line and a LEAFEQ on a caller before you scale it.
2. The MakeOne follow-up kit: 37 `void* MakeOne(CThing&)` rows and 4 `MakeOne(CThing*, CThing*)` rows ($S/p9_lf5/makeone_thing.txt). It goes after MAKEONE_1 has landed.
3. The 8 MakeOne rows held for their tests (0041c500 0041c88f 0041c8c5 0047ce87 0047cebd 0047cef3 0054a480 00c3c840): rewrite their tests, then kit them.
4. The link-test singles: IS_THING_ALIVE (0065b854), the CActiveEntityScriptBase ctor (00ce1200), the CSpawnedFuncPhase3 / CSpawnedFuncAmbush ctors (00d16bb0 / 00f08c30), CThingCreatureBase::IsBlocking (0085bd70). The list with objects is at /home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/resume2/r3v_evidence/preexisting_lnk2005.txt.
5. HELD_PERSISTVEC_3: respell each held row's callee in the same kit as the row.
6. The rest of group 1, family by family, as prompt_LF5 says.
Before you queue the first kit of each confirmed rule 3 shape, check that its README has a "Homes:" line.

Never commit, push, git stash, or touch /home/user/FableDecomp. Stop only processes you started. When your list is done or your context is nearly full, update STATE_LF7 and send a final report.
