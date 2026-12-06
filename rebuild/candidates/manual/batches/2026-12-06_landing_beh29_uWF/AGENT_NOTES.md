# Agent BEH29 (2026-12-06): behaviour lane after BEH28 (worktree wt_BEH29 = HEAD 712c26e952)

Tools: BEH28's tools/ copied, repointed to agentBEH29 / wt_BEH29, claim tag BEH29. New: gsub.sh (vland on a subset of a run, strict or non-strict, the run's
own HEADERS/ overlay), post2.sh (SELF_SYMBOLS + pk_all + vtgate2 + xcheck relocation symbols per run), ck.sh (clang pre-check with the VC7.1 CRT
includes), comb.sh (a combined run for cumulative trksim2 moves), lcnc.sh (the no-claim land_check pre alone). land_check_noclaim.py (my copy) takes
T3PORT="<addr>:<source> ..." to skip only the T3 lines a run itself ports (they are listed below). git disclosure as BEH22-28: naming_status runs with
the `nogit` shim; lcpre.sh / lcnc.sh drop the shim only for land_check's own read-only `git show`. I ran no git command. Every grade / compile /
land_check / tracker call waited on $S/LANDING_IN_PROGRESS (a landing at 21:46 held one step until it cleared).

## Landing order (all four READY; each run's RESULTS.tsv carries ACCEPT for every row)
1. **runs/uWF** -- scope 1, BEH28's held unit re-measured at HEAD under the landing_beh28_uTF ruling: 0x00415FD3 -> ?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z
   with all five binders. 0x00415FD3 / 0x00702C60 / 0x0096F570 / 0x006FDD60 RELOCATION_MATCH + PASS strict; 0x0074BAA0 / 0x00957A20 the ruled R522-7
   renames, RELOCATION_MATCH + PASS non-strict = HEAD's grade (diff = the callee declaration -> CMainGameComponent.h include + the call's spelling only).
   pk 0 NEQ x6; GATE2 OK x6; land_check pre (no-claim) PASS on all six; hdrcheck2 =same (45 macros), ppid 1,645 / 0 differ. **Change from BEH28's
   draft:** TABLE_CHANGES now deletes two lines, not three -- BEH28's delete of `?GetDisplayEngine@CThing@@QBEPAVCDisplayEngine@@XZ -> 0x004C7A70`
   was wrong alone (0x0083B9F0, 0x0083BE50, 0x0083D100 still emit it); it moves to uDD. EXPECTED_MOVES: 0x00415FD3 split_unknown -> agree_pdb.
2. **runs/uDD** (after uWF) -- 0x0083BE50 / 0x0083B9F0 / 0x0083D100 DrawIsDrawable ported (the BEH27 0x0083B3B0 twin recipe), RELOCATION_MATCH + PASS
   strict x3, with that delete. Headers: add-only CThingHolySite.h `_DRAWISDRAWABLE`, CThingMarker.h `_DRAWISDRAWABLE`. EXPECTED_MOVES: none.
3. **runs/uSB** (independent) -- scope 2: 0x00833010 SetNewBrain full port (strict), 0x004C7AA0 self respell ?GetDisplayEngine@@YAPAVCDisplayEngine@@XZ ->
   ?GetWorld@CThing@@IAEAAVCWorld@@XZ (strict; relabel _global -> CThing), 0x0083C800 + 0x0083CA90 in-place GetPlayerManager rebinds (R522-7, the NF442
   form; non-strict = HEAD). The 0x004C7A00 caller scan found 0x0083CA90 emitting the same made-up spelling as 0x0083C800 (no table line of its own).
   TABLE_CHANGES 5 deletes. EXPECTED_MOVES: 0x004C7A00, 0x008018B0 split_fixable -> agree_pdb. Needs the two T3 lines below closed or skipped.
