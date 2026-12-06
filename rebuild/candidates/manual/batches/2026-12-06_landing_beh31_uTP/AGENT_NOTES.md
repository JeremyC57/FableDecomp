# Agent BEH31 (2026-12-06): behaviour lane after BEH30 (worktree wt_BEH31 = HEAD 1447a89755)

Tools: BEH30's tools/ copied, repointed to agentBEH31 / wt_BEH31, claim tag BEH31. git: I ran none; naming_status (headrec / trksim2) ran with the `nogit`
shim; lcnc.sh drops the shim only for land_check's own read-only `git show`. Every compile / grade / land_check / tracker call waited on
$S/LANDING_IN_PROGRESS (a landing held my first mkrun at 23:16 until it cleared). ppcheck: not applicable (no new Alloc row; both rows are landed rows re-landed;
leaf / pk / relocations checked by post2.sh).

## Landing order
1. **runs/uTP** (stands on HEAD alone; RESULTS.tsv = ACCEPT x2) -- T3 nf437's last row 0x0089B780 onto the shared headers, plus 0x00661EA0 respelt from
   the free stand-in to ?SetUpdateMovementVectorThisFrame@CThingCreatureBase@@QAEX_N@Z (Ego_r + FableWin; Ego_r order = retail order). 0x0089B780
   RELOCATION_MATCH + PASS strict (/GS, HEAD test); 0x00661EA0 MATCH + PASS strict (new test, PassPattern PERSIST_OK kept). relabel.tsv (0x00661EA0).
   Headers add-only: CThingCreatureBase.h `_SETUPDATEMOVEMENTVECTORTHISFRAME`, CTCCarrying.h `_UPDATECARRIEDOBJECTS`. TABLE_CHANGES 1 delete (the made-up
   CTeleportThing binder); DERIVED add SetUpdateMovementVectorThisFrame -> 0x00661EA0 (witness 0x0089B780). EXPECTED_MOVES: 0x00661EA0 split_unknown ->
   agree_pdb. Checks: hdrcheck2 default + 119 existing macros `=same`; includer proof 1,773 / 1,773 SAME; pk 0 NEQ (no gained NEQ copy, so no symeq
   list needed); GATE2 OK 2/2; land_check pre (no-claim, T3PORT=0089b780:nf437) PASS.

## T3 lines a run ports
- nf437 (`family`, T3_PORT_QUEUE.tsv line 3083): uTP ports 0x0089B780, the line's only open row -> close the line when uTP lands (T3_PORTED.tsv). The
  real land_check holds on it unless the line is dropped / skipped.

## Recipe notes
- CTCPhysicsBase (engine header, PDB slot order): +0x78 = slot 30 SetPosition, +0x7C = slot 31 ResetPosition. HEAD's local model called +0x7C "SetPosition";
  the port's only diff before the fix was `[edx+78h]` x3. Check a local model's slot names against the header's, not just its offsets.
- CTCPerceiveThing.h: ResetPerceptionVariables (RADII block) sits inside `FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS` (lines 208-295): define
  FABLE_RETAIL_CTCPERCEIVETHING + _AWARENESS + _RADII.
- CTCCreatureGenerator.h pulls CEnginePrimitiveHandle: needs FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE.
- The four GetTC sites of 0x0089B780 differ in register use (two read end() as `[edi+48h]`, two through a register); CThing.h GetTC expanded gives all four
  as retail -- no per-site hand tuning was needed.
- HEAD's model names fixed by the port (no table effect, virtual / data): IsCreature -> CThingCreatureBase slot 77 IsPlayerCharacter; SetThingHeading ->
  EntitySetFacingAngle (474); GetRegionAt -> CWorldMap slot 16 GetMapNumberAt; AllowRegionLoad -> CWorld DisplayMiniMapOnRegionLoad; CTCCreatureGenerator
  +0xA1 Teleported -> DoNavCheckOnGeneration (Ego_r).

## Held (HELD.tsv)
- 0x00834760: blocked by a landed access spelling: its UpdateAction callee 0x006643C0 is landed as ?UpdateAction@CThingCreatureBase@@QAEXXZ but Ego_r and
  FableWin both say IAEXXZ (protected). A strict port emits the PDB spelling, which no landed row defines. The fix is the already-ruled R522-7 in-place access
  rename (landing_beh28_uTF) of 0x006643C0 + binders (0x0082FD90, 0x00834760, 0x006AD9D0, and the function holding call site 0x006645CF): unstarted work,
  no ruling needed (NAME_FIXES.tsv; R522_7.tsv stays header-only). The port plan is in HELD.tsv. Note for that port: it also
  needs CThingCreatureBase.h, so build its overlay on the post-uTP header.
- Not started for context: nf305's three binders of 0x00661ED0, 0x0083C800 / 0x0083CA90, 0x0074BAA0, 0x00849700 / 0x00849380, the pool.

RULINGS_NEEDED.tsv: none.
Base check before hand-back (read-only cmp against /home/user/FableDecomp after the 23:16 landing): both orig/ sources and HEAD tests, the CThingCreatureBase.h /
CTCCarrying.h bases, the nf437 T3 line and 0x00661EA0's PassPattern PERSIST_OK are unchanged in main; the CTeleportThing delete line is still there; no
SetUpdateMovementVectorThisFrame line or self exists in main's reloc_bindings / self_symbols.
RELOC_NAME: the strict grade of 0x0089B780 warns `?SetUpdateMovementVectorThisFrame... -> 00661ea0 labelled 'CThing::SetAsGameStatePersisted'` (the stale
catalog label relabel.tsv fixes). It is a warning: only LANDVERIFY_STRICT_RELOCS=1 makes it fatal (verify_and_land.py 634) and no landing tool sets it; if the
landing grades with it, apply relabel.tsv after pre and before the land grade. HEADER_REQUESTS.tsv: none. DESCRIPTIVE_NAMES.tsv: none (both new names are Ego_r + FableWin). NAME_FIXES.tsv: 6 lines (2 done in
uTP, 3 open, 1 lead: 0x013B86D5 may be Ego_d's ?GCombatStressTestDebug@NGlobalConsole@@3_NA, one source with no address, not applied).
Headers touched: CThingCreatureBase.h (my set), CTCCarrying.h (outside the named set; not in BRIEF_DEF25's set). Used read-only: CThing.h (no macro added),
CTCPhysicsBase.h, CTCCreatureNavigation.h, CTCPerceiveThing.h, CTCCreatureGenerator.h, CWorld.h, CWorldMap.h, CAIGameCameraBase.h, CGameCameraManager.h,
CGameEvent.h, CScriptThing.h, CGameScriptInterface.h, CIntelligentPointer.h, CCountedPointer.h.
