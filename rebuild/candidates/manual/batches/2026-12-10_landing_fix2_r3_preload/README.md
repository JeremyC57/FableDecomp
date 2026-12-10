# Landing fix2_r3 (2026-12-10, account A, agent FIX2): the three CEnginePrimitiveManagerMeshBase texture preload rows, now byte-exact

All three were in the landed catalog but never byte-matched (full scan 2026-12-09). Re-authored with their tests on the shared engine headers
(candidates/preload_bump_texture_compiled.h is no longer used; with fix2_r2 it and composed_texture_compiled.h have no includer left: debt).
New tests compile the row; callees the cases never reach are /alternatename stand-ins.
- 0x00BEC470 PreloadBumpTexture DIFFER(467v526) -> RELOCATION_MATCH PASS; 0x00BEC000 PreloadDiffuseTexture DIFFER(319v1124) -> RELOCATION_MATCH
  PASS; 0x00BEC950 GetOverlaidTextures DIFFER(517v578) -> RELOCATION_MATCH PASS, self respelled SI -> the PDB `KI` (protected static: Ego_r
  0x00AA4880, FableWin 0x02EE4C40). Non-strict and strict; purity genuine; reloc_identity no HARD/WARN; pk_all no NEQ (EQ: LowerBound 0x00BD8480,
  GetTextureDecal 0x00BD8800, vector<const CTexture*>::resize 0x00BEE5D0).
- Headers (add-only, default-off opt-ins; ppid over a full copy of the include tree per header, PPID.txt): CEnginePrimitiveManagerMeshBase.h
  ACCEPTABLEPRELOADMIPMAP (private static GetAcceptablePreloadMipmap, retail 0x00BEBBE0); CGraphicInfoFrame.h CURRENTLOADEDMIPMAP (STATICBLOCKS
  branch); CEngineInternalPrimitiveMorphInfo.h GETTEXTUREDECAL (FABLE_FORCEINLINE with an `// Inline-budget:` line: plain inline gives
  DIFFER(1075v1124); EXTRA_RULES 2026-11-08); C3DMeshMaterial.h DECALID.
- Tracker: 00bec950 unmeasured -> agree_pdb.
- NAME_FIXES (follow-up, not applied): landed 0x00BEE5D0's made-up `?Resize_CRetailVector_00bee5d0@...` is the STLport
  `?resize@?$vector@PBVCTexture@@V?$allocator@PBVCTexture@@@std@@@std@@QAEXIABQBVCTexture@@@Z` (pk EQ); DESCRIPTIVE_NAMES.tsv in this record
  carries its library-name line for that respell.
