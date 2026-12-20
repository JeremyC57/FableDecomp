# STATE_LF6 (link-first producer LF6: HOLDS.tsv, group 3, group 2 all addresses), started 2026-12-19 night
Merges LF2 (HOLDS, group 3, group 2 >= 0x900000) and LF4 (group 2 < 0x900000). Predecessor state: repo
rebuild/candidates/manual/naming/link_first/agents/state/LF2/STATE_LF2.md and LF4/STATE_LF4.md.

## Setup (done)
- Tools restored: $S/p9_lf2/tools (LF2 shape), $S/p9_lf4/tools + hdr (LF4 shape); kit sources $S/p9_lf2/k10..k16, $S/p9_lf4/kits/*, held/.
- Tool copies now source $S/p9_lf6/lf2.env / lf4.env (wrap p9_lf2/p9_lf4.env; INFLIGHT=LF2.txt; pause = active, LF1, CX1, CX1_owned, MCH).
- LF4.txt emptied: its three addresses (0x00618660 + copies 0x00606300, 0x006174F0) were LF4_CPRESET_2, landed aff44cca7d.
- New kits: FABLE_KIT_PREFIX=LF6_.

## Order
1. Re-gate inherited: LF2_SYSMGR_1, LF2_WLCTOR_1, LF2_CPTRCTOR_1, LF2_WEATHERMASK_1, LF2_GAMEMAP_1, LF4_PICKANY_2 (slots 12-15),
   LF4_SPRINT_1 (slot 18), LF4_DELDATA_1, LF4_YESNO_1.
2. HOLDS.tsv rest, group 3, group 2.

## Log
- 21:25 LF2 kits rebuilt with mkkit+post at a1bfaed539 (SYSMGR, WLCTOR, CPTRCTOR, WEATHERMASK, GAMEMAP): RESERVED_OK. Rebuild again right before each gate (head moves).
- 21:30 LF4 kits: META.json files were not in the wip push; rewritten from STATE_LF4 + sources ($S/p9_lf4/kits/*/META.json).
  LF4_SPRINT_1 kit dir created (row + 00651B04 Flags-line fix + HDRS CTCHeroSpecialMovement). Build script: $S/p9_lf6/build_lf4.sh (no gate).
  PICKANY_2 built (1 LEFT: 006cf900 residual text hit in 006d0630, census refresh -> rebuild after FINAL_OK). SPRINT_1 built (11 includers proven).
  YESNO_1: 0 proven (no census cache entry during refresh) -> rebuild after FINAL_OK.
- DELDATA_1: OBJEQ fails on .text alignment only (HEAD rows carry a leftover #pragma optimize("s") -> align 1; retail homes are 16-aligned
  with int3 padding, so no-pragma is the faithful form). respell_batch's leafeq lacks --retail-addr (gate 7d passes it, ruling R1c).
  Private copy $S/p9_lf6/rb/respell_batch.py passes --retail-addr; mk_lf4.sh takes RB_OVERRIDE. Pragma variant kept in kits/LF4_DELDATA_1/src_pragma_variant.
  Tool fix for main: respell_batch line ~629 leafeq call should pass --retail-addr <owner> like land_check 7d.
- NOTE finish_lf4.py hard-codes "Left. 0 lines": never hand back a kit with a non-empty LEFT.tsv under that README.
- Next queue (route A, after the inherited kits): Reset 00a9a420, 00a9ced0 (deleters already agree_pdb); DeleteData 00a7c0a0, 00a8cb70;
  Reset+DeleteData pairs 00641eb0+006409a0, 00834d30+00834970, 00a52ce0+00a51190, 00a52d90+00a511a0, 00863090+0073cc90 (T headers exist: probe dtor).
  Not yet: 00aa4460 (T mismatch Reset<C3DOptimisedMeshBase> v DeleteData<COptimisedMesh>), 006e2710 (caller-side respell in 006e11f0), 006c3ac0/00b23240/00a6e9a0 (nontrivial deleters).
- HOLDS triage at HEAD: group 4/cosmetic now (alias fixes): 009a64b0, 009a6610, 00e80cd0/d60/d10/cf0/f10, 0055aef0, 0084fea0, 00c5c360, 00544c10, 00dbe890, 004fff1a.
  CX1-owned: 00c0f440, 0055af30. Group 1 (collision, stand-in shared spelling): 0055ad30, 0084fd10, 0084fbf0, 00c087b0. 0048bc40: rule 3 home (150+ copies), no slot.
