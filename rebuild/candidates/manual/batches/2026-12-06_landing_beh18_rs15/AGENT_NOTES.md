# Agent BEH18 (2026-12-06): behaviour lane after BEH17 (worktree wt_BEH18 = HEAD 82ae6fc45c)
Tools: BEH17's tools/ copied (paths -> agentBEH18 / wt_BEH18, claim BEH18). Overlays per run (runs/<run>/HEADERS = HEAD + that run's
opt-in only; rsPT none). Tracker baseline regenerated on this worktree: $A/trk/rec.json (agree_pdb 33,474).
Order: item 1 (slot 15), then item 3 (PRIORITY beh18, cheap and independent) before item 2 (rsC), as the advisor suggested.

## Item 1: CThing slot 15 -- run rs15 HELD on a def-lane header grant (RULINGS_NEEDED 1, HEADER_REQUESTS 1-2); otherwise ready
- This run is T3 nf374 line 2806's port (0x004CC9B0 standin_alias, binder 0x004CA930): the coordinator can close that line with rs15.
  Line 2776 (0x005296B0 / binder 0x005299C0, the CThingPhysical ctor model) belongs to rsC.
- Unit size: one row. No reloc_bindings line binds the old self ?CreateFromDef@CThing@@QAEXPBUCThingDef@@@Z (callers use vftable slot
  +0x3C), so the self flips by SELF_SYMBOLS; one TABLE_CHANGES replace for the reserve callee.
- 0x004CA930 on engine/CThing.h (_LOADSINGLE slot 15, protected virtual, as 0x004CA010 / 0x004CA390 of the same TU), CThingBaseDef.h
  _COMPONENTS + CThingComponentSet.h _ENTRIES (DEF12) + two new def-lane accessor opt-ins (FableWin one PDB set), CThingManager.h
  _GETWORLD, CWorld.h IsSerialisingHeroState. Strict RELOCATION_MATCH PASS; pk EQ 1 NEQ 0; GATE2 OK; includers 1,268 SAME.
- Why the def-lane edit: DEF12's _ENTRIES leaves CSmallVector Start / Size protected and gives neither CSmallVector nor
  CThingComponentSet a const accessor; a const CThingBaseDef& cannot reach the entries otherwise (begin() is non-const). FableWin has
  exactly the four accessors (GetNoComponents / GetComponent next to CThing::CreateFromDef at 0x01CF39B0 / 0x01CF39D0).
- New def-lane macros (requested, staged in runs/rs15/HEADERS, diff runs/rs15/DEF_LANE_REQUEST.diff): FABLE_RETAIL_CSMALLVECTOR_CONST_ACCESS
  (engine/CSmallVector.h) and FABLE_RETAIL_CTHINGCOMPONENTSET_GETCOMPONENT (engine/CThingComponentSet.h). New BEH macro:
  FABLE_RETAIL_CTCASSASSINRUSH_SETTHINGCOLLISIONPTR (engine/CTCAssassinRush.h).
- Slot-15 identity re-read from Fable.exe: RTTI `.?AVCThing@@` vftable 0x01239ABC slot 15 = 0x004CA930.
- Recipe: `CCharString x = defString.GetString();` (a CDefString -> CCharString conversion in copy-init leaves a temp + copy ctor);
  call GetComponent(i) per use (a held `const CEntry&` spills the loop index).
- Made-up names dropped: CWorld m_loadingSavedGame is CWorld::SerialisingHeroState (+0x102, FableWin ?IsSerialisingHeroState@CWorld@@QBE_NXZ);
  CThingDef/STCDefEntry/CComponentMap stand-ins gone. Follow-up (not done): 0x00835AA0 CThingDeadCreature::CreateFromDef self is QAE, PDB MAE
  (NAME_FIXES line 3), a self-only port with no binder.

## Item 3 (PRIORITY beh18): both READY
- rsAR 0x004C8DA0: new add-only FABLE_RETAIL_CTCASSASSINRUSH_SETTHINGCOLLISIONPTR (engine/CTCAssassinRush.h: StatGetInterfaceType FableWin
  one PDB set; SetThingCollisionPtr Ego_r + FableWin); assert pinned at 40; local class gone; object identical to HEAD; strict PASS.
- rsPT 0x00832840: no header edit needed (existing FABLE_RETAIL_CTCPERCEIVETHING + _SETASDIRECTLYAWARE); local class gone; object
  identical to HEAD; strict PASS. BEH17's CTCPerceiveThing.h HEADER_REQUESTS line is withdrawn.
- Headers outside BEH17's set touched: none beyond the brief's grants (CTCAssassinRush.h). CSmallVector.h / CThingComponentSet.h are
  staged in rs15 as a REQUEST (def lane's), not as my edit; neither is named in BRIEF_DEF14.md, and DEF14 has no staged copy of either.

## Checks not run
- ppcheck: not run (all three runs are ports of landed rows; no new Alloc row; BEH15 precedent).
- Every new object: 0 WARN lines under strict headers (vland_new.log); land_check pre claim-only FAIL, no-claim PASS (runs/*/logs).

## Not reached (context)
- Item 2 rsC (0x004C9030 + binders 0x005296B0 / 0x008385B0 / 0x005299C0, NoThings 0x013B8A20): slots 15 / 41 / 44 are now all ported
  (15 pending rs15), so rsC is unblocked once rs15 lands; grade it only after rs15 has landed (??_7CThing slot 15 must bind
  the MAE spelling). The staged CThing.h `_ORIGINAL_SAVE` (BEH16 staged_rsC/) is still one add-only block on 82ae6fc45c. Not started.
- Item 4 (0x00970610 / 0x0095B280, MinionSitAtWork 0x0090F770 / 0x0090FBF0, 0x00934920, CThingMarker, JackOfBladesStage3, BackAway /
  HeroTitle / Marriage, nested entity-script Allocs): not started.

## Landing order
1. rsPT (independent, no header). 2. rsAR (independent). 3. rs15 once the def-lane opt-ins are granted (its HEADERS carries them; if DEF14 lands either file first, re-apply
   DEF_LANE_REQUEST.diff instead of copying the whole files). Then rsC (future run).
- Follow-ups: 0x00835AA0 self respell (NAME_FIXES 3); rsPT's C-style downcast (README).
No run depends on another. land_check pre: logs/land_check_pre{,_noclaim}.log per run.
