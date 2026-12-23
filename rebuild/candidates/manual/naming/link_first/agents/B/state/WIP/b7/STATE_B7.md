# STATE_B7 (producer B7, strong-copy lane). Stopped before any kit: owner wants research first.
Worktree base: 2530b5b50f. Its only edits are the two sources in k30/u778610.patch (also saved there). INFLIGHT holds 00778610 007786f0.
All 114 LANE lines listed against the tracker; no row's status was found closed. Sources read closely: 5 families below. Added tools: nm.sh (spelling in 3 PDB sets), nb.sh (PDB neighbours), st.sh (status + binders).

## Measured (try.sh only, not gated)
- 0x00778610 owner + 0x007786F0 thin (Option S, FINDING 3 form), caller ported to shared headers (CThing, CTCBase, CWorld, CGameTimeManager,
  NGraphicAppearance_CTCGraphicAppearance, CTimeAppearanceFadeDef; CTCTimeAppearanceFade itself has no shared header, stays row-local): MATCH / RELOCATION_MATCH.
  NEQ 0 after CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY (before: 2 NEQ copies, ~CDefPointer / Release<CDefClassBase>).
  Ego_r and FableWin list the two functions next to each other. Row comments of 007786f0 still describe the old stand-in.

## Read, NOT compiled (hypotheses)
- 0x006E8520: self is a stand-in; caller 0x006E94D0 already has the PDB spelling and real same-TU bodies of 6e8460, 6e8520, 6e8810, 6e8850. Idea: those
  four as thin rows of 0x006E94D0. Stand-in binder 0x006E93C0 must be ported in the same kit (exact-binder rule). 6e8460 6e8810 6e8850 6e93c0 6e9680 are
  outside my lane: chk.sh clean, need a CLAIM (not sent).
- 0x006E8850's only stand-in binder is 0x006E9680. 0x006F0250's are 0x006E93C0 and 0x006EA770 (big local models). Header needs: CCombatManager.h decls of
  IsCreatureOnRotatingCombatRing / GetCombatWheelRadiusForAttacker; CDefendingCombatantInfo.h IsRotating without ASSIGN_PASS27, GetWheelRadius (all in both PDBs).
- 0x006A2220: callers 0x006A2370 (partial body) and 0x006A23E0 (NRemap namespace models). Ego_r lists all three in one run, FableWin does not list them
  adjacent. engine/CTCCarrying.h exists, not read.
- 0x0075D940: PDB self ?GetOwnerBuilding@CTCCameraPointBuilding@@ABE_NPAPBVCThingBuilding@@@Z (both sets); landed self is QBE_NPAPAVCThing. Caller 0x0075DAA0 has a stand-in body.
- Many other pairs sit close in retail and may fit the same unit form; not checked per row.

## B_GETEVENT_1 (STOPPED on Parents first, waiting for main)
Trial sources k_getevent/r/hdr1_*.cpp, trial_owner48f0.patch. Donor object: game_script_thing.obj in Ego_r and FableWin (tools/pdbmod.py).

## B_GETEVENT_1 resumed: A approved owner 008d48f0. Base 09a6b681e0.
unit_v2.patch = current unit (WithWeapon operator() with separate true/false exits). 3 of 4 comdat_cmp IDENTICAL; 008d43c0 differs in COMDAT selection only (home strong). Waiting for main. Trial of the inline home: k_getevent/h/inl_008d43c0.cpp.

## B_GETEVENT_1 GATES_PASS at dc9efd9734 (kit in codex_review/kits). Next: wave 1 = B_STRONG_30 (caller edits, k30x), 31 (SR12 units), 32 (CAMERATOOLS).

## Coordinator message (after B_GETEVENT_1): order of work
- B_GETEVENT_1 accepted by A (both choices), going into the queue.
- Order: B_STRONG_30, _31, _32, THEN B_GETEVENT_2 = 008d4a90 008d4b50 008d4c10 008d4e30 + callers 008d1330 008d1440 008d17b0 (claimed, being pushed).
  Conditions: one object in both PDBs shown per row, parents first, one hash (link map), no other binder, IDENTICAL copies, no invented names.
  Must answer: do these rows belong in the pilot's unit (owner 008d48f0)? which is closer to retail, one unit or several, and the cost.
  Ships only after B_GETEVENT_1 has landed: final build on that base.
- A kit whose PURPOSE is replacing an invented class by its real one: may be built, not sent, until the owner's class trial is decided.
- B_STRONG_30 work folder: k30x (r = recipes, p = my ports on shared headers, h = HEAD copies).
- Ruling (main): overflow_ulong and engcomp go in B_STRONG_30 with option (a): a caller may keep HEAD's local models, never gain a new or wider one. 00abcaf0 on shared headers. For 00b2a010 / 00b91140 / 00a27030: README lists each remaining local model + header + what the header lacks; whole object vs HEAD: only vector parts change, no new strong, no new NEQ, no non-PDB name. 00b59750 SetGlobalPointerAddress -> SetGlobalComponentPointer in the kit if only that symbol changes (check other binders), else NAME_FIXES. Not a class rename. Full ports = second header kit list.

## 2026-12-22 03:06 UTC (after the reboot at 03:01)
- B_STRONG_30: kit in codex_review/kits, tests/slot/pre-check pass; first gate run died with the machine at step 3d (no verdict), run again 03:05 (gate/run_B_STRONG_30.out).
- B_STRONG_31 (k31x/): gen31.py writes p/; apply31.py puts p/ into a clean W and sets /EHsc on 00c19680 and 00c2ecd0; KIT/HAND/DESCRIPTIVE/CATALOG_EDITS/README/PA/PARENTS/fix.py ready; README placeholders __NMOVES__ __LEFT__ __NROWS__. Next: apply31, rb.sh, moves.sh, kitfin.
- B_STRONG_32 (k32x/): gen32.py, apply32.py, same set of files. 00778b30 = CTCFamilyMember::AddRelative (asked main to confirm).
- W is used by gate.sh (it resets it): never keep edits there while a gate is queued. SCOREBOARD / GUILDSEAL lists sent to main 03:06.
- Rulings: OBJECTMAP callee respell ok; SOUNDPARAMS declares the six float setters; libpk evidence worded "likely, not proven" per unit; each unit removable; TARGETSORT to the second header kit; 11 unused claims released.
- After 31 and 32: B_GETEVENT_2 (needs B_GETEVENT_1 landed). Second header kit list: ports of 00b2a010 00b91140 00a27030; TARGETSORT body in engine/CThingCompare_BestForTargeting2.h.

## 04:05 state
- Order now: B_STRONG_30 -> B_ANIMFILTER_1 -> 31 -> 32 -> B_GETEVENT_2. Lock for builds/checks: /opt/fable_lane/orphan2.lock (B6 shares it).
- Kit 30 rebuild: BUILDER=naming_batch/respell_batch_b7.py (written by tools/mkbuilder.py from k30x/KIT_SELVES.tsv; mirror tree p9_b7/mirror). W at 34d6c067ce. self_symbols edit is NOT in W during the build; fix.py must put both lines into the kit's SELF_SYMBOLS.tsv.
- If 6b stops on its own: send main its lines, do not take gate.lock.
- ANIMFILTER_1 trial: p9_b7/af (a = switch per row, 126/126 HOME; b = header default, breaks 005b3e4e 0078809b 00788406 007884f5). Plan sent to main; waits for the answer (21 local models: pragma pair or port).

## 04:15 state
- All 126 ANIMFILTER rows claimed (+0073e190). Folders: k40x/k41x/k42x = B_ANIMFILTER_1/2/3 (p/ = edited rows, HAND.tsv, README.md ready), k43x = B_ANIMFILTER_4 (0073e0d0, 0073e190).
- Kit 4: e190 = variant "del" (a direct dtor reference before MakeOne makes ??_G inline: 55 bytes, body same as HEAD). e0d0's own copy is still 30 bytes with the header port: needs the same reference or an Option S unit with e190.
- Kit 30: 00834cd0 is now a HAND line (own self), not a KIT line. Edits in k30x/w_v4.patch. After build: kitfin, kit_tests, slot check, pre.sh, pre56.sh; if 3b/6b stop send main the lines.

## 04:40 state (order: 30, 31, 32, wave 2, B_GETSUBDEF_1, ANIMFILTER_1..4, then B_GETEVENT_2)
- B_STRONG_30 now 18 rows (w_v5.patch, stock builder). Step 6b stopped the 28-row version on 0042b0a2: 5 landed definers. Gate it when pre.sh + pre56.sh are clean; no further OK needed.
- k44x = B_GETSUBDEF_1: 0042b0a2 + 8 callers + 0041e6d3 004bfc50 0077bec0 0077c160 00861e60 (all claimed) + 00834cd0 + 0041cce4 line. w_v4.patch holds the ten finished row edits; needs KIT_SELVES + mkbuilder.py. Each of the five must emit an IDENTICAL copy or only reference; if one cannot, home stays strong, group to LEFT except callers that bind without a copy. 0077c160 also wrong binder of 007091a0 (one-line fix: take along). B6 told that I edit 0041e6d3 first.
- 008e72d0 moved to kit 4 (k43x). Kit 4 README must name the landed row with the same file-local helper form (MakeOne: 0073ea40; find one with a direct dtor reference).
- w2/ = second tree for wave 2 edits (current FullDecomp + B_STRONG_HDR_1 stage). Read sr/WAVE2_SCREEN.tsv before assigning rows. No full gate of wave 2 before the header kit lands. Kits of 20-30 rows.
- Before any gate also look for OTHER landed definers of every home a kit changes (missed for 0042b0a2).