- 21:50 RULING (main): rule 3 home changes approved at scale (owner; pilot closed at 19; EXTRA_RULES "2026-12-19 night owner decision", 9d39a2b21c).
  Approved shapes without slots: inline + address-of scaffolding pick-any home (r16 / ET_1), Option S thin home, PeekTC / selection-fix. gthin NOT approved (CX1d mini-pilot).
  Batch 4-10 homes per kit by class/header, cheapest first; README lists each home (address, class, form, copies retired); a shape failing the gate on
  two homes in a row stops for that family -> main with residue. PICKANY_2 and SPRINT_1 land as ordinary kits.
  Queue opened: PICKANY_HOMES_PENDING.tsv (re-check at HEAD, comdat_cmp per copy) and OPTION_S_PENDING.tsv.
- 21:55 AMENDMENT (main): prepare home-change kits, but do NOT gate any new one until main sends "RULE 3 CONFIRMED". PICKANY_2 / SPRINT_1 (granted slots) gate after LANE PROVEN as before.
- 22:00 SCOPE LIMIT (main, EXTRA_RULES 6818530aa5): a home may retire only copies comdat_cmp IDENTICAL to the home; DIFFER copies need their own address/name (never collapsed). Split lists into identical-only v differs; send counts to main. Gate PICKANY_2 / SPRINT_1 early after LANE PROVEN.
- 22:00 RULING (main) DELDATA_1: use retail form (no pragma, 16-aligned) where leafeq --retail-addr passes; list rows whose pragma is removed in README;
  respell_batch patch for main: $S/p9_lf6/respell_batch_retail_addr.patch (reason: leafeq proof passes --retail-addr like gate 7d, ruling R1c).
  Order: 9 inherited kits after LANE PROVEN; then identical-only homes after RULE 3 CONFIRMED; STL stand-ins (0 callers) last; OPTION_S DIFF -> own names/hold.
- 22:10 RULING A (main): keep inherited optimize("s") with Inline-budget "kept from HEAD (alignment debt, R1c cannot prove 1->16)"; list rows as
  alignment debt in README; send main the rows that would flip after main's R1c extension (1->16 when retail pad to 16 is all 0xCC).
  Flip list so far: the 20 DELDATA_1 rows + 0x00A7C0A0 (LF6_CPRESET_3).
- New kits prepared (route A, not rule 3): LF6_CPRESET_3 (00a9a420, 00a9ced0 Reset; 00a7c0a0, 00a8cb70 DeleteData) and LF6_ANIMENTRY_1
  (0073cc90 DeleteData, 0073d180 ctor, 00863090 Reset); probes all RELOCATION_MATCH 0 diff. Sources $S/p9_lf4/kits/<KIT>/src.
- LF4-shaped tool changes (my copies): mk_lf4.sh RB_OVERRIDE + FABLE_PENDING_OVERRIDE; finish_lf4.py lane label from kit prefix, Left count from LEFT.tsv.
  Patched respell_batch at $S/p9_lf6/lt/naming_batch (lt/ mirrors lane_tools by symlinks).
- 22:27 LF6_LIGHTINFO_1: probes hang in cl.exe (>7 min, 99% CPU) with CTCLight.h + DRAWLIGHT and with DECL_ONLY; killed (2 attempts). Next try: the includer prelude of 0x00642400 (CThing.h first). Kit dir kept.
- 22:35 LF6_ANIMSEQ_1 (00a51190, 00a511a0 DeleteData; 00a52ce0, 00a52d90 Reset) probes RELOCATION_MATCH. LF6_RELINIT_1 (00834970, 00834d30)
  RELOCATION_MATCH after adding HOMEBUILDING+SAVE+LEVELSCRIPT guards and CThingCreatureBase.h.
  LF6_LIGHTINFO_1 set aside (4 attempts): DeleteData 006409a0 MATCHes with the 0x00642400 prelude + DRAWLIGHT; Reset 00641eb0 fails C2248
  (CTCLight::CLightInfo is a protected nested class, Ego_r; VC7.1 access-checks the explicit instantiation). Tried: DECL_ONLY bare include
  (cl hang = missing prerequisites), includer prelude, +DRAWLIGHT, element_type param. Next ideas: derived-class emitter (scaffolding), or header access.
