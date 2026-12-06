# Agent BEH28 (2026-12-06): behaviour lane after BEH27 (worktree wt_BEH28 = HEAD 061edc849f)

Tools: BEH27's tools/ copied, paths repointed to agentBEH28 / wt_BEH28, claim tag BEH28; trksim2.sh also applies a run's DERIVED_TABLE_CHANGES.tsv;
new tools/callsites.py (retail `call <target>` sites -> containing catalog functions and their landed files). git disclosure as BEH22-27: naming_status
runs with the `nogit` shim; lcpre.sh drops the shim only for land_check's own read-only `git show`. I ran no git command myself. Every grade /
compile / land_check waited on $S/LANDING_IN_PROGRESS (the DEF22 landing at 21:05 held two of my steps until it cleared).

## Landing order (uTF and uTR are READY, independent of each other, both on HEAD 061edc849f; uWF is HELD)
1. runs/uTF -- scope 1: 0x006A8930 / 0x006A89E0 (the CThingFilter IsOfType callers) onto the shared headers; 0x006A89E0 respelt to
   ??RCThingFilter_IsPreferredFirePoint@@QBE_NABVCThing@@@Z (Ego_r + FableWin; was the made-up IsOccupiableOfType). RELOCATION_MATCH x2, tests PASS
   strict; pk 0 NEQ; GATE2 OK; land_check pre no-claim PASS. No header change. TABLE_CHANGES 2 deletes; relabel 1. EXPECTED_MOVES: 0x006A89E0 and
   0x0087C420 split_fixable -> agree_pdb (BEH27 NAME_FIXES 1-2 done). READY.
2. runs/uTR -- scope 3 (second half): 0x00411010 respelt to ??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@@Z (Ego_r + FableWin)
   as the explicit instantiation the landed twin 0x00411060 uses. Caller scan first: 49 retail call sites in 17 landed functions; the 17 HEAD
   objects (compiled in a scratch run) relocate only to the template spelling, so nothing splits and no caller is ported. RELOCATION_MATCH, test
   PASS strict; pk 0 NEQ; GATE2 OK; land_check pre no-claim PASS. No header change, no table line. EXPECTED_MOVES: 0x00411010 split_fixable ->
   agree_pdb. READY.
3. runs/uWF -- scope 2: HELD (README top). The 0x00415FD3 -> ?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z respell has five binders, not two:
   0x006FDD60, 0x0074BAA0 and 0x00957A20 also relocate to the made-up spelling but have no table line. 0x00415FD3, 0x00702C60, 0x0096F570 and
   0x006FDD60 grade RELOCATION_MATCH + PASS strict; 0x0074BAA0 / 0x00957A20 are row-local models strict headers rejects (HEADER_POLICY), so they
   need full ports first (0x00957A20 also needs its own self respell to ?UpdateEmote@CAIStateGroupBehaviourBase@@IAE_NXZ). Header
   CMainGameComponent.h add-only `_CONVERTWFTOSECONDS` (hdrcheck2 default + 45 macros =same; ppid 1,645 includers 0 differ) goes with it.
Each READY run's RESULTS.tsv carries ACCEPT for every row; uWF's carries HOLD for all six.
Base check: worktree 061edc849f predates the DEF22 landing (21:05); cmp of the main repo's CMainGameComponent.h, CPersistContext.h, CThing.h,
CTCSinglePersonOccupiable.h and all nine orig/ sources against the worktree: identical. DERIVED_TABLE_CHANGES.tsv (uTF, uWF) is my own hand-written
prediction of the NF501 witness pass (not witness501s output), used only for the EXPECTED_MOVES measurement.

## T3 lines a run ports
None: holds.py / land_check's holds stage finds no T3 line naming any row of uTF, uWF or uTR. nf437 line 3086 (scope 4) not started: no change.

## Recipe notes
- 0x006A8930: returning `owned->GetPOwner() == Sleeper` folds to `sub ; neg ; sbb`; retail's `xor edx,edx ; sete dl ; mov al,dl` needs the owner in a
  named local first (as the old local model had it). CTCOwnedEntity.h needs FABLE_RETAIL_CINTELLIGENTPOINTER defined before CThing.h (the packed
  pointer; without it the POwner +0x0D assert fails). CThingFirePointFilters.h needs FABLE_RETAIL_STLP_REMOVE_COPY_IF (std::unary_negate), as its
  binder 0x0095DB90 defines.
- 0x00702C60 / 0x0096F570: a static member reached through an object expression (`PeekComponent().ConvertWFToSeconds(..)`,
  `GetWorld().GetFrame()`) still calls the getter with its result unused, exactly retail's bytes. CAIStateGroupBase::GetWorld is reachable through
  FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD alone. The seed-form random is GFRandom.h's inline GFRandom(range, GetPWorldSeed()). All three
  trials matched on the first compile.
- Scan every retail caller of a respelt address (tools/callsites.py), not only the table's binders: 0x00415FD3 had three landed callers the
  table never recorded (NF501 gap).
- 0x00415FD3: a __fastcall static with one float puts the float on the stack (`ret 4`, ecx unread), which is why the old model needed __stdcall.

## Headers touched
Mine: engine/CMainGameComponent.h (named in my set; not in BRIEF_DEF22's set). Used read-only, unchanged: CThing.h (no macro added),
CTCSinglePersonOccupiable.h, CTCOwnedEntity.h, CThingFirePointFilters.h, CThingObject.h, CAIStateGroup*.h, CTCTalk.h, CWorld.h, CPersistContext.h.

## Not reached / held (HELD.tsv)
uWF (six rows, above). 0x00833010 SetNewBrain (binds three more made-up callee spellings, among them 0x004C7AA0 whose own self is made up: a bigger unit), 0x00849700 /
0x00849380 (large shop ports), so 0x004C7A70 stays split on four binders (these three and 0x00702C60, held with uWF); scope 4 (T3 nf437 six rows, the behaviour pool rows) not started for context.

RULINGS_NEEDED.tsv: 1 (uWF: may the two local-model binders land respelt in place, non-strict, or must they be ported first). HEADER_REQUESTS.tsv: none. NAME_FIXES.tsv: 4 (the 0x00415FD3 and 0x00957A20 selves, drafted in the held uWF; two binding fixes in the held 0x00833010 / 0x0083C800 rows: 0x008018B0 -> ?Clear@CTCIdleScheduler@@QAEXXZ, 0x004C7A00 ->
?GetPlayerManager@CThing@@IAEAAVCPlayerManager@@XZ, both Ego_r + FableWin). DESCRIPTIVE_NAMES.tsv:
none (every name is in Ego_r + FableWin).
uWF non-strict grade of 0x0074BAA0 / 0x00957A20: RELOCATION_MATCH + PASS (logs/vland_sh0.log), so a "respell in place" ruling makes uWF landable as is (land_check pre would need a rerun on six rows).
Cleanup: lvw_*, lc/, trk/rec.json, shadow and the trial scratch deleted at hand-back (tools/headrec.sh rebuilds rec.json).