## Update 05:20
- B_GETSUBDEF_1 takes the CAugmentationDef group (home 0042B248). 0041E6D3: use sr/SR14/try/min_0041e6d3.cpp. 007677E0 handed over by A: only its GetSubDef<CAugmentationDef> copy changes; its own name and its spelling of 0076A2A0 stay. Final row list comes from SR14.
- B_STRONG_33 = 22 rows + 00942920 + 006153c0 (claimed; the second only if ~list v ~_List_base is settled by 3 agreeing proofs). B_STRONG_34 = 006e8520 006e94d0 006e93c0 006ea770 006e9360 (k34x).
- B_TESTQUEST_1 gates first (A waits for 004A89D0): tools2/recheck.sh, kit k_tq.
- 05:35 ORDER (main, owner roles): B_TESTQUEST_1 gate (queued), B_STRONG_33 (23 rows, 006153c0 left out), B_GETSUBDEF_1, B_STRONG_34, 31, 32. One compile stream. Kit sheets: sr/sheets/<GROUP>/. Symbol index: sr/loc/{defs,refs}.tsv (no census needed).
- 05:45 B_STRONG_33 now 20 rows: 008fadb0 (SCAN) and 006ac140 + 006ae830 moved to k35x (gain pick-any copies of strong homes 008fbb90, 006691c0; UpdateScan copy differs from 008fc430; see k35x/WHY.txt). 005fbd90 changes from inline_depth pragma to /d2inlT65.
- CAUGMENTATIONDEF (SR14, READY, 10 rows, recipes sr/SR14/recipes): 0042b248 0041e6d3 00766050 007660c0 00766140 00766260 00766330 00766400 007677e0 00839100. 0042b0a2 must be pick-any in the same kit. Needs headers.patch: CAugmentationDef.h, CTCObjectAugmentations.h only (claim + main's OK first). 007677e0 / 00839100: exactly two added lines. Definers outside, IDENTICAL, no edit: 0058578b 0058807d 005c4f42 005c574e 005c5f11 005d9870 00765f90 007661c0 00768120 00868ce0. Not done by SR14: gate, 6b, tests, repeat of the definer comparison.
- CLAIMED: the 8 CAUGMENTATIONDEF rows; both headers go inside B_GETSUBDEF_1 (condition: includers unchanged with the opt-in off, HDR_AS_HEAD; README lists both opt-ins)
- 05:55 Queue file: sr/kitplans/QUEUE.md (main keeps it). After B_GETSUBDEF_1: B_STRONG_35 = 22 rows, claimed (MSGEVENT 11 with one hunk in engine/CMessageEventFilters.h, CITEM 4, FIRSTTHING_0056D050 4, GETALLTHINGS_004BAA50 2, STRIKEEVENT 1); sheets sr/sheets/<GROUP>/. First compare six landed copies of 006af2b0 (00958770 has a local class). 0092c5a0: two debt lines; 0056be00: three, may stay out. My folder k35x is NOT that kit: it holds the three rows taken out of B_STRONG_33 (LEFT_STRONG_33.md).
- B_STRONG_33: sources, README, all copies IDENTICAL (129/129); build running in wt2 (k33x/rb.out), then tools2/chain.sh, then gate.
- 06:05 B_TESTQUEST_1 PASSED (8448921fe0). kgs/ = B_GETSUBDEF_1 sources: p/ has all but 00861e60; 004bfc50 0077bec0 0077c160 done. B_STRONG_33 rebuild waits for CLAIMED 00965fb0; then add RESIDUAL_OK + delete lines for 0090edc0/00934e50/0090e090 (LEFT).
- 06:20 00861e60 done (kgs/p). B_STRONG_33 rebuild running with 21 rows (00965fb0 CLAIMED); then moves.sh, README numbers, chain.sh, gate.
- QUEUE (06:20, sr/kitplans/QUEUE.md + KITPLAN.rows.tsv): B_STRONG_33, B_GETSUBDEF_1, B_SH_GROUPINFO (22 rows; 006cd890 needs a trial), B_STRONG_35, B_SH_ANIMEVENTS (20 rows), B_STRONG_34 + RING, 31, 32, LIGHTNING. B_STRONG_33 checks run in k33x/chain.out; gate output gate/run_B_STRONG_33.out
- 06:30 B_GETSUBDEF_1: keep A's line FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30 (before fable_map.h) in kgs/p/0041e6d3.cpp; build/gate only on a HEAD that has NE3_STL_1. If it has not landed when B_STRONG_33 is through: B_SH_GROUPINFO first.
  kgs: README.md, apply.py, headers.patch, gradeall.sh ready (not run). Also compare the 43 + 10 outside pick-any definers of 0042b0a2 / 0042b248 (sr/loc/defs.tsv) with the new homes; count of strong definers in README ("thirteen") is to be checked from hh/.

## 2026-12-22 06:30
- B_STRONG_33: 008ddd70 out (6b, GetEffectFromString; LEFT_STRONG_33.md), 20 rows, rebuild on 526e23e4fb (k33x/rb.out), then chain.sh, then gate. A kit whose 6b count IDENTICAL < definers needs DIFFCOPY_OK.txt.
- B_GETSUBDEF_1: whole kit waits for main's word on NE3_NR6_A (0041E6D3). B_SH_GROUPINFO is next (kgi/p now has the right recipes with headers).
- Census how-to: /opt/fable_lane/p9_b6/CENSUS_HOWTO.txt
## 06:34
- B_STRONG_33 rebuilt (20 rows proven); after.sh runs chain.sh, then queues the gate itself (k33x/after.out: AFTER_QUEUED / AFTER_STOP).
- kgi = B_SH_GROUPINFO (21 rows; 005b406d out: collides with strong stand-in body in 005b413d, LANE_B5). README/fix.py/apply.py written (placeholders __COPIES__ __NM__ __MOVES__). gradewait.sh grades p/. Then hh objects (k30x/one.sh), mkkit2, build, chain via after.sh.
- k35s = B_STRONG_35 (23 rows; SR14 recipes, comments repaired; header hunk CMessageEventFilters.h only). 004fe030 needs a claim line.
- kan = B_SH_ANIMEVENTS (21 rows, drafts written, nothing compiled). 006f9f90, 008efa00 stand in LANE_B5.txt: claim before building.
- tools2: hdr.py (restore landed comments), leafpos.py, after.sh KDIR KIT.

## 07:47
- B_SELFLINES_1 (ksl/): 266 lines; mk.py builds the kit, all6b.sh = strongdef_check over all lines (OUT6B = folder); gate starts after it. LEFT_SELFLINES_1.md sent. tools2/pre6b.sh fixed (lv/AA/BB path, REUSE=1).
- Next: GROUPINFO census (census/ holds my cache copy), rebuild with --cache; then kfx1/ (EFFECTSDEF_1, p/ = sheet drafts, nothing compiled), EFFECTSDEF_2.
- queue: GROUPINFO (19 rows; 006cd890/006cd7b0 out, wait for 006cc6b0 of B_GETDEF_1), EFFECTSDEF_1, _2, B_SH_HIDDENDUP_2 (sheet HIDDENDUP_2, 17 rows), then B_STRONG_35

## 08:55
- B_SELFLINES_1 gate PASS, reported. B_SH_GROUPINFO 15 rows (kgi/, LEFT_SH_GROUPINFO.md), gate running (gate/B_SH_GROUPINFO.log).
- EFFECTSDEF: kfx1/ 8 rows declared only, kfx2/ 35 rows visible body; all sources match (p/). 13 rows moved from sheet _1 to _2. kfx2 needs: 0065f604 of B_SOUNDDEF_1 landed for 008c1f70, all rows together.
- 09:05 queue: EFFECTSDEF_1 (kfx1, built), EFFECTSDEF_2 (kfx2; needs B_SOUNDDEF_1 landed), HIDDENDUP_2, B_SH_RETYPE_1 (sheet RETYPE_1 + 0049b8d0), B_SMALLREST_1 (005b406d+005b413d, 00889cb0+008884d0+008886e0), then STRONG_35... READMEs need '## Landing' (Queue subject, Body). 006cd890/006cd7b0 went to B6.
- 09:33: EFFECTSDEF_1 gate PASS, queued at A. EFFECTSDEF_2 (kfx2) built, 4 moves, 211/211 copies; chain/gate run in wt2 by tools3/{up,chain,gate,after}.sh with DEPS="B_SOUNDDEF_1 B_SH_EFFECTSDEF_1" (frozen in deps/). LANDS AFTER EFFECTSDEF_1 only (SOUNDDEF_1 landed). HIDDENDUP_2: khd2/ (p/ = drafts, o/ = HEAD), waits for wt2.
- selfkeep before each gate and hand-over: tools3/selfkeep.py KIT (copy of sr/selfkeep.py that reads from wt2, no git in /home/user/FableDecomp). A no-home ??_G copy reached through a stored vftable: NOHOME_BOOK.tsv line with its slot's address.
- 09:45: EFFECTSDEF_2 is 36 rows (0079dcc0 CLAIMED, stand-in GetSubDef copy clashed in 6b); chain + gate running (kfx2/after.out).
- RETYPE_1: 0075c420 009cd330 0049b8d0 CLAIMED; opt-ins OK in CFrontEndManager.h, CTCFadeOutAndIn.h, CBankFile.h. Conditions: declarations only, off by default, access as in the PDBs, no layout change, all includers compared per header (only kit rows may differ), README says which PDB sets hold each name, merge FullDecomp first and check the three headers are unchanged there. Order: EFFECTSDEF_2, HIDDENDUP_2, RETYPE_1.
- HIDDENDUP_2: khd2/ apply.py fix.py SELVES.tsv homes.txt written; to do: grade p/, compare.tsv, README, build.
- RETYPE_1 PDB lookup done: SetMainMenuDefName, UpdateFadingThings, AddCarriedThingsOfThingToFadeList, WriteData, WritePadding are each in Ego_r AND FableWin (same spelling, access), not in Ego_d.
- 10:01: EFFECTSDEF_2 gate passed steps 0-8, stopped in 9 (book): wt2 is sparse and lacked pending/2026-12-10_codex_pass32/RESERVED.tsv; added to the sparse set. Asked main before the 2nd run (tools3/gate.sh).
- 10:20: EFFECTSDEF_2 second gate: tools3/regate.sh (kfx2/regate.out), 6b clean at c5ead71981, waits for gate.lock. HIDDENDUP_2: 17/17 drafts RELOCATION_MATCH (g/, no/); next: homes objects, compare.tsv, KIT, build. RETYPE_1: krt1/ (p/ drafts, o/ HEAD, header.patch written, add-only).
- EFFECTSDEF_2: gate PASS at f057fba459, shipped to A. HIDDENDUP_2: form A (item local, no declared dtor) in the five element-class rows, 18/18 copies, building. Then RETYPE_1, SMALLREST_1, STRONG_35, then the queue in the order of /opt/fable_lane/sr/kitplans/PROBE_ORDER.tsv.
- SMALLREST_1 = 005b406d 005b413d + 005a94bd (sheet SHOPSTRINGS: draft drops its copy of ConstructNormalShopList, home 005a04f7, and 7 shop strings; test stubs the callee; if OpenInventory's bytes change leave the row out and send main the numbers). 005ac10e stays as is.
- SMALLREST_1 = ksm1/: 005b406d 005a94bd (+test) 00889cb0 008884d0 008886e0 (CLAIMED); 005b413d already landed in the SR5 form (no edit).
- From main (later kits, all in sr/kitplans/QUEUE.md, rows claimed): STRONG_31 (k31x) also takes 005bfd5e (sheet INVSELECTED, 2nd body of 005beaf5; try src/a, else src/b) and sheet INVENTORY_005BF482. ANIMFILTER_2 also takes sheet MODECTORS; 00742da0 moves there out of ANIMFILTER_3 (k42x); 007435e0 stays as at HEAD until A answers. GETEVENT_2: sheet has 3 units, 2 header opt-ins. Order now: HIDDENDUP_2, RETYPE_1, SMALLREST_1, STRONG_35.
- 11:05: HIDDENDUP_2 is 19 rows (00a74ea0 00a74940 CLAIMED), chain+gate running (khd2/after.out).
- ANIMFILTER_2 (later): 007435e0 allowed as one thin row of 00742da0 (claimed); conditions + name in sr/BUILD_NOTES.md 10:46. EFFECTSDEF_1 landed: tools3 base commit no longer needed (wt2 back on plain FullDecomp). Merge before each build.
- HIDDENDUP_2: gate PASS at 7bc4b27ffb, 19 rows, 1 move. RETYPE_1: 17/17 match; 006c3e80 keeps the landed text (no CTCFadeOutAndIn opt-in); KIT.tsv written; PK_DEBT needed: 00deb000 (??1,??_G MovieBase, emitter 00dea3f0), 00770d60 (list clear, 00770990), 0049b8d0 (vector<CCharString>::clear, 00b33390). Next: includer check, HAND, OPTION_S 0075c420->0075c280, build.
- 12-22: 008e7040 belongs to B6 (B_SH_VECOVF_POD), off my list; ANIMFILTER kits take the text that kit leaves. RETYPE_1: 15 rows gate queued. SMALLREST_1: 4 rows building (005a94bd left out 1488/1482; 0049b8d0 waits for A's comdat_cmp answer, source ksm1/later).
- GETSUBDEF_1 free (NE3_NR6_A landed a001630b9a): build right after SMALLREST_1, before STRONG_35; recheck names 00451c83 00454404, CHeroLogBook.h (do not edit) and CQuickAccessItemButtonGuiDef.h. RETYPE_1 PASS, queued by A.
- GETSUBDEF_1 also carries: TABLE_CHANGES delete ?GetSubDef@CDefClassBase@@QAE_NPAV?$CDefPointer@VCScorpionKingBattleDef@@@@@Z 008c5a50 witness 008da2e0 + EXPECTED_MOVES 008c5a50 split_fixable agree_pdb (README: why). Build only on a tree with B_SH_EFFECTSDEF_2 landed (main tells). For every kit: before hand-over check that rewitness witnesses still use the name.
- SMALLREST_1 PASS reported. GETSUBDEF_1 building via tools2/full.sh (PRE=mkbuilder, BUILDER=respell_batch_b7.py). Next STRONG_35 (k35s).
- GETSUBDEF_1: 0070b4d0 moved here from k40x (25 rows). ANIMFILTER emitters without prepared edit (today's census): 00429a2f 00739df0 0073fea0 00743d40 007441a0 00830dd0 008350d0 008e3720 008e7040(B6) 009380e0 009381b0 01229a10; list kgs/ANIMFILTER_EMITTERS.tsv (0073fcb0 0073fd80 00741370 00744130 00861e60 008ac4b0 008e3700 008ec050 no longer emit).
- ANIMFILTER kits: rows whose object holds a CAnimFilterNoGroup vftable also need #define FABLE_RETAIL_CANIMFILTERNOGROUP_DTOR_SIZE_BODY (landed opt-in), else step 6 stops (0070b4d0). tools2/full.sh now runs B6's vtpre.sh.
- NEXT after GETSUBDEF_1: B_LINK_ROWBUGS_1 (link_first/LINK_ROWBUGS.tsv): rows 0055d180 00401296 00c0ce50 00ab3810 00ca6f90 00cb0c10 00c16f00 00c174a0 00c48f80 00c4d340 00c56370 00c591f0 00c59250 0092e7e0 0092e3e0 + funclets 01215a30 012160a0; out: 004012ce 00401312 00c3c840 00c3c370. Read retail import slot/call target myself, both in README; library name only; confirm 00c13840 00c138f0 00c28870 no longer hold the copy. Before STRONG_35.
- ROWBUGS: 00c56370 and 00c3c840 OUT (A's NE3_NR6_D). 00c3c370 not edited; bind by landed name _CodaFree. drafts klr/p (klr/draft.py), retail reader klr/ret.py
- 13:14 GETSUBDEF_1: chain passed, gate queued (gate/run_B_GETSUBDEF_1.out)
- 13:22 ROWBUGS: klr/ has p/ (11 rows + test), KIT/HAND/PK_DEBT/README/apply/fix; build with full.sh AFTER GETSUBDEF_1 lands (needs ??_GCAnimFilterBase home 0041cce4); README __COPIES__ to fill.
- After ROWBUGS: B_TIMESETEVENT_1 (00ca6f90 00cb0c10; drafts klr/dropped): CATALOG_EDITS line "00cb0c10 Grade toolchain_library -", LIBSIG_RETIRE.tsv (address symbol reason) "00cb0c10 _timeSetEvent@20 <reason>", new behaviour test for 00cb0c10 (5 args passed on, result back). Gate step stumbles on empty HEAD stub (0b 5 7c 7d): send main step + exact text, no workaround. Then STRONG_35.
- 13:27 GETSUBDEF_1 gate PASS 6ddde2cc23, reported. Now B_TIMESETEVENT_1 (ktm/), ROWBUGS waits for GETSUBDEF landing
- 13:33 ROWBUGS: STAY mode (throw.sh B_GETSUBDEF_1 -> wt2 throwaway; STAY=B_GETSUBDEF_1 full.sh klr B_LINK_ROWBUGS_1 --pk-debt; gate_stay.sh runs in wt2). STRONG_35 all 23 rows graded ok (k35s/hh no gradeall.out)
- catalog_edits.py fixed (1a82c3de45): CATALOG_EDITS lines order TestSource, PassPattern (old -), Grade toolchain_library -. Order ROWBUGS, TIMESETEVENT (ktm/), STRONG_35
- ROWBUGS_1 = 8 rows on plain FullDecomp (klr/, full.sh without STAY). ROWBUGS_2 = 0092e7e0 0092e810 0092da20 (klr2/): main OK'd the test change: put #include "engine/CCreatureAction_GetInBed_copy.inl" in the 2 tests (or shared header only if no other landed test uses it), no assertion/count/loop changes; README own paragraph (tests compile the .inl, no longer link the row object, object proven by byte match, precedent 0092e3e0) + same in Landing body; ??_GCCreatureAction_GetInBed copy IDENTICAL to home in all three; PK_DEBT GetTC<CTCCreatureModeManager> emitter 008dec80; Option S proof text in klr2/README_old.md. Order: ROWBUGS_1, TIMESETEVENT_1, ROWBUGS_2, STRONG_35.
- before every gate: python3 /opt/fable_lane/sr/samemodel.py KIT must print 0 (in after.sh now)
- ROWBUGS_2 extra conditions (A): README says with the lines that 0092e7e0/0092e810's source takes copy ctor + Clone from the same .inl (via unit 0092da20's include), and why the row object cannot be linked. 
- local model check is now $LT/coordinator/kit/local_models.py KIT_DIR (FullDecomp >= f37ae24ea8; exit 1 = stop), replaces samemodel.py.
- GETSUBDEF_1 LANDED 39ebbb10a9: ROWBUGS_2 on plain FullDecomp, no LANDS AFTER
- comdat_cmp.py fixed on FullDecomp (static). ROWBUGS_2 = 0092e7e0 0092e810 0092da20 00c174a0; local_models.py 'also in' -> use that header
- WARNING env2 exports T=wt_coord, P, S, W: never use T/P/S/W as my own variable after sourcing env2
- 14:13 ROWBUGS_1 and TIMESETEVENT_1 gates queued; next build klr2 = ROWBUGS_2 (KIT/HAND/README ready, hh/no needed)
- ROWBUGS_1 PASS 1e85c9b4f4 reported
- TIMESETEVENT_1 PASS 981608cef5 reported; ROWBUGS_2 rerun with OWNER_DEFINERS 0092c520
- 14:35 ORDER CHANGED by main: B_STRONG_35 set aside. Next: sheet sr/sheets/TREE_ERASE_1 (27 rows; SR23 re-reads it in place, read SHEET.md again just before prep), then DEFDTOR_1, DEFDTOR_2 (names of link_first/LINK_OWN_NAMES.tsv first). Rows not claimed for B -> tell main. New name counts with every caller and class-table slot; differing copies outside the kit no longer block, but a kit row may not gain one that is referenced.
- k35s state: 22 rows (0056be00 out, in k35s/dropped: 3 copies differ from 004855a3 00485aa7 00485d25). KIT/HAND via k35s/mkkit.py; PK_DEBT.tsv ready (0092c5a0: 008dec80, 0096a260); 00963640+0097b900 have opt-in TARGET_CREATURE_POINTER_OWNER_PASS32 (??_G = home 004d6915). TODO: Pick-any comment in p/0092c5a0.cpp, re-run mkkit.py + allcopies, fix.py identity drops as klr/fix.py + drop 0056be00 from README/title (22 rows), __OUTSIDE__ __COPIES__, Landing, full.sh --pk-debt
- ROWBUGS_2 second gate running (LEAFEQ lines for 0092e7e0 0092e810)
- 14:33 stopped my gate run 2 of ROWBUGS_2 (PIDs 20532 22731 22709 17304) before step 7: main/A want 0092c520 as thin row in it
- 14:40 Removed my run folders/out of landed kits (logs kept; pre56_B_SH_GROUPINFO kept: SR19/cmpc.py reads it). ROWBUGS_1 landed.
- NEXT after ROWBUGS_2: kte/ = B_TREE_ERASE_1 (21 rows, sheet re-checked), then DEFDTOR_1+2 as ONE kit (~30 rows; shared header each in sheet hdr/; row 0045110c extra; run /opt/fable_lane/sr/own/unclaimed.sh SHEET and send unclaimed rows to main before editing)
- 14:42 kte/ = B_TREE_ERASE_1, 22 rows (005797fa added, claimed): p/ KIT HAND fix.py README ready, all grade ok, copies 9/9 IDENTICAL; next full.sh kte B_TREE_ERASE_1 (README __OUTSIDE__ from OUTSIDE_COPIES.txt). ROWBUGS_2 rebuilt with 0092c520 thin (5 rows), chain running.
- AFTER TREE_ERASE_1: B_OWN_1 = sheets OWNNAMES_SINGLETON (9 rows, opt-in in engine/CAppearanceModifierGraphics.h) + CTXDEF_PAIR (13 rows, new header engine/CContextSensitivePriorityCompare.h), all claimed; ship halves separately if one fails. THEN the DEFDTOR kit.
- 14:47 kon/ = B_OWN_1 prepared: 22 rows all grade ok (tried in hw/, a refreshed plain copy of rebuild+tools), copies 7/7 IDENTICAL, apply/fix/table.py/README ready; next: full.sh kon B_OWN_1 after kte. tools2/try_hw.sh = try.sh against hw/. DO NOT use variable names S W P T RB LT for own things.
- ROWBUGS_2 gate PASS 4e6541ddde, reported
- 14:58 kdd/ = B_DEFDTOR_1 (26 rows: both DEFDTOR sheets): all grade ok in hw/, 26/26 copies IDENTICAL; headers: COpinionSourceDef.h + CSpecialAbilitiesElectrocutedEffectDef.h (new), headers.patch (NUISystem_CUILocaleGraphicsDef.h opt-in). TODO: KIT/HAND (mkkit), table.py/fix.py as kon, tests that link a stand-in name (run kit_tests), README. tools2/redo.sh = rerun after a stop once rb.out is good (only fix.py/README changed).
- 15:00 TREE_ERASE_1 gate queued; kon full.sh running
- 15:12 kon build stopped: builder refuses NEW headers; asked main for OK of a header-only throwaway commit in wt2 (kon 1 header, kdd 2). kdd tests 0045855a/004588e2 PASS linked; 004588c6 test in work (t1.py)
- 15:20 main OK: header-only throwaway commit in wt2 for kits with new headers (KDIR/newhdr.txt; full.sh commits + drops, kitfin.py adds `add` lines in FILES.tsv). Say it in README build line; before hand-over check no queued/landed kit has the same path. Gate B_OWN_1 before B_TREE_ERASE_1 only if both wait. kon full.sh restarted 15:20.
- 15:18 TREE_ERASE_1 gate PASS 5c504d3c33 stale 0; k35s kit files complete (needs full.sh --pk-debt k35s/PK_DEBT.tsv; __OUTSIDE__)
- 15:20 main's ORDER: B_OWN_1 -> B_DEFDTOR_1 (kdd) -> B_TREE_ERASE_2 (sheets TREE_ERASE_2 14 rows + TREE_ERASE_4 without 005794c3 = 30 rows; dir kt2) -> B_OWN_2 (MAPCTOR_3, CODA_DTORS, SHORT_HOMES_29; 24 rows) -> rest of the LINK_OWN_NAMES list; B_STRONG_35 WAITS until the 317 list is done. TREE_ERASE_1 is in main's review (frozen).
- B_STRONG_35 resume point: k35s/ all files final (22 rows, README with Landing, fix.py, PK_DEBT.tsv, homes.sh -> ALLCOPIES 99/102 + 2 PK_DEBT + 1 hash-only). Resume: refresh hw, rerun mkkit.py + homes.sh, then `full.sh $B/k35s B_STRONG_35 --pk-debt $B/k35s/PK_DEBT.tsv`, fill __OUTSIDE__, gate.
- 15:30 0045a113 CLAIMED into kdd (27 rows). kt2/ = B_TREE_ERASE_2: 30 rows in p/, all grade ok in hw; next no/hh/homes/allcopies, KIT/HAND, table, README
- 0041c4a0 CLAIMED into kt2 (31 rows). kt2/hdr.py writes headers p0/ -> p/, rows.json for fix.py
- kt2 kit files final (README, fix, hdr); run full.sh kt2 B_TREE_ERASE_2 after kdd
- 15:35 kon rebuild (3 sort tests replaced as well); before each build run tools2/tests_hw.py KDIR (kdd, kt2 done: all PASS)
- 15:45 ko2/ = B_OWN_2 (24 rows, all match in hw). main OK: /Gr for 004e77b6 00594de2 through CATALOG_EDITS (CompilerFlags - -> "/O2 /Oy /W3 /Gr") + the ps1 edit in the throwaway commit; README own paragraph (ecx/edx instructions, neighbour 0059382b), check no copy in the two objects differs through /Gr. 00c77650 thin of 00c77440 (README: three facts + why not 00c775a0: 75 bytes, dtor expanded).
- 00c77650 OUT of ko2 (23 rows): goes to REVERB_DSPMODULE; drafts ko2/v/00c77440.cpp 00c77650.cpp. RELOCATION_MATCH does not judge unbound names: check call targets via mkkit binder lines
- 15:50 kon rebuild (test 00594c33 now uses the header: header policy forbids a local model of a class with a header in tests too). kdd: tests 0045855a 004588e2 004588c6 rewritten via the row's harness function (no local class), PASS. Then ko2 kit files.
- 16:05 ko2 = 19 rows: CSalOpenALReverb group (00c6ac50 00c71cf0 00c71710 00c71cd0) out -> ko2/v2 (needs five slot rows renamed, 3 in A_INFLIGHT; asked main, default waits). 00c73ea0/00c88890 need VT_ACCEPT (vtnortti OK) .
- 16:20 ko2 files complete (flags.tsv + tools2/flags_commit.py in full.sh, VT_ACCEPT, NOHOME_BOOK). Order: kon, kdd, kt2, ko2
- 15:58 004cb640 CLAIMED (kon 23 rows), rebuild running; after gate: call target tool (BUILD_NOTES 15:50), keep the gate folder's lv/ until main reviewed
- 16:05 kst/ = B_STLHOMES_1 (mine per main): 15 sheet rows + 004da6c8 (~CHitLocation, needs CLAIM). All grade ok, tests PASS, HAND/KIT done; headers.patch CTCSkeletalMorph.h element opt-in; 005356a0 PK_DEBT ??1CCountedPointer<CAction> 00429b72 emitter 00532d90. TODO table/fix/apply/README, order after ko2
- 16:35: B_OWN_1 is only QUEUED at A (0acf5bda66), line at HEAD still has witness 004cbed0. The first kit built AFTER it lands must carry a correction in reloc_bindings: `?_Push_heap@@YIXPAUSPair@@JJU1@USLess@@@Z` -> 004cb640 (witness 004d04f0) goes; add same symbol -> 004cfd80 witness 004d04f0; one README sentence. Check every "rewitness ... still references this spelling" line by hand until A merges respell_batch_witness.patch.
- A: yes to 005b26e9 + 007676a0 00768210 0076ba70 0076bac0 via DIFFCOPY_REF.tsv, only after B_VECCLEAR_1 landed.
- kt3 = B_TREE_ERASE_3 (12 rows) split off kt2 (28); kvm = B_VECMEMBERS_1 (23+ rows); tools2/finish.sh KDIR KIT after AFTER_STOP readme (writes DIFFCOPY_OK.txt, fills __OUTSIDE__, queues the gate).
- 16:45: respell_batch_witness.patch on FullDecomp since edb058a67d: build from there on. CTCInventoryExperience.h SPENDINFO CLAIMED for kvm.
- 16:45: B_DEFDTOR_1 chain passed, gate queued. B_TREE_ERASE_2 build started (carries the _Push_heap correction via kt2/fix.py). tools2/start.sh KDIR KIT [args] starts a build. kvm ready to build (README/table/fix/tests done).
- 16:58: B_DEFDTOR_1 GATES_PASS cbeacdba3a, reported. kt2 stop: 004e4b5e catalog /Oa -> pragma a off; tools2/flagcheck.py K.. lists catalog/source flag mismatches (k31x has eight /EHsc rows to re-trial).
- 17:20: B_DEFDTOR_1: kit_tests.log + four-conditions section added on main's request. finish.sh now keeps kit_tests.log. RULE: any kit with implicit dtor rows needs the four conditions + tpi_flags lines (FABLE_PDB_DIR=/opt/fable_lane/dl/debug_owner). B_SCRIPT_SLOTS_1 = kss/, mine after VECMEMBERS; tell main the 2 header paths before editing.
- 17:00: DEFDTOR_1 at A, frozen. Headers for SCRIPT_SLOTS_1, STLHOMES_1, OWN_2 CLAIMED. STLHOMES_1 also takes 005359a0 from sr/sheets/CALL_TARGETS_1 (calls 005356a0; calltargets 0 BAD). Check CDrawMiniMap.h in queued kits before building ko2.
- 17:15: kt2: 005794c3 added as 29th row (callee list<long>::insert; else 0042ab33 agree->open); moves_fix.sed for 0059271d; third build running. kss/: 22 rows match (00e32350 claimed), PK_DEBT 00e57a80; still local CTCInventory*/quest classes to port to headers.
- 17:10: kss README/table/headers.patch done, 5 headers + 00e32350 CLAIMED, builds AFTER kvm landed. kt2: check calltargets 0 BAD for 005794c3.
- 17:12: ko2 now 17 rows (00c73ea0 00c88890 out: no PDB flag; drafts in sheets/CODA_DTORS/from_b7 and ko2/out_nopdb). kt2 redo running.
- 17:25: libpk/IAudioStream.h CLAIMED; ko2 19 rows again (strong out-of-line dtors; DESCRIPTIVE lines for both class names in table.py basis style). ko2 ready to build.
- 17:35: kt2 = 26 rows (0041c4a0 004e35d4 004e4108 out -> kt2/out_handle: ten landed rows call differing copies of 0041c4a0). refdiff/newself/gain only see rows with a HAND self line: a row that keeps its name but goes strong->pick-any needs a hand-made HAND line. Build 4 running.
- 17:35: kt2 gate queued; kt3 build started.
- 18:05: kt2 GATED (reviewed by main next). kt3 = 14 rows (+004e35d4 004e4108 from sr/sheets/PRIMITIVEHANDLE_DTOR; header opt-in FABLE_RETAIL_STLP_TREE_ULONG_ULONG_DTOR_SIZE_OWNER in fable_map.h, CLAIM sent, wait for CLAIMED). ko2 builds.
- 17:48: B_TREE_ERASE_2 at A (folder frozen, its gate folders deleted). CLAIMED for kt3: fable_map.h opt-in, 004e35d4, 004e4108.
- 18:00: moves.sh now applies CATALOG_EDITS Module + MANIFEST_RELABEL (ko2 stopped on 004378b0 for it); ko2 README template restored: rerun start.sh ko2 B_OWN_2 after kt3's build. strongflip.sh = check for strong->pickany rows that keep their name (0 in kt3, ko2).
- 18:08: no VT_ACCEPT lines allowed (owner decides). ko2 = 17 rows building. VT_QUESTION.md written; kss waits: ten rows, plus own fixes to do (00cdff50, 00d732a0 names; header overrides for 00e37660, 00e57a80). vtpre_k.sh = check before build; homes_line.py = Homes: line in README.
- 18:12: VT_QUESTION.md rewritten in main's per-table format (tools2/vtblocks.py). kss cures to prepare: 00cdff50 00d732a0 names, 00e54990 UAEXXZ, RegisterMain/Main/Init/OnPersist opt-ins in CV_BookCollectingScript.h, RegisterMain in CV_ArcheryCompetitionScript.h (used by 00e57aa0's and 00e32350's units).
- 18:20: NEW ORDER (main): B_OWN_2, B_TREE_ERASE_3 (15), B_PRIMHANDLE_1 (22: sheet PRIMITIVEHANDLE_DTOR ten rows + 12 of PRIMITIVEHANDLE_LOCAL_2; not 00bdfd80), B_PRIMHANDLE_2 (25: PRIMITIVEHANDLE_LOCAL src/ 23 + 00839940 009c8890; after _1 landed), then B_STLHOMES_1, B_VECMEMBERS_1. 0041c4a0 stays strong. README table per row: copy before/after. vt check before build. kss cures later: header opt-in FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_OVERRIDES (ctor + 4 overrides + vector<bool> members, size 0xb8), port 00e57aa0 off its local model (it, not the header, emits the wrong table).
- 18:30: kp1 (B_PRIMHANDLE_1) prepared: 15 rows (12 + 00442350 00b32e90 00bbdcb0 cured with the shared header), 7 in kp1/out_vt -> VT_QUESTION.md (todo add). ko2 rebuild running. kp2 next (hw has kp1 header.patch applied).
- 18:40: kp1 = 19 rows ready (README done, build next after kt3); kp2 = 21 rows wait for owner (VT_QUESTION.md second part).
- B_OWN_2 (16 rows) gated, reviewed, at A; gate folder deleted. New class-table check approved (sr/vtfix); kp2 = 24 rows (17 + 004c0050 00b3a180 00b3a910 00b3aae0 00bbcf70 00839940 cured, sources in kp2/c). kss cures 00cdff50 00d732a0 match (kss/v).
- 19:20: order now: kt3 -> kp1 -> k31x (first cut 00778610/007786f0 if the rest is long; 005bdec1 own name) -> kp2 (ready) / kvt = B_VTCURES_1 (11 rows, drafts OK, README + fix.py open) -> kst (+004dd7ea) -> kvm -> kss (26 rows). tools2/vtpre.sh uses the new rule. kp1 has the README done.
- 19:55: kt3 gate queued (run_B_TREE_ERASE_3.out). kp1 build restarted (005bbba5 Flags line removed). k31a = B_STRONG_31 (18 rows, README done, ready: start.sh k31a B_STRONG_31). k31b = B_STRONG_31B (18 rows: OBJECTMAP, SUBEVENT, INVENTORY_005BF482 with NEW opt-in FABLE_RETAIL_STLP_PAIR_LONG_FILL_N_SPEED_OWNER in fable_containers.h -> CLAIM needed; README/fix.py open). kvt ready. kst ready (19 rows incl. 004dd7ea). kss ready (26 rows). kvm ready.
- 19:40 ORDER (main): kt3, kp1, k31a, kp2, kvt, kvm, kss, kst, k31b (k31b gated ALONE; opt-in CLAIMED). Small kits may gate before a big one if the slot is free. 004dd7ea stays in kst (no header edit needed).
- 19:42 k31b: do NOT build before main passes on A's answer (A's old claim on fable_containers.h)
- 20:00 k31b complete (README, fix.py, flags.tsv, headers.patch at the end of fable_containers.h). kt3 GATES_PASS aa4f1aade2, reported, frozen.
- 20:15 kvt = 15 rows (4 slot-0 ??_G rows CLAIMED), README done. kp1 redo + pre-checks running (kp1/full.out). kt3 at A.
- 31B (k31b): build only after main says NE3_SOUND_PARAMS_1 landed; then rebase 00c199a0 on its text (its 00c1ba70 callee is respelt).
- pre56.sh fixed: writes reloc_bindings_head.tsv itself (step 3d skipped there; step 6 needs it since the new VT rule). kp1: chain56.sh rerun -> kp1/full56.out.
- kp1 pre-checks pass, gate QUEUED (gate/run_B_PRIMHANDLE_1.out). k31a build started.
- k31a: 00c5c130 taken out (builder: second target sal_levelToGain 00c54ae0; draft k31a/out_salsw; tool gap to report), 17 rows, build restarted 20:20.
- 20:20 B_PRIMHANDLE_1 GATES_PASS 2bab7dbe30, reported, frozen. Next k31a (pre-checks), then after _1 landed kp2, kvt.
- 20:40 k31a gate QUEUED/running, kvm build started. Cleaned gate2 old, k*/out of landed kits.
- hw brought from 0acf5bda66 to af2cffd7d578dd7c9fc948fca50344c89f419067 (tools2/hwsync.py OLD NEW)
- B_STRONG_31 GATES_PASS afdaa3eda4 reported, frozen. kvm building. kc1 = B_CALLTARGETS_1 prep (22 rows + 00938db0 CLAIM sent); drafts kc1/p; 009438f0 -> t/009438f0_a.cpp (shared header) good; open: 0080c590 SRC_FAIL, 0080e5d0 Leaf, 00918150 DIFFER.
- B_STRONG_31 reviewed, at A. 00938db0 CLAIMED.
- B_PRIMHANDLE_1 LANDED (abf9365ace); B_STRONG_31 accepted+queued. Order: VECMEMBERS_1, PRIMHANDLE_2, VTCURES_1, SCRIPT_SLOTS_1, STLHOMES_1, CALLTARGETS_1, _2, STRONG_31B (after NE3 sound kit). 00c5c130 may join 31B once the static-self patch of respell_batch.py is merged (its move split_unknown->agree_unverified by hand in EXPECTED_MOVES, main asks A). keep k31a/g/00c5c130, k31a/out_salsw.
- kc1: anonymous-namespace names: HAND/KIT take wt2's hash (tools2/anonhash.sh; mkkit does it). 00a5dde0 00a5e4d0 00a5dee0 00f3faa0 being moved to shared headers (kc1/t/*_a.cpp).
- 00c5c130 -> into B_CALLTARGETS_1 (kc1), build on c8f1ea0860 or later. DESCRIPTIVE basis one-source:gamecoda-sdk; EXPECTED_MOVES by hand split_unknown->agree_descriptive + reason in README; README: descriptive_check.py prints two known FAIL lines for a name at two addresses, stop nothing. Any step stops -> send main the line, take the row out, no workaround.
- hw at 541aa7df8f
- B_STRONG_31 LANDED (4fa8ea3745)
- kc1 (B_CALLTARGETS_1, 23 rows): README, table, tests done; 23/23 match, tests PASS. Build after STLHOMES_1 (EXPECTED_MOVES 00c5c130 by hand).
- 31B: 00c133d0 first in A's NE3_EVENT_SET_1 (then on landed text; may be left out, main tells).
- kvm gate queued; kp2 build started.
- kc2 (B_CALLTARGETS_2) 15 rows match, copies identical; CLAIM sent for engine/CTCActivationReceptorBase.h; todo: 00c73ea0 00c88890 (+libpk/IAudioStream.h, ko2/out_stream), tests, table.py, README.
- CLAIMED kc2 header. Order now: PRIMHANDLE_2, VTCURES_1, CALLTARGETS_1 (cures wrong behaviour), SCRIPT_SLOTS_1, STLHOMES_1, CALLTARGETS_2. 31B: leave 00c133d0 out if NE3_EVENT_SET_1 is not queued. kc2 README: name 00488b20->0048d5c0, 004a0940->004adcb0 as open unit.
- kc2 done (17 rows, README/table/fix). Next prepare: B_OWN_3 / free lines, B_REFPAIRS_1 (B_VECCLEAR_1 landed?)
- 31B: opt-in's #error must be replaced by A's form (under _MSC_VER a declaration that errors, #error elsewhere); main sends B6's exact form. README text then too.
- B_VECMEMBERS_1 GATES_PASS 0ffa9756a4, reported, frozen
- kow = B_OWN_3 prep; dropped (A_INFLIGHT): 00c21f30 00c5d550 00c5d5b0 -> tell main
- 31B guard form (B6 measured): #ifdef _MSC_VER / typedef char <OwnName>Guard[<MACRO>_excludes_<MACROS>]; / #else / #error <same text> / #endif . README must show: excluded combination stops; objects same as without the guard.
- B_OWN_3 (kow): main said yes; LIBPK_RETURNEVENT out (00c21f30 = A's NE3); 006404b0 stays, shares old name with 00c21f30 until NE3 landed; compare sheets with present FullDecomp first.
- B_VECMEMBERS_1 reviewed, with A (62ad350b9f), frozen. RULE for all later kits: every REVIEW line of local_models.py gets one sentence in the README (check kp2 kvt kc1 kss kst kc2 k31b kow)
- 31B guard form done + tested, README updated
- kow: 23 drafts match in hw (header patches applied in hw: 3 of OWNNAMES + 2 REPEATEDMESH); open: NEQ copies 00651904 00656d0b 008e60d0(strong 00436ac0!) 00b9ab30; FILTER_SHOTFIRED 00809210 + 006a81f0 not written/verified
- kow: 008e60d0+008e57d0 OUT (kow/later): text on the shared CThingSearchTools.h template is 704/704 with ONE load-order diff left (mov edi,[esp+5c]) using CTS_trial.patch; local-model draft matches but is a new local CThingSearchTools = STOP in local_models.
- kp2 PRECHECK_PASS 20:56 -> finish.sh
- B_VECMEMBERS_1 LANDED 340ff99db5. LINK_STILL_OPEN.tsv rows may come before other kits (A splits; wait for main)
- kp2 pre56 CHAIN_STOP: pk NEQ 1 + no-home ??_GCEngineInternalAttachedPrimitiveInfo in 00b3aae0 (fix: NOHOME_BOOK line / NEQ copy); kow 24 rows now (00581266 005810da added: CLAIM needed), 00b9ab30 ported on shared headers (needs kp2's SETDATA_FORCEINLINE)
- B_OWN_3 CLAIMED 10b9a37d1a (00581266 005810da + 7 headers, /GS for 00c8ea70, test 006404b0). README reason for /GS: libvorbis-1.0.1 has /GS in vendor_libs.tsv, same file info.c. If step 4b too long: split REPEATEDMESH part (00b31fe0 00b32f70 00b991d0 00b9ab30 00bf9bc0 00bf9cc0 00bfaba0) as own kit. 008e60d0 trial: kow/later (one displaced load `mov edi,[esp+5c]`, CTS_trial.patch).
- newmodels.py K.. (tools2) = local_models before build; STOPs being fixed: kc1 0080c590 009438f0, kc2 004adcb0 00857b70; k31b CObjectMap in 10 files (STOP: modelled anew in many files -> needs shared header or check after NE3)
- kow README/table/fix done (24 rows)
- hw synced to d168e2047e; NE3_SOUND_PARAMS_1 landed d168e2047e -> rebase k31b (00c199a0), 00c133d0 out if NE3_EVENT_SET_1 not in (release it to main)
- 21:20 k31b: 17 rows (00c133d0 released to main, edit in k31b/later); new header libpk/CObjectMap.h (CLAIM sent, wait for CLAIMED; newhdr.txt); 00c199a0 on NE3_SOUND_PARAMS_1's text. Before build: that kit's sources landed, refresh hh/hd, rerun mkkit/homes.
- CObjectMap.h CLAIMED; before 31B's GATE wait for main's answer on NE3's class name for the map
- CSoundEventManager.h CLAIMED if objects of 00c12d50 00c29ec0 00c29f70 unchanged (00c12d50: only $L/$T label numbers differ -> tell main); 31B on NE3_EVENT_SET_1's text if that edits the header
- 21:30 CSoundEventManager.h edit OUT of 31B (k31b/later/CSoundEventManager.patch, with 00c133d0 after NE3_EVENT_SET_1); label numbers alone count as unchanged. 31B waits only for NE3_SOUND_PARAMS_1 landing. krv = B_REVERB_1 (rows not to touch: see main 21:30: 00c6ac00 00c73ed0 .. ). FIRST: send names of member +2F8 of CSalSwReverb + engine classes
- hw synced to 9752b487c7
- REVERB split: krv = B_REVERB_1 = CReverbDspProcessor unit + 20 parts on the header base (26 rows, WITHOUT 00c77470 00c77590 00c77650); krv2 = B_REVERB_2 = SDK names of the engine classes and parts (seven rows + CLAIMED 00c6afc0 00c6ae90 00c77770 00c6a3d0, all four ours, GEN5 only binds; 00c774a0/00c774f0 need a CLAIM line; repeat the ReverbDspEngine.obj comparison). engine/CSalSwReverb.h is GEN5's: do not edit. Basis one-source:gamecoda-sdk. SDK objs: scratch coda/
- k31b: 00c199a0 on landed NE3 text (hh refreshed); start.sh $B/k31b B_STRONG_31B when wt2 is free, main: may gate at once on 2272477f7e+
- 21:30 order (main): kp2 -> k31b -> kvt -> kc1 -> rest; link-list rows first when sent
- REVERB is now THREE kits (table check): _1 = 14 kernels (CLAIM sent) 00c74130 00c740b0 00c74030 00c73fc0 00c741c0 00c742c0 00c74230 00c88bf0 00c88b20 00c88ab0 00c88a50 00c88cd0 00c88d80 00c88d10 + 00c74360 00c88a30 00c763d0 00c74450 00c74480; slot-0 rows 00c73fb0 00c88a40 are A's GEN5 (asked). _2 = krv (26 rows, ready, flags.tsv). _3 = engine classes. SDK table relocations in scratch coda/CODAApi/ReverbFns_SSE.obj.
- 14 kernels CLAIMED 8fa1c52612; krk = B_REVERB_1; order: kp2, k31b, krk, then others. 00c73fb0/00c88a40: A's answer pending
- 00c73fb0 00c88a40 released to me (main claims); DESCRIPTIVE replace lines gamecoda-sdk; fix comments 'SDK searched: no name'
- 00c763c0 + CReverbFnsSSE.h CLAIMED 97369b3adb (krk, 22 rows); krk may go before 31B if 31B is not built
- krk ready (README, table, fix, VT_GONE): start.sh $B/krk B_REVERB_1; both tables 9/9 OK in trial. k31b ready.
- 21:45 kp2 pre56 stop: strong-definition pre-check, 005482d0 v 00548540 (00548530 / 00548540 define the CMovie constructor strongly at HEAD already). 005482d0 taken OUT (kp2/out_rows). New prepared unit kmv (B_MOVIE_1): 005482d0 on engine/CMovie.h = owner, 00548530 00548540 thin rows; needs CMovie.h opt-in for overrides (Update Draw GetSize Initialise[exists FORWARDS] ChangeState GetDynamicSize) + 00548520 self ?IsPlaying@CMovie@NUISystem@@UAE_NXZ. krk build STARTED, then kp2 again, then k31b.
- CLAIMED kmv (B_MOVIE_1: 00548530 00548540 00548520 CMovie.h). Order: krk, kp2(22), k31b, kmv, kvt, kc1. B6 edits 0041e6d3 in B_THINGALIVE_1
- kmv ready
- krk 23 rows (012167d0 CLAIMED; kit files made by krk/funclet.sh). k31b funclets: header is in the throwaway commit, so not 'changed'
- 22:00 krk build STOPS in the builder on funclet 012167d0 (no census self -> no leafeq; objeq fails on $T numbers and .sxdata index). Asked main: (a) modified header CReverbFnsSSE.h in the throwaway commit + FILES 'replace' line, or (b) A teaches respell_batch the parent's leaf for funclet rows. kp2 (22 rows) build running meanwhile.
- main ruled on krk: neither (a) nor (b). main writes the respell_batch.py patch (HEAD text for included kit sources, lmap --tables, .sxdata by symbol); A merges it; WAIT for main's word before building krk. Keep krk unchanged (15 HAND lines of 012167d0 stay). Go on: kp2, then k31b.
- main: patch agents/B/tools/funclet_head_object is with A; trial proved krk 23 rows, 41 renames. WAIT for "merged", then merge FullDecomp + build krk (no own tool patch). After the build: LEFT.tsv line 00c763d0 (_Forward, text hit in std_uninitializedfilln_007af940.cpp) -> README sentence if real; compare moves (trial's 20 mismatches = no DESCRIPTIVE lines).
- krv (B_REVERB_2): main OK'd 9 funclets (012164e0 01216500 01216520 01216540 01216560 01216580 012167f0 01216810 claiming by main, 012167d0 ours), 33 rows, no split. Compare with real HEAD text of parent. Build after krk landed.
- Follow-up kit after NE3_EVENT_SET_1 (k31b/later): ALSO respell 00c131c0 00c13310 (PlaySoundList@CSoundEventManager; symbols change when CObject_00c196a0 -> CNamedEntry) and their callers. Wait for main's word.
- MERGED: tool patch c33aad944b on FullDecomp. Now: merge + build krk (23), gate it before kp2; then kp2, k31b, kmv.
- krk built (23 rows); vtpre.sh now applies the kit's TABLE_CHANGES first (as the gate does); full2.sh running (22:2x), then finish.sh krk, then redo.sh kp2 (README template restored)
- krk: DESCRIPTIVE was: format fixed, after.sh restarted 22:2x (no rebuild)
- 22:3x main CLAIMED all 39 rows for B_REVERB_3 + 00c54170 (goes into 3A). 00c54090, 00c54110 = GEN5: do NOT touch until main says; 3A must work both ways. 3B README: names of multi-fit parts rest on SDK object order, with byte-proven neighbours on both sides; deleting dtor needs the class table that points at it; else leave out / descriptive. 00c6af50's descriptive line may be replaced.
- krw/ = B_REVERB_3A draft: p/00c77440.cpp whole ReverbDspEngine unit (all bodies match; ??_G under test with /EHsc); needs header opt-ins engine/CReverbDspEngine.h (…PARAMETERBUFFERS), CFloatReverbDspEngine.h, CFloatReverbEngine.h, CFloatReverbParameterTranslator.h: headers NOT CLAIMED yet.
- A released CSalSwReverb to me, CLAIMED: 00c54090 ??0CSalSwReverb, 00c54110 ??1, 00c54780 ??_G, table 012b89c8 slots: 00c547a0 Create, 00c54170 Release, 00c54100 IsSoftware, 00c540e0 (slot4), 00c54190 Update, 00c546e0 Process, 00c540f0 (slot7); header engine/CSalSwReverb.h (member CFloatReverbEngine at +0x2f8, 0x52c bytes, replaces the open bytes; 00c3e640 includes it: its object must stay equal to HEAD). Names are A's reading: check each against SalSwReverb.obj and the class table, slots 4 and 7 above all. >30 rows: split CSalSwReverb off as own kit after the engines. Start from a HEAD that has B4's B_SALREVERB_1 (00c6ac50 ??1CSalBaseReverb).
- krw FINDING: whole FloatReverbDspEngine unit (ctor/dtor/Destroy + all parts' ctor/dtor/??_G, 31 rows) reproduces from the shared GameCODA headers in ONE source with /EHsc and implicit members (opt-in FABLE_RETAIL_CFLOATREVERB_IMPLICIT_MEMBERS in hw headers; Filter/Echo/Pitch have a written inline dtor; CFloatLongReverb a declared ctor, own unit 00c75980). Rows = Option S thin of 00c6a650. Written->implicit rows need the owner's 4 conditions (compgen flag: from the SDK Dbg CodeView).
- 22:3x sent main: owner question (SDK type record as compgen proof; default ctors), claim of 13 reverb headers + new row 00c69840; kit split 3A = both DSP engine units+parts (~41 rows + 20 funclets), 3B = CFloatReverbEngine + CSalSwReverb. Until answer: the 5 rows stay written {} in header.
- 22:4x main: headers + 00c69840 CLAIMED. Three kits: 3A = CReverbDspEngine ten rows + callers 00c6a650 00c6a780 00c6a3d0 00c6a8b0 (00c54170 only if its callee's name changes) + funclets; 3B = CFloatReverbDspEngine unit + parts + 00c69840 + funclets; 3C = CFloatReverbEngine + CSalSwReverb after B_SALREVERB_1. README: per unit which SDK object; reason of /EHsc. Owner question passed on: 00c69870 00c69880 00c698d0 00c6a280 00c75530 stay written `{}`; do not say in a README they are allowed otherwise; keep the flag list (krw/objtypes.py).
- asked main to join 3A+3B (3A alone stops in vt check: 00c6a650 table 012b9594 slots 3,4)
- main: joined = B_REVERB_3A (krw); 3C is now B_REVERB_3B. README top: table source / SDK object / rows it gives; comment-only funclets counted apart; the five stay written `{}` (also 00c69840 as written `{}`).
- krw drafted: 3 sources (00c77440 00c6a650 00c75980), 38 thin rows, callers 00c6afc0 00c6ae90 00c54170 (minimal, own names kept for 3B); TODO funclets, tests, mkkit, table.py, README, headers.patch from hw
- main: B6's B_LINKREPAIR_2 also edits stlport/fable_containers.h and goes to A FIRST; build + check 31B as planned, but report when finished, main decides; do not assume it is queued.
- 22:36 krk CHAIN_OK, gate queued behind others; kp2 redo.sh running (kit built at 49743, no kit file changed on FullDecomp since)
- 2026-12-22 the OWNER answered "Allow all five" (typed in the main session, relayed by main): 00c69870 00c69880 00c698d0 00c6a280 00c75530 may land compiler-generated in B_REVERB_3A, proof = type records of CODAApiDbg.lib FloatReverbEngine.obj. ONLY these five. README per row: flag line, retail bytes fit (dtor stores no own table), RELOCATION_MATCH + gate steps 5/strongdef/link clean, SDK symbol; cite answer + date. 00c69840 stays written `{}`; tell main of any other such row.
- krw/funceq.py + map.tsv: all 12 EH-framed parents' .text/.text$x/.xdata$x equal under the map; sent main: builder needs this proof for funclet rows whose parent becomes a unit (whole-object objeq cannot hold); also 012167d0 in B_REVERB_2
- 22:4x main ORDERED a tool patch as files only in krw/toolpatch/ (leafeq.py --eh, respell_batch step 3, land_check.sh step 7d, tests, README like agents/B/tools/funclet_head_object, against c33aad944b+; no scratch paths). main checks and sends to A; do not change my lane's tools. Gates first when a slot is free: krk, kp2.
- hw synced to 020ca53d02

## 2026-12-22 23:30 (after compaction 5)
- krk LANDED 3c6d650f40 (23:03). Refresh krv hh (00c74360 00c74450 00c74480), rebase krv. Delete gate/gate2 folders of B_REVERB_1.
- toolpatch: COMPLETE patch handed to main/A (krw/toolpatch: 80 tests, LEAFEQ_SITE.tsv, wider rule, list of 339). A reviews and merges. krv and krw wait for the merge.
- kp2: 23 rows proven, prechecks run (redo.sh after rmoves stop: README template). Then finish.sh (outside.py now gives bytes; if an object is missing it says "no size"), gate, report.
- k31b: 23 rows + 7 rows only reached by libpk/CSoundEventManager.h (apply.py copies HEAD text into p/). CLAIMED: 00c131c0 00c13310 00c133d0 012117d4 012117e6 012117f8 + header. All text done; not built. Build after B_LINKREPAIR_2 is through A; gated alone. HAND/KIT/table/fix/README/headers.patch updated.
- B_REVERB_3B is OFF my list: B4's joint kit after 3A. CSalSwReverb + 00c6afc0 rest, 00c6ae90, 00c6af50, 00c77770, funclets 012166e0 012166ee are B4's. Notes in k3b/for_B4.
- 3A = 42 rows of A.txt (without 00c54170 00c6ae90) incl. 00c6afc0 (shared header for the engine + constants member) with funclet 01216710; README "Left" says what is B4's. Check the class table of 00c6afc0 before the build.
- logs are never edited by hand (auto mode refused it once): rerun the tool instead.
- hw synced to 8828bb1c32
- kow (B_OWN_3): build on a HEAD that has B6's B_DELDTOR_4 (opt-in in engine/CLocalDetailPrimitiveMeshZSpriteBatch.h first).
- 23:4x main: tool patch MERGED 8ae2f0d2a2. Order: kp2 gate -> krv / krw (whichever ready; 3A preferred when equal) -> k31b after B_LINKREPAIR_2.
- hw synced to 595ecd74c6
- kp2 PRE56_PASS, gate queued 23:4x; krv build next (start.sh), krw text done (README, table, flags; rerun mkkit+funclet+vtkit after krv landed; VT_GONE.tsv from VT_GONE.new)
- 23:50 kp2 GATES_PASS at 59feb0a775, reported; frozen. krv built 33/33 at 103f6e0d3c, prechecks running. ehhand.py: __ehhandler$ HAND lines (also krw, in funclet.sh)
- kp2 reviewed, with A 9e7de25397. krv: 34 rows (00c75a00 added, else 00c74420/50 split_unknown); 3A README: 16 homes each with evidence (SDK selection pick-any + copies).
- 3A README groups done; k3b/NEW_00c69840.md. main asks A about six ??_G rows as Option S; krv must NOT enter the gate before main's answer (00c75a00 is in krv, but as an own row, not thin).
- 00:1x B_PRIMHANDLE_2 LANDED 99eedfeed7. hw synced to 99eedfeed7. krv = 37 rows (00c75a00 00c77410 00c77430 00c77470 added), building
- 00:25 main: A down since 00:09, landing paused at 99eedfeed7. Go on: krv gate; then kmv, kvt, kc1, kss, kst (check: none edits fable_containers.h CMemoryAllocator.h CRangeCompressor.h reverb headers). krw waits for krv landed; k31b for B_LINKREPAIR_2. Tell main folder names of new kits.
- main CLAIMED 009e5120 009e6fa0 for kc1: name the call to 009e6530 ?FastCompare@CCharString@@QBE_NABV1@@Z (example 00cbb4d0).
- 00:35 main: 009e51c0 claimed for kc1 (26 rows now: +009e5120 009e51c0 009e6fa0, tests done). Order: krv gate -> kc1 -> kmv -> kvt.
- FINDING: 33 landed rows bind 009e6530 as ??MCCharString (the sorts); CLAIM sent for new kit kfc = B_FASTCOMPARE_1 (after kc1, before kmv). Drafts prepared, no build before CLAIMED.
- CLAIMED 33 rows kfc (B_FASTCOMPARE_1). Both READMEs (kc1,kfc): maps sorted by text and searched by FastCompare in a link until both are in. 31B: take opt-in of /opt/fable_lane/p9_b6/k53/HDR_FOR_31B.md along.
- 01:0x krv: strongdef CLASH from funclet self lines (01216520 01216580); only 012167d0 keeps one. redo running. kc1 back to 23 rows; kfc 36 rows (009e5120 009e51c0 009e6fa0 moved in); kfc built first.
- 01:2x krv PRE56_PASS, gate queued. kfc build started. 31B: add B6's opt-in (HDR_FOR_31B.md exists).
- k31b: B6's opt-in added to headers.patch + README (hw header has it). Rebase headers.patch after B_LINKREPAIR_2 lands.
- 01:4x krv GATES_PASS at fa48c665c6, reported, frozen.
- 01:5x krv shipped by main (afcbb439ad), waits for A. READMEs: list differing copies inside kit rows under Copies (also when as HEAD). GATE kfc FIRST (A lands it right behind B_LINKREPAIR_2).
- 005f8197 dropped from kst (18 rows now); draft stays in kst/p for B6.
- kfc: comment fix in 4 rows, redo running (fix.py stages tree text). Census ??MCCharString: kfc/census/ (224 define, 34 outside rows refer in secondary copies only, 006fa4e0's LowerBound copy calls operator<). Follow-up kit: retire the table line via nohome_copies (BOOK_EXTRA).
- 01:0x kfc = 37 rows with 006fa4e0 (claimed), full build running. NEW later: B_FINDSYMBOL_1 (opt-in engine/CSymbolMap.h: FindSymbol inline in class; 009e5170 strong->pick-any, 006fa4e0); claim header when there. Table line ??MCCharString->009e6530: main asks A for 'no home' line (7 shapes).
- kfs/ = draft B_FINDSYMBOL_1 (2 rows, both match; headers.patch). Needs CLAIM header engine/CSymbolMap.h; after kfc landed (006fa4e0 edited in kfc).
- NEW order (main): inline_only/ tool patch (table rebuild/oracles/inline_only.tsv; calltargets+grading refuse; step 3d accepts listed copies; tests a-e + 34 refs). Files only. A order: LINKREPAIR_2, REFPAIRS_1, REVERB_2, FASTCOMPARE_1. kfs claimed asked.
- FINDING: retail operator< = 0x0042A990 (39 b, unreferenced, no row). inline_only patch stopped (draft in inline_only/). Proposed B_CHARLESS_1 (new thin row + table line replaced); waits for main.
- main: confirmed 0042a990; draft B_CHARLESS_1, build ONLY after main's word (A asked). gap lists: rebuild/manifest/manifest-gaps.tsv:250, function_partition/UNREFERENCED_INCOMPLETE_00.tsv:1185
- CLAIMED 0042a990 (B_CHARLESS_1, folder kch), build after kfc landed; conditions: NEW_ROWS.tsv, manifest-gaps line resolved (GAPS.tsv?), table line moved, README source one PDB + 190 copies identical + differing listed; after landing run calltargets over all rows binding either name. Next build: kc1.
- 01:15 kfc CHAIN_OK, gate queued; kc1 build started; kch: A allows DIFFCOPY_REF for 00490be0 00cbfb7d (each line: trial with declared-only operator< and what differs; README: disassembly of both copies beside home, mnemonics only).
- kch: trials done (00490be0 decl works -> next kit [asked: B_FINDSYMBOL_1]; 00cbfb7d not). DIFFCOPY_REF.tsv written. TODO kch/build.py kit folder.
- 01:22 kfc GATES_PASS (built+gated fa48c665c6, stale 0 at 69717128f3). kc1: HAND needed census-hash self lines (?A0x of head_pairs) + '-' map line; rebuild running.
- kfs has 3 rows (00490be0 claimed), all RELOCATION_MATCH, tests PASS, README/KIT/HAND/fix/apply done; TODO before build: ALLCOPIES.txt. kch README + build.py done, run build.py after kfc landed.
- 01:35 main: kfc shipped aa1cdf4993. RULE: README Copies list = one.py NEQ lines of EVERY kit row (also same as HEAD). NEW: 00cb8960 -> later kit: real CVectorMap<unsigned __int64,CCountedPointer<CActiveEntityScriptBase>,..> container like neighbours (B_SCRIPT_SLOTS_1 if fits). Order: kc1, kch (after A landed kfc), kfs.
- 01:50 kc1 23 of 23 proven (HAND self lines with census ?A0x hash; fix.py drops 3 own ?A0x table lines = dup adds), full2.sh running; tools2/neq.py KDIR = Copies list from NEQ lines; rb.sh joins the build line.
- main: 00cba190 00cba1f0 (B6's sources in /opt/fable_lane/p9_b6/for_b7_scriptmap/) + 00cb8960 -> my script-map kit after kfc LANDED. Before every build run /opt/fable_lane/sr/kit_overlap.py; overlaps: 00436ac0 004b73a0 (kc1,kc2), 0099eae0 (kc1,kst): drop from later kit or build on landed text.
- main: 0058056f (kow) now on A's list GEN5: leave out or give reason.
- 02:10 ksm = B_SCRIPTMAP_1 (draft): 00cb8960 on shared CScriptBase.h/CVectorMap = RELOCATION_MATCH, all copies EQ; needs opt-in in engine/CEntityScriptBindingBase.h (public Create, 3 PDBs access 3) -> CLAIM header; ksm/p has B6's 00cba190 00cba1f0. Consider 00cbdef0 (sort home, stand-in self) + 00cbd700 00cbcf20 00cbb270, 00cbd5d0.
- main CLAIMED 00cb8960 00cba190 00cba1f0 + CEntityScriptBindingBase.h; 0058056f fine (name already landed).
- 01:36(clock) kc1 pre56 stop: 00c5c130 verify_and_land NOT_GENUINE (thin row) -> row OUT (kc1/out_sal), 22 rows, rebuild started. ksm: t/ holds matching ports of 00cbdef0 00cbdfd0 00cbe010 00cbdf70 00cbdff0 00cbe030 00cbd5d0 00cb8930 (all RELOCATION_MATCH) -> CLAIM.
- ksm: main CLAIMED all 8 more rows (11 in all). README: per name whether FableWin.pdb has it or template's name for other map; check binders under old names. tests by ksm/mktests.py.
- ksm: 11 rows p/ + tests done (all RELOCATION_MATCH + PASS), HAND/KIT by mkkit.py (rerun after kfc landed, hd/hh refresh), TODO README/table/fix/apply/ALLCOPIES. kc1: postbuild.py after rb (drops 3 dup lines) then vtpre + full2.
- 01:50 kc1 pre56 stop: strong ctor 004dce57 v pick-any copy in 004dce88 -> thin row of 004dce88; DIFFCOPY_OK.txt for ??1CAIStateGroup_Gaze (3 copies); rebuild running (full.sh now runs KDIR/postbuild.py).
- kow TODO (newself.py): strong new selves with outside pick-any copies would CLASH: 0041c150 0041c700 (12+ rows with ??1CGraphicFrame/ReleaseData; order-only names, no callers -> DROP both + the RELEASE_OWNERS opt-in in CGraphicFrame.h), 00471c9a (copies in 00682810 00684610) and 006a81f0 (copy in 00744fb0, CThingNoiseFilters.h) -> make inline/pick-any homes, compare copies.
- READMEs still to get their NEQ lists under Copies: kc2 (006929e0 GetPItem 5 v 54, new name), kss (00e54990: 5 vector copies), kst (0053848f 005384dd 007a0d90 005356a0), kow (00651904). Lists in k*/NEQ.txt
- main: B_CHARLESS_1 lands after FASTCOMPARE_1 AND B_TREE_BOUNDS_1 (its PK_DEBT lines 009d2ba0 00a2ac30 00cd39b1 for operator< at 009e6530): take the 3 lines out + older bookings of the name at 009e6530; check kit format for removal.
- kc1 build3: vtpre stop 004dce57 -> cure prepared kc1/t2 (004dce88 + rename 007f50b0), CLAIM sent; wait for CLAIMED then put in p/, KIT/HAND, rebuild.
- 004dce88+007f50b0 CLAIMED, kc1 24 rows, build 4 started. main ruled (c) for kch: README lists T3_PORT_QUEUE lines word for word under Landing (3 TREE_BOUNDS + 009f03b0/00a2f740: away if IDENTICAL to 0042a990's object, move to 0042a990 if not); nf382 unit line stays. kow reworked: 0041c150/0041c700 dropped (kow/dropped), 00471c9a thin of 00471c79, 006a81f0+00744fb0 with CThingNoiseFilters.h opt-in (CLAIM needed 00744fb0 + header).
- kch README: 'Lines to remove at booking' written (all 5 IDENTICAL). TODO kch after TREE_BOUNDS landed: 00cd39b1 becomes identical -> recount 224/190/34 -> DIFFCOPY_OK 33 (37-byte list without 00CD39B1).
- kow: copies compared; asked main to put 0041c150/0041c700 back as thin rows of 0041b550 (kow/dropped/*_0041b550.cpp, PK_DEBT ~CCountedPointer<CGraphicDataBank> emitter 0041b550) -> 25 rows; needs DIFFCOPY_OK for _M_create_node (00682810 00684610 60 bytes unreferenced). B_DELDTOR_4 not needed first any more.
- kc1 CHAIN_OK, gate queued 02:1x
- kow B_OWN_3 build started (25 rows, --pk-debt)
- finish.sh now runs sr/orph.sh (step 3d) through tools2/orphgate.sh, gate queued only on ORPH_PASS (log gate/orph_KIT.out)
- kc2 has 19 rows ready to build (p/, KIT/HAND, table, README done).
- kow build 2 (first stop: // Pick-any: note missing in 0041c150/0041c700; postbuild.py for 00809210)
- kc1 B_CALLTARGETS_1 GATES_PASS at bfafb86bb4, reported. Took B_IPTR_1 (kip, 17 rows; libpk 8 rows out, A holds 5): CLAIM sent. 007d9ed0 needs delete-new form (no copy ctor); header rows to try.
- kc1 reviewed + pushed to A (frozen). VECCLEAR_3 went to A: COpinionDeedReactionDef.h base text = its stage. kip: 007d8da0 007d7b80 CLAIM sent; p/ final for the SpotTheAddition unit.
- 12-23 02:45: kow split: REPEATEDMESH (7 rows) -> krm/ (needs pick-any homes 0041be50 005bb9e4 0041c4a0); kow 18 rows, build 3 running. tools2/gain.py KDIR.. = new pick-any copy v strong home check (run before each build; thin rows whose landed parent holds the copy are fine). kip 23 rows ready (needs VECCLEAR_3 landed), kvt 00afb7c0 keeps own pack helpers.
- krm handed to B6 (p9_b6/for_b6_repmesh); do not touch the 7 rows, 3 homes, 4 headers.
- 12-23 03:15: order: kow gate, krw, k31b, kmv, kip, kfl (B_FILLN_1, 29 rows), kms (B_MORPHSORT_1, 9 + CTCHeroMorph.h); kch in front once TREE_BOUNDS_1 landed. LINKREPAIR_2 FASTCOMPARE_1 REVERB_2 landed at 803ae44374. VECCLEAR_3 5th in A's queue (needed by 0047955b, 00479875)
- 0081d620 claimed (10 rows); README: both macros with users; caller 0081d7d0 still binds the local PushBack name
- 02:58 kow handed over + pushed; delete gate folder. 00656a40 0049d380 claimed kfl (30). krw build stop: funclet rows miss callee lines (tools2/funcmiss.py). 0085e570 note to main at kfl handover. README kfl: rtm-vs2003 reason, PDB record lines, 0049d380 under strong->pick-any
- 03:20 main: A sent B_OWN_3 back: rebuild 14 rows as **B_OWN_3_2 (kow2)** without 0041c150 0041c700 00471c79 00471c9a; no DIFFCOPY_OK/PK_DEBT; README "replaces B_OWN_3"; then krw. New kit **B_OWN_4 (ko4)** after B_IPTR_1: those 4 + 0041ac20 009fe780 009ff220 00a69f70 00b2d330 (~CGraphicFrame) 00682810 00684610 (_M_create_node), all CLAIMED. RULE: strong->pick-any home may only have IDENTICAL copies (EXTRA_RULES 2026-12-19 night scope limit); check all prepared kits (list landed copies outside kit that differ); kch (00490be0, 00cbfb7d) and krw (16 homes): does A's word cover every differing copy? tell main before build.
- 03:35 A's ruling kch: accepted. DIFFCOPY_OK lists all 31/32 with size (6b shows identical to HEAD's copy); README: catalog position of 0042a990 v all 33 differing (name any before it); COPIES_TO_CURE.tsv in the kit (row, size, reason, referred or not; 00490be0 00cbfb7d first) + send file to main; a later kit that makes one referred cures it. Build still waits TREE_BOUNDS_1.
- /opt/fable_lane/sr/outdiff.py written for main (general version of tools2/outdiff.py). Tell main when krw gate starts; kow2 next in the tree.
- kch/COPIES_TO_CURE.tsv written (33), README has it; build.py must copy it into the kit; recount 224/190 at build
ORDER 03:35: kow2, krw (A's strongdef commit), k31b, kmv (+handle cure), kvt (+handle cure), kip, ko4, kfl, kms ...; for_b7_handle/NOTE.md
- 12-23 03:33: FullDecomp a8c4a42978+ has A's tools. kow2 (B_OWN_3_2) gate running (gate/B_OWN_3_2.log). krw rebuild from start running (krw/full.out), then finish. ko4 complete (10 rows; 0041c090 added; hdr CGraphicFrame.h CLAIMED). kst cut to 12 rows (kst/later has 0043027a 00655a2e 004da6c8 004dd7ea 004e1c5c 00818ca0). kss 27 rows (00e54310 thin CLAIMED). handle cure already in kmv/kvt.
- order: kow2, krw, k31b, kmv, kvt, kip, ko4, kfl, kms, ... kch in front once TREE_BOUNDS_1 landed
- 03:36 B_OWN_3_2 gate passed at 037d36bd34, handed over
- 03:48 krw gate running; k31b building; kre (B_RESIZE_1, 14 rows) complete, waits
## 2026-12-23 04:06
- B_REVERB_3A: first gate stopped at 7b (onetu / lnk_gained.py one step only); A merged lnk_chain 22be66bc73; second gate runs since 04:02. Stopped folder gate/B_REVERB_3A_stop1 stays until 3A passed, then delete it, gate/B_REVERB_3A and gate2/pre56_B_REVERB_3A.
- B_STRONG_31B: headers.patch refreshed (offsets), KIT self lines and __ehhandler$ lines (tools2/ehhand.py now finds interleaved prologues); build restarted 04:02 on 884ad22ae2. Gate behind 3A (B6: B_PRIMHANDLE_4 stands in line too).
- B_RESIZE_2 (kre2): 22 rows CLAIMED with engine/CMapInfo.h (one opt-in); 0050f910 00515250 00519cd0 00506940 0051a350 out (condition 4), files in kre2/dropped/CMapInfo; 00476212 is A's (NE3). README, table.py, fix.py, apply.py, headers.patch ready.
- 04:11 B_REVERB_3A GATE PASS at 884ad22ae2 (497 s); frozen; folders deleted.
- 04:23 B_OWN_4: 00471c79 00471c9a handed to B6 (B_TREE_DTOR_1); 8 rows left; texts in ko4/dropped.
- 04:16 B_REVERB_4: 13 tests drafted in kr4/t (kr4/run.sh ADDR..), all PASS against the landed objects; not claimed yet.
- 04:24 B_REVERB_4: kr4/gen.py writes 42 more tests (all non-funclet rows of 3A); 55 in kr4/t.
- 04:30 k31b restarted (third stop: KIT owner_rows need a comma between rows; the three funclets were left). 30 p files, all other 27 proven.
- 04:30 sent main: status, B_OWN_4 8 rows, 00476212 correction, CLAIM B_REVERB_4 (55 tests).
- 04:36 main: kip/libpk_out: ITEM_TABLE_1 (A's NE4) adds CSingleItemTable to libpk/CItem.h; 00c1f640 00c1f720 00c20230 ours AFTER it landed, with that class; 00c1f540 A's; 00c35170 00c350f0 00c35120 00c35160 asked. Build nothing of the group. DELDTOR_4 landed 1bb7786ef7. kitlists.py in sr/, runs in start.sh. B_REVERB_4 CLAIMED except 00c75e90 00c89b60 (wait).
- 04:36 main: 00c75e90 00c89b60 CLAIMED for B_REVERB_4 (all 55). 00c35170.. offered to NE4: do not start.
- 04:42 kr4: 3 tests tightened (position past the buffer), 23 mutation tries on 19 rows all FAIL as wanted (kr4/mut.sh).
- main: 00c35170 00c350f0 00c35120 00c35160 are A's (NE4, ITEM_TABLE_1): off my list. Ours after it landed: 00c1f640 00c1f720 00c20230; they bind the U spellings ??1CItem@@UAE@XZ ??1CItemTable@@UAE@XZ ??1CSingleItemTable@@UAE@XZ ??1CHashedItem@@UAE@XZ ??1CKeyedItem@@UAE@XZ and ??0CSingleItemTable@@QAE@XZ. CALLTARGETS_1 landed 3c96843455 (kc2 free of it).
- 04:49 k31b built (27 proven), pre56 step 4 stop: funclets 01213c2c 01213c3e (parents 00c2e8d0 00c2e960) RELOC_SECOND_TARGET ??1CString -> 00c2eba0 v table 00c0ba40; same at HEAD. PLAN: take 00c2e8d0 00c2e960 00c2ecd0 out (later kit), diag56.sh runs the later steps first, kch goes ahead of the rebuild.
- 04:51 main: VECCLEAR_3 b0031c3357 and CTIMER_1 a0511e43b0 landed: 0047955b into kip, 00479875 into kfl; rebase opinion.patch (COpinionDeedReactionDef.h) and kms CTCHeroMorph.h; keep clear of B6's B_OPINION_1 opt-in (block before the copy ctor).
- 04:54 main: order ok: diag, kch, k31b (20). Later small kit (k31b/subevent): 00c2e8d0 00c2e960 00c2ecd0 + call-target cure of funclets 01213c2c 01213c3e (class with dtor 00c2eba0; SR30 looks in the SDK).
- 04:59 kms/headers.patch rebased on VECCLEAR_3; hw refreshed to 870ceacb32; kms rows, 0047955b, 00479875 all match -> kip keeps 23, kfl 30.
- 05:02 CLAIMED **B_SUBEVENT_1** (ksu; 9 rows): 00c2e8d0 owner, thin 00c2e960 00c2ecd0 00c2ed20 00c2eba0, new row 00c2e0a0 (ctor 19 bytes, likely), funclets 01213c2c 01213c3e 01213c46. Sheet /opt/fable_lane/sr/sheets/BANKPROC_LOCAL/. Class CSubEventName in a shared libpk/ header (send main the text -> claim). Dtor WRITTEN OUT empty in class body (not compiler-made), 00c2eba0 strong->pick-any. '?IsSubEventName@@YI_NABVCString@@@Z' lands nowhere. DESCRIPTIVE with the sheet's basis; +0x76 of CBankProcessor = AllowSubEventDecoding. Order: after k31b's rebuild, before kip.
- 05:04 ksu drafted: header + 2 opt-ins in hw, 5 rows match; CLAIM sent for libpk/CSubEventName.h, engine/CString.h ASSIGN_SETAT, libpk/CBankProcessor.h ADDEVENT. h0/ holds hw originals. New row 00c2e0a0 via NEW_ROWS (as kch).
- ktm/out/_work/head_pairs.json (read by mkkit/homes scripts) replaced by k31b's newer copy after the clean-up; do not delete ktm/out/_work.
- 05:05 B_SUBEVENT_1 CLAIMED incl. libpk/CSubEventName.h, engine/CString.h, libpk/CBankProcessor.h (one opt-in each). A's GEN5 holds 00c2e030 00c2e080 00c2ef90 00c2efc0 00c2eff0: do not touch; if one lands a local CBankProcessor model first, take over its names. m_option76 follow-up noted.
- 05:07 kch: counts 222/193/29 (HEAD: 227/198/29), four rows left the list after TREE_BOUNDS_1; orphgate started. tools2/kit_tests_new.py reads NEW_ROWS. Next: k31b start.sh when orph is done.