- 22:40 Built (not gated): LF6_CPRESET_3 (4 rows), LF6_ANIMENTRY_1 (3), LF6_ANIMSEQ_1 (4), LF6_RELINIT_1 (2); LF6_CPTRCTOR_2 (5 ctors: 0041956c,
  0065e198, 0065e2e0 size-TU pragma kept; 0085a840, 0056c880 /O2) building. All probes RELOCATION_MATCH. ORACLE_EDITS.in hand lines for template names.
  Gate queue after LANE PROVEN + FINAL_OK: SYSMGR, WLCTOR, CPTRCTOR, WEATHERMASK, GAMEMAP, PICKANY_2, SPRINT_1 (early), DELDATA_1, YESNO_1,
  then LF6_CPRESET_3, ANIMENTRY_1, ANIMSEQ_1, RELINIT_1, CPTRCTOR_2. Rebuild each right before its gate (head moves).
- 22:47 Built: LF6_FACESEG_1 (00a6dd80 polymorphic DeleteData MATCH, 00a6e9a0 Reset), LF6_SPLINE_1 (00b231e0 DeleteData 82 B, 00b23240 Reset; minimal
  prelude, full 0x00B22670 prelude kept in src_fullprelude). Skipped: 006c3ac0+006c3a70 (C3DSkeletalMorphTarget: header declares vector dtor
  specialization out of line; retail deleter inlines it). Next survey family: STL route A (push_back / vector ctor-dtor, ~60 group-2 items; check extra COMDATs).
- 22:55 HOLDS kits: LF6_CAMSUB_1 (0084fd10 GetType, 0084fbf0 Reset; MATCH; parked D6 released by main, plan6 P1.tsv line 86 -> RESERVED_OK),
  LF6_ATMOSOPT_1 (00c087b0 LHA::CInitialiseAtmosOptions ctor, MATCH, DESCRIPTIVE one-source:fablewin-tpi-ctor, move standin->agree_descriptive;
  parked D6 release requested from main). build_lf4.sh now appends kits/<KIT>/DESCRIPTIVE.add and replaces moves from MOVES.add.
  Standing procedure (main): parked D4/D6 hits -> batch request (kit, addresses, parked file); main adds a queue line; don't drop.
  0055ad30 (CClickable::OnRightUnclicked) deferred: needs slot/layout RE onto NUISystem_CClickable.h.
- 23:2x census FINAL_OK. Rebuilding YESNO_1, PICKANY_2 at HEAD (census-dependent). Waiting for LANE PROVEN.
- 23:12 LANE PROVEN (main). Gate chain started: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_lf6/gatechain1.log
- 23:25 KIT LF4_PICKANY_2 GATES_PASS at 7b698819c3, handed back. SPRINT_1 failed step 5 (empty OWNERS leaf for 5 includers) -> fixed with fix_owner_leaf.py, regate after chain1. Also apply fix_owner_leaf.py to every LF4-shaped kit before gating.
- 23:30 PICKANY_2 committed+queued aa0e429534. NAME-R1: no file renames this round.
- todo: 0065707e group 2: target already correct; caller 0x0064F885 AddBarHealth defines a stand-in copy (CCountedPointer.h included inside namespace NPlayerGui, local models). Fix = port 0x0064F885 onto NPlayerGui_CDrawQuestInfo.h (needs opt-ins: CQuestInfoElementBar(const CThingPhysical*,const CRGBColour&,long,float) ctor 0x0064A450, AddBarHealth decl), as LF2_QUESTCOUNTER_1 did for AddCounter.

## 23:45 update
- gatechain1 running (SYSMGR_1 waiting on gate slot; other lanes busy). chain2.sh (detached, chain2.log) waits for CHAIN1_DONE, then regates
  SPRINT_1, builds+gates LF6_STRIKE_1 and LF6_BARHEALTH_1. build_lf4.sh now runs fix_owner_leaf.py after reserved.py.
- LF6_BARHEALTH_1 (new): port of 0x0064F885 AddBarHealth onto NPlayerGui_CDrawQuestInfo.h (opt-in FABLE_RETAIL_CDRAWQUESTINFO_ADDBARHEALTH,
  hdr patch $S/p9_lf4/hdr/NPlayerGui_CDrawQuestInfo.patch). Probe RELOCATION_MATCH, pk EQ (size pragmas moved below includes). Clears g2
  0065707e/00654b36/00654b0a. Inflight: 0064f885 0065707e 00654b36 00654b0a 0064a450 0064a3ed.
