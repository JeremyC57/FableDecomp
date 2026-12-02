# C03 (wfr3 closure pool, porter W3C03): notes

## Predecessor
The stopped predecessor left only `tools/` (C01's toolset, retargeted to C03), `work/addrs.txt` and `work/binders.txt`: no LOCKS.txt, drafts,
graded rows or batch files. Nothing graded needed re-checking; every unit was screened and probed again at the current HEAD
(tracker base `lwr2/post_trk/trk/after.json` for the screen; my own same-tree base for the dry run).

## Result
- 36 units: **6 ported**, 22 header_lane, 8 held, 0 not_naming (VERDICTS.tsv; one reason each).
- One land_scripted run dir, `batches/C03/`, with 6 rows: 00718a00 00b23170 008c2490 0096c9a0 00b91f50 00b936e0.
- u2 (binder 0x007222F0) was graded in the batch and then **left it**: the emitter census (below) found two landed objects that emit the
  pick-any Reset<CMeshMorphSet>, and the link with them gains 2 LNK2005 on the strong specialization. It is header_lane now (FOLLOWUPS.tsv);
  its draft and 7-row evidence are kept in `held/007222f0/` (rows/, orig/, evidence/, relabel.tsv, removed_lines.txt).
- Tracker dry run for the 6 rows (base and new from the same tree in one session, REPO_STABLE stamp equal; the batch applied through
  apply_tables): agree_pdb 32863 -> 32872, split_fixable 3654 -> 3645. **9 SPLIT_CLOSED, exactly the 9 lines of EXPECTED_MOVES.tsv, and
  nothing else**: 0 new splits, 0 narrowings (evidence/trkdiff_C03.txt, trk_counts.txt).
  - The first run (7 rows) gave 10 closures and 1 narrowing (0x007222F0 4 -> 3, dropped from EXPECTED_MOVES under R513-2); its diff is
    held/007222f0/evidence/trkdiff_C03_7rows.txt. EXPECTED_MOVES.tsv was cut to 9 lines before the 6-row run.
- Closures: the 6 pool targets 0x007180B0, 0x00B230E0, 0x008C3810, 0x0096C820, 0x00B308E0 and 0x00B8FE60, plus 3 binder selves:
  0x00718A00, 0x00B23170 and 0x0096C9A0.

## Routes
- **u1, u3 (CCountedPointer family; u2 drafted the same way, now header_lane):** each binder ports onto engine/CCountedPointer.h. The stored deleter now binds the target's
  PDB `DeleteData`, and the binder's own stand-in self moves to its PDB spelling.
  - u1 is the explicit instantiation of the (T*) ctor. It uses the FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS view (no libcp
    `.drectve` line) and FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY.
  - u3 is the explicit instantiation of Reset over the CPSCSplineBase NO_CONTAINERS view.
  - u2 (not in the batch): probe 1, an explicit instantiation of the default Reset, gained `ReleaseData<CMeshMorphSet>` reading NEQ at
    0x0071E8A0 (NF559-1). Probe 2, a strong explicit specialization (the landed 0x00BB64A0 form, RESET_CAMERA_DECL), passed vland, pk and
    the 7-row link, but it is a NoDuplicates COMDAT, and the landed 0x007222B0 (`template class CCountedPointer<...CMeshMorphSet>;`) and
    0x00728000 emit the pick-any Reset (EQ at 0x007222F0) because no header declares the specialization. Linking them gives LNK2005. With
    two probes spent, it waits for a CCountedPointer.h declaration opt-in that those two rows define (FOLLOWUPS.tsv).
- **u28 (header_lane after a re-check):** engine/CEngineLightingManager.h declares no FrameEnd override, and binder 0x00B47980 is the PDB
  ?FrameEnd@CEngineLightingManager@@UAEXABVCEngineComponentParams@@@Z. Its HEAD row-local model (a made-up CEngineFrameListener base,
  FrameEnd(long)) is not a rename away from that (vfptr / base change, R522-7).
- **u9, u11 (rename in the row-local declaration, R522-7):** the action ctor stand-ins `N_<addr>::CCreatureAction_*` become the PDB
  classes CCreatureAction_JackGetUp and CCreatureAction_StopEatingAtTable, each taking `CThingCreatureBase&` (R489-3). Neither class has
  an engine header; JackGetUp has only a flat `_quarantine/` header with no ctor (RULINGS_NEEDED C03-1).
  - Each class's implicit dtor COMDAT is renamed with it (??1CCreatureAction_JackGetUp@@UAE@XZ / ??1CCreatureAction_StopEatingAtTable@@UAE@XZ,
    pk NOADDR). So these are not rename-only objects under R521-1, and both rows took the full gates.
  - u11 also renames its own stand-in class to CAIStateGroup_EatAtTable with Eat protected, so the self becomes the PDB
    ?Eat@CAIStateGroup_EatAtTable@@IAE_NPAVCThing@@@Z (RULINGS_NEEDED C03-2).
