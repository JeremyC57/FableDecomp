# MESHINFO_OVERFLOW: vector<NGraphicAppearance::CMeshInfo>::_M_insert_overflow

## Names
- 007091a0 ?_M_insert_overflow@?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@IAEXPAVCMeshInfo@NGraphicAppearance@@ABV34@ABU__false_type@2@I_N@Z (right at HEAD). STLport header form; landed 0077b2e0, 0077bc80, 007a6ab0 and 00706c90 (B_STRONG_2, landed) bind it.

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 0077c160 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MESHINFO_OVERFLOW/src/0077c160.cpp): CRetailVector -> std::vector of the header, overflow declared only (as at HEAD); self gets its PDB name.
- 007e1990 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MESHINFO_OVERFLOW/src/007e1990.cpp): the same for its three CRetailVector uses; the invented grow body (GrowVectorStorage_s7) is the copy the link takes and goes. engine/CThing.h moves to the top of the file, unchanged.
- 00727c20 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MESHINFO_OVERFLOW/src/00727c20.cpp): global struct vector -> std::vector; its invented grow body goes too. Needs the three-argument constructor of CMeshInfo in the shared header.

## Settled: do not decide again
- 007091a0 is right and is not edited.
- CMultiStaticMeshDef, CAppearanceDef and the component classes stay row-local as at HEAD: not wider.
- GetSubDef in 0077c160 (own noinline body of 0042b0a2) is another finding, see the GETSUBDEF sheets; not touched.

## Read or inferred
- Names: Ego_r and FableWin for 0077c160 and 00727c20; Ego_r for 007e1990.
- Nothing compiled. The tag becomes __false_type (header); 00706c90 kept its bytes with the same change.
- 007e1990 and 00727c20 keep a visible, noinline grow body because the landed text says that the tag slot depends on it.

STATUS: READY TO TRY (all three must be compiled; 00727c20 is the doubtful one, its temporary order). 0077c160 is claimed; claim 007e1990 and 00727c20. Any of the three can go alone, except that 00727c20 brings the header edit.
