# STATE_LF1 (link-first producer LF1, group 1 collisions)
2026-12-19 start. Base cd3365ecef. No kits yet.
- g1 list: $S/p9_lf1/g1.tsv (3,635 incl. done names); map join w/g1_map.tsv (3,086 no map name; ~350 proven tier).
- rev.tsv: census reverse index (target, row, spelling). xref.py: E8/E9 + aligned rdata refs from Fable.exe.
- Finding: ?Get@T@@QAEHXZ rows (e.g. 00405730, 0040e480) have NO retail reference (whole-file 4-byte search: none). Pure duplicate
  definitions; only a unique self name is needed. 00405730 FableWin order -> ?Get@?$CCountedPointer@VCFontBank@@@@QBEPAVCFontBank@@XZ (tier B, one-source).
- Plan: evidence table, route split (self rename vs copy-row decl edit), pilot one proven-tier class kit through the gate.
- Rulings (main, 2026-12-19): (1) link_first ownership overrides plan5 assign a/b/c/parked/truth; assign/codex stays Codex (send decision).
  Use private hport copy in $S/p9_lf1/tools refusing only codex + in-flight; note in README. (2) Priority: referenced / landed-caller items first.
  Unreferenced: pick-any-only collisions -> FAMILY_SURVEY.tsv (cosmetic, main re-tags). Strong dups -> option B best-evidence name + descriptive line
  (PDB > callee/neighbour class > layout predictor incl FableWin order; T from predictor allowed). Route-closed (??_G) -> hold. No evidence -> hold family C.
- hport run hp1 started (86 decisions, tag G1P), log $S/p9_lf1/hp1/run.log.
- Probes MATCH (proot = $S/p9_lf1/proot, include copy with my opt-ins; try.sh in $S/p9_lf1/tools):
  k1 CTCInventoryTrade 6 static string getters 0059b6bc..da (opt-in _ITEMSTRINGS); k2 CTCInventory 00581995/9b/a1 (existing decls, PASS22 branch);
  k3 CTCInventoryClothing 005b34bb/c1/c7 (_STRINGS); k4 CTCInventoryWeapons 005c2de1/e7 (_STRINGS); k5 NUISystem::CManager 0041cd89/cf1f/cf2c/cf33/cf40 (_DESCRIPTIONSCROLLING).
  Bodies keep HEAD's typed-in string address (anon-namespace object in another TU); names Ego_r+FableWin, Ego_r order = retail spacing.
- Survey: 1,356 unreferenced strong; only 4 pick-any-only (FAMILY_SURVEY candidates). ref_binder_pdb.tsv (141) = referenced selves whose landed binder spelling is a PDB name.
- Owner rule: retail bugs -> one line 'RETAIL BUG: <addr> <donor> <what happens> <expected>' in hand-back; code keeps bug.

## 2026-12-19 coordinator FYI
- 0x00401377 re-graded by main (2037767ac6) as CRT `_setargv` toolchain_library stub (msvcrt.lib dllargv.obj). Dropped from ?Get@T family and all w/ lists.
- Rule: any `xor eax,eax; ret` row in 0x004010xx..0x004013xx — check libsig coff_lib.py on $S/wine/vs2003lib/msvcrt.lib before naming as Fable code. (No other group-1 row of mine is in that range.)
- 2026-12-19: HP_G1PP2_1 / HP_G1PP2_2 committed by main. For later kits: HPORT_KIT_PREFIX=LF1_; gate log at logs/land_check.log; README base == gate base.
- 2026-12-19 SPLIT: LF3 takes group 1 >= 0x00900000; LF1 keeps < 0x00900000. Cross-boundary class family -> owner of lowest address (tell main). LF3.txt in pause list. In flight >= 0x900000 to finish: k7 CXMVPlayer 009bc890/009bc8a0 (LF1_XMV_1).

## 2026-12-19 kits (hand pipeline: tools/mk_lf1.sh build, finish_lf1.py README/DECISIONS, gd_gate.sh, post_gate.sh; driver run_kits.sh)
- LF1_INVTRADE_1 handed back + committed (15d9181567).
- GOTCHA: never write an OLD mangled stand-in spelling in a row comment (land_check 3b text census greps it in rows outside the kit -> RESIDUAL for every later kit retiring that stand-in). INVTRADE did; LF1_INVSTR_1 carries the six comment-only fixes.
- Rebuilt kits (run2.log): INVSTR_1 (k2+k3+k4 + INVTRADE comment fixes), CMANAGER_1 (test 0041cf2c rewritten), HITLOC_1, XMV_1 (>=0x900000, finishing), GIFT_1, NOHDR_1 (k9 k10 k11 k15 k16 incl. group-4 00446110), HITLOCS_1 (k12), BERSERK_1 (k13), SHOTDEF_1 (k14).
- NAME_FIXES to report: ?GameEventManager@NAnimationEvents@@3V?$CCountedPointer@VCManager@NAnimationEvents@@@@A -> ?PGameEventManager@... ; same Sound (Ego_d carved, one PDB). Rows 006f9ee0 006faa90 006fabf0 use the old.
- INVSTR_1 committed aad25ffef0; CMANAGER_1 17f2bf9f18 (main sed-fixed T::Set comments in stage). 0041cf2c = Codex.
- GOTCHA 2: never write old stand-in as `Class::member` in comments either (3b greps \bClass::member\b). hdrcmt.py now writes "`member` (made-up Class view)".
- ORACLE_EDITS: finish_lf1.py writes auto-re-candidates name fixes (catalog_standin otherwise).
- run4: HITLOC_1 (rebuilt w/ fixed comments), XMV_1, GIFT_1, NOHDR_1, HITLOCS_1, BERSERK_1, SHOTDEF_1, NOHDR_2 (004c74f0 00661ff0), BOSS_1 (007aed40).
- Probe pending: k19 007022e0 CTCQuestCard::IsVignette (compile slow / result unknown).
- Next candidates: w/cand_short.tsv (P1 tiny rows <0x900000): 007befa0 CanBeHitByMeleeStrike (NThingShot), 00810f00/10 CEventHitBase, 00640000..30 CViewBase, 007898f0, 0082fec0, 004c7a80/7ab0/7d90 CThing, 005fad30, 00749dc0.

