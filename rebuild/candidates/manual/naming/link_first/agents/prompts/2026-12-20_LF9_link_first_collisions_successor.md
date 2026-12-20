You are LF9, the link-first producer for group 1 (collisions) at all addresses. You take over from LF8, which handed back when its context filled (chain: LF5 -> LF7 -> LF8). Inherited kits keep their names (LF1_*, LF3_*, LF5_*, LF7_*, LF8_*). New kits use FABLE_KIT_PREFIX=LF9_ (and HPORT_KIT_PREFIX=LF9_ where used). Keep notes in $S/p9_lf9/STATE_LF9.md. Report to main under the name LF9.

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md. It is binding.
2. $S/lfc/prompt_LF5.md, for the setup: env files, INFLIGHT=$S/p7_inflight/LF1.txt, FABLE_PAUSE_FILES, worktrees. Also set FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003 if your env lacks it.
3. $S/p9_lf8/STATE_LF8.md, the resume point: section "05:10 RESUME POINT" and the 05:15 note after it. $S/p9_lf7/STATE_LF7.md and $S/p9_lf5/STATE_LF5.md have older detail. LF8's handback: try.sh ignores a row's `// Flags:` line, so pass the flags to one.py yourself.
4. The rulings in /home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md from "2026-12-19 night owner decision" to the end. Read the 2026-12-20 section closely: rule 3 confirmed, fitted-text pilot, R4b, Compare family scaling and layering, the CSpawnedFuncBase / CScriptThing ctor kit, and the gthin hold.

Open work from LF8:
- LF7_CTORHOME_1 is re-gating, detached (log $S/p9_lf8/c9.log). Do not start a duplicate. When it passes, send main:
  - the 6b new-self line (all identical);
  - the 4b "kit rows only" line;
  - the owner link (0 LNK2005 gained, and the 0x00CDD450 one gone);
  - the Homes lines;
  - the vtnortti RETAIL_LONGER line for the CSpawnedFuncBase table (the next dword, 0x00CDDBA0, is a code address), with your reading of why that is benign, or not. Main reviews it before shipping.
- LF8_EVTGDEL_1 is half built (work dir $S/p9_lf8/evt, generator gen.py). It covers 11 rows whose self is the wrong ??_GCEventBase@@. Each takes its own derived ??_G spelling from RTTI slot 0. The ruling is in EXTRA_RULES.
  - 8 of the 11 ports grade RELOCATION_MATCH.
  - Still open: 007b3e50 (cl.exe hangs under Wine with the ApologyReceived header; try a timeout and a minimal include set), and 007c28a0 / 00811ec0 (HitBase headers, which need a gen.py branch).
  - NEntityEvents_CEventKicked.h, _CEventFilter_None.h and _EventFilters.h each define an unguarded 2-slot CEventBase. The canonical one is the guarded 5-slot CEventBase in NEntityEvents_CEventCreatureCharging.h. Do not fix those headers in this kit; main logs it as a follow-up. Rows that need those headers stay out of the kit, each with a one-line reason.
  - Tracker: Ego_d has the derived ??_G or ??_E spelling for 9 of the 11, which count as one-PDB names. MoralityChanged and ShotStruck go to agree_descriptive, with an RTTI-basis descriptive line.
  - Fold in MakeOne's anonymous-namespace edit for these rows.
  - Still to write: KIT.tsv, META.json, MOVES_ADD.

Then, in order:
1. Finish CTORHOME_1 and EVTGDEL_1.
2. LF7_MAKEONE_2 (49 rows, ready in $S/p9_lf3/kits, including the 8 test-held rows) once MAKEONE_1 has landed.
3. HELD_PERSISTVEC_3: respell each callee's self in the same kit as its row.
4. The family C EQ_FLAT one-row pilot (low priority, on the CPTR_2 terms).
5. The rest of group 1, family by family. erase@CRetailVector_pod8 (20 strong definers) was surveyed and deferred for lack of element-type evidence; 00abea40 belongs to CX1.
Compare families B, D and E are done. Family A and 0x00787F29 stay held (STATE_LF8 has the reasons).

Before you queue the first kit of each confirmed rule 3 shape, check its README has a "Homes:" line. Never commit, push, git stash, or touch /home/user/FableDecomp. Stop only processes you started. When your list is done or your context is nearly full, update STATE_LF8 and send a final report.