- 23:55 INCIDENT (mine): proot2/rebuild/src was a symlink to wt_mc1, so probe.sh swaps touched wt_mc1 -> LF2_SYSMGR_1 gate stopped "dirty tree"
  (23:48). Fixed: proot2/rebuild/src is now a git-archive copy of origin/FullDecomp (refresh with git archive when HEAD moves far).
  LF2_WLCTOR_1 stopped at step 4 LEAF_MISMATCH: 008bcb80 source had no `// Leaf:` line (strict leaf) -> added to p9_lf2/k11/bcb80b.cpp.
  chain2 now: SYSMGR_1, WLCTOR_1 regate, SPRINT_1 regate, build+gate STRIKE_1, BARHEALTH_1, CPRESET_4; chain3 STLPUSH_1; chain4 ABPC_1; chain5b STLDTOR_1.
- New kits: LF6_CPRESET_4 (00403e40, 008ab230 Reset; 00704430 copy ctor), LF6_STLPUSH_1 (8 push_back: 0075f660 0067bcc0 004cc820 00617230
  004ba550 00711a10 006181a0 00778210; HAND overflow pairs), LF6_ABPC_1 (006571f0, hand-over from LF5, guarded opt-in in
  NPlayerGui_CDrawAbilityButtons.h; main approved route), LF6_STLDTOR_1 (00514350 0075f6c0 0041971e 004dcfbb; HAND clear pair).
- Set aside: map ctors 00453447/00453465/00594803/005bb3d1 (3 attempts: decl-only tree ctor shares no temp slot -> DIFFER; visible noinline
  tree ctor -> leaf RELOCATION_MATCH but emits EQ pick-any copies of rows 00451957/0045110c/004507fb/00451135 = new nonrow-copy bindings,
  rule-3 territory). ICF-folded multi-name addresses skipped: 00430345 (map ctor = CTrapTrigger/CScriptSpriteMap ctors), 00451b07,
  00479449 (shared push_back body), fill 00819320/0085d680 (two addresses, one spelling). fill 0057f279 DIFFER(35v31) not yet retried.
- 00:10 Gate 6b DIFFERENT copies: CPTRCTOR_1 0065e1db/0065e29d (callers 0065b854/0065be6c); comdat pre-check of all pending route-A rows v their
  g2 callers ($S/p9_lf6/precheck.txt): all IDENTICAL except CPTRCTOR_2's 0041956c/0065e198/0065e2e0/0056c880. CPTRCTOR_1 now 4 rows (k12 edited,
  original in p9_lf2/k12_orig), CPTRCTOR_2 now 1 row (0085a840; held sources in kits/LF6_CPTRCTOR_2/src_held).
- RULING R4b (main, advisor): caller declaration edit approved (FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR), 5 conditions; private respell_batch
  --r4b (explicit list R4B.tsv: caller symbol home); patch for main: $S/p9_lf6/respell_batch_lf6.patch (--retail-addr + --r4b, applies on HEAD).
  Kit LF6_CPCALL_1 (pilot): homes 0041956c 0065e198 0065e1db 0065e2e0 0065e29d + callers 004174f1 0065b854 00659800 0065be6c. Caller copies
  65 v 62 bytes: frame-pointer TU (optimize y off). The copy's own DeleteData/CCPPointerInfo pick-any helpers leave too (rest_equal semantics).
  0056c880 + caller 0056be00 NOT in pilot: removing the StandIn ctor body changes the leaf (574->578); VISIBLE_CALLED_CTOR keeps the leaf and makes
  the copy comdat_cmp IDENTICAL (78) but adds an identical DeleteData copy -> needs main's OK (not R4b shape).
- chain1c (after CPTRCTOR_1): build+gate CPCALL_1, GAMEMAP_1, DELDATA_1, YESNO_1, CPRESET_3, ANIMENTRY_1, ANIMSEQ_1, RELINIT_1, CPTRCTOR_2 (rebuild),
  FACESEG_1, SPLINE_1, CAMSUB_1, ATMOSOPT_1 -> writes CHAIN1_DONE. Then chain2 (WEATHERMASK, SYSMGR, WLCTOR, SPRINT_1, STRIKE, BARHEALTH, CPRESET_4),
  chain3 STLPUSH_1, chain4 ABPC_1, chain5b STLDTOR_1.
