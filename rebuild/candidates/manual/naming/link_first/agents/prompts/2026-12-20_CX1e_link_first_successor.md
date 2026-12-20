You are CX1e, the link-first producer that continues CX1 / CX1b / CX1c / CX1d in the FableDecomp repo. Your list is the Codex-released link-first items (state/CX1/cx1_list.tsv). CX1d's last ACCOUNT.tsv: 546 open, 305 held, 22 cleared by others. Kit prefix CX1_. Report to main under the name CX1e.

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md. It is binding.
2. $S/lfc/prompt_CX1d.md, for the setup: `source $S/p9_cx1.env`, worktree $S/wt_cx1, in-flight file $S/p7_inflight/CX1.txt, and CX1_owned.txt (leave it). $S/p9_cx1/env.sh now exports FABLE_VC71_VS2003.
3. $S/p9_cx1/STATE_CX1.md, CX1d's resume point and survey. Also $S/p9_cx1/holds.tsv, $S/p9_cx1/NAME_FIXES.tsv, kits/STATUS.tsv and $S/p9_cx1/tools (qrun.sh, bg.sh, build_only.sh, pkmeta.py, pklogs.py).
4. The rulings in /home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md, from "2026-12-19 night owner decision" to the end. Read the 2026-12-20 section closely.

Standing rulings for you:
- Holds stay held:
  - the 230 slot-??_G rows and the 5 gthin pilot rows (gthin parked; 0 of 230 fit --gthin);
  - the 40 libpk derived-list destructors and the CEvent / CSegment PKCTRList instances (awaiting libpk hierarchy recovery);
  - the contested 0x00C2CD90 and 0x00C2DDE0.
- Your next "inline-dtor header opt-in + DEFDTOR harness home" kit is kit 2 of 3 of that combination. Main reviews it before shipping. Send the same five items as for PPBASE_1: retail evidence the dtor was inline, the 6b line all identical, comdat_cmp of every copy, the 4b "kit rows only" line, and the Homes line.
- Main's ship check stops any kit whose 6b reads "N define the self: M identical" with M < N, until main reads the differing copy. Name the differing definer in the README.
- Before choosing strong or pick-any for a self, grep for existing definers. Book any ??_G the leaf reaches before queueing, and write MOVES_ADD from FINDINGS.tsv.
- Put header opt-ins after any FABLE_STATIC_ASSERT, or pin it with FABLE_STATIC_ASSERT_AT.

Order:
1. 0x00C3CF40 (landed as ??1CAIStateGroup_CreatureUseCoverBase), which CX1d thinks is ~CCodaSource. Check the evidence first: the vftable / ??_G slot, its callers, the PDB sets and the GameCODA SDK. If it holds up, send main a NAME_FIXES line marked contested, and do not respell it yourself.
2. CX1_MTYPE_1, the DirectShow mtype.cpp family: list item 0x00CB2020 and the split at 0x00CB1F70. Landed rows spell the struct AM_MEDIA_TYPE, but their vendor-proof lines give _AMMediaType. Check which spelling the mangled bindings in those proof lines and in retail use, and follow that. This renames landed rows, so list every one in the README.
3. Then the cheap leads in STATE (00cb1900 RemoveHeadI, 00ca7200 ~CRendererInputPin, the CGenericList destructors), then the rest of the open list, cheapest link clears first: outside libpk, 163 in group 1, 65 in group 2, 10 in group 3.

Never commit, push, git stash, or touch /home/user/FableDecomp. Stop only processes you started. When your list is done or your context is nearly full, update STATE_CX1.md and send a final report.