## 2026-12-19 later
- Committed by main: NOHDR_2 (11f700f9e4), BOSS_1 (7db9e36a24; EXPECTED_MOVES hand-added split_unknown->split_fixable, accepted).
- GIFT_1 PASS (handed back). NOHDR_1 gating (run5). run6 queued: HITLOCS_1, VIEWBASE_1, DMGFX_1, THINGBANK_1, INVMAP_1.
- HITLOCS ruling: rule 3 pilot home 2 of 20 (pick-any home via anon-ns self-address helper, no header change, includers untouched).
  Attempt 3 (friend + field read) refused. proot CTCHitLocations.h restored to $T.
- DISPFADE_1 (004349e0, rule 3 pilot home 3 candidate) ready, NOT built: awaiting main's yes.
- finish_lf1.py body now states the actual move list.
- Disk: deleted _work/gate trees of landed kits (main asked).
- Group-2 seen (LF4): 008444a0->00661ee0 OnKicked; 00584fe3->005fad30 Close@CTCMapMenu; 2 rows->004349e0 IsLoading@CLoaderCalls.
- 07:05 run6 restarted: HITLOCS_1 (Flags line removed), VIEWBASE_1, THINGBANK_1, DMGFX_1 (+00838a30 IsVulnerableToMelee, 008444a0 full shared-header port), INVMAP_1 (+00584fe3), DISPFADE_1 (pilot 7; +00488a80/ab0, CDisplayEngine decl opt-in), SHOTDEF_2 (007befa0 +00857250), NOHDR_1 (6 rows; 006f90b0/c0 dropped -> rule 3 candidates, srcs in w/held_nohdr1).
- Probe dirs k25..k41 (k25 HITLOCS home, k26 VIEWBASE, k27 DMGFX, k28 THINGBANK, k29 INVMAP, k30 DISPFADE, k32 SHOTDEF2, k33 CPlayer binders, k34 00584fe3, k36/k41 008444a0, k38 00857250, k40 00838a30).
- Rule 3: ask main for a slot before any further pilot home (13 left after 7).
- GOTCHA: a rewritten behaviour test must print the catalog PassPattern (build_candidates.ps1), else vland FAIL.

## 2026-12-19 (later)
- THINGBANK_1 committed by main.
- HELD FOR CODEX (owner standing rule: Codex rows stay Codex's; plan5/RESERVED.tsv lane CODEX). Kits are ready in kits/:
  - DMGFX_1 (00661ee0, 00838a30, 008444a0)
  - INVMAP_1 (005fad30, 00584fe3)
  - DISPFADE_1 (004349e0 + 00488a80/ab0; its pilot slot 7 is freed)
  - SHOTDEF_2 (007befa0, 00857250)
- VIEWBASE_1 (option c):
  - Folded the real binder 0069e8f0 (GetCamera -> PeekWorld().GetCurrentRenderCamera(info), shared CWorld.h, RELOCATION_MATCH). Probe in k44/.
  - kits/LF1_VIEWBASE_1/POST_BUILD.sh adds the RESIDUAL_OK line and the table delete, and drops the residual LEFT lines. run_kits.sh now runs POST_BUILD.sh when it exists.
- RULE: run `reserved.py ADDR...` (address mode) before planning any kit. --kit mode on an unbuilt out dir prints RESERVED_OK trivially.
- run9: NOHDR_1, HITLOCS_1, EVTMGR_1, VIEWBASE_1.
- 07:5x: run9 was killed by the 30-minute background limit during HITLOCS. NOHDR_1 had passed by then and is committed.
  Now one detached driver (setsid nohup, pid 10816) writes kits/run14.log, in order: HITLOCS, EVTMGR, VIEWBASE, PROFVID, PMODE, SCROLLMAX, QFAIL, DMGFX, INVMAP, DISPFADE, SHOTDEF_2.
  GOTCHA: run long jobs detached; run_in_background stops them at 30 min.
- New kits:
  - PROFVID_1 (00548670 / 005486f0): probe k45.
  - PMODE_1 (006334f0 / 00633510): probe k46.
  - QFAIL_1 (004af280 / 006a73e0): probe k47.
  - SCROLLMAX_1 (0041cf2c + binder 0053eda0, fully ported onto the shared NUISystem headers, RELOCATION_MATCH): probe k48.
  - k49: 00810f60 / 00810f70 CIsHitEventHitByExplosion / Shot, in progress. proot EventFilters.h has the EXPLOSION opt-in.
- Codex kits are released back to LF1 (owner 07:30). The CX1 agent owns the other Codex items (CX1_owned.txt).
