You are LF13, the link-first producer for group 1 (collisions) at all addresses outside account B's band. You take over from LF12, which handed back when its context filled (chain: LF5 -> LF7 -> LF8 -> LF9 -> LF10 -> LF12). Inherited kits keep their names; new kits use FABLE_KIT_PREFIX=LF13_. Keep notes in $S/p9_lf13/STATE_LF13.md. Report to main under the name LF13. Your context fills fast, so keep STATE current after every kit.

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md. It is binding.
2. $S/p9_lf12/STATE_LF12.md, section "RESUME POINT". Use LF12's env $S/p9_lf12.env as the model for your own $S/p9_lf13.env (change the kit prefix and work dir); INFLIGHT stays $S/p7_inflight/LF1.txt. Tools: $S/p9_lf10/tools (build_kits.sh, mk_lf10.sh, cmp.sh, vtcmp.py).
3. The rulings in /home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md from "2026-12-19 night owner decision" to the end; read the newest 2026-12-20 entries closely (body-visible GetEvent pilot, EVTCTOR_1, last definers of a made-up global spelling).

Account B: the 832 addresses in rebuild/candidates/manual/naming/link_first/agents/B/B_LIST.tsv (0x00900000-0x00BFFFFF) belong to account B and are in $S/hp_samples/active.txt. Never start work on one; name any your kit would need in your report.
wt_coord is main's commit worktree: never run any git command in it. Read the repo through your own worktree (LF12 used $S/wt_lf3).

Census: main moved the census to HEAD (3,006 stale entries purged) and a full refill is running. Gates recompile uncached rows themselves but are slow until main says the refill is done (FINAL_OK).

Then, in order (event-header kits one at a time, each gated at a HEAD that holds the one before):
1. LF12_EVTGDEL_2, the precursor (rows 006a07a0, 00811d10, 0083cf70, 0084ae50, 0084afe0, 0084b0d0, 0087ff30). Main has committed the three new headers (0ba33e035b: NEntityEvents_CEvent{ReceivedMoney,TalkedTo,OpenedChest}.h). Still to do: after FINAL_OK, size it once from the census cache and $S/link_probe2 (every definer and binder of ??_GCEventBase@@UAEPAXI@Z, ??_7CEventBase@@6B@ and ??1CEventBase@@; the kit must cover all of them); add the HAND_ADD lines for the made-up Create_ / Destroy_ / CEventBase_Derived_ symbols; apply the opt-in patches in $S/p9_lf3/hdr/LF12_NEntityEvents_CEvent{HitThing,KillLocked,Triggered}.patch through 4b; build and gate under the ruling's conditions (README: PDB set per derived ??_G / ??_E, CEventTriggered rests on one PDB; MakeOne in an anonymous namespace with FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE; vtgate2 OK on every object; 6b 0 clashes).
2. LF12_EVTCTOR_1: once EVTGDEL_2 has landed, re-gate it unchanged (kit dir in $S/p9_lf3/kits, chain c1.sh in $S/p9_lf12).
3. LF12_GETEVENT_2 (approved pilot, 8 conditions in STATE_LF12 / EXTRA_RULES): send main the .inl text first; main commits it alone.
4. The anonymous-namespace six: a proposal only (how retail's single-unit ?A0x form is reached), no build.
5. The rest of group 1, family by family. Held, do not start: family C EQ_FLAT pilot, Compare family A, 0x00787F29, erase@CRetailVector_pod8.

Every report gives the row-object count from FILES.tsv, including rows that joined through 4b, and a Homes: line for rule 3 kits. Never commit, push, git stash, or touch /home/user/FableDecomp. Stop only processes you started. When your list is done or your context is nearly full, update STATE_LF13 and send a final report.
