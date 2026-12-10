# r3_preload: CEnginePrimitiveManagerMeshBase preload group (agent FIX2)

| address | function | HEAD | new |
|---|---|---|---|
| 0x00BEC470 | PreloadBumpTexture | DIFFER(467v526) | RELOCATION_MATCH PASS (ns + st) |
| 0x00BEC000 | PreloadDiffuseTexture | DIFFER(319v1124) | RELOCATION_MATCH PASS (ns + st) |
| 0x00BEC950 | GetOverlaidTextures | DIFFER(517v578) | RELOCATION_MATCH PASS (ns + st) |

Rows on the shared engine headers (the old `candidates/preload_bump_texture_compiled.h` model is gone from all three rows and tests).
Statement order from the FableWin.pdb debug bodies (0x02EE4AE0 / 0x02EE4900 / 0x02EE4C40); inline callees by their PDB names
(PeekGraphicInfoFrame, CGraphicInfoFrame::GetTexture, GetCurrentLoadedMipmapLevel, GetTextureDecal, GetDecalID).

Header changes (HEADERS/engine, add-only, default-off, ppid 406/406 same):
- CEnginePrimitiveManagerMeshBase.h: `FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_ACCEPTABLEPRELOADMIPMAP` declares the private static
  `GetAcceptablePreloadMipmap` (Ego_r 0x00AA3DE0 / FableWin 0x02EE4810, retail 0x00BEBBE0; calls 0x00BEC519 / 0x00BEC107 / 0x00BEC2F9).
- CGraphicInfoFrame.h (STATICBLOCKS branch): `FABLE_RETAIL_CGRAPHICINFOFRAME_CURRENTLOADEDMIPMAP`, FableWin `GetCurrentLoadedMipmapLevel`.
- CEngineInternalPrimitiveMorphInfo.h: `FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_GETTEXTUREDECAL`, FableWin 0x02E80B10
  `GetTextureDecal`, FABLE_FORCEINLINE with an `// Inline-budget:` line (plain inline leaves it called: DIFFER 1075v1124; retail expands it
  at 0x00BEC02A..0x00BEC06C and keeps the uncalled copy 0x00BD8800, pk EQ).
- C3DMeshMaterial.h: `FABLE_RETAIL_C3DMESHMATERIAL_DECALID`, FableWin 0x02E8E830 `GetDecalID`.

Symbols: 0x00BEC950 respelled SI -> KI (PDB: protected static). NAME_FIXES: 0x00BEE5D0's made-up
`?Resize_CRetailVector_00bee5d0@...` -> STLport `vector<const CTexture*>::resize(size_type,const value_type&)` (pk EQ; DESCRIPTIVE_NAMES
line: library name, the PDBs carry only the one-argument overload). No table, catalog or T3 change.

Cleanup after landing r2_composed and this run: `rebuild/include/candidates/preload_bump_texture_compiled.h` and
`candidates/composed_texture_compiled.h` have no includer left.

Landing: independent of r1/r2 (any order). Evidence in evidence/ (GATES.txt, GRADE_*, PKLAND_*, PPID.txt).