- **u24:** the stand-in CEngineCameraMethods, with its local C2DBoxF / CMatrix3x4 / CEngineCameraDesc views, gives way to
  engine/CEngineCamera.h's retail class. The opt-ins are FABLE_RETAIL_CENGINECAMERA_POSITION, FABLE_RETAIL_CENGINECOMPONENT and
  FABLE_RETAIL_SCENEGRID_VISIBILITY_PASS27, the same ones the landed 0x00B92950 uses; the position comes from PeekCameraPos().
  - Probe 1 was SRC_FAIL: the header's sizeof(CEngineCamera)==552 assert needs FABLE_RETAIL_CENGINECOMPONENT. Probe 2 is RELOCATION_MATCH.
  - The Leaf line is now the full self (it was the bare `PreloadPrimitives`).
- **u26:** the stand-in CPrimitiveMethods is dropped. engine/CEngineInternalPrimitiveBase.h's attached branch (ATTACHED +
  SCENEGRID_VISIBILITY_PASS27 + NEXT_PASS23, as 0x00B92950) declares RemoveFromList; the private NextPrimitive is read through the PDB
  getter GetNextPrimitive.
- No header was edited.

## Gates (batches/C03/evidence)
- **vland --recheck-landed, HEAD and new:** all 6 rows RELOCATION_MATCH / PASS on both sides.
- **Strict (r449d), not worse:**
  - 00718a00 and 00b23170 are PASS on both sides; their WARN lines go from 5 to 0.
  - 008c2490, 0096c9a0, 00b91f50 and 00b936e0 are HEADER_POLICY on both sides. Their warnings stay equal or fall (00b91f50 -3, 008c2490 -1).
  - The remaining warnings are DEBT.tsv.
- **objcmp:** every leaf RAW_EQUAL with relocation offsets equal, and `.drectve` equal on all 6 (SUMMARY.txt). Each row's Leaf is a
  symbol its new object defines.
- **name_gate:** u1 and u3 go FAIL(5) -> PASS. The rest improve: 9->7, 14->11, 28->23 and 13->11.
- **purity:** genuine on both sides; no __asm, naked, _emit or volatile.
- **pk_all --leaf on each new object:** neq 0. Every gained copy is NOADDR (`leafref n, reach n`): CCPPointerInfo ctor, ReleaseData<CSplinePosParamData>,
  the renamed implicit dtors and inline helpers, GetNextPrimitive and PeekCameraPos.
