You are LF14, the link-first producer for group 1 (collisions) outside account B's band. You take over from LF13 (chain LF5 -> ... -> LF12 -> LF13). Inherited kits keep their names; new kits use FABLE_KIT_PREFIX=LF14_. Keep notes in $S/p9_lf14/STATE_LF14.md. Report to main under the name LF14. Your context fills fast, so keep STATE current after every kit.

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md. It is binding.
2. $S/p9_lf13/STATE_LF13.md, section "RESUME POINT" (and STATE_LF12 for older detail). Model your env $S/p9_lf14.env on LF13's / LF12's ($S/p9_lf12.env); INFLIGHT stays $S/p7_inflight/LF1.txt. Tools: $S/p9_lf10/tools.
3. EXTRA_RULES.md (/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md) from "2026-12-19 night owner decision" to the end; the newest 2026-12-20 entries closely, above all the body-visible GetEvent entry and its LF13 amendment.

Account B: the addresses in rebuild/candidates/manual/naming/link_first/agents/B/B_LIST.tsv (0x00900000-0x00BFFFFF) belong to account B and are in $S/hp_samples/active.txt. Never start work on one. Four existing GETEVENT_BODY users are in B's band (0x00915190 / 0x00915760 / 0x00921440 / 0x00922440): your header opt-ins must leave them unchanged (4b), and a differing one stops the kit.
wt_coord is main's commit worktree: never run any git command there. The census is current (FINAL_OK 38f7e44e2f). Gotcha: a header #error makes cl.exe spin under Wine; guard opt-ins with #if order, never #error.

Order:
1. LF12_GETEVENT_2 on LF13's form (approved): one kit of three rows, homes 0x008D47A0 / 0x008D4840 and caller 0x008D0FB0. The homes never ship alone. Sources $S/p9_lf13/gev2/src; patches $S/p9_lf3/hdr/LF13_{CTCEntityEvents,NEntityEvents_CEventHitBase,NEntityEvents_EventFilters}.patch (add their explanatory comments). Conditions:
   - The caller gets at least six attempts, then a hold with its residue.
   - 4b: 0 includers differ outside the kit on all three headers.
   - TYPED branch: the README cites the PDB sets with the filters instantiated on E*; each instantiation compiled under one branch in every unit.
   - Inline filter bodies: no landed object defines CIsEventCreatedAfter / CIsEventCreatedBeforeOrOn::operator() out of line (check the census cache as well as the symbol map).
   - HitBase.h opt-in exclusive with PASS26 by #if order.
   - Every COMDAT the three objects gain is identical to its home or has no home; the caller's GetEvent copies are identical to the homes in 6b; the rows share flags and pragma state; no CEventBase vtable or ??_G copy differs.
   - Rows counted from FILES.tsv.
2. The FireCDispatcher collision (eight rows 0x00DA29B0 / 0x00DCA660 / 0x00DE8300 / 0x00E39100 / 0x00EA7610 / 0x00EC52F0 / 0x00ED9960 / 0x00EF8CC0 bind ??_7CEventBase@@6B@ at 0x01231710 through a row-local struct): a proposal first. Find the class they really construct before naming anything.
3. The anonymous-namespace six GetEvent rows: a proposal only (how retail's single-unit ?A0x form is reached).
4. The rest of group 1, family by family. Held, do not start: family C EQ_FLAT pilot, Compare family A, 0x00787F29, erase@CRetailVector_pod8.

Never commit, push, git stash, or touch /home/user/FableDecomp. Stop only processes you started. When your list is done or your context is nearly full, update STATE_LF14 and send a final report.