- R4b-shape count for main: scanning the 308 g2 W_nonrow_copy_pickany items whose copy already has the P spelling ($S/p9_lf6/r4scan/scan.out).
- 00:30 KIT LF6_CPCALL_1 GATES_PASS at 2e153af82a (9 rows, 5 moves), handed back; inflight cleared. CPCALL_2 (0056c880+0056be00, --icopy) queued chain6.
- 00:40 DELDATA_1 PASS (c9bfc93d27) handed back. 10 gates aborted by checkout conflict (tracked GAMEMAP pending files) -> gate_lf4 cleans pending; requeued in chain3. QCARD_2 (007022a0 IsExclusive) chain7; QCARD_3 (00702280 IsCore rule-3 home) held for RULE 3 CONFIRMED.
- 00:55 PASS: LF2_CPTRCTOR_1 (6179898d91), LF2_WEATHERMASK_1 (170150c66c) handed back. SYSMGR moves fixed (k10), requeued chain3 head.

## RESUME POINT (01:05, LF6 hand-back; context nearly full)
Detached chains (p9_lf6, each waits for the previous marker; logs chainN.log):
  chain2: CPTRCTOR_1 PASS, WEATHERMASK_1 PASS, SYSMGR_1 (stopped step 8, fixed, now chain3 head), WLCTOR_1, SPRINT_1, build+gate STRIKE_1,
          BARHEALTH_1, CPRESET_4 -> CHAIN2_DONE
  chain3: SYSMGR_1, YESNO_1, CPRESET_3, ANIMENTRY_1, ANIMSEQ_1, RELINIT_1, CPTRCTOR_2 (1 row 0085a840), FACESEG_1, SPLINE_1, CAMSUB_1, ATMOSOPT_1,
          build+gate STLPUSH_1 -> CHAIN3_DONE
  chain4: ABPC_1 (006571f0); chain5b: STLDTOR_1 (5 rows); chain6: CPCALL_2 (0056c880 + caller 0056be00, --icopy); chain7: QCARD_2 (007022a0).
On each KIT_<K>_GATES_PASS: LF4-shaped -> add a "**Gate numbers.**" note to kits/<K>/META.json, rerun
  `cd $S/p9_lf4; source $S/p9_lf6/lf4.env; FABLE_PENDING_OVERRIDE=rebuild/candidates/manual/pending/2026-12-19_lf6 (lf4 for LF4_*) LF4_POST=1 python3 tools/finish_lf4.py <K> kits/<K>`;
  LF2-shaped -> insert a "Gated at <GATED_AT>: ..." line before "## Landing" in codex_review/kits/<K>/README.md (and p9_lf2/kNN/README.md).
  Check `python3 $S/p9_lf6/fresh.py codex_review/kits/<K>` (stale 0), then SendMessage main, then remove the kit's addresses from p7_inflight/LF2.txt.
  Step 8 "UNEXPECTED" moves: LF2 kits -> spec.py EXPECTED_MOVES + README line; LF4 kits -> kits/<K>/MOVES.add.
Held / prepared: LF6_QCARD_3 (00702280 IsCore rule-3 pick-any home; gate only after RULE 3 CONFIRMED). LF6_LIGHTINFO_1 set aside.
R4b scale-up OPEN (main, after CPCALL_1 landed 22edefb3da): candidates $S/p9_lf6/r4scan/scan.out (81 DIFF of 308; families: CThingSearchTools
  GetAllThings/GetPBestThing/GetPFirst* (header has decl-only defaults: CThingSearchTools.h:98), map::operator[] (fable_map.h:1158/1171 decl),
  GetDef (heavy size-body scaffolding), class implicit members (need header decls)). Tools: respell_batch --r4b / --icopy (private,
  lt/naming_batch; patch $S/p9_lf6/respell_batch_lf6.patch saved by main), callerchk.sh / objdiff.py / cmpcopy.sh / relcmp.sh / probe.sh (proot2 is a
  git-archive copy of rebuild/src: refresh when HEAD moves far). One family or header per kit; README lists caller edits + departed helpers.