- **Definer link:** the expected counts were written first each time (link_C03_expected.txt), and the 6-row runs match them.
  - run C03: HEAD 0 / new 0 duplicates.
  - plant (a second copy of 0096c9a0's object): HEAD 1 (old self) / new 1 (new self).
  - run C03cen (the 6 rows + the 22 census emitters below): HEAD 1 / new 1, the same pre-existing pair
    ?AllocateMode@CTCCreatureModeManager@@... (0073ae10 v 0073a8e0, two landed census objects, not batch rows); no duplicate on a batch self.
  - No landed self or Leaf line is among the gained names.
- **Emitter census of the new template selves** (evidence/census/): the HEAD source of every landed row whose text names CCountedPointer
  and one of CModeBase / CMeshMorphSet / CSplinePosParamData (187 rows, the 3 batch rows excluded; work/cen_addrs.txt), compiled with
  nf.compile_one (all 187 compiled: 179 RELOCATION_MATCH, 8 MATCH). For each object I recorded whether it DEFINES
  ??0?$CCountedPointer@VCModeBase@..., ?Reset@...CMeshMorphSet... or ?Reset@...CSplinePosParamData....
  - 21 objects define the CModeBase ctor; pk_all --addrs at 0x00718A00 reads EQ (78 bytes) in all 21.
  - 2 define Reset<CMeshMorphSet> (007222b0, 00728000), EQ at 0x007222F0. This is what took u2 out (link above).
  - None defines Reset<CSplinePosParamData> besides the batch row.
  - Note: cen.py ran as one background loop under `timeout 3000`; each cl compile inside it ran under vland's own 180 s limit. The whole loop
    was not under `timeout 900` as the hand-off asked. It is a census read, not a grade, and every grade above ran under `timeout 900`.
- **Callee pairs:** each row has exactly one changed pair, HEAD -> new (callee/*_diff.txt). The absolute check against the new
  dry-run records reads 27 SELF and 7 TABLE (from the 7-row dry-run records; the 3 u2 lines moved to held/). The 2 NOT_BOUND are the ??_C literal pairs, unchanged (callee_abs.txt).
- **Layout (laymove r3, layout/):** 25 lines, all numeric and SAME_OFFSET. They cover the counted-pointer / count-block pairs of u1 / u3
  (sizeof 8 / 12), CEngineCamera::CameraDesc +0x14 / sizeof 552 and CEngineCameraDesc::WorldPosition +0x40 / sizeof 108 (u24), and the
  CEngineInternalPrimitiveBase / CNativeOcclusionBase / CNativeOcclusionGroup offsets and sizes (u26).
- **Table:** re-derived from the new objects (rederive.tsv).
  - TABLE_CHANGES.tsv: 3 replace + 3 delete (the u2 replace of Destroy_007222b0 left with u2).
  - The deletes are NF517 duplicates: the new pair is already tabled under 00867010, 00b92500 and 00b8ff70.
  - apply_table --dry: misses 0; multi-target 21 -> 21. HAND is empty.
- **Old-spelling census** (oldspelling_census.tsv, non-comment lines over every rebuild/src/compiled source): every dropped token is
  emitted only by batch rows.
  - 00848db0 and 008ed950 name Destroy_007180b0 in comments only.
  - 00b92660, 00b92f80, 00b92e50 and 00b92d30 declare CEngineCameraMethods::ClipWorldSpaceBoundingBox but never call it, so their objects
    emit no symbol for it.
  - Object check (oldspelling_objects.tsv): those six landed rows' HEAD objects compiled and read with llvm-nm (defined and undefined);
    none emits ?ClipWorldSpaceBoundingBox@CEngineCameraMethods@@, ?RemoveFromList@CPrimitiveMethods@@ or ?Destroy_007180b0@@ (00b92f80
    defines only its own inline ?Position@CEngineCameraMethods@@, not a deleted line).
  - Hence deletes, no rewitness.
- **T3:** every column, with and without 0x, rows and relocation targets, re-run for the 6 rows (T3_SCAN_full.txt, 29 hits on 23 lines;
  T3_PULL.tsv).
  - 4 lines close: nf285 lines 40 / 44, nf287 lines 72 / 74.
  - 19 lines are pull_and_restore, among them nf284 deferred-12 (2 of its 10 addresses answered). No T3 line names a batch row in
    column 2 / 3 (the nf295 0x007222f0 line left with u2).
- **Hash-keyed lists:** no HEAD sha1 is in any list (hash_lists.txt).
- **land_check by import (6 rows):** screen OK; results OK (6). The holds stage stops at "claim wfr3 is still claimed" (the coordinator's
  line); its per-row loop finds only my own locks (released at the end): no T3 line and no open claim names a batch row.
- **orig/:** equal to HEAD for every source and test (orig_cmp.txt).

## Screens
- No lock, other wfr3 pool, HOLDS.tsv line or open claim names a batch row.
- HEADER_QUEUE names 0x0064F885 (F569-7) and 0x00B2F8E0 (F552-5). Those units (u21, u22, u29) are header_lane.
- HEADER_QUEUE line 169 (F565-5, row 0x008F47E0) names 0x00718A00 only as a callee it would respell to the same PDB ctor this batch lands:
  consistent with u1, not a hold.
- Operations: no git, rm, sleep or kill was used, and nothing was written in the repo.
  - The first orig/ copy attempt mis-parsed binders.txt, and cp refused it (multiple sources to a non-directory target); nothing was copied.

## For the coordinator
- Apply the 6 rows and TABLE_CHANGES.tsv (HAND is empty). relabel.tsv is empty (its one line, 007222f0, left with u2).
- There are no header changes, so the lander's pre stage grades HEAD as is.
- Pull the 19 pull_and_restore lines and close the 4 answered lines (T3_PULL.tsv).
- Header-lane declarations are in FOLLOWUPS.tsv: 20 unit lines (u2 and u28 added), plus the queued F569-7 for u21 / u22.
- Two ruling questions are in RULINGS_NEEDED.tsv: whether `_quarantine/` headers count as serving (C03-1), and the u11 self-class rename
  (C03-2). Rows 008c2490 (u9) and 0096c9a0 (u11) rest on them. If the rulings go the other way, strip those two rows; the other four are
  independent (each its own unit), and the tracker moves of 0x008C3810, 0x0096C820 and 0x0096C9A0 go with them.

## Close-out
- All 7 locks (the 6 batch rows and 007222f0) released with lock.sh; each w22/nflocks/<addr>/owner reads `released` (LOCKS.txt).
- work/rsroot, work/cen and work/plant cleaned through clean.py; no tracker dump is left (work/trk keeps only logs and stamps).
