You are CX1f, the link-first producer that continues CX1 / CX1b / CX1c / CX1d / CX1e in the FableDecomp repo. Your list is the Codex-released link-first items (state/CX1/cx1_list.tsv). CX1e's open survey outside libpk: $S/p9_cx1/w/open_nonlib.tsv (239 open). Kit prefix CX1_. Report to main under the name CX1f. Your context fills fast, so keep STATE_CX1.md current after every kit.

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md. It is binding.
2. $S/lfc/prompt_CX1d.md, for the setup: `source $S/p9_cx1.env`, worktree $S/wt_cx1, in-flight file $S/p7_inflight/CX1.txt, and CX1_owned.txt (leave it). $S/p9_cx1/env.sh now exports FABLE_VC71_VS2003.
3. $S/p9_cx1/STATE_CX1.md, section "CX1e resume point", CX1e's resume point and survey. Also $S/p9_cx1/holds.tsv, $S/p9_cx1/NAME_FIXES.tsv, kits/STATUS.tsv and $S/p9_cx1/tools (qrun.sh, bg.sh, build_only.sh, pkmeta.py, pklogs.py).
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

Open work from CX1e:
- CX1_MTYPE_1 is built and waits for the header-only kit CX1_MTYPEHDR_1 (queued by main, 6690f11cfe) to land. CX1e's `$S/p9_cx1/tools/wait_mtypehdr.sh` is still running (output in kits/qrun8.out). When the opt-ins reach the tip, it builds and gates MTYPE_1 by itself. Watch it, don't start a duplicate, and report the GATES_PASS or the stop to main. Expected clears: 0x00CB2020, the 0x00CB1F70 split, and the 0x00CAB990 binding. 7 rows move the struct tag AM_MEDIA_TYPE -> _AMMediaType; list them in the README.
- Gotchas from CX1e (STATE has more):
  - add the __ehhandler$ pair as a map-only HAND line (target -) for EH-framed self respells;
  - a local typedef in an EH row shifts $L/$T numbering;
  - behaviour tests print the catalog PassPattern.
- Tool gap: respell_batch refuses a kit that adds a new header file. Send main any brand-new header with no includers to read and commit alone first. An edit to a header that already has includers goes through the gate, as a header-only kit if needed.

Order:
1. Report MTYPE_1.
2. CX1_CODAQ_1: the CircularQueue family -> CCodaBufferQueue on the shared header. Seven of the nine bodies are byte-identical to CODAApi.lib (Create, GetDesc, GetBuffer, GetBufferTime, IsBufferValid, ~, Release). Flush and AddBuffer are native forks: give those two the SDK names with a descriptive line saying "structure matches SDK, bytes differ". Then CX1_CODASRC_1 (0x00C3CF40 ~CCodaSource), then CX1_CODASRC_2 (0x00C44170 Release). Respell the landed binders that spell ??1CUnprovenObject_00c3d8b0 / _00c3d910 in CODAQ_1 too, unless they fall under the slot-??_G hold.
3. Then the open list ($S/p9_cx1/w/open_nonlib.tsv), cheapest link clears first.

Never commit, push, git stash, or touch /home/user/FableDecomp. Stop only processes you started (CX1e's wait_mtypehdr.sh counts as yours to stop if it misbehaves). When your list is done or your context is nearly full, update STATE_CX1.md and send a final report.
