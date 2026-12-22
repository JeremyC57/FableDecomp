# FINDIF_MESHINFO: two std::__find_if bodies of the clothing mesh lookup

## Names
- 005ba23a ??$__find_if@PAVCMeshInfo@NGraphicAppearance@@VCIsMeshInfoWithIndex@@@std@@YIPAVCMeshInfo@NGraphicAppearance@@PAV12@0VCIsMeshInfoWithIndex@@ABUrandom_access_iterator_tag@0@@Z. Sources: FableWin ??$_Find_if@PAVCMeshInfo@NGraphicAppearance@@VCIsMeshInfoWithIndex@@@std (Dinkumware twin), landed forwarders 005ba765 / 005ba778 bind these names.
- 005ba2a3 ??$__find_if@PAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@VCIsMeshAndMorphInfoWithIndex@@@std@@YIPAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@0@PAU10@0VCIsMeshAndMorphInfoWithIndex@@ABUrandom_access_iterator_tag@0@@Z. Sources: FableWin ??$_Find_if@PAVCMeshInfo@NGraphicAppearance@@VCIsMeshInfoWithIndex@@@std (Dinkumware twin), landed forwarders 005ba765 / 005ba778 bind these names.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 005ba23a (draft, NOT compiled: /opt/fable_lane/sr/sheets/FINDIF_MESHINFO/src/005ba23a.cpp): the shared body with the real element and predicate (defines and headers of its landed caller 005ba765, plus the _BODY opt-in); new self; flags line as there.
- 005ba2a3 (draft, NOT compiled: /opt/fable_lane/sr/sheets/FINDIF_MESHINFO/src/005ba2a3.cpp): the same for pair<CMeshInfo, CEngineTextureMorphSet>.

## Settled: do not decide again
- If the shared body misses a byte, keep the present in-row template and only replace SKeyedRecord / CIsRecordKeyEqualTo by the two headers' classes: sizes 12 and 24 and the first-member key are the same.
- desc lines: one-source:caller-binding (STLport spelling, no PDB set holds it).

## Read or inferred
- Read: sources, the forwarders, FableWin names.
- Inferred: predicate reads the first member of the element (retail `cmp [ecx],esi`).

STATUS: READY TO TRY (compile both homes)