4. **runs/uUE** (after uWF; base HEAD + uWF) -- scope 3a: 0x00957A20 UpdateEmote full port + self respell to ?UpdateEmote@CAIStateGroupBehaviourBase@@IAE_NXZ,
   RELOCATION_MATCH + PASS strict. Header: CAIStateGroupBehaviourBase.h add-only `_UPDATEEMOTE` with its ten static asserts pinned AT their old lines.
   EXPECTED_MOVES: 0x00957A20 split_fixable -> agree_pdb. land_check pre (no-claim) passes screen / holds / results and stops at stale on its
   orig/ alone (uWF's row): re-run it once uWF has landed.
Cumulative trksim2 (uWF + uDD + uSB + uUE at HEAD): exactly 0x00415FD3, 0x004C7A00, 0x008018B0, 0x00957A20 -> agree_pdb.

Base check (after the 21:46 landing): the main repo's CMainGameComponent.h, CThingHolySite.h, CThingMarker.h, CAIStateGroupBehaviourBase.h, CThing.h,
CThingAICreature.h, CThingManager.h, CAIBrain.h, CTCIdleScheduler.h, CThingSwitch.h and all 13 orig/ sources of uWF / uDD / uSB equal the worktree's;
T3_PORT_QUEUE.tsv equal. reloc_bindings.tsv differs by 7 lines, none naming a target of these runs; all 8 TABLE_CHANGES deletes are still present there.
**R522-7 by analogy (coordinator may object):** 0x0083C800 / 0x0083CA90 (uSB) land non-strict as in-place callee rebinds, by analogy with the uWF ruling
(name/access/qualifier-only diff, HEAD's grade, full ports queued in HELD.tsv) and the NF442 rebind each row already carries; strict headers would
need full CThingSwitch.h ports. If that is not acceptable, uSB lands without them only if its fifth delete is also dropped (0x004C7A00 then stays split).
ppcheck: not applicable -- it checks a new Alloc row's ctor / leaf declarations; no row here is a new Alloc (every row is a landed row re-landed).
Each uSB/uDD/uUE row's leaf and pk were checked by post2.sh instead.

## T3 lines a run ports
- uSB: **nf296 line 355** (0x008018B0, "Left: 0x00833010 (skipped-held)": the 0x00833010 port binds ?Clear@CTCIdleScheduler@@QAEXXZ; may close) and
  **nf314 line 1257** (0x004C7AA0 census FREE / WRONGCLS: the self leaves the free stand-in; 0x004C7AA0 itself stays split on two binders, so whether
  the line closes is the coordinator's call). runs/uSB/T3_PORTED.tsv. The real land_check holds on them until they are closed or skipped.
- uWF, uDD, uUE: none (holds: no T3 line names their rows). nf437 line 3086 (scope 4): not started, no change.

## Recipe notes
- Scan every caller of an address whose made-up binder line a run deletes (callsites.py + a source grep of each landed caller), not only the line's
  witness: the table keeps one witness per pair, and here two pairs had unrecorded emitters (0x004C7A70 x3, 0x004C7A00 x1).
- 0x00833010: CThing.h's member GetThingManager() (FABLE_RETAIL_CTHING_GETTHINGMANAGER) keeps retail's early `mov ebx,[0x013B8A1C]` as the tuned free
  helper did; GetTC<CTCIdleScheduler> under GETTC_EXPANDED gives the in-place presence test; CAIBrain's ctor needs FABLE_RETAIL_CAIBRAIN_CTOR_PASS23.
  First compile matched.
- 0x00957A20 = the 0x0096F570 recipe plus GFFloatRandom.h; CAIStateGroupBehaviourBase.h's retail branch needs FABLE_RETAIL_CTCPERCEIVETHING(_AWARENESS).
  First compile matched.
- A header opt-in that moves unpinned FABLE_STATIC_ASSERT lines changes every includer's typedef names: pin them first (uUE).

## Headers touched (all in my set; none in BRIEF_DEF23's)
engine/CMainGameComponent.h (uWF, BEH28's opt-in, unchanged; also carried in uUE's overlay as the base), engine/CThingHolySite.h + engine/CThingMarker.h
(uDD), engine/CAIStateGroupBehaviourBase.h (uUE). Used read-only, unchanged: CThing.h (no macro added), CThingAICreature.h, CThingManager.h, CAIBrain.h,
CTCIdleScheduler.h, CThingSwitch.h, CThingVillage.h pattern, CAIStateGroupBase.h, CTCTalk.h, CWorld.h, GFRandom.h, GFFloatRandom.h.

## Not reached / held (HELD.tsv)
0x0074BAA0 full port (scope 3b: CTCCreatureGenerator.h's retail-layout branch; not started for context); 0x00957B80 (0x00957A20's other, made-up
binder, no table line, found by the uUE call-site scan); 0x00661ED0 / 0x00834760 (0x004C7AA0's last made-up
binders); 0x00849700 / 0x00849380 (0x004C7A70's last); scope 4 (nf437 six rows, the behaviour pool) not started. Debt: 0x0083C800 / 0x0083CA90 stay
row-local CThingSwitch models (in-place rebinds only).
RULINGS_NEEDED.tsv: none. HEADER_REQUESTS.tsv: none. DESCRIPTIVE_NAMES.tsv: none (every name is in Ego_r + FableWin; IsEditorActive is FableWin only, one
PDB, already landed so). NAME_FIXES.tsv: 8 lines (6 done in these runs; 2 open: 0x004C7AA0's binders 0x00661ED0 / 0x00834760, 0x00957A20's binder 0x00957B80).
Cleanup: lvw_*, lc/, trk/rec.json, combined runs and the tracker scratch deleted (tools/headrec.sh rebuilds rec.json). Workspace 2 MB.