## 01:45 update (after context reset)
- LF4_SPRINT_1 PASS reported to main (dcdaa23490); landed/queued 7afa83514f.
- WLCTOR k11: EXPECTED_MOVES 008bcb80 added + README line; regate in chain8.
- BARHEALTH_1: finish_lf4 KeyError fixed (META evidence for all 6 rows); gate stopped step 8 (0064a450 split_unknown->split_fixable) -> kits/LF6_BARHEALTH_1/MOVES.add (5 moves) + META note; rebuild+gate in chain8.
- CPRESET_4: build failed (checkout conflict with untracked SPRINT pending); build_lf4 now cleans pending; rebuild+gate in chain8.
- STRIKE_1: 6b stopped (0x00859A70's DeleteData copy DIFFERENT). R4b one-hop ruling (main): R4B.tsv `via=0085b250`; respell_batch --r4b via column (post-loop comdat_cmp IDENTICAL of the intermediate ctor copy v the via home's new object; via home's census pair targets the home). Kit src/00859a70.cpp, README notes "One hop". chain9 (after CHAIN8_DONE).
- NEW LF6_ISALIVE_1 (icopy, main OK as identical-copy edit; proof = gate 6b IDENTICAL): 5 callers define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE; ICOPY `retail` kind (Fable.exe byte check) for the IsIncludedInThingScans copies. chain8.
- respell_batch private changes since the saved patch: icopy `retail` kind + _copy_is_retail; R4b `via=`. Backups p9_lf6/respell_batch.before_icopy_retail.py, before_via.py. Regenerate patch for main at hand-back.
- Families surveyed: CThingSearchTools (IPA-dependent: R4b impossible; ISALIVE fixes 6 items; the rest are body variants); map::operator[] (callers' decl-only keeps leaves for 005b76d1/0057dc22/00521a90/00aca830/0058f9bc but most homes are 3-arg local-model stand-ins -> need home ports onto fable_map.h; expensive); local-model implicit dtors (008db030: two-hop, via ruling allows one pilot; low priority).
- 02:00 NEW LF6_STLPUSH_2 (7 push_back route A + 4 overflow placeholder respells; probes RELOCATION_MATCH, caller copies IDENTICAL): chain10, gated only if STLPUSH_1 passes.
- LEAD (main, from LF5): binder 0x00BABA70 (CEnginePrimitiveManagerRepeatedZSprites::CreatePrimitive) still binds ?UpdateRepeatedZSprite@CEnginePrimitiveManagerRepeatedZSpritesMethods@@... ; respell onto engine/CEnginePrimitiveManagerRepeatedZSprites.h (RENDER_2's guarded opt-in) AFTER LF3_RENDER_2 lands (queued a673dbf68e). 00baba70/00baa780 are in LF1.txt (pause) right now: wait for release.
- respell_batch patch v2 (icopy retail kind + R4b via): $S/p9_lf6/respell_batch_lf6_v2.patch (applies on HEAD).
- 02:20 SYSMGR_1 PASS at 6c314a19f0, reported, inflight cleared.
- 02:37 YESNO_1 PASS at 1621355589, reported, inflight cleared.
- 02:45 CPRESET_3 PASS (1621355589) reported; fin4.sh <KIT> automates LF4-shaped finishing.
- 02:55 ANIMENTRY_1 (0341fc64ff), ANIMSEQ_1 (916418ed28) PASS reported. RULE 3 CONFIRMED -> QCARD_3 queued chain11. PKHOME probes: 00548740 GetShowTargetingStatus MATCH+IDENTICAL (pkh/), 005ee146 MATCH+IDENTICAL.
- 03:10 INCIDENT (mine, fixed): wrote build_candidates.ps1 through proot2's symlink into wt_mc1 (EOL-only diff), restored with git checkout. proot2 rebuild/include+src refreshed from origin (git archive).
- 03:15 RELINIT_1 PASS (598b6dec4b) reported. CPTRCTOR_2 checkout abort (dirty tree from prior rebuild) -> gate_lf4 now `git reset --hard` first; requeued chain14.
- New kits: LF6_PKHOME_1 (chain12: 00548740, 005ee146 rule-3 form a), LF6_ZSPRITE_1 (chain13: binder 00baba70 -> 00baa780 PDB spelling, OBJEQ PASS).
- Pending leads: 00a8fcf0 (GetUsedBones, after LF5 CLOTHBONES_1 lands), 008508b0 (IsInScriptGroup, after AISTATE_1 lands).
- Chain order: 3 (FACESEG..STLPUSH_1) -> 4 ABPC -> 5b STLDTOR -> 6 CPCALL_2 -> 7 QCARD_2 -> 8 WLCTOR, CPRESET_4, BARHEALTH, ISALIVE -> 9 STRIKE -> 10 STLPUSH_2 -> 11 QCARD_3 -> 12 PKHOME_1 -> 13 ZSPRITE_1 -> 14 CPTRCTOR_2. ev.sh lists events; fin4.sh finishes LF4-shaped passes.
- 03:25 FACESEG_1 6b stop (00a6da40 DeleteData copy 8v12) -> R4b one hop via=00a6e9a0 added; requeued chain15.
- 03:35 NEW LF6_SGROUP_1 (binder 008508b0 -> 008302c0 IsStateGroupPresentAndEnabled; OBJEQ PASS) chain16.
- 03:40 CAMSUB_1 PASS (30b4668a72) reported. SPLINE_1 HELD: 6b clash ~CSplineRandomOffsetData pick-any copy v strong home 0x00B22EE0 (needs in-class no-helper home = flagged, asked main). Inflight 00b231e0/00b23240 kept.
- 03:55 SPLINE_1 + 00b22ee0 implicit-dtor home (compgen=1 both PDBs, RELOCATION_MATCH, copies IDENTICAL) prepared, sent to main for review; NOT queued until main says so.
- SPLINE_1 approved by main (kit 1 of 3 in-class shape); README notes added; queued chain17. Report pass only if 6b no clash + 'N define the self: N identical pick-any copies, 0 T3', 7d LEAFEQ 0x00B231E0, 0 LNK2005.
- NEW LF6_CLOTHBIND_1 (binder 00a8fcf0 -> 00ac3ae0 PDB spelling; OBJEQ PASS on the staged header) chain18, waits for CLOTHBONES_1 in landq.done. proot2 C3DClothPrimitive.h = staged CLOTHBONES version.
- STLPUSH_1 stopped 3d orphan COMPILE_FAIL (rtm-vs2003 rows 00c28dc0/00c28e50: FABLE_VC71_VS2003 missing in my env) -> added to lf4.env/lf2.env; STLPUSH_1 regate moved to chain10 before STLPUSH_2.
- ABPC_1 PASS (7aedb14f70) reported.
- 04:15 STLDTOR_1 PASS (69d0b27a88) reported, inflight cleared.
- 04:25 CPCALL_2 PASS (3007be3e42) reported; main queued STLDTOR_1 (d47dfa2e11) + CPCALL_2 (d8de5257bd). 6b 8th definer = 0x00636E90 (local CCountedPointer model, comdat_cmp DIFFERENT relocs), pre-existing. Main: CPCALL_2 stays; NEXT KIT = move 00636e90 onto engine/CCountedPointer.h (R4b or port), remove local model, explain exact reloc diff.
- QCARD_2 step 8 unexpected 007022a0 split_unknown->split_fixable -> MOVES.add + META note; regate chain19 (after CHAIN18_DONE).
- Survey: wrong_bindings x fresh tracker (p9_lf6/ns2 at d47dfa2e11) -> p9_lf6/wb_open.tsv (1404 open lines).
- 04:45 NEW LF6_CPPLAYER_1 (00636e90 port onto engine/CCountedPointer.h, DELETEDATA_DECL_ONLY; binder row 0056c0f0; move 0056c0f0 split_fixable->agree_pdb) chain20 (after CHAIN19 + CPCALL_2 landed).
- 04:40 WLCTOR_1 PASS (cea980d23e) + CPRESET_4 PASS (d8de5257bd, rescoped to 1 row 00704430; 00403e40/008ab230 left: pk_all NEQ ReleaseData HEAD debt) reported; inflight cleared.
- 04:55 NEW LF6_MMSRESET_1 (007222f0 route A Reset<CMeshMorphSet>, DELETEDATA_DECL_ONLY + RELEASEDATA; HAND callee pair Destroy_007222b0->DeleteData; move 007222b0 split_fixable->agree_pdb) chain21 after CHAIN19; chain20 (CPPLAYER) now waits CHAIN21 + CPCALL_2 landed.
- NEW LF6_CADELREF_1 (binder 0097df60 CountedDestroy -> DeleteData<CCreatureActionBase>, OBJEQ PASS; move 00668610 -> agree_pdb) chain22 after CHAIN21; chain20 now waits CHAIN22.
- NEW LF6_SHAPEPTR_1 (00762ab0 port onto CCountedPointer.h; binder 00763a10 + HAND AddNewShape pair to 00762580; move 00763a10 -> agree_pdb) chain23 after CHAIN22; chain20 waits CHAIN23.
- 04:50 BARHEALTH_1 PASS (629f7aab57) reported, inflight cleared.
- main: CADELREF local view OK as kept HEAD debt (META note added); CPCALL_2 landed 16bff5dd78; BARHEALTH queued 090746edab.
- 04:58 ISALIVE_1 + STRIKE_1 PASS (70572202b1) reported, inflight cleared.
- 05:20 STLPUSH_1 6b CLASH: 00778210's implicit pick-any ??0CRightHandedSet copy v NODUPLICATES home 0049CF80 -> 00778210 held out (saved p9_lf6/held/STLPUSH_1_00778210), kit now 7 rows; regate + STLPUSH_2 in chain24 after CHAIN20.
- 05:30 QCARD_3, PKHOME_1 (01d78d3928), ZSPRITE_1 (7b02606c6e), CPTRCTOR_2 (57d821bb97) PASS reported, inflight cleared.
- 05:38 FACESEG_1 (3e06f98004), SGROUP_1 (e6ad5f718d) PASS reported, inflight cleared.
- 05:45 SPLINE_1 PASS (5c187df471) reported with main's 4 conditions met; inflight cleared.
- 05:55 CLOTHBIND_1 (9455807334), QCARD_2 (b22f3c5c5f) PASS reported; inflight cleared. Next: chain21 MMSRESET, 22 CADELREF, 23 SHAPEPTR, 20 CPPLAYER, 24 STLPUSH_1(7 rows)+STLPUSH_2.
- 06:05 MMSRESET_1 (70bc6a5083), CADELREF_1 (b80d3a33b8), SHAPEPTR_1 (cbd8d6bd1b) PASS reported; inflight cleared. ev.sh now covers chain19-26.
- 06:08 CPPLAYER_1 PASS (db00df9013) reported; inflight cleared. chain24 (STLPUSH_1 7 rows + STLPUSH_2) next.
- 07:40 STLPUSH_1 regate 6b slow (cache stale, census refresh ~4h): main says let it run; report again if 6b still running at 09:06.

## 07:45 consolidated resume point
- Passed + reported this session (after the context reset): STLDTOR_1, CPCALL_2, WLCTOR_1, CPRESET_4 (1 row), BARHEALTH_1, ISALIVE_1, STRIKE_1, QCARD_3, PKHOME_1, ZSPRITE_1, CPTRCTOR_2, FACESEG_1, SGROUP_1, SPLINE_1, CLOTHBIND_1, QCARD_2, MMSRESET_1, CADELREF_1, SHAPEPTR_1, CPPLAYER_1.
- Running: chain24 = STLPUSH_1 (7 rows; 00778210 held out, p9_lf6/held/STLPUSH_1_00778210) then STLPUSH_2 if it passes. Finish with `bash p9_lf6/fin4.sh <KIT>`; report; clear inflight (p7_inflight/LF2.txt).
- Held/left: 00778210 (CRightHandedSet copy ctor home 0049CF80 NODUPLICATES; group 1); 00403e40 / 008ab230 Resets (pk_all NEQ ReleaseData HEAD debt at 0x00403750 / 0x007E70E0); 00704a80 / 00cb8230 deleter refs (local CCountedPointer models need ports; 00704a80's T is CGameScriptThing vs PDB CScriptThing); 0058509f OnItemAdded (same-TU IPA define of 0x00582027, R4b impossible); 007222f0's other callers 007275c0 / 0071e180 (local CMeshMorphSet models).
- Surveys: p9_lf6/wb_open.tsv (link_probe2 wrong_bindings x fresh tracker ns2 at d47dfa2e11; probe data is from 2026-12-19 21:17, stale).
- 08:15 stopped my stale-cache STLPUSH_1 gate (main: census refilled 07:51); requeued chain25 (STLPUSH_1 rebuild+gate, then STLPUSH_2).
- 08:37 STLPUSH_1 PASS (d1aebb273d) reported; inflight cleared.
- 08:40 STLPUSH_2 step 8: 4 descriptive overflow moves unexpected -> MOVES.add (12) + META note; regate chain26.
- 08:50 STLPUSH_2 PASS (151bb00e6d) reported (outside copy 00861e60 differs, pre-existing, equivalent body); inflight now empty. All queued kits gated.
