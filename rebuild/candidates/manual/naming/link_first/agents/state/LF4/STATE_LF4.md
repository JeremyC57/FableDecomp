# STATE_LF4 (link-first producer LF4: group 2 wrong bindings < 0x00900000), started 2026-12-19 06:45
List: $S/p9_lf4/g2_lf4.tsv (1,092). join.tsv = list + tracker spelling + bindings + link_chunk handoff name/status.
w/cmp.tsv = bound copy vs retail target bytes (relocs masked): pickany SAME 552 / DIFF 311; strong SAME 70 / DIFF 306.
Tools (tools/): mk_lf4.sh / finish_lf4.py / post_gate.sh / run_kits.sh adapted from LF1 (FABLE_PENDING=pending/2026-12-19_lf4,
  lane letter C, META basis per address); cmpcopy.py (above). mkkit.py = new-row kits only. grade.sh needs $MC (unset): unused.
Findings:
- Wrong binding fix = target row takes the caller spelling. If the target becomes strong and other rows emit pick-any copies -> gate 6b clash.
  Routes: rule 4 decl edit in copy rows, or the pick-any home form (template<> inline + address-of scaffolding helper, LF2_CRATE_1 h0848, queued db6bdcff86).
- CCountedPointer<T>::Reset family: landed form 0x00BB64A0 (strong explicit specialization, RESET_CAMERA_DECL).

## Kits
- LF4_BOASTUI_1 (0x0056A860, 0x0056A880): GATES_PASS at d6a50f558d, handed back, committed+queued by main. Rule 3 pilot homes 8-9 (main counted them).
- LF4_PICKANY_1 (0x007660C0, 0x00766050, 0x00702280, 0x00639B70, 0x0048DA30): pilot homes 10-14 of 20 (main allotted 10-15).
  Sources kits/LF4_PICKANY_1/src; run log kits/run2.log; gate log gate/LF4_PICKANY_1.log. (LF4_AUGMENT_1 dir = superseded, folded in.)
- Kit pipeline: tools/run_kits.sh KIT (mk_lf4.sh build -> reserved -> finish_lf4.py README -> gd_gate.sh -> post_gate.sh). Kit dir needs
  KIT.tsv (respell_batch format), src/<addr>.cpp (+ _test.cpp), META.json (title, header, evidence{}, notes[], link, body).

## Coordinator ruling 2026-12-19 (main)
- inline+scaffolding (r16 pick-any home) = home change = rule 3 pilot. Only slots 10-15 are mine; do no more of that shape until the owner rules.
  Pending homes of that shape: PICKANY_HOMES_PENDING.tsv (323 lines, noref copies, the copy bytes are SAME as retail; comdat_cmp still has to be run
  per copy). Caution: lines whose only "copy" is the target row itself (e.g. 00666d10, 004498c0, 004c12d0) are probe-stale; recheck at head.
- Work instead on: the target taking the real spelling without a home change, caller respells, rule 4 declaration edits.

## Findings (group 2 survey, w/defref2.tsv)
- coff.tsv R lines are only for UNDEFINED targets; whether a copy is referenced must be read from the objects (done in defref2.tsv).
- Copies: noref (inlined + emitted unreferenced) 583; allref 183; mixed 127; >12 definers 57.
- allref looked like rule 4 material, but the two I checked are same-TU strong copies that the copy row needs for expansion
  (0x005C150B carries IsSameItemTypeAsDefIndex 0x005BC450; 0x004A3740 carries SetGuildSealRecallPos 0x0049C9B0, both expanded and called).
  A declaration edit would change the leaf, so those need an Option S thin row (a rule 3 home change too). Check each allref copy's source for the
  "same-TU callees" comment before you plan a declaration edit.
- 0x007E0670 SetSprinting: its copy sits in a local class model in 0x007E0750 (no shared header member), so a home would need a mirrored model. Skipped.
- LF4_PICKANY_1: GATES_PASS at 13a2acfcc4 with 2 rows (0x00639B70, 0x0048DA30) = pilot homes 10-11; handed back. respell_batch LEFT 0x007660C0 / 0x00766050
  (OBJEQ_RENAME fails: the port drops HEAD's row-local strong GetSubDef stand-in body; needs a port-proof route) and 0x00702280 (header policy: local CQuestCardDef
  view while engine/CQuestCardDef.h exists). Pilot slots 12-15 unused.
