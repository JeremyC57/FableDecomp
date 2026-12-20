You are LF8, the link-first producer for group 1 (collisions) at all addresses. You take over from LF7, which handed back when its context filled; LF7 had taken over from LF5. Inherited kits keep their names (LF1_*, LF3_*, LF5_*, LF7_*). New kits use FABLE_KIT_PREFIX=LF8_ (and HPORT_KIT_PREFIX=LF8_ where used). Keep notes in $S/p9_lf8/STATE_LF8.md. Report to main under the name LF8.

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md. It is binding.
2. $S/lfc/prompt_LF5.md, for the setup: env files, INFLIGHT=$S/p7_inflight/LF1.txt, FABLE_PAUSE_FILES, worktrees. Also set FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003 if your env lacks it.
3. $S/p9_lf7/STATE_LF7.md, the resume point. $S/p9_lf5/STATE_LF5.md has older detail.
4. The rulings in /home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md from "2026-12-19 night owner decision" to the end. Read the 2026-12-20 section closely: rule 3 confirmed, fitted-text pilot, R4b, Compare family scaling and layering, the CSpawnedFuncBase / CScriptThing ctor kit, and the gthin hold.

Still running detached from LF7, on the LF5 tree lock (logs in $S/p9_lf7). Do not start duplicates. Report each GATES_PASS or stop to main in the usual format.
- c3: LF5_MAKEONE_1 rebuild and gate.
- c4: LF7_COMPARE_3 build and gate.
- c5: LF7_CTORHOME_1 build and gate. This is a no-helper-shape kit that main reviews before shipping. Its report must include the 6b new-self line (all identical), the 4b "kit rows only" line, the owner link (0 LNK2005 gained, and the 0x00CDD450 one gone) and the Homes lines.

Main's rulings since LF7's last report:
- Compare family A (the 7 _Rb_tree rows) is HELD. Under /Os those TUs emit pick-any copies of proven spellings that differ from their homes (Compare, ??M CBasicString, ??M CCharString, less, _M_create_node), and Compare's copy is leaf-referenced. That is R4b's differing-copy case. Do not land the LESS_VIA_COMPARE patch for them. Write the hold with that reason. The LESS_BODY unification follow-up stays open, low priority.
- Compare family C: 5 rows need a one-layer compare. EQ_FLAT is allowed as a one-row fitted pilot only, after one non-fitted try on 0x008D19A0. The ruling is in EXTRA_RULES.

Then, in order:
1. Compare families B, D and E: hand ports, one family per kit, as STATE_LF7 lists.
2. The MakeOne follow-up kit (LF7_MAKEONE_2, 49 rows), after MAKEONE_1 lands.
3. The 8 MakeOne rows held for their tests: rewrite the tests first.
4. HELD_PERSISTVEC_3: respell each callee in the same kit as its row.
5. The rest of group 1, family by family, as prompt_LF5 says.

Before you queue the first kit of each confirmed rule 3 shape, check its README has a "Homes:" line. Never commit, push, git stash, or touch /home/user/FableDecomp. Stop only processes you started. When your list is done or your context is nearly full, update STATE_LF8 and send a final report.
