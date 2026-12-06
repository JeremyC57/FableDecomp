# Agent BEH25 (2026-12-06): behaviour lane after BEH24 (worktree wt_BEH25 = HEAD 47dbacaa66)

Tools: BEH24's tools/ copied, paths repointed to agentBEH25 / wt_BEH25, claim tag BEH25. Changes: pkrun.sh exports FABLE_ROOT=${FR:-$W}
(BEH24's note: env.sh points it at the main repo); trksim2.sh takes a new row's file path from <run>/NEWFILES.tsv and appends
<run>/MANIFEST_ROW.tsv to the shadow manifest. git disclosure as BEH22-24: naming_status runs with the `nogit` shim; lcport.sh drops the shim only
for land_check's own read-only `git show`. I ran no git command myself.

## Landing order (independent of each other; both on HEAD 47dbacaa66)
1. runs/n838580 -- 0x00838580 CThingNoise::ConstructFromParams, new thin row of 0x008385B0 (ruling 2). READY (payload carries the owner's /Gr). New row: MANIFEST_ROW.tsv,
   NEWFILES.tsv (row + test paths). No header change.
2. runs/uTN -- the CThingTrackNode ctor unit (scope 2, first of three callers): 0x00837C70 ctor now binds ??0CThingPhysical@@QAE@K@Z; 0x00836D00
   dtor and 0x00838500 thin ??_G ported; 0x00837CE0 / 0x008384F0 / 0x00837040 respelt (made-up QAE -> PDB virtual). READY: 6 rows,
   RELOCATION_MATCH x5 + MATCH x1, all PASS strict; vtgate2 GATE2 OK x6; pk 0 NEQ (HEAD's six objects had 3, cured); land_check pre (no-claim copy;
   the claim copy stops only on the claim line) PASS. READY pending RULINGS_NEEDED 1 (0x00837C70 as a second Option S definer of ??1CThingTrackNode). Header: engine/CThingTrackNode.h new add-only FABLE_RETAIL_CTHINGTRACKNODE_OVERRIDES (hdrcheck2 =same, 23 includers 0 differ).
   TABLE_CHANGES 1 delete; 6 slot lines; relabel 0x00837B30; EXPECTED_MOVES 4 to agree_pdb.

## T3 lines a run ports
- uTN: T3 nf310 line 1021 (0x006A5AF0 binders): ports the binder 0x00837CE0 (now ?SerialiseGameState@CThingPhysical@@UAE_NAAVCPersistContext@@@Z).
  The line stays open (0x0083C230 CThingSwitch, 0x0083D940). It names 0x00837CE0 only in its reason column, so the holds stage passes without
  T3PORT (no-claim copy PASS); the coordinator closes nothing for it and should note the binder as ported.
- n838580: none (rows.txt is 0x00838580 only; T3 nf437 names 0x008385B0, which this run does not touch).
- nf437 line 3086: not started (HELD.tsv); no change.

## Recipe notes
- A ctor port onto the shared headers is a vftable unit: the TU emits ??_7<Class>, ??_7CThingGameObject and their ??_G. Census first
  (`vtdump.py <retail vft>`): every slot whose landed self is a made-up non-virtual spelling must be respelt in the same run, or vtgate2 is BAD.
- The ??_G form: with no destructor declared, VC7.1's implicit dtor omits the vptr store (41 v retail 47 for CThingTrackNode); declared but
  defined elsewhere gives the 28-byte call form. Retail's TU held ctor + dtor + ??_G together, so the ctor row includes the dtor row (Option S)
  and the ??_G is a thin row of the dtor row: one identical copy in all three objects (symeq d5b2ae739332).
- CThingTrackNode::DrawIsDrawable is `PeekComponent().IsEditorActive()` (CMainGameComponent.h _EDITOR slot 9); several other DrawIsDrawable rows
  bind made-up GetDisplayEngine spellings at 0x004C7A70 (NAME_FIXES 1).
- CThingTrackNode::SerialiseGameState on the shared CPersistContext.h: `!context.IsSaving()` gives retail's mode test; the two-argument
  `Transfer("TrackName", TrackName)` (FABLE_RETAIL_CPERSISTCONTEXT, no _NAMED_DEFAULTS) binds the PDB template spelling at 0x00411010.
- A new row is outside the worktree manifest: grade on a mkshadow.py shadow whose functions.tsv carries MANIFEST_ROW.tsv. The tracker leaves
  the address out until landing fills the manifest row's landed fields, so its EXPECTED_MOVES is not measurable here (header-only file; adding a catalog line to the shadow did not help).

## Not reached / held (HELD.tsv)
0x00529B00 CThingSwitch and 0x007031C0 CThingObject ctors (each a 6+-row vftable unit: the slot respells are listed with their PDB spellings),
T3 nf437's six rows, scope 4. RULINGS_NEEDED.tsv: whether a ctor port may land before its slot respells.

Headers touched: engine/CThingTrackNode.h only (not in BRIEF_DEF20's NUISystem set). No CThing.h macro added.
trk/rec.json (naming_status on HEAD 47dbacaa66) deleted at hand-back to save disk; tools/headrec.sh rebuilds it.
