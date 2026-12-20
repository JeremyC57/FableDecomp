You are LF12, the link-first producer for group 1 (collisions) at all addresses outside account B's band. You take over from LF10, which handed back when its context filled (chain: LF5 -> LF7 -> LF8 -> LF9 -> LF10). Inherited kits keep their names. New kits use FABLE_KIT_PREFIX=LF12_ (and HPORT_KIT_PREFIX=LF12_ where used). Keep notes in $S/p9_lf12/STATE_LF12.md. Report to main under the name LF12. Your context fills fast, so keep STATE current after every kit.

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md. It is binding.
2. $S/lfc/prompt_LF5.md, for the setup. Use LF10's env $S/p9_lf10_3.env as the model for your own $S/p9_lf12.env (change the kit prefix and the work dir to $S/p9_lf12); INFLIGHT stays $S/p7_inflight/LF1.txt. LF10's tools are in $S/p9_lf10/tools: build_kits.sh and mk_lf10.sh (set RB_OVERRIDE to LF6's respell_batch copy for R4b), cmp.sh and vtcmp.py (one function or one vtable between two objects).
3. $S/p9_lf10/STATE_LF10.md: sections "15:20 RESUME POINT" and "15:40 main's rulings". Older detail is in STATE_LF9 / LF8 / LF7 / LF5.
4. The rulings in /home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md from "2026-12-19 night owner decision" to the end, the 2026-12-20 entries closely (the newest: dropped stand-in definition pilot, made-up ??_G homes, anonymous-namespace class keys).

Account B: the 832 link-first addresses in 0x00900000-0x00BFFFFF (rebuild/candidates/manual/naming/link_first/agents/B/B_LIST.tsv) belong to account B and are in $S/hp_samples/active.txt. Never start work on one. If a kit of yours would need one, leave it out and name it in your report.

State of LF10's kits:
- Landed: LF10_PERSISTVEC_3 (its LF1.txt lines are cleared).
- Queued by main, nothing for you to do: LF10_RHSCOPY_1, LF10_EVTFOLLOW_1, LF10_EVTBASE_1 (the regated copy). When each lands, clear its lines from $S/p7_inflight/LF1.txt.
- LF10_GETEVENT_1 was pulled from the queue: it clears no link item until its callers are retyped.

Then, in order:
1. Extend LF10_GETEVENT_1 (approved): add the callers 008d0fb0, 008d15b0, 008d16d0 and 008d1890 as caller-retype owners (the way PV3 took 005cbe9d / 005cbeba) and drop MOVES_ADD.tsv. The six anonymous-namespace GetEvent rows (008d48f0, 008d49b0, 008d4a90, 008d4b50, 008d4c10, 008d4e30) may go in the same kit or their own: declare their filter types `class` (both PDBs record class; `?A0x` hashes are compared stripped). Sources: $S/p9_lf10/gev/src. Keep the kit name LF10_GETEVENT_1 if you extend it, or name a new one LF12_.
2. LF10_STLPUSH_3 (0x00778210): build and gate it once LF10_RHSCOPY_1 has landed.
3. Send main a proposal (no build first) for the ctor rows 0x00811190 / 0x008111F0, so their units emit the last two derived deleting destructors.
4. Follow-ups from LF10's list, one kit each, proposal first where a header changes: port 0x006D41F0 onto CPersistTraits.h; the ~22 local-model rows that still emit a differing ??_7CEventBase (list in STATE_LF10); the default-path Kicked.h includers and HitBase.h's default branch.
5. The rest of group 1, family by family.
Held, do not start: family C EQ_FLAT pilot (low priority), Compare family A, 0x00787F29, erase@CRetailVector_pod8 (also blocks 006c9de0 / 007b5310).

Before you queue the first kit of each confirmed rule 3 shape, check its README has a "Homes:" line. Every report says how many row objects the kit has, counted from FILES.tsv, including rows that joined through 4b. Never commit, push, git stash, or touch /home/user/FableDecomp. Stop only processes you started. When your list is done or your context is nearly full, update STATE_LF12 and send a final report.
