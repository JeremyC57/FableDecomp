# runs/rsG (agent BEH21): the 0x00838A40 CThingGameObject::OnCreate group (PRIORITY beh21; **T3 nf305's port**, QUEUE line 916)
**Status: READY.** 5 RELOCATION_MATCH + test PASS, strict headers + strict leaf, no RELOC_IDENTITY; pk_all 0 NEQ; vtgate2 GATE2 OK x5;
land_check pre: claim-only FAIL (no BEH21 claim line), no-claim FAIL only on `holds: 00838a40 T3 nf305` (this run is that line's port),
and the port copy (no-claim + nf305 skipped, `logs/land_check_pre_port.log`) PASS through stale + HEAD grade. Lands BEFORE rsV (rsV's
0x0083B610 vftable slot 8 needs this run's self; vtgate2 for rsV uses this run's SELF_SYMBOLS).

| address | old self | new self | how |
|---|---|---|---|
| 0x00838A40 | ?OnCreate@CThingGameObject@@QAE_NXZ | ?OnCreate@CThingGameObject@@MAE_NXZ | local model -> CThingGameObject.h new `_OVERRIDES`; base call binds 0x006A4D20's self MAE (was QAE); `PThingStandingOn = CIntelligentPointer<CThing>(0)` with CIntelligentPointer.h `_ASSIGN`; EQ 94 first try |
| 0x0083B610 | ?OnCreate@CThingVillage@@QAE_NXZ | ?OnCreate@CThingVillage@@MAE_NXZ | local model -> CThingVillage.h new `_OVERRIDES` (+ GetCurrentGraphic IBE), CThing.h AddTC / PTCGraphicAppearance, CTCGraphicAppearance `_SETMAINGRAPHIC`; binder of 0x00838A40 QAE -> MAE |
| 0x0083BA20 | ?OnCreate@CThingHolySite@@UAE_NXZ | ?OnCreate@CThingHolySite@@MAE_NXZ | local model -> CThingHolySite.h `_DEFINITION` + new `_ONCREATE`; shape = CThingBuilding::OnCreate 0x0082D6F0; binder UAE -> MAE |
| 0x0083BE20 | ?vfunc_8@CThingSwitch@@UAE_NXZ (made-up) | ?OnCreate@CThingSwitch@@UAE_NXZ | CThingSwitch.h new `_ONCREATE` (public per both PDBs); binder made-up QAEEXZ -> MAE |
| 0x0083D6F0 | ?vfunc_8@CThingPhysicalSwitch@@UAE_NXZ (made-up) | ?OnCreate@CThingPhysicalSwitch@@MAE_NXZ | CThingPhysicalSwitch.h new `_ONCREATE`; binder made-up QAEEXZ -> MAE |

- Every binder of 0x00838A40 is now on the self's spelling MAE (0x00835FD0 already was): the address leaves with one spelling. 0x006A4D20's only
  other binder (this run's 0x00838A40) moves onto its self MAE. Slot owners confirmed by RTTI: CThingSwitch 0x012453FC / CThingPhysicalSwitch
  0x01245644 / CThingHolySite 0x012452DC / CThingVillage 0x012451BC slot 8.
- Headers (runs/rsG/HEADERS, add-only, nothing defines the new macros): CThingGameObject.h `_OVERRIDES`; CThingVillage.h `_OVERRIDES` +
  `_CURRENTGRAPHIC`; CThingSwitch.h / CThingPhysicalSwitch.h / CThingHolySite.h `_ONCREATE` (CThingHolySite.h's bare FABLE_STATIC_ASSERT on
  line 45 pinned as FABLE_STATIC_ASSERT_AT(45, ...): it moved). hdrcheck2 logs/hdrcheck2.txt: every pre-existing macro =same, only the new ones
  DIFF. Includer proof (rsG + rsV headers together) logs/incproof.txt: 5,032 includers, 5,031 SAME + 1 __FILE__-path-only DIFF.
- Tests: the HEAD tests (they print the registered `<addr>_TEST PASS` patterns).
- EXPECTED_MOVES (trksim, TABLE_CHANGES applied): 6 moves, 0x006A4D20 / 0x00838A40 split_fixable -> agree_pdb, the four binders
  agree_unverified -> agree_pdb. No relabel (catalog names already OnCreate on these classes).
