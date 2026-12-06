# Landing BEH21 (2026-12-06): CThingGameObject::OnCreate group (rsG, T3 nf305) and the CThingVillage ctor unit (rsV, T3 nf374)

| record | rows | kind |
|---|---|---|
| this (rsG) | 0x00838A40 `?OnCreate@CThingGameObject@@MAE_NXZ` (QAE -> MAE) and its binders 0x0083B610 CThingVillage, 0x0083BA20 CThingHolySite, 0x0083BE20 CThingSwitch, 0x0083D6F0 CThingPhysicalSwitch, each on its PDB `OnCreate` self (made-up `vfunc_8` / QAE / UAE before); TABLE_CHANGES 5 replaces | port x5 |
| `..._beh21_rsV` | 0x005299C0 `CThingVillage::CThingVillage` on the shared headers (its base call binds `??0CThingPhysical@@QAE@K@Z` at 0x005296B0, that address's own spelling, not `??0CThing@@QAE@J@Z`); thin `??_GCThingGameObject` 0x005298C0; 0x005298E0 SetThingStandingOn (made-up name replaced, relabelled); 0x00529A20 ModifyHealth; 0x004C73B0 `??3CThing@@KIXPAX@Z` (relabelled) | port x5 |

Coordinator checks: header bases unchanged since the agent's worktree (d396ea8614); every diff add-only (CThingGameObject.h / CThingVillage.h
`_OVERRIDES`, CThingVillage.h `_CURRENTGRAPHIC` as a new `#elif` branch of the existing DEFINITION chain, CThingSwitch.h /
CThingPhysicalSwitch.h / CThingHolySite.h `_ONCREATE`, CThing.h `_OPERATORDELETE`; CThingHolySite.h's assert pinned at line 45); BEH21's
includer proof 5,031 of 5,032 SAME (one `__FILE__` path). T3 nf305 (0x00838A40) and nf374 (0x005296B0, binder 0x005299C0) closed by hand:
each run is its line's port (T3_CLOSED.tsv). land_check pre PASS x2; relabel 2; land 10, 0 held. Tracker exactly 11 moves (agree_pdb
33,508). pk 0 NEQ on rsG; rsV's two `??0?$CIntelligentPointer@VCThing@@@@QAE@XZ` lines are equal-length EQ_AMBIG (18 v 18 at two retail
addresses: R-WFB1-AMBIG = EQ). Witness OK x2; 57 vftable slot lines applied (`??_7CThing` / CThingPhysical / CThingGameObject /
CThingVillage slots onto addresses with no other spelling; `??_E` skipped). BEH20's "+0x24 PThingStandingOn DIFF" was the missing
CurrentGraphic zeroing, closed by `_CURRENTGRAPHIC` + `CENGINEGRAPHIC_CTOR`.

## Ruling on RULINGS_NEEDED.tsv
1. **held_rsVd (~CThingVillage 0x0083B390 + thin `??_GCThingVillage` 0x00529A40) stays held until its R-LINKORDER-1 record exists.**
   R-LINKORDER-1 needs all four conditions written down (compiler-generated; retail's bytes prove the link order, i.e. retail's slot 0 is the
   28-byte ctor-TU copy at 0x00529A40 while a dtor TU would emit the 36-byte inlined form; the EQ copy lands pick-any with a definer link
   adding nothing; the NEQ copy listed in DEBT.tsv), as in `pending/2026-12-03_park50_continuation/PRED/assassins/README.md`. The next
   agent writes that record; then both rows land together.

Next (`PRIORITY beh22`): held_rsVd with its R-LINKORDER-1 record; 0x00838BA0 CThingGameObject::WorldUpdate group (self + three made-up
`GetState` binders; T3 nf315 / nf386; fixes 0x006A6880's binder spelling); the CThingNoise unit (T3 nf437's seven rows) with rsC + rsPC
and nf310's ~CThing spelling. rsPC's EXPECTED line for 0x004C73B0 is now stale (re-measure); its TABLE_CHANGES still apply.

Worktree HEAD at hand-back d396ea8614; landed on 1e7af89edf.
