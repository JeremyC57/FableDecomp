# ROUGHAREA_BIND3: CThingSearchTools::GetAllThingsInRoughArea with the physics filters

## Names
- 008e60d0 ??$GetAllThingsInRoughArea@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@V?$CFilter_Bind3@VCThingFilter_CanCollideOrInteractWithThing@@VCThingFilter_OverlappingSphere@@VCThingFilter_HasTC@@@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABV?$CFilter_Bind3@VCThingFilter_CanCollideOrInteractWithThing@@VCThingFilter_OverlappingSphere@@VCThingFilter_HasTC@@@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z. Ego_r.pdb and FableWin.pdb have this instance with T = CThing. The caller asks for <const CThing>, so both sides are wrong at HEAD.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 008e60d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/ROUGHAREA_BIND3/src/008e60d0.cpp): text of the landed twin 0075bc40 with this row's three filters; new self.
- 008e57d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/ROUGHAREA_BIND3/src/008e57d0.cpp): one word: `<const CThing>` becomes `<CThing>`.

## Settled: do not decide again
- THINGSEARCH_00617780 (SR22) lists 008e60d0 only as a binder of 006a80a0 without an edit: its binding stays right here.
- Fallback if the twin's text differs: keep the present body and only rename its class, method and vector.

## Read or inferred
- Read: both rows, landed 0075bc40, both PDB names.
- Inferred: that the twin's text matches with these filters (both bodies have the same statements).

STATUS: READY TO TRY (compile both)