- Coordinator ruling 2026-12-19: route A for templates (explicit instantiation of a body already in the shared header) is NOT a home change.
  Conditions: every copy IDENTICAL, one pick-any group in strongdef, 0 LNK2005, no new pk_all NEQ. Where a copy differs, use route B
  (strong specialization + DECL_ONLY opt-in in each copy row, leaf unchanged) or hold the item with its residue.
- LF4_CPRESET_1 (route A): Reset<T> 0x00695A00 / 0x006D6260 / 0x008AB230, building and gating (kits/run3.log). Probes in k6.
  Next Reset items: 0x00863090 (deleter 0x0073CC90 still stand-in Destroy_0073cc90 / FreeSelf; needs DeleteData named first), 0x00403E40 (route B: 2 of 3
  copies are 62-byte DIFFERENT), 0x007222F0 / 0x006E2710 (nested-class T: use the shared class headers), 0x00618660 (T = vector<unsigned __int64>, 2 copies).
  Other template families in OPTION_S_PENDING / PICKANY_HOMES_PENDING: vector push_back, DeleteData<T> (0x0050CDD0..), GetAllThings / GetPBestThing etc.

## 07:30 owner ruling: Codex reservations released (CORRECTED: they go to CX1, $S/p7_inflight/CX1_owned.txt, now a pause file; not LF4's)
- 111 group-2 items < 0x900000 previously skipped as Codex rows are now LF4's: `w/codex_released.tsv` (rank.tsv columns).
  57 W_nonrow_copy_pickany + 15 alias/pickany (pilot-home shape: rule 3, waits for the owner's ruling after 20), 34 W_nonrow_copy_strong + 4
  alias/strong (mostly made-up STL helper spellings: uninitialized_copy / fill_n / copy_backward / find instances that need template route A/B),
  1 mixed. To triage after LF4_PICKANY_2.
- LF4_PICKANY_1 landed (264424d5c2): pilot homes 10-11 landed.

## 07:40 kits in flight
- LF4_CPRESET_1: 2 rows (0x00695A00, 0x006D6260). 0x008AB230 dropped at build (respell_batch LEFT: its explicit instantiation also emits
  ReleaseData<CScriptGameResourceObjectScriptedThingBase>, NEQ while retail 0x007E70E0 binds another spelling; waits for 0x007E70E0's fix).
  First gate stopped at step 8 (006d6260 -> catalog_standin: the auto-re-candidates name was CCountedPointer_006d6210::Reset); fixed with
  ORACLE_EDITS (kits/<KIT>/ORACLE_EDITS.in, finish_lf4.py now merges hand lines for template names). Regate queued (kits/run4.log).
- LF4_PICKANY_2 (rule 3 pilot homes 12-15): 0x007331E0 CTCCombat::IsBlocking, 0x004C7930 CThing::IsLevelLess, 0x007E0670
  CTCHeroSpecialMovement::SetSprinting (header opt-in FABLE_RETAIL_CTCHEROSPECIALMOVEMENT_SETSPRINTING, hdr/CTCHeroSpecialMovement.patch),
  0x006CF900 CTCWife::IsInLoveWithHero. Builds after the CPRESET regate (k8/chain.sh).
- LF4_CPRESET_2 (route A): 0x007222F0 Reset<CTCAppearanceMorphBase::CMeshMorphSet>, 0x00618660 Reset<vector<unsigned __int64>>. Prepped.
- LF4_DELDATA_1 (route A): 20 CCountedPointer<T>::DeleteData file-record deleters (0x0050CDD0..0x0050D230, 0x00822BF0..0x00822EA0). Prepped.
- Probe stale: 0x006E2710 already defines its PDB spelling at HEAD (removed from PICKANY_HOMES_PENDING).
- Route A candidate, not kitted: 0x004121D0 vector<ETutorialCategory>::push_back (RELOCATION_MATCH, IDENTICAL vs 0x0040B790) but the
  instantiation emits 16 more STL pick-any COMDATs (_M_insert_overflow etc.); pk_all may count them NEQ. Try in a separate kit.
- Held: 0x00403E40 Reset<NGameText::CDataBank> (route B: 2 of 3 copies 62-byte DIFFERENT; needs a header opt-in declaring the strong
  specialization in each copy row). 0x00863090 (deleter 0x0073CC90 not yet on its DeleteData spelling).
- Follow-ups from PICKANY_1: 0x007660C0 / 0x00766050 CTCObjectAugmentations (OBJEQ_RENAME: port drops HEAD's row-local GetSubDef body);
  0x00702280 CTCQuestCard::IsCore (header policy: should move onto engine/CQuestCardDef.h first).
- Probe root: p9_lf4/proot = symlinks into wt_lf4 with patched headers copied in (never edit wt_lf4 while a kit builds there).
- LF4_YESNO_1: 0x00633670 -> ?UninitModeYesNoQuestion@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z (LF1 report via main; the mode table
  0x0121AF20 references it unresolved). Probe RELOCATION_MATCH. Queued after DELDATA_1 (kits/run6.log).
- Queue: run4 (CPRESET_1 regate -> PICKANY_2), run5 (CPRESET_2, DELDATA_1), run6 (YESNO_1).
- 07:58 PICKANY_2 rebuilt without the header edit: slot 14 is now 0x00548690 CUserProfileManager::IsCameraResetting. 0x007E0670 held
  (held/007e0670/: its header opt-in reaches includer 0x00651B04, whose // Flags: line differs from the catalog CompilerFlags).
  All four rows keep their HEAD tests (new tests on retail class names gain header-policy warnings).
- CPRESET_2 trimmed to 0x00618660; 0x007222F0 held (OBJEQ_RENAME FAIL with the full CTCAppearanceMorphBase.h include set).
- 0x008AB230 Reset<CScriptGameResourceObjectScriptedThingBase>: comes back once 0x007E70E0 (ReleaseData) is fixed.

# ===================== STOP HAND-OFF (owner order 2026-12-19 08:00) =====================
Everything below supersedes the running notes above where they differ. Kit sources: $S/p9_lf4/kits/<KIT>/ (KIT.tsv, META.json, src/,
optional ORACLE_EDITS.in / HDRS.txt); built kits: $S/codex_review/kits/<KIT>/. Build + gate: `bash tools/run_kits.sh KIT` (mk_lf4 -> reserved
-> finish_lf4 -> gd_gate -> post_gate). Probe a single row: `PROOT=$S/p9_lf4/proot bash tools/try.sh ABS_SRC 0xADDR LEN LEAFSUB`
(proot = symlink mirror of wt_lf4, so probes never touch wt_lf4 while a kit builds there; copy a header in for a header-edit probe).

## Kits
- LF4_BOASTUI_1: GATES_PASS, landed (pilot homes 8-9: 0x0056A860 RequestActivate, 0x0056A880 Deactivate).
- LF4_PICKANY_1: GATES_PASS, landed 264424d5c2 (pilot homes 10-11: 0x00639B70 IsDrawing, 0x0048DA30 IsOpen).
- LF4_CPRESET_1: GATES_PASS at 0c86322494, committed and queued by main (0x00695A00, 0x006D6260 Reset<T>, route A; ORACLE_EDITS for 006d6260).
- LF4_CPRESET_2: path kits/LF4_CPRESET_2, out codex_review/kits/LF4_CPRESET_2. 1 row: 0x00618660 Reset<vector<unsigned __int64>> (route A).
  Status: gd_gate was running at the stop (step 6b, started 07:55, ~10 min); run_kits loop killed, so post_gate did NOT run.
  Next: if gate/LF4_CPRESET_2.log ends KIT_LF4_CPRESET_2_GATES_PASS, run `tools/post_gate.sh LF4_CPRESET_2 kits/LF4_CPRESET_2` and hand
  back; otherwise rerun `bash tools/run_kits.sh LF4_CPRESET_2`. META/KIT already trimmed to the one row.
- LF4_PICKANY_2 (planned, not built in its current form): rule 3 pilot homes 12-15 of 20 = 0x007331E0 CTCCombat::IsBlocking,
  0x004C7930 CThing::IsLevelLess, 0x00548690 CUserProfileManager::IsCameraResetting (slot 14, swapped in for 0x007E0670), 0x006CF900
  CTCWife::IsInLoveWithHero. All probes MATCH/RELOCATION_MATCH, every copy comdat_cmp IDENTICAL, 0 absolute retail refs, no header change,
  HEAD tests kept. First build (with 0x007E0670) failed the --headers proof (see 0x00651B04). Next: `bash tools/run_kits.sh LF4_PICKANY_2`.
- LF4_DELDATA_1 (planned, not built): 20 CCountedPointer<T>::DeleteData file-record deleters, route A (not rule 3):
  0x0050CDD0 0x0050CDE0 0x0050CEB0 0x0050CEC0 0x0050CF90 0x0050CFA0 0x0050D030 0x0050D040 0x0050D0A0 0x0050D120 0x0050D180 0x0050D230
  0x00822BF0 0x00822C00 0x00822CA0 0x00822CB0 0x00822D10 0x00822D90 0x00822E60 0x00822EA0. All FableWin names (0x0050CFA0 also Ego_r),
  all probes RELOCATION_MATCH (8 bytes), all copies IDENTICAL, probe objects define DeleteData<T> only (k10/). 9 take T from
  engine/CFileFormatBrush.h, 11 declare an empty T (no header holds them). Main: keep every file < 400 KB; split in two if the gate log or
  kit goes past that. Next: `bash tools/run_kits.sh LF4_DELDATA_1`.
- LF4_YESNO_1 (planned, not built): 0x00633670 -> ?UninitModeYesNoQuestion@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z (LF1 report;
  mode table 0x0121AF20 references it unresolved). Probe RELOCATION_MATCH (k12/). HEAD test respelled. reserved.py: free.
- LF4_SPRINT_1 (next kit after the above; main reserved pilot slot 18): 0x007E0670 ?SetSprinting@CTCHeroSpecialMovement@@QAEX_N@Z pick-any
  home + header opt-in FABLE_RETAIL_CTCHEROSPECIALMOVEMENT_SETSPRINTING (patch hdr/CTCHeroSpecialMovement.patch, HDRS.txt line
  `CTCHeroSpecialMovement`) + the 0x00651B04 comment fix. Held sources: held/007e0670/007e0670.cpp (row), held/007e0670/007e0670_test.cpp
  (do NOT use: gains a header-policy warning; keep the HEAD test), held/007e0670/src/00651b04.cpp (Flags-line fix). Probe RELOCATION_MATCH,
  comdat_cmp IDENTICAL vs 0x007E0750, 0 absolute refs, call site 0x0062C499. To build: mkdir kits/LF4_SPRINT_1/src, copy the two .cpp,
  KIT.tsv one row (007e0670 ... ?SetSprinting@CTCHeroSpecialMovement@@QAEX_N@Z), HDRS.txt, META with "rule 3 pilot home 18 of 20".

## 0x00651B04 Flags-line finding (blocks any header kit reaching it)
- Row line `// Flags: none (size TU: ...)`; catalog has no CompilerFlags. respell_batch normalize_comments (regex `^// Flags:[ \t]*(.*?)`)
  takes the whole rest of the line; _flagstrip only drops none/(none)//O2//Oy//W3, so "(size TU:..." reads as flags -> "differs: hand".
  Both sides mean no flags; no flag-set rebuild needed. Fix = comment-only: `// Flags: none` + a separate `// Size TU: ...` line.
- Same form in 4 more landed rows: 0x00A60D40 (CChecksumCacheFile_Open), 0x005DCC00 (CAnimationSet_GetRandomAnim), 0x00B68DA0
  (CEngineLandscapeRenderer_RenderSortedPatches), 0x007BDE31 (CTCShotDefinitionFireballSpell_OnCollision; line reads `// Flags...`).
- Tool fix idea (main logged it): in respell_batch read only the first token of the Flags value, or cut it at "(".

## Holds (with attempts)
- 0x007E0670: see LF4_SPRINT_1 (blocked only by 0x00651B04's comment; slot 18).
- 0x008AB230 Reset<CScriptGameResourceObjectScriptedThingBase>: CPRESET_1 build LEFT; the instantiation also emits ReleaseData<T> pick-any,
  NEQ while retail 0x007E70E0 binds another spelling. Comes back after 0x007E70E0's own fix.
- 0x007222F0 Reset<CTCAppearanceMorphBase::CMeshMorphSet>: CPRESET_2 build LEFT, OBJEQ_RENAME FAIL (the nested T needs the full
  CTCAppearanceMorphBase.h include set; object has more sections than HEAD). Probe RELOCATION_MATCH, copies 0x007222B0/0x00728000 IDENTICAL
  (k9/007222f0.cpp). Only route-A row so far to fail on the include set (main wants the count if more do).
- 0x00403E40 Reset<NGameText::CDataBank>: route B needed (2 of 3 copies 62-byte DIFFERENT); needs a header opt-in declaring the strong
  specialization in each copy row. Not attempted.
- 0x00863090 Reset<CAnimEntryLite>: deleter 0x0073CC90 not yet on its DeleteData spelling.
- 0x007660C0 / 0x00766050 CTCObjectAugmentations: OBJEQ_RENAME (port drops HEAD's row-local GetSubDef body). 0x00702280 CTCQuestCard::IsCore:
  header policy, move it onto engine/CQuestCardDef.h first.
- 0x00698B20 CGameCameraManager::PlayCameraSoundThroughObservedThing: copy 0x00698B50 calls an anonymous-namespace free function, so a home
  in another TU would reloc a different ?A0x symbol; not attempted.
- 0x004121D0 vector<ETutorialCategory>::push_back: route A probe RELOCATION_MATCH, IDENTICAL vs 0x0040B790 (k11/), but the instantiation
  emits 16 more STL pick-any COMDATs; untried at the gate (pk_all may count NEQ).
- 0x006E2710: probe stale, already correct at HEAD.

## Pilot slots
- 8-9 BOASTUI_1, 10-11 PICKANY_1 (landed); 12-15 PICKANY_2 (0x007331E0, 0x004C7930, 0x00548690, 0x006CF900; recorded by main);
  18 reserved for 0x007E0670 (LF4_SPRINT_1). The owner rules on the remaining ~770 pick-any homes after all 20 land.

## Survey files
- PICKANY_HOMES_PENDING.tsv (319 lines after removing taken/stale ones; columns address,status,copies_same_as_retail,copies(obj:sel:ref),
  n_landed_callers,spelling,handoff): candidate pick-any homes (rule 3). Backup before trimming: k8/pp.bak.
- OPTION_S_PENDING.tsv (180 lines; allref copies). Template lines there go to route A/B: the DeleteData family is in LF4_DELDATA_1; vector /
  map / GetDef / GetAllThings instances remain (route A needs each instantiation's extra COMDATs checked).
- w/rank.tsv, w/cmp.tsv, w/defref2.tsv: the group-2 ranking and copy referencedness. w/codex_released.tsv: the 111 Codex items, now CX1's
  (not LF4's).

## Only-in-head notes
- finish_lf4.py's oracle-name regex skips template names; add hand lines in kits/<KIT>/ORACLE_EDITS.in (address<TAB>name<TAB>old<TAB>new).
  Without it a kit whose auto-re-candidates name holds a hex stand-in stops at gate step 8 (catalog_standin).
- Rows whose HEAD file name / oracle name are stand-ins: 0x007331E0 file is GetCanItemBeQuickAssigned_..._007331e0.cpp (finish fixes the
  oracle name; the file rename is left to main).
- New tests on retail class names gain SHARED_HEADER_AVAILABLE warnings; keep HEAD tests in respell kits.
- An explicit template instantiation emits every inline member it uses (ReleaseData, CCPPointerInfo ctor, STL helpers): check the probe
  object's defined externals (k10 one-liner with pk_all.coff) before kitting.
- INFLIGHT at stop: only LF4_CPRESET_2 (0x00618660 + copies 0x00606300, 0x006174F0); planned kits released (old list: k8/inflight_before_stop.txt).
- 08:04 LF4_CPRESET_2: KIT_LF4_CPRESET_2_GATES_PASS at 259531cf8d, post_gate run (README/log refreshed). Moves 1 expected 1, pk_all NEQ 0,
  LNK2005 0. Note: its ORACLE_EDITS.tsv still carries the 0x007222F0 name line (CCountedPointer_007222b0::Reset -> CCountedPointer<
  CTCAppearanceMorphBase::CMeshMorphSet>::Reset) written before the row was dropped; it was gated that way and the name is correct, but
  the row is not in the kit. Main may keep or strip it. Awaiting main's check; INFLIGHT keeps its three addresses until then.
